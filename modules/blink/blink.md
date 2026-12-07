---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Blink on your devkit
footer: ESP-IDF Workshop · Blink on your devkit
---

## Blink on your devkit · Step 1 of 7

# Open the IDF terminal

1. In the dashboard, make sure that your version shows under **Installed Versions**.
2. Click the **Open IDF Terminal** icon (the first icon). Windows opens PowerShell. macOS opens Terminal.

![w:740](images/dashboard.png)

<p class="muted">The folder line shows where ESP-IDF is installed, for example <code>C:\esp\v6.1.1\esp-idf</code> or <code>~/.espressif/v6.1.1/esp-idf</code>.</p>

<!--
All ESP-IDF commands must run in this activated terminal. A normal PowerShell or Terminal window does not know idf.py.
If idf.py is "not recognized", the student opened a normal PowerShell. Use the EIM terminal.
The IDF_v<version>_Powershell desktop shortcut opens the same terminal.
-->

---

<style scoped>
pre { font-size: 19px; padding: 12px 18px; margin: 10px 0; }
</style>

## Blink on your devkit · Step 2 of 7

# Copy the Blink example

The Blink example is in the ESP-IDF folder. Copy it to your project folder:

<span class="os">WINDOWS · POWERSHELL</span>

```powershell
cd <your-project-folder>
Copy-Item -Recurse $env:IDF_PATH\examples\get-started\blink .\blink
cd blink
```

<span class="os">MACOS · TERMINAL</span>

```bash
cd <your-project-folder>
cp -r $IDF_PATH/examples/get-started/blink ./blink
cd blink
```

<div class="tip">Replace <code>&lt;your-project-folder&gt;</code> with a folder path that has no spaces. <code>IDF_PATH</code> points to your ESP-IDF folder.</div>

<!--
The folder must already exist. Create it in File Explorer, Finder, or with mkdir. Examples: C:\esp\projects or ~/esp/projects.
A path without spaces avoids problems with Windows user names that contain spaces.
Students can open the folder in VS Code to see main/blink_example_main.c.
-->

---

## Blink on your devkit · Step 3 of 7

# Connect the devkit and find the serial port

1. Connect the devkit to the laptop with the USB data cable.
2. Find the port name, and write it down:
   - **Windows:** open **Device Manager** → **Ports (COM & LPT)**. Example: `COM5`
   - **macOS:** in the IDF terminal, type `ls /dev/cu.*`. Example: `/dev/cu.usbmodem1101`

<div class="warn"><strong>No port in the list?</strong> Try a different cable first. On Windows, click <b>Install Drivers</b> in the EIM dashboard, then connect the devkit again.</div>

![w:620](images/dashboard-install-drivers.png)

<!--
Install Drivers installs the USB-to-UART bridge drivers that Espressif boards use.
macOS usually needs no driver. Ports show as /dev/cu.usbmodem* (native USB) or /dev/cu.usbserial-* (UART bridge).
TODO: check if the Install Drivers button also shows on macOS.
TODO: add a photo of the course devkit with the USB port labelled.
-->

---

## Blink on your devkit · Step 4 of 7

# Set the target chip

Tell ESP-IDF which chip is on your devkit:

```powershell
idf.py set-target esp32s3
```

![w:1000](images/run_set_target.webp)

<p class="muted">Use the chip name of your board: <code>esp32</code>, <code>esp32s3</code>, <code>esp32c3</code>, <code>esp32c6</code> ...</p>

<!--
The course kit uses ESP32-S3. Students with other boards must change the name.
TODO: the screenshot shows esp32c3. Replace it with an esp32s3 capture from the course laptop.
Run set-target before the first build. It resets the build folder and the sdkconfig.
-->

---

## Blink on your devkit · Step 5 of 7

# Set the LED GPIO

```powershell
idf.py menuconfig
```

1. Go to **Example Configuration**.
2. Set **Blink LED type**: `LED strip` (RGB LED) or `GPIO` (plain LED).
3. Set **Blink GPIO number** to the LED pin of your board.
4. Push **S** to save, then **Q** to quit.

| Board | Blink LED type | Blink GPIO number |
|---|---|---|
| ESP32-S3-DevKitC-1 v1.1 (default) | LED strip | 38 |
| ESP32-S3-DevKitC-1 v1.0 | LED strip | 48 |

<!--
set-target esp32s3 loads sdkconfig.defaults.esp32s3: LED strip on GPIO 38. Only v1.0 boards must change to 48.
TODO: confirm the LED type and GPIO for the course kit and replace this table.
-->

---

## Blink on your devkit · Step 6 of 7

# Build the project

```powershell
idf.py build
```

![w:1000](images/run_build.webp)

- The first build takes **2 to 5 minutes**. Later builds are faster.
- Success: the output ends with `Project build complete`.

<!--
The first build compiles all the components. Later builds compile only the changed files.
-->

---

## Blink on your devkit · Step 7 of 7

# Flash and monitor

```powershell
idf.py -p <port> flash monitor
```

![w:700](images/output_blink.webp)

Replace `<port>` with your port, for example `COM5` or `/dev/cu.usbmodem1101`. The LED turns **on and off every second**. To exit the monitor, push **Ctrl + ]**.

<!--
flash monitor writes the firmware, resets the board, and opens the serial output in one command.
-->

---

## Blink on your devkit

# Troubleshooting

| Symptom | Fix |
|---|---|
| `idf.py` is not recognized | Open the terminal from the EIM, not a normal PowerShell or Terminal |
| `could not open port <port>` | Close other serial monitors. Check the port name |
| No serial port shows | Change the cable. On Windows, click **Install Drivers** in the EIM dashboard |
| `Failed to connect to ESP32` | Hold **BOOT**, push **RESET**, then release **BOOT**. Flash again |
| Build works, but the LED does not blink | Check the LED type and GPIO in `menuconfig` |
| Strange build errors | Move the project to a path without spaces |
| `idf.py` is not recognized in VS Code | Close all VS Code windows. Open VS Code again from the IDF terminal |
