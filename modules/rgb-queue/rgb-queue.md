---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: RGB with a queue
footer: ESP-IDF Workshop · RGB with a queue
---

## RGB with a queue

# One LED, three blink tasks

The red, green and blue channels of the LED blink at different periods. Each channel has its own task.

<div class="cards" style="grid-template-columns: 1fr 1fr;">
<div class="card"><b>❌ Each task writes the LED</b>
Three tasks call <code>led_strip_refresh()</code>. Two tasks can write the LED at the same time. Then the LED shows a wrong color, and you need a lock.</div>
<div class="card"><b>✅ One task owns the LED</b>
Only <code>led_task</code> writes the LED. The blink tasks send <strong>commands</strong> to a <strong>queue</strong>. No lock is necessary.</div>
</div>

<p class="muted">The starter file gives you <code>led_task</code> and the queue. You write the blink tasks.</p>

<!--
The second design is a common pattern: one task owns a peripheral, and other tasks send requests to it.
led_strip 3.1.1 has no lock in the RMT backend. The SPI backend returns an error if a refresh is in progress.
-->

---

## RGB with a queue

# The set-up

<svg class="diagram" width="1150" height="370" viewBox="0 0 1150 370">
<defs>
<marker id="ahq" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M270,52 C340,52 330,150 416,150" marker-end="url(#ahq)"/>
<path class="edge" d="M270,150 L416,150" marker-end="url(#ahq)"/>
<path class="edge" d="M270,248 C340,248 330,150 416,150" marker-end="url(#ahq)"/>
<text class="sub" x="292" y="38">xQueueSend()</text>
<path class="edge" d="M680,150 L766,150" marker-end="url(#ahq)"/>
<text class="sub" x="770" y="104">xQueueReceive()</text>
<path class="edge" d="M970,150 L1036,150" marker-end="url(#ahq)"/>
<rect class="node node-red" x="20" y="20" width="250" height="64" rx="12" style="stroke-dasharray: 9 6"/>
<text class="b" x="40" y="48">red task</text>
<text class="sub" x="40" y="70">every 500 ms · prio 5</text>
<rect class="node node-red" x="20" y="118" width="250" height="64" rx="12" style="stroke-dasharray: 9 6"/>
<text class="b" x="40" y="146">green task</text>
<text class="sub" x="40" y="168">every 700 ms · prio 5</text>
<rect class="node node-red" x="20" y="216" width="250" height="64" rx="12" style="stroke-dasharray: 9 6"/>
<text class="b" x="40" y="244">blue task</text>
<text class="sub" x="40" y="266">every 1100 ms · prio 5</text>
<text class="mono" x="420" y="92">s_led_queue</text>
<rect class="node" x="420" y="110" width="260" height="80" rx="12"/>
<rect class="bar-ink" x="434" y="124" width="54" height="52" rx="6"/>
<rect class="bar-ink" x="496" y="124" width="54" height="52" rx="6"/>
<rect class="bar" x="558" y="124" width="54" height="52" rx="6"/>
<rect class="bar" x="620" y="124" width="46" height="52" rx="6"/>
<text class="sub" x="420" y="215">8 commands · first in, first out</text>
<rect class="node node-ink" x="770" y="118" width="200" height="64" rx="12"/>
<text class="b on-ink" x="790" y="146">led_task</text>
<text class="sub on-ink" x="790" y="168">prio 6</text>
<circle cx="1062" cy="138" r="22" fill="#E63432" fill-opacity="0.75"/>
<circle cx="1086" cy="138" r="22" fill="#22C55E" fill-opacity="0.75"/>
<circle cx="1074" cy="160" r="22" fill="#3B82F6" fill-opacity="0.75"/>
<text class="b" x="1052" y="215">LED</text>
<rect class="node node-red" x="20" y="320" width="44" height="30" rx="6" style="stroke-dasharray: 9 6"/>
<text class="sub" x="76" y="341">you write it (TODO)</text>
<rect class="node node-ink" x="300" y="320" width="44" height="30" rx="6"/>
<rect class="node" x="352" y="320" width="44" height="30" rx="6"/>
<text class="sub" x="408" y="341">in the starter file</text>
</svg>

<p class="muted">A command is small: one channel, and on or off. The queue keeps the commands in order until <code>led_task</code> takes them.</p>

<!--
The dark slots are commands that wait in the queue. The gray slots are free.
-->

---

<style scoped>
pre { font-size: 19px; padding: 12px 18px; margin: 8px 0; }
</style>

## RGB with a queue

# The command and the queue

```c
typedef struct {
    led_channel_t channel;   // LED_RED, LED_GREEN or LED_BLUE
    bool on;
} led_cmd_t;

s_led_queue = xQueueCreate(8, sizeof(led_cmd_t));
```

| Call | What it does |
|---|---|
| `xQueueCreate()` | Makes a queue for 8 commands. The starter file does this |
| `xQueueSend()` | Copies a command into the queue. Waits while the queue is full |
| `xQueueReceive()` | Copies the oldest command out of the queue. Waits while the queue is empty |

<p class="muted">Example: <code>xQueueSend(s_led_queue, &amp;cmd, portMAX_DELAY)</code>. <code>portMAX_DELAY</code> means: wait with no time limit.</p>

<!--
The queue copies the data. After xQueueSend() returns, the sender can change cmd.
portMAX_DELAY: wait with no time limit. A waiting task is blocked and uses no CPU time.
Include freertos/queue.h. Source: docs/en/api-reference/system/freertos_idf.rst, "Queue API".
-->

---

## RGB with a queue

# What happens when a task sends a command

<div class="flow">
<div><b>green task</b>xQueueSend()</div><span>→</span>
<div><b>queue</b>holds the command</div><span>→</span>
<div><b>led_task</b>wakes up</div><span>→</span>
<div><b>LED</b>set pixel, refresh</div><span>→</span>
<div><b>led_task</b>waits again</div>
</div>

1. `led_task` waits in `xQueueReceive()`. It is blocked and uses no CPU time.
2. A blink task sends a command. `led_task` becomes ready.
3. `led_task` has priority **6**, and the blink tasks have priority **5**. The scheduler runs `led_task` immediately.
4. `led_task` writes the new color, then waits for the next command.

<div class="tip">Because <code>led_task</code> has the higher priority, it empties the queue quickly. The queue does not become full.</div>

<!--
This connects to Part 3, "Your code at runtime": the highest-priority ready task runs.
On ESP32-S3, led_task can also run on the other core. The result is the same.
-->

---

<style scoped>
pre { font-size: 19px; padding: 12px 18px; margin: 8px 0; }
</style>

## RGB with a queue

# `led_task` is given

```c
static void led_task(void *arg)
{
    uint8_t level[3] = {0, 0, 0};
    led_cmd_t cmd;

    while (1) {
        xQueueReceive(s_led_queue, &cmd, portMAX_DELAY);
        level[cmd.channel] = cmd.on ? LED_LEVEL : 0;
        led_strip_set_pixel(s_strip, 0, level[LED_RED], level[LED_GREEN], level[LED_BLUE]);
        led_strip_refresh(s_strip);
        ESP_LOGI(TAG, "R %3d  G %3d  B %3d", level[LED_RED], level[LED_GREEN], level[LED_BLUE]);
    }
}
```

- `led_task` keeps the level of each channel. A command changes one channel only.
- `LED_LEVEL` is `16` of `255`. The LED is bright at low levels.

<!--
level[] is a local variable of led_task. No other task can change it, so it needs no lock.
-->

---

<style scoped>
pre { font-size: 18px; padding: 8px 16px; margin: 4px 0; }
p { margin: 8px 0; }
</style>

## RGB with a queue · Step 1 of 4

# Get the starter file

Download the starter file over the main file of your Blink project:

<span class="os">WINDOWS · POWERSHELL</span>

```powershell
curl.exe -o main\blink_example_main.c `
  {{FILES_URL}}/rgb_queue_main.c
```

<span class="os">MACOS · TERMINAL</span>

```bash
curl -o main/blink_example_main.c \
  {{FILES_URL}}/rgb_queue_main.c
```

To read the file in your browser, click the link:

<!-- download: code/rgb_queue_main.c -->

<div class="warn"><strong>Set Blink LED type to <code>LED strip</code> in <code>idf.py menuconfig</code>.</strong> A plain GPIO LED has one color only.</div>

<!--
Run the commands in the blink folder from Part 4. The file keeps the name blink_example_main.c, so main/CMakeLists.txt needs no change.
The build puts the files URL of the GitHub Pages site into the commands. The Pages workflow publishes the file there.
Windows 10 and 11 include curl.exe. In PowerShell, "curl" is a different command, so type "curl.exe".
-->

---

<style scoped>
pre { font-size: 19px; padding: 12px 18px; margin: 8px 0; }
</style>

## RGB with a queue · Step 2 of 4

# TODO 1: write the blink task

Find `TODO 1` in `main/blink_example_main.c`. Write a task that does this in a loop:

```c
led_cmd_t cmd = {.channel = LED_RED, .on = false};
while (1) {
    cmd.on = !cmd.on;
    // 1. Send cmd to s_led_queue
    // 2. Wait for the period
}
```

<div class="cards" style="grid-template-columns: 1fr 1fr;">
<div class="card"><b>Option A: one function</b>Write one <code>blink_task</code>. Give the channel and the period to it with the <code>arg</code> parameter.</div>
<div class="card"><b>Option B: three functions</b>Write <code>red_task</code>, <code>green_task</code> and <code>blue_task</code>. Each function has its own channel and period.</div>
</div>

<!--
Option B is easier. Option A has less code and needs a pointer cast. Let students select.
Step 1 is xQueueSend(s_led_queue, &cmd, portMAX_DELAY). Step 2 is vTaskDelay(pdMS_TO_TICKS(period_ms)).
-->

---

<style scoped>
pre { font-size: 19px; padding: 12px 18px; margin: 8px 0; }
</style>

## RGB with a queue · Step 3 of 4

# TODO 2: create the blink tasks

Find `TODO 2` in `app_main()`. Create one task for each channel, with priority `5`:

| Channel | Period |
|---|---|
| Red | 500 ms |
| Green | 700 ms |
| Blue | 1100 ms |

```c
xTaskCreate(blink_task, "red", 4096, (void *)&s_red_cfg, 5, NULL);
```

<div class="warn"><strong>Do not give a pointer to a local variable of <code>app_main()</code>.</strong> <code>app_main()</code> returns, and the variable is then not valid. Use a <code>static</code> variable.</div>

<!--
The xTaskCreate() line is for Option A. s_red_cfg is a static struct with the channel and the period. For Option B, the arg is NULL.
The solution is in modules/rgb-queue/code/rgb_queue_solution.c. It uses Option A with a static array of three configs.
-->

---

<style scoped>
pre { font-size: 19px; padding: 12px 18px; margin: 8px 0; }
</style>

## RGB with a queue · Step 4 of 4

# Build, flash and monitor

```powershell
idf.py -p <port> build flash monitor
```

```text
I (1310) rgb: R  16  G   0  B   0
I (1310) rgb: R  16  G  16  B   0
I (1310) rgb: R  16  G  16  B  16
I (1810) rgb: R   0  G  16  B  16
I (2010) rgb: R   0  G   0  B  16
```

- Each line is one command that `led_task` received.
- The LED shows a mix of colors. The color changes at each command.

<div class="tip"><strong>Extra:</strong> add a fourth task that sends <code>LED_RED</code> on and off very fast. Does the queue become full?</div>

<!--
The log above is an example. The time stamps change from board to board.
Extra answer: usually no. led_task has the higher priority and empties the queue. On ESP32-S3, led_task can also run on the other core.
TODO: run the solution on an ESP32-S3 course devkit and replace the log with a real capture.
-->
