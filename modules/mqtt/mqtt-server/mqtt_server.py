#!/usr/bin/env python3
"""MQTT broker and projector page for the MQTT exercise. Install: pip install -r requirements.txt. Run: python mqtt_server.py"""
import argparse
import asyncio
import colorsys
import json
import logging
import random
import socket
import time
from pathlib import Path
from urllib.parse import unquote

from amqtt.broker import Broker
from amqtt.client import MQTTClient
from amqtt.plugins.base import BasePlugin

STATIC = Path(__file__).resolve().parent / 'static'
TYPES = {'.html': 'text/html', '.css': 'text/css', '.js': 'text/javascript'}
ALL_LED_TOPIC = 'workshop/all/led'
SERVER_ID = 'workshop-server'
WINNER_COLOR = '#00FF00'
LOSER_COLOR = '#FF0000'

devices = {}        # name -> {'online': bool, 'seen': float, 'color': str}
names = {}          # MQTT client ID -> name from the topics of the client
chat = []           # newest last: {'time', 'name', 'text'}
quiz = {'open': False, 'start': 0.0, 'buzzes': []}
colors = {'on': True, 'current': None}
listeners = set()   # one queue for each open web page
client = None       # the server's own MQTT client
BROKER_URI = ''


def device(name):
    return devices.setdefault(name, {'online': False, 'seen': 0, 'color': None})


def log(text):
    print(time.strftime('%H:%M:%S'), text, flush=True)


def broadcast():
    state = json.dumps({'devices': devices, 'chat': chat[-30:], 'quiz': quiz, 'colors': colors,
                        'broker': BROKER_URI, 'now': time.time()})
    for queue in listeners:
        queue.put_nowait(state)


class PresencePlugin(BasePlugin):
    """Links each MQTT client to a name from its topics, and marks the name online or offline."""

    def link(self, client_id, topic):
        parts = topic.split('/')
        if client_id != SERVER_ID and len(parts) == 3 and parts[0] == 'workshop' and parts[1] != 'all':
            names[client_id] = parts[1]
            d = device(parts[1])
            if not d['online'] or d['seen'] == 0:
                log(f'+ {parts[1]} connected')
            d.update(online=True, seen=time.time())
            broadcast()

    async def on_broker_message_received(self, *, client_id, message):
        self.link(client_id, message.topic)

    async def on_broker_client_subscribed(self, *, client_id, topic, qos):
        self.link(client_id, topic)

    async def on_broker_client_disconnected(self, *, client_id, client_session):
        if client_id in names:
            devices[names[client_id]]['online'] = False
            log(f'- {names[client_id]} disconnected')
            broadcast()


async def publish(topic, text):
    await client.publish(topic, text.encode(), qos=0)


async def on_message(topic, text):
    parts = topic.split('/')
    if len(parts) != 3 or parts[0] != 'workshop':
        log(f'  {topic}: {text}')
        return
    _, name, leaf = parts
    if leaf == 'led':
        for d in devices.values() if name == 'all' else [device(name)]:
            d['color'] = text
    elif leaf == 'chat':
        chat.append({'time': time.strftime('%H:%M:%S'), 'name': name, 'text': text[:200]})
        log(f'> {name}: {text}')
    elif leaf == 'buzz' and quiz['open'] and name not in [b['name'] for b in quiz['buzzes']]:
        ms = int((time.time() - quiz['start']) * 1000)
        quiz['buzzes'].append({'name': name, 'ms': ms})
        log(f'! {name} buzzed after {ms} ms')
        await publish(f'workshop/{name}/led', WINNER_COLOR if len(quiz['buzzes']) == 1 else LOSER_COLOR)
    broadcast()


async def receive_messages():
    await client.subscribe([('workshop/#', 0)])
    while True:
        message = await client.deliver_message()
        await on_message(message.topic, bytes(message.data).decode(errors='replace'))


def random_color():
    r, g, b = colorsys.hsv_to_rgb(random.random(), 1.0, 1.0)
    return f'#{int(r * 255):02X}{int(g * 255):02X}{int(b * 255):02X}'


