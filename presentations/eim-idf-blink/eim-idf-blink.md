---
marp: true
size: 16:9
paginate: true
html: true
title: Getting Started with ESP-IDF
footer: ESP-IDF Workshop · Getting Started
theme: espressif-workshop
---

<!-- _class: cover -->
<!-- _paginate: false -->
<!-- _footer: "" -->

![bg](../../common/images/cover-bg.jpg)

## Hands-on Workshop

# Getting Started<br>with ESP-IDF

Install ESP-IDF with EIM.<br>Code in VS Code.<br>Look inside ESP-IDF.<br>Flash **Blink** to your devkit.

<!--
Welcome everyone. Today we go from an empty laptop to a blinking LED on a real ESP32 board.
Plan for about 2 to 2.5 hours. The download during the installation takes a large part of Part 1.
-->

---

## Course Outline

# What you do today

<div class="cards" style="grid-template-columns: repeat(4, 1fr);">
<div class="card"><span class="n">1</span><b>Install with EIM</b>Use the ESP-IDF Installation Manager. Select <i>Easy Installation</i>.</div>
<div class="card"><span class="n">2</span><b>Code in VS Code</b>Use the IDF terminal inside VS Code while you write code.</div>
<div class="card"><span class="n">3</span><b>Inside ESP-IDF</b>The folder, components, <code>app_main()</code>, examples, project files and the <code>idf.py</code> loop.</div>
<div class="card"><span class="n">4</span><b>Blink on your devkit</b>Copy the Blink example. Build it, flash it, and see the LED blink.</div>
</div>

<div class="tip"><strong>Goal:</strong> at the end of the session, your devkit blinks an LED from code that you built yourself.</div>

<!--
Four parts. Part 1 has a long download, so we start it early and talk while it runs.
Ask students to plug in power and connect to the Wi-Fi now.
-->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 1

# Installing with EIM

Easy Installation route · about 10 to 45 minutes

---

<!-- include: ../../modules/eim/eim.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 2

# Code in VS Code

Use the IDF terminal inside your editor

---

<!-- include: ../../modules/eim/vscode-terminal.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 3

# Inside ESP-IDF

The folder · components · runtime · examples · project files · the <code>idf.py</code> loop

<!--
Facts come from the ESP-IDF v6.0 documentation (docs/en/api-guides/build-system.rst and tools/idf-py.rst).
The slides use the Blink project as the example. Students build it in Part 4.
Ask students to keep the IDF terminal open. Most slides have a command that students can run on their laptop.
-->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 3 · Section 1 of 6

# The ESP-IDF folder

What you installed with the EIM

---

<!-- include: ../../modules/idf-walkthrough/idf-folder.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 3 · Section 2 of 6

# Components and dependencies

How the build finds the code that your code needs

---

<!-- include: ../../modules/idf-walkthrough/components.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 3 · Section 3 of 6

# Your code at runtime

The entry point and the FreeRTOS tasks

---

<!-- include: ../../modules/idf-walkthrough/runtime.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 3 · Section 4 of 6

# Examples and the registry

Do not start from an empty folder

---

<!-- include: ../../modules/idf-walkthrough/examples.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 3 · Section 5 of 6

# Anatomy of a project

Which files you write, and which files the tools make

---

<!-- include: ../../modules/idf-walkthrough/project.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 3 · Section 6 of 6

# The development loop

set-target → menuconfig → build → flash → monitor

---

<!-- include: ../../modules/idf-walkthrough/dev-loop.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 4

# Blink on your devkit

IDF terminal · Blink example · ESP32 devkit

---

<!-- include: ../../modules/blink/blink.md -->

---

## Challenge

# Make it your own

1. Open `idf.py menuconfig` → **Example Configuration**.
2. Change **Blink period in ms** from `1000` ms to `200` ms.
3. In the VS Code terminal, run `idf.py build flash monitor` again.

<div class="tip"><strong>Extra:</strong> open <code>main/blink_example_main.c</code>. Find where the LED color is set, and change it to green.</div>

### You did it ✅

ESP-IDF is installed · Blink is built · Your devkit runs your firmware

<!--
For the extra task: led_strip_set_pixel(led_strip, 0, 16, 16, 16) sets the RGB values. Green is (0, 16, 0).
-->

---

## Challenge

# Find your way in ESP-IDF

1. Open `$IDF_PATH/examples/peripherals/gpio`. Find the example for your chip.
2. Open `components/esp_driver_gpio/include/driver/gpio.h`. Find `gpio_set_level`.
3. In your Blink project, run `idf.py size-components`. Find the largest component.
4. Open `build/config/sdkconfig.h`. Find `CONFIG_BLINK_GPIO`.

<div class="tip"><strong>Extra:</strong> start a new project from <code>examples/get-started/hello_world</code>. Run the five passes without the slides.</div>

<!--
Answers: the gpio examples are generic_gpio and matrix_keyboard. In size-components, a large component is usually libc or the RMT driver for the LED strip.
TODO: run the challenge on an ESP32-S3 course laptop and record the answers here.
-->

---

## Get help

# Ask the Espressif documentation

<div class="cards">
<div class="card"><span class="n">1</span><b>Documentation chatbot</b>Open <code>chat.espressif.com</code>. Ask about ESP-IDF, chips and APIs. The chatbot answers from the official documentation.</div>
<div class="card"><span class="n">2</span><b>Documentation MCP server</b>Add <code>https://mcp.espressif.com/docs</code> to your AI agent, for example in VS Code, Cursor or Claude Code. Log in with GitHub or WeChat.</div>
<div class="card"><span class="n">3</span><b>ESP-IDF Tools MCP server</b>ESP-IDF v6.0 and newer. Your agent sets the target, builds and flashes. It runs <code>eim run "idf.py mcp-server"</code>.</div>
</div>

<div class="tip"><strong>Setup:</strong> in the chatbot, click <b>MCP Server</b> (upper-right). Select your agent and follow the steps.</div>

<!--
Some people call the chatbot "esp-bot". The same chatbot is on espressif.com and in the ESP-IDF Programming Guide.
Use the chatbot to learn and explore. Use the MCP servers to give your agent the documentation and the idf.py actions.
Claude Code example for the Tools server: claude mcp add --transport stdio esp-idf-eim -- eim run "idf.py mcp-server"
The Tools server needs the EIM "mcp" feature at installation time.
TODO: check that EIM Easy Installation enables the "mcp" feature.
Sources: developer.espressif.com/blog/2026/04/doc-mcp-server/ and developer.espressif.com/blog/2026/04/esp-idf-tools-mcp-server/
-->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 5 · Extra challenge

# RGB with a queue

Three blink tasks · one queue · one LED task

<!--
Use this part when students finish early, or as homework. It needs the LED strip type, which the course kit has.
-->

---

<!-- include: ../../modules/rgb-queue/rgb-queue.md -->

---

<!-- _class: cover -->
<!-- _paginate: false -->
<!-- _footer: "" -->

![bg](../../common/images/cover-bg.jpg)

# Q & A

Thank You
