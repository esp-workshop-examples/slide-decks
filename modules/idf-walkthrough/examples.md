---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Examples and the registry
footer: ESP-IDF Workshop · Examples and the registry
---

## Examples and the registry

# The `examples/` folder

| Folder | What you find |
|---|---|
| `get-started/` | `hello_world`, `blink`. Start here |
| `peripherals/` | GPIO, UART, I2C, SPI, ADC, LEDC, RMT, USB and more |
| `wifi/`, `bluetooth/` | Station, access point, provisioning, BLE GATT server |
| `protocols/` | HTTP, HTTPS, MQTT, WebSocket, SNTP |
| `storage/` | NVS, FAT file system, SPIFFS, SD card |
| `system/` | Deep sleep, OTA, tasks, timers, watchdogs |

<p class="muted">Each folder has a <code>README.md</code> that lists the examples in it. The same files are on GitHub: <a href="https://github.com/espressif/esp-idf/tree/master/examples">github.com/espressif/esp-idf/tree/master/examples</a></p>

<!--
Ask students to open $IDF_PATH/examples/peripherals in VS Code or the file browser.
-->

---

## Examples and the registry

# Select an example

1. Open the `README.md` of the example.
2. Find your chip in the **Supported Targets** table.
3. Copy the example folder to `<your-project-folder>`.
4. Read the rest of the README for the wiring and the expected output.

| Supported Targets | ESP32 | ESP32-C3 | ESP32-C6 | ESP32-S3 | ... |
|---|---|---|---|---|---|

<div class="warn"><strong>Do not build inside <code>IDF_PATH</code>.</strong> Always copy the example out first. A build in place adds files to your ESP-IDF folder.</div>

<!--
The table header above is the format at the top of each example README.
If the chip is not in the table, the example does not build or does not work for that chip.
-->

---

## Examples and the registry

# The ESP Component Registry

More drivers and libraries: **[components.espressif.com](https://components.espressif.com)**

1. Search for a part or a function, for example `led_strip` or `bme280`.
2. Open the component page. Copy the **add-dependency** command.
3. Run the command in your project folder:

```powershell
idf.py add-dependency "espressif/led_strip^3.0.0"
```

<div class="tip">Blink already uses this. Open <code>blink/main/idf_component.yml</code> to see the <code>espressif/led_strip</code> dependency.</div>

<!--
The ESP-IDF components ship with ESP-IDF. Registry components download when you build.
^3.0.0 means "3.0.0 or newer, but less than 4.0.0".
-->

---

## Examples and the registry

# What happens when you add a dependency

<div class="flow">
<div><b>add-dependency</b>writes the line</div><span>→</span>
<div><b>idf_component.yml</b>in main/</div><span>→</span>
<div><b>idf.py build</b>resolves versions</div><span>→</span>
<div><b>managed_components/</b>downloaded code</div>
</div>

<br>

| File | Do you edit it? |
|---|---|
| `main/idf_component.yml` | Yes. It lists the components that you want |
| `dependencies.lock` | No. It records the exact versions. Commit it to Git |
| `managed_components/` | No. The build downloads it again. Do not commit it |

<p class="muted">Registry components also have examples: <code>idf.py create-project-from-example "namespace/name:example"</code></p>

<!--
Source: docs/en/api-guides/build-system.rst, section "Example Project", and tools/idf-component-manager.rst.
To change a managed component, copy it to the project components/ folder. Do not edit managed_components/.
-->

---

## Examples and the registry

# Find the API documentation

1. Go to **[docs.espressif.com/projects/esp-idf](https://docs.espressif.com/projects/esp-idf/)**.
2. Select your **chip** and your **ESP-IDF version** at the top left.
3. Open **API Reference** → **Peripherals API** → for example **GPIO & RTC GPIO**.

<div class="cards">
<div class="card"><b>API Reference</b>One page for each driver. Functions, types, and links to the examples.</div>
<div class="card"><b>API Guides</b>How the system works: build system, partition tables, startup, memory.</div>
<div class="card"><b>From the terminal</b><code>idf.py docs</code> opens the page for your version and chip.</div>
</div>

<div class="warn"><strong>Select the same version that you installed.</strong> The API changes between major versions.</div>