async def send_colors(every):
    while every > 0:
        await asyncio.sleep(every)
        if colors['on'] and not quiz['open']:
            colors['current'] = random_color()
            await publish(ALL_LED_TOPIC, colors['current'])


async def send_color_to(name):
    if name in devices:
        color = random_color()
        log(f'~ {color} to {name}')
        await publish(f'workshop/{name}/led', color)


async def start_round():
    colors['on'] = False
    quiz.update(open=True, start=time.time(), buzzes=[])
    log('? quiz round open: press BOOT')
    await publish(ALL_LED_TOPIC, '#000000')


async def handle_http(reader, writer):
    try:
        request = (await reader.readline()).decode().split()
        while (await reader.readline()) not in (b'\r\n', b'\n', b''):
            pass
        method, path = (request + ['', ''])[:2]
        if method == 'GET' and path == '/events':
            await stream_events(writer)
            return
        if method == 'POST' and path == '/quiz':
            await start_round()
        elif method == 'POST' and path == '/quiz/close':
            quiz['open'] = False
        elif method == 'POST' and path == '/colors':
            colors['on'] = not colors['on']
        elif method == 'POST' and path.startswith('/color/'):
            await send_color_to(unquote(path[len('/color/'):]))
        if method == 'POST':
            broadcast()
            writer.write(b'HTTP/1.1 204 No Content\r\nConnection: close\r\n\r\n')
        else:
            write_file(writer, path)
        await writer.drain()
    except (ConnectionError, asyncio.IncompleteReadError):
        pass
    finally:
        writer.close()


def write_file(writer, path):
    file = STATIC / ('index.html' if path == '/' else path.lstrip('/'))
    if file.parent != STATIC or file.suffix not in TYPES or not file.is_file():
        writer.write(b'HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n')
        return
    body = file.read_bytes()
    writer.write(f'HTTP/1.1 200 OK\r\nContent-Type: {TYPES[file.suffix]}; charset=utf-8\r\n'
                 f'Content-Length: {len(body)}\r\nConnection: close\r\n\r\n'.encode() + body)


async def stream_events(writer):
    queue = asyncio.Queue()
    listeners.add(queue)
    writer.write(b'HTTP/1.1 200 OK\r\nContent-Type: text/event-stream\r\nCache-Control: no-cache\r\n\r\n')
    broadcast()
    try:
        while True:
            writer.write(f'data: {await queue.get()}\n\n'.encode())
            await writer.drain()
    finally:
        listeners.discard(queue)


def lan_ip():
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
        try:
            s.connect(('10.255.255.255', 1))  # selects the interface; sends no packet
            return s.getsockname()[0]
        except OSError:
            return '127.0.0.1'


async def main():
    global BROKER_URI, client
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', type=int, default=1883, help='MQTT port (default 1883)')
    parser.add_argument('--web-port', type=int, default=8080, help='projector page port (default 8080)')
    parser.add_argument('--color-every', type=float, default=5, help='seconds between colors, 0 = off (default 5)')
    args = parser.parse_args()
    BROKER_URI = f'mqtt://{lan_ip()}' + ('' if args.port == 1883 else f':{args.port}')

    logging.basicConfig(level=logging.WARNING)
    broker = Broker({
        'listeners': {'default': {'type': 'tcp', 'bind': f'0.0.0.0:{args.port}'}},
        'plugins': {
            'amqtt.plugins.authentication.AnonymousAuthPlugin': {'allow_anonymous': True},
            f'{__name__}.PresencePlugin': {},
        },
    })
    await broker.start()
    client = MQTTClient(client_id=SERVER_ID)
    await client.connect(f'mqtt://127.0.0.1:{args.port}')
    web = await asyncio.start_server(handle_http, '0.0.0.0', args.web_port)

    log(f'Broker URI for menuconfig: {BROKER_URI}')
    log(f'Projector page: http://localhost:{args.web_port}')
    async with web:
        await asyncio.gather(receive_messages(), send_colors(args.color_every))


if __name__ == '__main__':
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        pass
