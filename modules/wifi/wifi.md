---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Connect to Wi-Fi
footer: ESP-IDF Workshop · Wi-Fi
---

## Wi-Fi

# Four ways to use the radio

<div class="cards" style="grid-template-columns: repeat(4, 1fr);">
<div class="card"><span class="n">1</span><b>Station</b>The board connects to an access point, like your phone does. <strong>We use this mode today.</strong></div>
<div class="card"><span class="n">2</span><b>SoftAP</b>The board is the access point. Phones connect to the board, for example to set it up.</div>
<div class="card"><span class="n">3</span><b>Station + SoftAP</b>The board does the two at the same time.</div>
<div class="card"><span class="n">4</span><b>ESP-NOW</b>Boards send short packets directly to other boards. No access point is necessary.</div>
</div>

<p class="muted">ESP32-S3 uses 2.4 GHz only. It does not find 5 GHz networks.</p>

<!--
ESP-NOW is not a Wi-Fi mode in the API, but it uses the same radio. ESP-WIFI-MESH is a fifth option. We do not use it today.
Source: ESP-IDF Programming Guide, API Guides > Wi-Fi Driver, and API Reference > ESP-NOW.
-->

---

## Wi-Fi

# How a station proves who it is

| Security | What the station sends | Use |
|---|---|---|
| Open | Nothing | Guest networks. Anyone can read the traffic |
| WEP | A key | Do not use. It is broken |
| WPA2-Personal, WPA3-Personal | A password | Home and workshop networks |
| WPA2-Enterprise, WPA3-Enterprise | A certificate, or a user name and a password | Company and university networks |

<div class="tip">Today you use <strong>WPA2-Personal</strong>: an SSID and a password. You set the two values in <code>menuconfig</code>, not in the code.</div>

<!--
WPA3-Personal uses SAE. ESP-IDF supports it in station mode. Enterprise is out of scope.
Source: ESP-IDF Programming Guide, API Guides > Wi-Fi Security.
-->

---

## Wi-Fi

# The Wi-Fi workflow

<div class="flow">
<div><b>Init</b>Network interface, event loop, Wi-Fi driver</div><span>→</span>
<div><b>Configure</b>Station mode, SSID, password</div><span>→</span>
<div><b>Start</b>The radio turns on</div><span>→</span>
<div><b>Connect</b>Join the access point</div><span>→</span>
<div><b>Use</b>HTTP, MQTT, ...</div>
</div>

1. The Wi-Fi driver works in the background.
2. It tells your code what happens with **events**: started, connected, got an IP address, disconnected.
3. Your code does not wait in a loop. It reacts to each event.

<!--
The network interface (esp_netif) connects the Wi-Fi driver to the TCP/IP stack (lwIP). The default event loop carries the Wi-Fi and IP events.
Source: ESP-IDF Programming Guide, API Guides > Wi-Fi Driver > ESP32-S3 Wi-Fi Station General Scenario.
-->

---

## Wi-Fi

# HTTP: ask, then get an answer

<div class="flow">
<div><b>Your devkit</b>sends a <strong>request</strong><br><code>GET /hello?name=alice</code></div><span>→</span>
<div><b>Workshop server</b>on the presenter laptop</div><span>→</span>
<div><b>Your devkit</b>gets a <strong>response</strong><br><code>200</code> + a text</div>
</div>

- A **URL** has the server address, the path and the query: `http://<server>:8000/hello?name=alice`
- The **status code** tells the result: `200` is OK, `400` is a bad request, `404` is not found.
- The response **body** is the data. Today it is a short text.

<p class="muted">The projector shows each devkit that says hello.</p>

<!--
The workshop server is modules/wifi/http-server/http_server.py. It uses the Python standard library only.
Presenter set-up before the exercise:
  1. Connect the presenter laptop to the workshop Wi-Fi.
  2. python modules/wifi/http-server/http_server.py
  3. Open http://localhost:8000 on the projector. The header shows the server URL for menuconfig.
