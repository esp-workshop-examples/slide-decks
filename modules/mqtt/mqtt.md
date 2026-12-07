---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Talk with MQTT
footer: ESP-IDF Workshop · MQTT
---

## MQTT

# The rules of publish and subscribe

<svg class="diagram" width="1150" height="360" viewBox="0 0 1150 360">
<defs>
<marker id="ahr" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<g transform="translate(0,0)">
<rect class="node" x="0" y="0" width="360" height="356" rx="16"/>
<circle class="bar-red" cx="32" cy="34" r="17"/>
<text class="b on-ink" x="26" y="41">1</text>
<text class="b" x="60" y="41">Subscribe</text>
<rect class="node" x="20" y="70" width="140" height="56" rx="10" style="fill: #fff"/>
<text class="b" x="36" y="95">phone</text>
<text class="sub" x="36" y="115">wants temp</text>
<rect class="node" x="200" y="70" width="140" height="56" rx="10" style="fill: #fff"/>
<text class="b" x="216" y="95">lamp</text>
<text class="sub" x="216" y="115">wants light</text>
<path class="edge" d="M90,126 L128,186" marker-end="url(#ahr)"/>
<path class="edge" d="M270,126 L232,186" marker-end="url(#ahr)"/>
<rect class="node node-ink" x="60" y="190" width="240" height="90" rx="12"/>
<text class="b on-ink" x="80" y="218">broker</text>
<text class="mono on-ink" x="80" y="244" style="font-size: 15px">temp  → phone</text>
<text class="mono on-ink" x="80" y="266" style="font-size: 15px">light → lamp</text>
<text class="sub" x="20" y="314">Clients connect only to the broker.</text>
<text class="sub" x="20" y="336">Each client asks for the topics it wants.</text>
</g>
<g transform="translate(395,0)">
<rect class="node" x="0" y="0" width="360" height="356" rx="16"/>
<circle class="bar-red" cx="32" cy="34" r="17"/>
<text class="b on-ink" x="26" y="41">2</text>
<text class="b" x="60" y="41">Publish</text>
<rect class="node" x="20" y="70" width="130" height="56" rx="10" style="fill: #fff"/>
<text class="b" x="36" y="95">sensor</text>
<text class="sub" x="36" y="115">measures 21.5</text>
<path class="edge" d="M150,98 L180,98" marker-end="url(#ahr)"/>
<rect class="node node-red" x="184" y="70" width="156" height="56" rx="10"/>
<text class="b" x="198" y="94" style="font-size: 16px">topic: temp</text>
<text class="sub" x="198" y="115">payload: 21.5</text>
<path class="edge" d="M262,126 L262,186" marker-end="url(#ahr)"/>
<rect class="node node-ink" x="60" y="190" width="240" height="90" rx="12"/>
<text class="b on-ink" x="80" y="218">broker</text>
<text class="sub on-ink" x="80" y="244">reads the topic: temp</text>
<text class="sub on-ink" x="80" y="266">does not read 21.5</text>
<text class="sub" x="20" y="314">A message has a topic and a payload.</text>
<text class="sub" x="20" y="336">The broker reads only the topic.</text>
</g>
<g transform="translate(790,0)">
<rect class="node" x="0" y="0" width="360" height="356" rx="16"/>
<circle class="bar-red" cx="32" cy="34" r="17"/>
<text class="b on-ink" x="26" y="41">3</text>
<text class="b" x="60" y="41">Forward</text>
<rect class="node node-ink" x="60" y="66" width="240" height="72" rx="12"/>
<text class="b on-ink" x="80" y="96">broker</text>
<text class="sub on-ink" x="80" y="120">temp matches phone only</text>
<path class="edge" d="M120,138 L92,204" marker-end="url(#ahr)"/>
<text class="sub" x="44" y="178">21.5</text>
<path class="edge" d="M240,138 L268,204" style="stroke-dasharray: 6 6"/>
<text class="red" x="266" y="178">✕</text>
<rect class="node" x="20" y="208" width="140" height="56" rx="10" style="fill: #fff"/>
<text class="b" x="36" y="233">phone</text>
<text class="sub" x="36" y="253">gets a copy</text>
<rect class="node" x="200" y="208" width="140" height="56" rx="10" style="fill: #fff; opacity: .55"/>
<text class="b" x="216" y="233" style="opacity: .55">lamp</text>
<text class="sub" x="216" y="253">gets nothing</text>
<text class="sub" x="20" y="314">The broker sends a copy to each match.</text>
<text class="sub" x="20" y="336">Other clients get nothing.</text>
</g>
</svg>

