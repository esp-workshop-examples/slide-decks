---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Your code at runtime
footer: ESP-IDF Workshop · Your code at runtime
---

## Your code at runtime

# From reset to `app_main()`

<div class="flow">
<div><b>ROM bootloader</b>in the chip</div><span>→</span>
<div><b>Bootloader</b>bootloader.bin</div><span>→</span>
<div><b>App startup</b>ESP-IDF code</div><span>→</span>
<div><b>main task</b>FreeRTOS</div><span>→</span>
<div><b>app_main()</b>your code</div>
</div>

1. The ROM bootloader in the chip loads the bootloader from flash.
2. The bootloader reads the partition table and loads your application.
3. App startup initializes the components and starts the FreeRTOS scheduler.
4. The scheduler runs the **main task**. The main task calls `app_main()`.

<p class="muted">You see these stages in the monitor output each time the board resets.</p>

<!--
Source: docs/en/api-guides/startup.rst.
On chips with two cores, app startup also starts the second core before the scheduler.
-->

---

<style scoped>
pre { font-size: 20px; padding: 12px 18px; }
</style>

## Your code at runtime

# `app_main()` is your entry point

```c
void app_main(void)
{
    configure_led();
    while (1) {
        blink_led();
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
```

- There is no `main()`. ESP-IDF calls `app_main()` from the **main task**.
- The main task has priority **1** and a stack of **3584 bytes** by default.
- `app_main()` can return. The main task stops, and the other tasks continue.

<!--
This is a short form of examples/get-started/blink/main/blink_example_main.c. vTaskDelay() needs freertos/FreeRTOS.h and freertos/task.h.
Stack size: CONFIG_ESP_MAIN_TASK_STACK_SIZE, default 3584. Source: startup.rst, "app_main Task", and esp_system/Kconfig.
Two styles are correct: app_main does the work in a loop (Blink), or app_main creates tasks and returns.
-->

---

## Your code at runtime

# FreeRTOS runs your code in tasks

A **task** is a function with its own stack and a priority from `0` (lowest) to `24` (highest).

<svg class="diagram" width="1150" height="235" viewBox="0 0 1150 235">
<text class="b" x="0" y="54">sensor</text><text class="sub" x="90" y="54">prio 5</text>
<text class="b" x="0" y="109">main</text><text class="sub" x="90" y="109">prio 1</text>
<text class="b" x="0" y="164">IDLE</text><text class="sub" x="90" y="164">prio 0</text>
<rect class="bar-red" x="190" y="30" width="56" height="36" rx="6"/>
<rect class="bar-red" x="660" y="30" width="56" height="36" rx="6"/>
<text class="sub" x="728" y="54">wakes up and preempts main</text>
<rect class="bar-ink" x="246" y="85" width="113" height="36" rx="6"/>
<text class="sub" x="372" y="109">blocked in vTaskDelay()</text>
<rect class="bar-ink" x="613" y="85" width="47" height="36" rx="6"/>
<rect class="bar-ink" x="716" y="85" width="76" height="36" rx="6"/>
<rect class="bar" x="359" y="140" width="254" height="36" rx="6"/>
<rect class="bar" x="792" y="140" width="338" height="36" rx="6"/>
<line class="axis" x1="190" y1="195" x2="1130" y2="195"/>
<text class="sub" x="182" y="222">0 ms</text>
<text class="sub" x="642" y="222">50 ms</text>
<text class="sub" x="1094" y="222">100 ms</text>
</svg>

1. The scheduler runs the **highest-priority** task that is ready.
2. A task that waits is **blocked**. It uses no CPU time.
3. Tasks with the **same priority** share the CPU. They switch at each tick.

<!--
The diagram is an example with one CPU core. Each bar is the time that the task runs.
Tick: CONFIG_FREERTOS_HZ, default 100 Hz, so one tick is 10 ms.
Source: docs/en/api-reference/system/freertos_idf.rst, "Scheduling". configMAX_PRIORITIES is 25.
-->

---

<style scoped>
pre { font-size: 18px; padding: 10px 18px; }
</style>

## Your code at runtime

# Create a task

```c
static void sensor_task(void *arg)
{
    while (1) {
        read_sensor();
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

void app_main(void)
{
    xTaskCreate(sensor_task, "sensor", 4096, NULL, 5, NULL);
}
```

<p class="muted">Arguments: function · name · stack size · parameter · priority · handle</p>

<div class="warn"><strong>Do not return from a task function.</strong> To stop a task, call <code>vTaskDelete(NULL)</code>.</div>

<!--
If a task function returns, ESP-IDF logs 'FreeRTOS Task "<name>" should not return, Aborting now!' and aborts (freertos port.c).
In ESP-IDF, the stack size is in bytes. Vanilla FreeRTOS uses words. Source: freertos_idf.rst.
To select a core, use xTaskCreatePinnedToCore(). The last argument is the core number. ESP32-S3 has two cores.
read_sensor() is an example function.
-->

---

## Your code at runtime

# Tasks that ESP-IDF starts for you

| Task | Priority | What it does |
|---|---|---|
| `IDLEx` | 0 | Runs when no other task is ready. One for each core |
| `main` | 1 | Calls `app_main()`. Stops when `app_main()` returns |
| `Tmr Svc` | 1 | Runs FreeRTOS timer callbacks |
| `esp_timer` | 22 | Runs `esp_timer` callbacks |
| `ipcx` | 24 | Calls between the cores. One for each core, on chips with two cores |

<div class="tip">Wi-Fi, Bluetooth and the TCP/IP stack start more tasks, for example Wi-Fi at priority 23 and TCP/IP at 18. Give your tasks priorities that do not block these.</div>

<!--
Source: docs/en/api-reference/system/freertos.rst, "Background Tasks", and api-guides/performance/speed.rst, "Built-in Task Priorities".
Tmr Svc priority is CONFIG_FREERTOS_TIMER_TASK_PRIORITY, default 1.
-->

---

<style scoped>
pre { font-size: 20px; padding: 12px 18px; margin: 8px 0; }
</style>

## Your code at runtime

# Wait. Do not spin

<div class="cards" style="grid-template-columns: 1fr 1fr;">
<div class="card"><b>❌ The task never blocks</b>
<pre><code>while (!data_ready()) {
}</code></pre>
Lower-priority tasks, and <code>IDLE</code>, never run.</div>
<div class="card"><b>✅ The task blocks</b>
<pre><code>while (!data_ready()) {
    vTaskDelay(pdMS_TO_TICKS(10));
}</code></pre>
Other tasks run while this task waits.</div>
</div>

If `IDLE` cannot run for **5 seconds**, the Task Watchdog prints:

```text
Task watchdog got triggered. The following tasks/users did not reset the watchdog in time:
```

<!--
Better than a delay loop: block on a queue, a semaphore or a task notification. The task then wakes up when the data is ready.
Timeout: CONFIG_ESP_TASK_WDT_TIMEOUT_S, default 5. The TWDT watches the idle task of each core by default. Source: api-reference/system/wdts.rst.
Caution: with a 10 ms tick, pdMS_TO_TICKS(5) is 0 ticks, so the task does not block.
-->
