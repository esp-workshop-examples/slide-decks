---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: FreeRTOS lab
footer: ESP-IDF Workshop · FreeRTOS lab
---

## Lab

# Four problems, your choice of tools

<div class="cards" style="grid-template-columns: 1fr 1fr; gap: 18px;">
<div class="card"><span class="n">1</span><b>Shared counter</b>Two tasks, one on each core, add to one counter. The total is wrong. <span class="muted">Scenario 7</span></div>
<div class="card"><span class="n">2</span><b>Button</b>A task polls the button. It reacts late, and misses short presses. <span class="muted">Scenario 3</span></div>
<div class="card"><span class="n">3</span><b>Sensor samples</b>The process task loses samples while it writes to flash. <span class="muted">Scenario 1</span></div>
<div class="card"><span class="n">4</span><b>Listeners</b>Add a slow cloud upload to each press. The LED must still react at once. <span class="muted">Scenario 5</span></div>
</div>

<div class="tip">Use any tool from today. Do not edit <code>lab.c</code> and <code>lab.h</code>: they check your work.</div>

<!--
Plan for about 45 minutes. The starter is in modules/freertos/code/freertos-lab. A full solution is in modules/freertos/code/freertos_lab_solution.c. It is not in the download.
The four TODOs are independent, except TODO 4: it changes on_button_press(), which the button task of TODO 2 calls. Students can do TODO 4 before TODO 2, but the LED test is easier after TODO 2.
Hardware: ESP32-S3 devkit with the RGB LED and the BOOT button. No wiring.
-->

---

<style scoped>
pre { font-size: 18px; padding: 8px 16px; margin: 4px 0; }
</style>

## Lab · Step 1 of 6

# Get the starter project

In the IDF terminal, go to your projects folder. Then download and unzip the project:

<span class="os">WINDOWS · POWERSHELL</span>

```powershell
curl.exe -O {{FILES_URL}}/freertos-lab.zip
Expand-Archive freertos-lab.zip -DestinationPath .
```

<span class="os">MACOS · TERMINAL</span>

```bash
curl -O {{FILES_URL}}/freertos-lab.zip && unzip freertos-lab.zip
```

<!-- download: code/freertos-lab -->

<!--
The zip has the folder freertos-lab/ at the top level, with the status_led component in freertos-lab/components/.
main/main.c is the file to edit. main/lab.c and main/lab.h are the checker.
-->

---

<style scoped>
pre { font-size: 19px; padding: 10px 18px; margin: 6px 0; }
</style>

## Lab · Step 2 of 6

# Configure, build and flash

```bash
cd freertos-lab
idf.py set-target esp32s3
idf.py menuconfig
```

1. In **Status LED**, set the GPIO of the RGB LED: 38 on DevKitC-1 v1.1, 48 on v1.0.
2. In **Workshop Configuration**, keep the button GPIO at 0 (the BOOT button). Push **S**, then **Q**.
3. Run `idf.py -p <port> build flash monitor`.

<div class="tip"><strong>Done when:</strong> the log shows <code>TODO 1 counter: ... FAIL</code>, and every 5 s <code>TODO 3 sensor: ... FAIL</code>. Now you can see the bugs.</div>

<!--
The counter result comes once, some milliseconds after the start. Push the RESET button (or Ctrl+T Ctrl+R in the monitor) to see it again.
The sensor report comes every 500 samples, that is every 5 s.
To quit the monitor: Ctrl+].
-->

---

## Lab · Step 3 of 6

# TODO 1: make the counter correct

Two tasks, one on each core, call `add_one()` 200 000 times each. Change the code so that **no add gets lost**.

1. Find the steps of `add_one()` that the other core can interrupt.
2. Make the read and the write one step. Use any tool from Part 3.
3. Look at the time in the log. Try a second tool, and compare.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/system/freertos_idf.html#critical-sections">FreeRTOS (IDF): critical sections</a> · <a href="https://github.com/espressif/esp-idf/tree/v6.1.1/examples/system/freertos/basic_freertos_smp_usage">Example: system/freertos/basic_freertos_smp_usage</a></div>

<div class="tip"><strong>Done when:</strong> the log shows <code>TODO 1 counter: 400000 of 400000 ... PASS</code>.</div>

<!--
Solutions, from fast to slow:
  1. A local sum: each task counts in a local variable, then adds the total once, in a critical section. Fastest. The best answer: share less.
  2. An atomic: atomic_fetch_add() from stdatomic.h, with s_counter as atomic_int.
  3. A critical section: portMUX_TYPE and taskENTER_CRITICAL() / taskEXIT_CRITICAL() around the read and the write. This is the solution file.
  4. A mutex: xSemaphoreTake() / xSemaphoreGive() around the read and the write. Correct, but much slower: the tasks block and switch on each add.
Ask the room for their times, and write them on the board.
Help for stuck students:
  - volatile does not fix it.
  - vTaskSuspendAll() does not fix it: it stops the scheduler on one core only.
  - Make the mutex once, in app_main(), before the tasks start. Not in add_one().
-->

---

## Lab · Step 4 of 6

# TODO 2: wake the button task on each press

The button task polls the button every 500 ms. Change it, so that the task **sleeps until a press**.