<div class="tip"><strong>No match at all?</strong> The broker discards the message. It does not keep it for later.</div>

<!--
The publisher and the subscriber do not know the address of each other. The broker is the only address that a client needs.
Exceptions to rule 6, for questions only:
  - Retained message: the publisher sets the retain flag. The broker keeps the last retained message of each topic and sends it to each new subscriber.
  - Persistent session: a client with clean session = false and QoS 1 or 2 gets the messages that arrived while it was offline.
Topics are case sensitive: workshop/Alice/chat and workshop/alice/chat are different topics.
One client can publish and subscribe at the same time. The devkit does both in the exercise.
A client that subscribes to its own topic gets its own message back.
Source: MQTT 3.1.1 specification (OASIS), sections 3.3 PUBLISH and 4.7 Topic Names and Topic Filters.
-->

---

## MQTT

# One message through the broker

<svg class="diagram" width="1150" height="300" viewBox="0 0 1150 300">
<defs>
<marker id="ahm" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<rect class="node" x="10" y="112" width="240" height="76" rx="12"/>
<text class="b" x="30" y="144">your devkit</text>
<text class="sub" x="30" y="168">publishes</text>
<path class="edge" d="M250,150 L476,150" marker-end="url(#ahm)"/>
<text class="mono" x="266" y="136">workshop/alice/chat</text>
<text class="sub" x="266" y="176">"Hello world!"</text>
<rect class="node node-ink" x="480" y="100" width="210" height="100" rx="12"/>
<text class="b on-ink" x="502" y="138">broker</text>
<text class="sub on-ink" x="502" y="164">compares the topic</text>
<text class="sub on-ink" x="502" y="184">with each subscription</text>
<path class="edge" d="M690,128 C780,128 790,48 876,48" marker-end="url(#ahm)"/>
<path class="edge" d="M690,150 L876,150" marker-end="url(#ahm)"/>
<path class="edge" d="M690,172 C780,172 790,252 860,252" style="stroke-dasharray: 6 6"/>
<text class="sub" x="742" y="262">no match</text>
<rect class="node" x="880" y="10" width="260" height="76" rx="12"/>
<text class="b" x="900" y="42">projector page</text>
<text class="sub" x="900" y="66">subscribes to workshop/#</text>
<rect class="node" x="880" y="112" width="260" height="76" rx="12"/>
<text class="b" x="900" y="144">chat dashboard</text>
<text class="sub" x="900" y="168">subscribes to workshop/+/chat</text>
<rect class="node" x="880" y="214" width="260" height="76" rx="12" style="opacity: .55"/>
<text class="b" x="900" y="246" style="opacity: .55">bob's devkit</text>
<text class="sub" x="900" y="270" style="opacity: .8">subscribes to workshop/bob/led</text>
</svg>

- Your devkit publishes one message. It does not know who gets it.
- Two subscriptions match the topic, so the broker sends two copies.
- The subscription of bob's devkit does not match. bob's devkit gets nothing.

<!--
MQTT is small: a 2-byte header for a small message. It is good for slow networks and small devices.
The publisher does not know the subscribers. You can add a subscriber, for example a dashboard, and change no device code.
-->

---

## MQTT

# Topics and wildcards

A topic is a path of levels with `/` between them: `workshop/alice/chat`

| Topic | Who publishes | Who subscribes |
|---|---|---|
| `workshop/<your-name>/chat` | Your devkit | The projector page |
| `workshop/all/led` | The workshop server, every 5 s | Each devkit |
| `workshop/<your-name>/led` | The workshop server, for the quiz or on request | Your devkit only |
| `workshop/<your-name>/buzz` | Your devkit, when you push BOOT | The projector page |

<div class="tip"><strong>Wildcards:</strong> <code>+</code> is one level, <code>#</code> is all levels below. The projector page subscribes to <code>workshop/#</code>. <code>workshop/+/chat</code> gets the chat of all devices.</div>

<!--
<your-name> is the name from menuconfig. Two students with the same name get the same topics, so ask for unique names.
The starter project has the four topics as macros: CHAT_TOPIC, ALL_LED_TOPIC, LED_TOPIC, BUZZ_TOPIC.
Wildcards are for subscribe only. You cannot publish to a topic with + or #.
Do not start a topic with "/". It makes an empty first level.
-->

---

## MQTT

