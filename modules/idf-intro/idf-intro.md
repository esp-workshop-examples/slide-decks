---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: What is ESP-IDF?
footer: ESP-IDF Workshop · What is ESP-IDF?
---

## What is ESP-IDF?

# The official framework for Espressif chips

**ESP-IDF** = **E**spressif **I**oT **D**evelopment **F**ramework. It is open source and free on GitHub.

<div class="cards">
<div class="card"><b>Toolchain</b>Cross-compilers (GCC) for Xtensa and RISC-V, plus the assembler, linker and debugger.</div>
<div class="card"><b>Components</b>FreeRTOS, Wi-Fi, Bluetooth LE, TCP/IP, and drivers for GPIO, UART, I2C, SPI and more.</div>
<div class="card"><b>Tools</b><code>idf.py</code> builds, flashes and monitors. <code>menuconfig</code> sets the project options.</div>
</div>

<div class="tip">One framework supports the full family: ESP32, ESP32-S3, ESP32-C3, ESP32-C6, ESP32-P4 and more.</div>

<!--
Keep this short. Chapter 2 covers the architecture in detail.
The key message: ESP-IDF is everything that you need between your C code and the chip.
-->

---

## What is ESP-IDF?

# From your code to a blinking LED

<div class="flow">
<div><b>Your code</b>main/blink_example_main.c</div><span>→</span>
<div><b>idf.py build</b>CMake, Ninja, GCC</div><span>→</span>
<div><b>Firmware</b>.bin files</div><span>→</span>
<div><b>idf.py flash</b>USB cable</div><span>→</span>
<div><b>Devkit</b>LED blinks</div>
</div>

### Today you use only four commands

`idf.py set-target` · `idf.py menuconfig` · `idf.py build` · `idf.py flash monitor`

<p class="muted">The EIM installs the toolchain and opens a terminal where these commands work.</p>

<!--
This is the full loop. Every ESP-IDF project, small or large, follows the same four steps.
-->
