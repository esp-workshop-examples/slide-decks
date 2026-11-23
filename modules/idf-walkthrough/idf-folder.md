---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: The ESP-IDF folder
footer: ESP-IDF Workshop · The ESP-IDF folder
---

<style scoped>
pre { font-size: 20px; padding: 12px 18px; }
</style>

## The ESP-IDF folder

# What is in `IDF_PATH`

```text
IDF_PATH/
├── components/   The framework code: ~140 components
├── examples/     460+ example projects that you can copy
├── tools/        idf.py, the CMake build system, IDF Monitor
├── docs/         The source of docs.espressif.com
├── export.ps1    Sets up a terminal (Windows)
└── export.sh     Sets up a terminal (macOS, Linux)
```

<div class="tip">You do not edit files in <code>IDF_PATH</code>. Your projects live in a different folder and use ESP-IDF from there.</div>

<p class="muted">Go there now: <code>cd $env:IDF_PATH</code> (Windows) or <code>cd $IDF_PATH</code> (macOS).<br>
The same files are on GitHub. View or clone them at <a href="https://github.com/espressif/esp-idf">github.com/espressif/esp-idf</a>.</p>

<!--
The EIM terminal runs the export script for you. That is why idf.py works there and not in a normal terminal.
IDF_PATH changes with the installation. Examples from EIM Easy Installation: C:\esp\v6.1.1\esp-idf or ~/.espressif/v6.1.1/esp-idf.
Counts are from ESP-IDF v6.0: 140 folders in components/, 463 example projects.
-->

---

## The ESP-IDF folder

# Everything is a component

A **component** is a folder of code that the build system compiles into one library. ESP-IDF itself is a set of components.

<div class="cards" style="grid-template-columns: repeat(4, 1fr);">
<div class="card"><b>System</b><code>freertos</code><br><code>esp_system</code><br><code>log</code><br><code>heap</code></div>
<div class="card"><b>Peripherals</b><code>esp_driver_gpio</code><br><code>esp_driver_uart</code><br><code>esp_driver_i2c</code><br><code>esp_adc</code></div>
<div class="card"><b>Connectivity</b><code>esp_wifi</code><br><code>bt</code><br><code>lwip</code><br><code>esp_http_client</code></div>
<div class="card"><b>Storage</b><code>nvs_flash</code><br><code>fatfs</code><br><code>spiffs</code><br><code>spi_flash</code></div>
</div>

<div class="tip">Your <code>main</code> folder is also a component. The build system treats it the same way as <code>freertos</code>.</div>

---

## The ESP-IDF folder

# The layers below one function call

What happens when your code calls `gpio_set_level()`:

<div class="flow">
<div><b>Your code</b>main/</div><span>→</span>
<div><b>Driver</b>esp_driver_gpio</div><span>→</span>
<div><b>HAL</b>esp_hal_gpio</div><span>→</span>
<div><b>SoC</b>soc (registers)</div><span>→</span>
<div><b>Chip</b>ESP32-S3</div>
</div>

- **Driver:** the public API. Use this layer in your application.
- **HAL** (Hardware Abstraction Layer): one API for all chips.
- **SoC:** register definitions and capabilities for each chip.

<p class="muted">The same application code runs on an ESP32-C3 or an ESP32-S3. Only the lower layers change.</p>

<!--
Source: docs/en/api-guides/hardware-abstraction.rst.
In v6.0 the HAL code moved to esp_hal_* components. Older versions keep it in the hal component.
-->

---

<style scoped>
pre { font-size: 20px; padding: 12px 18px; }
</style>

## The ESP-IDF folder

# Inside one component

```text
components/esp_driver_gpio/
├── CMakeLists.txt     Registers the source files and the dependencies
├── Kconfig            The options that show in menuconfig
├── include/driver/
│   └── gpio.h         The public API: #include "driver/gpio.h"
├── src/               The implementation
└── test_apps/         Tests for this component
```

1. Read the header in `include/` to see the full API.
2. Read the `Kconfig` file to see the options for this component.

<div class="tip">Each component that you write has the same shape. The minimum is a <code>CMakeLists.txt</code> and one source file.</div>