# Quality of service (QoS)

<div class="cards">
<div class="card"><span class="n">0</span><b>At most once</b>Send and forget. The message can get lost. Fastest.</div>
<div class="card"><span class="n">1</span><b>At least once</b>The receiver sends an acknowledgement. The sender sends again until it gets one. A message can arrive two times.</div>
<div class="card"><span class="n">2</span><b>Exactly once</b>Two round trips for each message. Slowest.</div>
</div>

<p class="muted">Think about it: which QoS is good for a chat message? Which QoS is good for a quiz buzzer?</p>

<!--
QoS applies to each link: publisher to broker, and broker to subscriber. The subscriber gets the lower of the publish QoS and the subscribe QoS.
Answer: chat QoS 1, so that the message arrives. Buzzer QoS 0, so that it is fast.
-->

---

## MQTT

# ESP-MQTT in ESP-IDF

- From ESP-IDF v6.0, the MQTT client is a **managed component**: `espressif/mqtt`.
- The starter project has it in `main/idf_component.yml`. The build downloads it.
- The client connects in the background. It connects again after a disconnect.
- Your code gets **events** from the client, as with Wi-Fi: connected, disconnected, data.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-mqtt/en/stable/">ESP-MQTT documentation</a> · <a href="https://github.com/espressif/esp-mqtt/tree/v1.1.0/examples/tcp">Example: esp-mqtt/examples/tcp</a></div>

<!--
Before v6.0, the mqtt component was inside ESP-IDF. The API is the same.
To add it to another project: idf.py add-dependency espressif/mqtt
Source: ESP-IDF v6.0 docs/en/api-reference/protocols/mqtt.rst, and components.espressif.com/components/espressif/mqtt.
-->

---

## MQTT

# The exercise: three TODOs, one project

<div class="cards">
<div class="card"><span class="n">1</span><b>Say hello</b>Connect to the broker. Publish "Hello world!". It shows on the projector.</div>
<div class="card"><span class="n">2</span><b>LED from the broker</b>Subscribe to the LED topics. The server sends a new color every 5 s.</div>
<div class="card"><span class="n">3</span><b>Quiz buzzer</b>Push BOOT to buzz. The first devkit turns green.</div>
</div>

<div class="tip">The starter project connects to Wi-Fi for you, with the <code>wifi_connect</code> component. The TODO comments tell you what to do.</div>

<!--
Plan for about 60 minutes. The full solution is in modules/mqtt/code/mqtt_solution.c. It is not in the download.
The starter has empty functions start_mqtt() and start_buzzer(), and the four topic macros.
Presenter set-up before this part:
  1. Connect the presenter laptop to the workshop Wi-Fi.
  2. pip install -r modules/mqtt/mqtt-server/requirements.txt
  3. python modules/mqtt/mqtt-server/mqtt_server.py
  4. Open http://localhost:8080 on the projector. The header shows the broker URI.
If macOS asks to accept incoming connections for Python, click Allow.
-->

---

<style scoped>
pre { font-size: 18px; padding: 8px 16px; margin: 4px 0; }
</style>

## MQTT · Step 1 of 5

# Get the starter project

In the IDF terminal, go to your projects folder. Then download and unzip the project:

<span class="os">WINDOWS · POWERSHELL</span>

```powershell
curl.exe -O {{FILES_URL}}/mqtt-starter.zip
Expand-Archive mqtt-starter.zip -DestinationPath .
```

<span class="os">MACOS · TERMINAL</span>

```bash
curl -O {{FILES_URL}}/mqtt-starter.zip && unzip mqtt-starter.zip
```

<!-- download: code/mqtt-starter -->

<!--
The zip has the folder mqtt-starter/ at the top level, with the status_led and wifi_connect components in mqtt-starter/components/.
-->

---

<style scoped>
pre { font-size: 19px; padding: 10px 18px; margin: 6px 0; }
</style>

## MQTT · Step 2 of 5

# Configure, build and flash

```powershell
cd mqtt-starter
idf.py set-target esp32s3
idf.py menuconfig
```

1. In **Wi-Fi Connection**, set the SSID and the password.
2. In **Status LED**, set the GPIO, as in the Wi-Fi exercise.
3. In **Workshop Configuration**, set the broker URI from the projector, and your name. Push **S**, then **Q**.
4. Run `idf.py -p <port> build flash monitor`.

<div class="tip"><strong>Done when:</strong> the LED is green. The devkit is on the Wi-Fi, but not on MQTT yet.</div>