1. Let the GPIO make an interrupt when you push the button.
2. In the ISR, wake the button task. Do not call `on_button_press()` in the ISR.
3. A button bounces: one press can give many edges. Make one press give one call.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/peripherals/gpio.html">GPIO API reference</a> · <a href="https://github.com/espressif/esp-idf/tree/v6.1.1/examples/peripherals/gpio/generic_gpio">Example: peripherals/gpio/generic_gpio</a></div>

<div class="tip"><strong>Done when:</strong> each press changes the LED color at once, one time. When you hold the button, nothing repeats. Between presses, the task does not wake up.</div>

<!--
Solution: gpio_config() with .intr_type = GPIO_INTR_NEGEDGE. gpio_install_isr_service(0), gpio_isr_handler_add(BUTTON_GPIO, button_isr, NULL).
ISR: vTaskNotifyGiveFromISR(s_button_task, &woken); portYIELD_FROM_ISR(woken).
Task: ulTaskNotifyTake(pdTRUE, portMAX_DELAY); vTaskDelay(50 ms); ulTaskNotifyTake(pdTRUE, 0) to clear the bounces; if the level is still 0, call on_button_press().
Other correct tools: a binary semaphore, or a queue (as in generic_gpio).
Help for stuck students:
  - Keep the task handle from xTaskCreate() in a static variable. The ISR needs it.
  - Install the ISR service after the task exists, or check the handle in the ISR.
  - Do not log in the ISR, and do not call status_led_set() in the ISR: the LED driver is not for ISRs.
-->

---

## Lab · Step 5 of 6

# TODO 3: keep each sample

The sensor task reads a sample every 10 ms. `lab_sensor_process()` sometimes blocks for 300 ms. Change the code, so that the process task gets **each** sample, in order.

1. Replace the shared variable and the flag with a tool from Part 2.
2. The sensor task must keep its 10 ms period: it must not wait.
3. Find the size that you need, and explain it.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/system/freertos_idf.html#queue-api">FreeRTOS (IDF): Queue API</a> · <a href="https://github.com/espressif/esp-idf/tree/v6.1.1/examples/system/freertos/basic_freertos_smp_usage">Example: system/freertos/basic_freertos_smp_usage</a></div>

<div class="tip"><strong>Done when:</strong> each report shows <code>0 lost, 0 out of order: PASS</code>.</div>

<!--
Solution: a queue of lab_sample_t. The sensor task sends with timeout 0. The process task receives with portMAX_DELAY.
Size: 300 ms / 10 ms = 30 samples during one flash write. 32 is just enough. The solution uses 64 for a margin. Ask a student with a queue of 10 to show the FAIL.
Other correct tools: a stream buffer or a message buffer (one writer, one reader), or a ring buffer.
Help for stuck students:
  - The process task must block on the queue, not poll it with vTaskDelay().
  - Send the sample, not a pointer to the local variable of the sensor task.
  - The checker counts gaps in the sequence numbers. A full queue makes a gap.
-->

---

## Lab · Step 6 of 6

# TODO 4: many listeners, one slow

Each press must also call `lab_upload_press()`. It takes **1.5 s**. The LED and the press log must still react at once.

1. Decouple the button task from the listeners. The button task only reports "a press happened".
2. Give each press to all three listeners: LED, count, upload.
3. Keep the slow upload from delaying the LED.

<div class="tip"><strong>Read:</strong> <a href="https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-reference/system/esp_event.html">Event loop library</a> · <a href="https://github.com/espressif/esp-idf/tree/v6.1.1/examples/system/esp_event/default_event_loop">Example: system/esp_event/default_event_loop</a></div>

<div class="tip"><strong>Done when:</strong> you push 3 times fast. The LED changes 3 times at once, and the log shows <code>press 1</code> to <code>press 3</code> at once. Later, the log shows <code>upload 1: done</code> to <code>upload 3: done</code>.</div>

<!--
Solution: a BUTTON_EVENT base on the default loop, and three handlers. The upload handler only calls xTaskNotifyGive() on an upload task. The upload task calls ulTaskNotifyTake(pdFALSE, ...) and lab_upload_press(), one time for each press.
Common mistake: the upload handler calls lab_upload_press() itself. Then the loop task blocks for 1.5 s, and the LED is late for the next press. This is the "Handlers run one after another" slide.
Other correct tools: one queue for each listener task; or a user event loop for the upload only.
Help for stuck students:
  - esp_event_loop_create_default() must run before the first register.
  - The upload task must count presses: ulTaskNotifyTake(pdFALSE, ...) or a queue. ulTaskNotifyTake(pdTRUE, ...) loses presses.
-->

---

## Lab

# Compare your solutions

<div class="cards">
<div class="card"><b>TODO 1</b>Which tool did you use? How many milliseconds did it take? Why is the mutex the slowest?</div>
<div class="card"><b>TODO 2 and 3</b>How did you remove the bounces? Which queue size failed, and why?</div>
<div class="card"><b>TODO 4</b>Where does the upload run? What happens when you push 10 times fast?</div>
</div>

<div class="tip">There is no one correct answer. A good answer is simple, does not lose data, and does not block a task that must react fast.</div>

<!--
Collect the TODO 1 times on the board, grouped by tool. Typical order: local sum < atomic < critical section < mutex.
TODO 4 with 10 fast presses: with a counting notification or a queue, all 10 uploads come, 1.5 s apart. With a binary notification, some are lost.
-->