TODO: check that the venue Wi-Fi lets clients talk to each other (no AP isolation). Test with one devkit before the workshop.
-->

---

## Wi-Fi

# The exercise: three TODOs, one project

<div class="cards">
<div class="card"><span class="n">1</span><b>Scan</b>List the networks around you. Find the strongest network.</div>
<div class="card"><span class="n">2</span><b>Connect</b>Join the workshop network. Show the Wi-Fi state on the RGB LED.</div>
<div class="card"><span class="n">3</span><b>Say hello</b>Send an HTTP request to the workshop server. Print the response.</div>
</div>

<div class="tip">The starter project is almost empty. Each TODO comment tells you what to do. Use the documentation and the ESP-IDF examples on each slide.</div>

<!--
Plan for about 60 minutes. TODO 1 is about 20 minutes, TODO 2 about 20 minutes, TODO 3 about 15 minutes.
The starter has empty functions scan_networks(), connect_wifi() and say_hello(), and app_main() calls them in sequence.
main/CMakeLists.txt already has the components (esp_wifi, esp_netif, esp_event, nvs_flash, esp_http_client), so students do not edit CMake.
The full solution is in modules/wifi/code/wifi_solution.c. It is not in the download.
-->

---

<style scoped>
pre { font-size: 18px; padding: 8px 16px; margin: 4px 0; }
</style>

## Wi-Fi · Step 1 of 5

# Get the starter project

In the IDF terminal, go to your projects folder. Then download and unzip the project:

<span class="os">WINDOWS · POWERSHELL</span>

```powershell
curl.exe -O {{FILES_URL}}/wifi-starter.zip
Expand-Archive wifi-starter.zip -DestinationPath .
```

<span class="os">MACOS · TERMINAL</span>

```bash
curl -O {{FILES_URL}}/wifi-starter.zip && unzip wifi-starter.zip
```

<!-- download: code/wifi-starter -->

<!--
The zip has the folder wifi-starter/ at the top level. The build copies the status_led component from common/components into wifi-starter/components/.
Windows 10 and 11 include curl.exe. In PowerShell, "curl" is a different command, so type "curl.exe".
-->

---

<style scoped>
pre { font-size: 19px; padding: 10px 18px; margin: 6px 0; }
</style>

## Wi-Fi · Step 2 of 5

# Configure, build and flash

```powershell
cd wifi-starter
idf.py set-target esp32s3
idf.py menuconfig
```

1. In **Workshop Configuration**, set the Wi-Fi SSID and password, the server URL and your name.
2. In **Status LED**, set the GPIO: `38` for DevKitC-1 v1.1, `48` for v1.0. Push **S**, then **Q**.
3. Run `idf.py -p <port> build flash monitor`.

<div class="tip"><strong>Done when:</strong> the monitor shows <code>Wi-Fi exercise</code>, and the LED is blue.</div>

<!--
The presenter shows the SSID and the password. The projector page header shows the server URL, for example http://192.168.1.10:8000.
The workshop network must be 2.4 GHz.
TODO: confirm the LED GPIO of the course kit, as in the Blink part.
-->

---

## Wi-Fi · Step 3 of 5

# TODO 1: scan for networks

Fill in `scan_networks()`:

1. Start Wi-Fi in station mode.
2. Scan for networks.
3. Print the SSID, the signal strength (RSSI) and the channel of each network.
4. Print the strongest network.

<div class="tip"><strong>Read:</strong> <a href="https://github.com/espressif/esp-idf/tree/v6.1.1/examples/wifi/scan">Example: wifi/scan</a> · <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/network/esp_wifi.html">Wi-Fi API reference</a> · <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/wifi.html">Wi-Fi Driver guide</a></div>

<div class="tip"><strong>Done when:</strong> the monitor shows a list of networks, and the name of the strongest network.</div>