<!--
Names: letters and digits only, and unique in the room. The name is part of the topics.
-->

---

## MQTT · Step 3 of 5

# TODO 1: say hello

Fill in `start_mqtt()`:

1. Make an MQTT client for the broker URI from `menuconfig`.
2. Add an event handler, then start the client.
3. When the client connects, publish `Hello world!` to `CHAT_TOPIC`.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-mqtt/en/stable/">ESP-MQTT documentation</a> · <a href="https://github.com/espressif/esp-mqtt/tree/v1.1.0/examples/tcp">Example: esp-mqtt/examples/tcp</a></div>

<div class="tip"><strong>Done when:</strong> your "Hello world!" shows in the chat on the projector, and your name shows in the device list.</div>

<!--
Solution: esp_mqtt_client_config_t with .broker.address.uri = CONFIG_WORKSHOP_BROKER_URI. esp_mqtt_client_init(), esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, handler, NULL), esp_mqtt_client_start().
In the handler, case MQTT_EVENT_CONNECTED: esp_mqtt_client_publish(client, CHAT_TOPIC, "Hello world!", 0, 1, 0). len 0 means: use strlen(data).
Help for stuck students:
  - Keep the client handle in a static variable. The handler and the buzzer task need it.
  - Publish in MQTT_EVENT_CONNECTED, so that the devkit says hello again after each reconnect.
  - The tcp example connects to a public broker. Use CONFIG_WORKSHOP_BROKER_URI instead.
-->

---

## MQTT · Step 4 of 5

# TODO 2: the LED follows the broker

1. When the client connects, subscribe to `LED_TOPIC` and to `ALL_LED_TOPIC`.
2. When a message arrives, read the color from the data, for example `#FF8800`.
3. Set the LED to that color.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-mqtt/en/stable/">ESP-MQTT documentation</a>: find the event for received data, and the fields that it gives.</div>

<div class="tip"><strong>Done when:</strong> all the LEDs in the room change to the same color every 5 seconds.</div>

<!--
Solution: in MQTT_EVENT_CONNECTED, esp_mqtt_client_subscribe(client, LED_TOPIC, 0) and the same for ALL_LED_TOPIC.
In MQTT_EVENT_DATA: if event->data_len == 7 and event->data[0] == '#', copy the 7 bytes to a buffer with a '\0', sscanf(text, "#%6x", &rgb), then status_led_set(rgb >> 16, (rgb >> 8) & 0xFF, rgb & 0xFF).
Help for stuck students:
  - event->data has no '\0' at the end. Use event->data_len, or printf("%.*s", len, data).
  - A variable declaration directly after "case X:" needs braces { } in C.
The color period comes from --color-every on the server (default 5 s). The "Random colors" button on the projector page turns it on and off.
To test one devkit, click the dice button next to its name. The server sends a random color to workshop/<name>/led only. This checks the LED_TOPIC subscription.
-->

---

## MQTT · Step 5 of 5

# TODO 3: the quiz buzzer

Fill in `start_buzzer()`: when you push **BOOT**, publish `buzz` to `BUZZ_TOPIC`.

1. The presenter clicks **Start round**. All the LEDs go off.
2. The presenter asks a question. Push **BOOT** if you know the answer.
3. The first devkit turns **green**. The devkits after it turn **red**.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/gpio.html">GPIO API reference</a> · <a href="https://github.com/espressif/esp-idf/tree/v6.1.1/examples/peripherals/gpio/generic_gpio">Example: peripherals/gpio/generic_gpio</a></div>

<p class="muted">Try it at home: download the workshop server.</p>

<!-- download: mqtt-server -->

<!--
Solution: gpio_config() with the button GPIO as input with pull-up. A task polls gpio_get_level() every 20 ms. On a change from 1 to 0, esp_mqtt_client_publish(client, BUZZ_TOPIC, "buzz", 0, 0, 0).
An interrupt also works (generic_gpio shows it), but do not publish from the ISR. Send to a queue, and publish from a task.
esp_mqtt_client_publish() is thread safe, so a task can call it.
The server counts the first buzz of each devkit in a round. "Close round" stops the round. Click "Random colors" to start the colors again.
Quiz questions (examples): Which QoS can deliver a message two times? (1) Which wildcard matches one level? (+) Which event gives the IP address? (IP_EVENT_STA_GOT_IP)
The download is the server, for students who want to try at home: pip install -r requirements.txt, then python mqtt_server.py
-->
