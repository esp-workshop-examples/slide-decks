#!/usr/bin/env python3
"""HTTP server for the Wi-Fi exercise. Devkits call GET /hello?name=<name>. Run: python http_server.py"""
import argparse
import json
import socket
import threading
import time
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

STATIC = Path(__file__).resolve().parent / 'static'
visitors = {}  # name -> {'number', 'calls', 'ip', 'time'}
lock = threading.Lock()
server_url = ''


class Handler(SimpleHTTPRequestHandler):
    def do_GET(self):
        url = urlparse(self.path)
        if url.path == '/hello':
            self.hello(parse_qs(url.query).get('name', [''])[0].strip()[:40])
        elif url.path == '/api/visitors':
            with lock:
                data = {'url': server_url, 'visitors': visitors}
                self.reply(200, json.dumps(data), 'application/json')
        else:
            super().do_GET()

    def hello(self, name):
        if not name:
            self.reply(400, 'Add ?name=<your-name> to the URL.\n')
            return
        with lock:
            v = visitors.setdefault(name, {'number': len(visitors) + 1, 'calls': 0})
            v.update(calls=v['calls'] + 1, ip=self.client_address[0], time=time.strftime('%H:%M:%S'))
            text = f"Hello {name}! You are visitor {v['number']}. This is call {v['calls']} from you.\n"
        print(time.strftime('%H:%M:%S'), self.client_address[0], text.strip(), flush=True)
        self.reply(200, text)

    def reply(self, status, body, content_type='text/plain; charset=utf-8'):
        data = body.encode()
        self.send_response(status)
        self.send_header('Content-Type', content_type)
        self.send_header('Content-Length', str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def log_message(self, *args):
        pass


def lan_ip():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
        try:
            s.connect(('10.255.255.255', 1))  # selects the interface; sends no packet
            return s.getsockname()[0]
        except OSError:
            return '127.0.0.1'


def main():
    global server_url
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', type=int, default=8000, help='HTTP port (default 8000)')
    args = parser.parse_args()
    server_url = f'http://{lan_ip()}:{args.port}'
    server = ThreadingHTTPServer(('0.0.0.0', args.port), partial(Handler, directory=str(STATIC)))
    print(f'Server URL for menuconfig: {server_url}')
    print(f'Projector page: http://localhost:{args.port}', flush=True)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == '__main__':
    main()
