---
marp: true
size: 16:9
paginate: true
html: true
title: Wi-Fi, HTTP and MQTT with ESP-IDF
footer: ESP-IDF Workshop · Wi-Fi, HTTP and MQTT
theme: espressif-workshop
---

<!-- _class: cover -->
<!-- _paginate: false -->
<!-- _footer: "" -->

![bg](../../common/images/cover-bg.jpg)

## Hands-on Workshop

# Wi-Fi, HTTP and MQTT<br>with ESP-IDF

Connect your devkit to Wi-Fi.<br>Say hello to a server with HTTP.<br>Talk to the whole room with MQTT.

<!--
This workshop follows "Getting Started with ESP-IDF". Students must have ESP-IDF v6.0 or newer, and must know idf.py build flash monitor.
Plan for about 2 to 2.5 hours.
-->

---

## Course Outline

# What you do today

<div class="cards" style="grid-template-columns: 1fr 1fr;">
<div class="card"><span class="n">1</span><b>Wi-Fi and HTTP</b>Scan the networks. Connect, and show the Wi-Fi state on the LED. Send an HTTP request to the workshop server.</div>
<div class="card"><span class="n">2</span><b>MQTT</b>Send a message to the projector. Let the broker set your LED. Win the quiz with the BOOT button.</div>
</div>

<div class="tip"><strong>Goal:</strong> at the end of the session, your devkit is on the network, and it talks to the other devkits in the room.</div>

<!--
Ask students to plug in the devkit now. Write the Wi-Fi SSID and password on the whiteboard.
Start the HTTP server before Part 1, and the MQTT server before Part 2. See the speaker notes of each part.
-->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 1

# Connect to Wi-Fi

Station mode · events · scan · HTTP

---

<!-- include: ../../modules/wifi/wifi.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 2

# Talk with MQTT

Broker · topics · publish · subscribe

---

<!-- include: ../../modules/mqtt/mqtt.md -->

---

<!-- _class: cover -->
<!-- _paginate: false -->
<!-- _footer: "" -->

![bg](../../common/images/cover-bg.jpg)

# Q & A

Thank You
