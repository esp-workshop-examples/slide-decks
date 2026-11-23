---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: The development loop
footer: ESP-IDF Workshop · The development loop
---

## The development loop

# Five passes, one tool

<div class="flow">
<div><b>set-target</b>select the chip</div><span>→</span>
<div><b>menuconfig</b>set the options</div><span>→</span>
<div><b>build</b>make the binaries</div><span>→</span>
<div><b>flash</b>write the chip</div><span>→</span>
<div><b>monitor</b>read the output</div>
</div>

| Pass | How often |
|---|---|
| `idf.py set-target <chip>` | One time for each project, or when you change the chip |
| `idf.py menuconfig` | When you change an option |
| `idf.py build flash monitor` | Each time that you change the code |

<div class="tip"><code>idf.py flash</code> builds first if necessary. <code>idf.py -p &lt;port&gt; flash monitor</code> is the usual daily command.</div>

---

## The development loop · Pass 1 of 5

# `set-target`: select the chip

```powershell
idf.py set-target esp32s3
```

The command does three things:

1. It deletes the `build/` folder (the same as `idf.py fullclean`).
2. It renames `sdkconfig` to `sdkconfig.old`.
3. It makes a new `sdkconfig` from the defaults for the new chip.

<div class="warn"><strong>Do not run <code>set-target</code> after you change options in menuconfig.</strong> It removes your <code>sdkconfig</code> changes. Put the options that you need in <code>sdkconfig.defaults</code>.</div>

<p class="muted">Show all the chips that your version supports: <code>idf.py --list-targets</code></p>

<!--
Source: docs/en/api-guides/tools/idf-py.rst, "Select the Target Chip".
If no target is set, the build system uses esp32.
-->

---

## The development loop · Pass 2 of 5

# `menuconfig`: set the options

<div class="flow">
<div><b>Kconfig</b>each component</div><span>→</span>
<div><b>menuconfig</b>you select</div><span>→</span>
<div><b>sdkconfig</b>project folder</div><span>→</span>
<div><b>sdkconfig.h</b>build/config/</div><span>→</span>
<div><b>Your C code</b>CONFIG_BLINK_GPIO</div>
</div>

### Where the values come from

1. The default in the `Kconfig` file of the component.
2. `sdkconfig.defaults`, then `sdkconfig.defaults.<chip>`. Used only for options that are not in `sdkconfig` yet.
3. Your changes in `menuconfig`. These go into `sdkconfig`.

<p class="muted">Search in menuconfig: push <b>/</b> and type part of the option name.</p>

<!--
Source: docs/en/api-guides/build-system.rst, "Custom Sdkconfig Defaults".
Blink has sdkconfig.defaults.esp32s3 with CONFIG_BLINK_LED_STRIP=y. That is why the LED type changes when you run set-target esp32s3.
-->

---

## The development loop · Pass 3 of 5

# `build`: make the binaries

```powershell
idf.py build
```

<div class="flow">
<div><b>CMake</b>find the components</div><span>→</span>
<div><b>Component Manager</b>download dependencies</div><span>→</span>
<div><b>Ninja + GCC</b>compile each component</div><span>→</span>
<div><b>Linker</b>one firmware file</div>
</div>

- The first build compiles all the components. It takes **2 to 5 minutes**.
- Later builds compile only the changed files.
- Success: the output ends with `Project build complete`.

<!--
Source: docs/en/api-guides/build-system.rst, "Build Process". The four phases are Initialization, Enumeration, Processing and Finalization.
Each component compiles into a static library (.a). The linker joins the libraries into the .elf file.
-->

---

## The development loop · Pass 3 of 5

# What the build makes in `build/`

| File | What it is |
|---|---|
| `blink.bin` | Your application. This goes to the chip |
| `bootloader/bootloader.bin` | The second-stage bootloader. It starts your application |
| `partition_table/partition-table.bin` | The map of the flash: where each part goes |
| `blink.elf` | The application with debug symbols. The monitor and the debugger use it |
| `blink.map` | Which function and variable uses which memory |
| `config/sdkconfig.h` | Your options as C macros |

<p class="muted">See the size of each component: <code>idf.py size-components</code></p>

---

## The development loop · Pass 4 of 5

# `flash`: write the chip

```powershell
idf.py -p <port> flash
```

`idf.py` uses **esptool** to write three files to the flash:

| Address | File |
|---|---|
| `0x0` (ESP32-S3) | `bootloader.bin` |
| `0x8000` | `partition-table.bin` |
| `0x10000` | `blink.bin` |

<div class="tip">Write only the application, which is faster: <code>idf.py -p &lt;port&gt; app-flash</code></div>

<p class="muted">The bootloader address changes with the chip: <code>0x1000</code> on ESP32 and ESP32-S2, <code>0x2000</code> on ESP32-C5 and ESP32-P4. See <code>build/flash_args</code>.</p>

<!--
Source: components/bootloader/Kconfig.projbuild (BOOTLOADER_OFFSET_IN_FLASH), and build/flash_args after a build.
Set the ESPPORT environment variable to skip -p each time.
To erase all the flash, including NVS data: idf.py -p <port> erase-flash.
-->

---

## The development loop · Pass 5 of 5

# `monitor`: read the output

```powershell
idf.py -p <port> monitor
```

| Keys | Action |
|---|---|
| **Ctrl + ]** | Exit the monitor |
| **Ctrl + T**, then **Ctrl + R** | Reset the board |
| **Ctrl + T**, then **Ctrl + F** | Build, flash, and continue the monitor |
| **Ctrl + T**, then **Ctrl + A** | Build and flash the application only |
| **Ctrl + T**, then **Ctrl + H** | Show all the keys |

<div class="tip">After a crash, the monitor uses <code>blink.elf</code> to show the file name and line number of each address.</div>

<!--
Source: docs/en/api-guides/tools/idf-monitor.rst.
-->

---

## The development loop

# When something looks wrong

| Situation | Command |
|---|---|
| You changed the chip | `idf.py set-target <chip>` |
| You added or removed a source file | `idf.py reconfigure`, then build |
| You moved or renamed a component | `idf.py reconfigure`, then build |
| The build fails for no clear reason | `idf.py fullclean`, then build |
| The board runs old data from flash | `idf.py -p <port> erase-flash`, then flash |

<div class="warn"><strong>Do not delete <code>sdkconfig</code> by accident.</strong> <code>fullclean</code> deletes only <code>build/</code>. <code>set-target</code> replaces <code>sdkconfig</code>.</div>

<!--
Source: docs/en/api-guides/tools/idf-py.rst, "fullclean" and "reconfigure".
-->