<!--
Solution: init NVS, esp_netif_init(), esp_event_loop_create_default(), esp_netif_create_default_wifi_sta(), esp_wifi_init(), esp_wifi_set_mode(WIFI_MODE_STA), esp_wifi_start().
Then esp_wifi_scan_start(NULL, true), esp_wifi_scan_get_ap_num(), esp_wifi_scan_get_ap_records(), and a loop that keeps the highest rssi.
Help for stuck students:
  - nvs_flash_init() must run before esp_wifi_init().
  - Make the record array static: 20 records do not fit well on the main task stack.
  - RSSI is negative. -50 dBm is strong, -80 dBm is weak.
  - A scan fails with ESP_ERR_WIFI_STATE while the station connects. Scan first, then connect in TODO 2.
-->

---

## Wi-Fi · Step 4 of 5

# TODO 2: connect and show the state

Fill in `connect_wifi()`:

1. Add an event handler for the Wi-Fi events and the IP events.
2. Connect to the SSID and the password from `menuconfig`.
3. Return only when the board has an IP address.
4. Set the LED in the event handler: **yellow** when connected, **green** with an IP address, **red** when disconnected.

<div class="tip"><strong>Read:</strong> <a href="https://github.com/espressif/esp-idf/tree/v6.1.1/examples/wifi/getting_started/station">Example: wifi/getting_started/station</a> · <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/system/esp_event.html">Event loop library</a></div>

<div class="tip"><strong>Done when:</strong> the LED changes to yellow, then green. With a wrong password, the LED is red.</div>

<!--
Solution: register on_wifi_event for WIFI_EVENT/ESP_EVENT_ANY_ID and IP_EVENT/IP_EVENT_STA_GOT_IP. Set wifi_config_t .sta.ssid and .sta.password, esp_wifi_set_config(), esp_wifi_connect(), then wait on an event group bit that the IP_EVENT_STA_GOT_IP branch sets.
LED: WIFI_EVENT_STA_CONNECTED yellow (255, 160, 0), IP_EVENT_STA_GOT_IP green (0, 255, 0), WIFI_EVENT_STA_DISCONNECTED red (255, 0, 0) and esp_wifi_connect() again.
Help for stuck students:
  - Wi-Fi is already started in TODO 1. Do not call esp_wifi_init() or esp_wifi_start() again.
  - The station example calls esp_wifi_connect() in WIFI_EVENT_STA_START. Here the station already started, so call it directly.
  - The reason field of the disconnect event tells why: 15 or 204 for a wrong password, 201 for a wrong SSID.
-->

---

## Wi-Fi · Step 5 of 5

# TODO 3: say hello to the server

Fill in `say_hello()`:

1. Send `GET` to `<server URL>/hello?name=<your name>`. The two values are in `menuconfig`.
2. Print the status code.
3. Print the response body.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/protocols/esp_http_client.html">HTTP client API reference</a> · <a href="https://github.com/espressif/esp-idf/tree/v6.1.1/examples/protocols/esp_http_client">Example: protocols/esp_http_client</a></div>

<div class="tip"><strong>Done when:</strong> the monitor shows <code>200</code> and the text from the server, and your name is on the projector.</div>

<p class="muted">Try it at home: download the workshop server.</p>

<!-- download: http-server -->

<!--
Solution: esp_http_client_config_t with .url = CONFIG_WORKSHOP_SERVER_URL "/hello?name=" CONFIG_WORKSHOP_NAME. Then esp_http_client_init(), esp_http_client_open(client, 0), esp_http_client_fetch_headers(), esp_http_client_read_response(), esp_http_client_get_status_code(), esp_http_client_cleanup().
esp_http_client_perform() also works, but then the body comes in HTTP_EVENT_ON_DATA in an event handler.
The server answers: "Hello <name>! You are visitor N. This is call M from you." Without a name, it answers 400.
Help for stuck students:
  - The response buffer needs space for a '\0' at the end.
  - "No connection": check that the laptop and the devkit use the same Wi-Fi, and that the URL starts with http://.
The download is the server, for students who want to try at home: python http_server.py
-->
