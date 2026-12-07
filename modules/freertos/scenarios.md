---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: FreeRTOS scenarios
footer: ESP-IDF Workshop · FreeRTOS scenarios
---

## Scenarios

# Eight common problems

<div class="cards">
<div class="card"><b>Move data</b>1. Producer → consumer<br>2. Request → response</div>
<div class="card"><b>Signal</b>3. One signal, one listener<br>4. Wait for several conditions<br>5. One event, many listeners<br>6. Tasks wait for each other</div>
<div class="card"><b>Share</b>7. One shared resource<br>8. A pool of N items</div>
</div>

<div class="flow">
<div><b>The problem</b>a diagram, and what the solution needs</div><span>→</span>
<div><b>The options</b>two or three tools</div><span>→</span>
<div><b>The verdict</b>✅ good · ⚠️ works, with a cost · ❌ do not use</div>
</div>

<!--
Each scenario has two slides. Show the problem slide, and ask the room for a solution before you show the options.
Most problems have more than one correct solution. The verdict says when each option is the better one.
-->

---

## Scenarios · 1 of 8

# Producer → consumer

<svg class="diagram" width="1150" height="200" viewBox="0 0 1150 200">
<text class="b" x="0" y="44">producer</text>
<text class="sub" x="0" y="66">a sample every 5 ms</text>
<text class="b" x="0" y="134">consumer</text>
<text class="sub" x="0" y="156">fast, but pauses</text>
<g class="bar-red">
<rect x="230" y="26" width="10" height="34" rx="2"/><rect x="270" y="26" width="10" height="34" rx="2"/><rect x="310" y="26" width="10" height="34" rx="2"/><rect x="350" y="26" width="10" height="34" rx="2"/><rect x="390" y="26" width="10" height="34" rx="2"/><rect x="430" y="26" width="10" height="34" rx="2"/><rect x="470" y="26" width="10" height="34" rx="2"/><rect x="510" y="26" width="10" height="34" rx="2"/><rect x="550" y="26" width="10" height="34" rx="2"/><rect x="590" y="26" width="10" height="34" rx="2"/><rect x="630" y="26" width="10" height="34" rx="2"/><rect x="670" y="26" width="10" height="34" rx="2"/><rect x="710" y="26" width="10" height="34" rx="2"/><rect x="750" y="26" width="10" height="34" rx="2"/><rect x="790" y="26" width="10" height="34" rx="2"/><rect x="830" y="26" width="10" height="34" rx="2"/><rect x="870" y="26" width="10" height="34" rx="2"/><rect x="910" y="26" width="10" height="34" rx="2"/><rect x="950" y="26" width="10" height="34" rx="2"/><rect x="990" y="26" width="10" height="34" rx="2"/><rect x="1030" y="26" width="10" height="34" rx="2"/><rect x="1070" y="26" width="10" height="34" rx="2"/><rect x="1110" y="26" width="10" height="34" rx="2"/>
</g>
<rect class="bar-ink" x="230" y="116" width="200" height="34" rx="6"/><text class="sub on-ink" x="244" y="139">reads samples</text>
<rect class="node node-red" x="430" y="116" width="400" height="34" rx="6"/><text class="b" x="446" y="140">writes to flash · 200 ms</text>
<rect class="bar-ink" x="830" y="116" width="300" height="34" rx="6"/><text class="sub on-ink" x="844" y="139">reads samples, fast</text>
<line class="axis" x1="230" y1="180" x2="1130" y2="180"/>
</svg>

The average rates are the same, but not at each moment. The solution must:
- keep **each** sample, in order, while the consumer pauses
- never make the producer wait: it must keep its 5 ms period

<!--
Ask the room: where do the 40 samples go while the consumer writes to flash?
-->

---

## Scenarios · 1 of 8

# Producer → consumer: the options

<div class="cards">
<div class="card"><b>✅ Queue</b>Copy each sample into a queue. Size it for the longest pause: 200 ms ÷ 5 ms = <strong>40 items</strong>, plus a margin. Send with timeout 0, and count the fails.</div>
<div class="card"><b>✅ Stream buffer</b>A queue of bytes, with one writer and one reader: serial data, audio. The reader takes as many bytes as it wants.</div>
<div class="card"><b>❌ Shared variable and a flag</b>The producer writes over the value before the consumer reads it. Samples get lost, and a read can see half an update.</div>
</div>

<div class="tip"><strong>Pick:</strong> a queue for items, a stream buffer for bytes. For large items, send pointers, or use an ESP-IDF ring buffer.</div>

<!--
Queue size: the longest time the consumer does not read, divided by the producer period. Add a margin, because the consumer must also catch up.
A producer at a fixed rate must not block on a full queue: it would miss its period. Timeout 0 and a counter of fails shows the problem in the log.
The lab, TODO 3, is this scenario with different numbers.
-->

---

## Scenarios · 2 of 8

# Request → response

<svg class="diagram" width="1150" height="230" viewBox="0 0 1150 230">
<defs>
<marker id="fc-ah2" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
<marker id="fc-ahr2" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head-red" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M270,45 C470,45 520,95 676,95" marker-end="url(#fc-ah2)"/>
<path class="edge" d="M270,185 C470,185 520,135 676,135" marker-end="url(#fc-ah2)"/>
<text class="sub" x="380" y="40">"read the key wifi_ssid"</text>
<text class="sub" x="380" y="210">"read the key calib_offset"</text>
<path class="edge edge-red" d="M680,110 C560,110 470,75 274,62" marker-end="url(#fc-ahr2)"/>
<path class="edge edge-red" d="M680,122 C560,122 470,155 274,168" marker-end="url(#fc-ahr2)"/>
<text class="red" x="700" y="190">red: the answer, to the right task</text>
<rect class="node node-ink" x="20" y="15" width="250" height="70" rx="12"/><text class="b on-ink" x="40" y="57">client task 1</text>
<rect class="node node-ink" x="20" y="145" width="250" height="70" rx="12"/><text class="b on-ink" x="40" y="187">client task 2</text>
<rect class="node" x="680" y="70" width="450" height="90" rx="12"/>
<text class="b" x="700" y="106">storage task</text>
<text class="sub" x="700" y="132">owns the flash · one job at a time</text>
</svg>

A task asks another task to do a job, and waits for the result. The solution must:
- give **each** client its own answer, also when two clients ask at the same time
- let the owner task do one job at a time

<!--
Real cases: a task that owns a modem (AT commands), a sensor bus, a file system or a display.
-->

---

## Scenarios · 2 of 8

# Request → response: the options

<div class="cards">
<div class="card"><b>✅ Queue + notification</b>The request holds the handle of the client task. The owner sends the result back with <code>xTaskNotify()</code>. Good for a result of 32 bits or less.</div>
<div class="card"><b>✅ Queue + reply queue</b>The request holds a queue for the answer. The owner sends the result to it. Good for a large result.</div>
<div class="card"><b>⚠️ A mutex around the job</b>Each client does the job itself, with a mutex. Simple, but each client needs the stack for the job, and the job runs at the priority of the client.</div>
</div>

<div class="tip"><strong>Pick:</strong> a request queue to the owner. Send the answer with a notification when it is small.</div>

<!--
Request struct example: { int cmd; const char *key; TaskHandle_t reply_to; }. The client sends, then calls xTaskNotifyWait() with a timeout.
If the client can stop waiting (timeout), the owner can reply to a task that does not wait any more. Use a sequence number in the reply to find old answers.
-->

---

## Scenarios · 3 of 8

# One signal, one listener

<svg class="diagram" width="1150" height="190" viewBox="0 0 1150 190">
<defs>
<marker id="fc-ah3" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<rect class="node node-ink" x="20" y="40" width="200" height="80" rx="12"/><text class="b on-ink" x="40" y="88">button</text>
<path class="edge" d="M220,80 L326,80" marker-end="url(#fc-ah3)"/>
<rect class="node node-red" x="330" y="40" width="200" height="80" rx="12"/><text class="b" x="350" y="76">ISR</text><text class="sub" x="350" y="100">some microseconds</text>
<path class="edge" d="M530,80 L636,80" marker-end="url(#fc-ah3)"/>
<text class="sub" x="555" y="66">wake up!</text>
<rect class="node" x="640" y="40" width="490" height="80" rx="12"/><text class="b" x="660" y="76">handler task</text><text class="sub" x="660" y="100">debounce, update the LED, log, post events: milliseconds</text>
<text class="sub" x="330" y="160">An ISR must be short. It gives the work to a task.</text>
</svg>

The solution must:
- wake the task **fast**, from an ISR that never blocks
- not lose a press, also when two presses come close together
- use little RAM and CPU

<!--
This pattern is "deferred interrupt processing". Most ESP-IDF drivers use it.
-->

---

## Scenarios · 3 of 8

# One signal, one listener: the options

<div class="cards">
<div class="card"><b>✅ Task notification</b>Fastest, and no extra object. The ISR must know the task handle. In counting mode, the task sees each press.</div>
<div class="card"><b>✅ Binary semaphore</b>Works when the ISR does not know which task will wait. Any task can take it.</div>
<div class="card"><b>✅ Queue</b>Use it when the ISR has data to give: the GPIO number, a time stamp, a received byte.</div>
</div>

<div class="tip"><strong>Pick:</strong> a task notification. Use a queue when the event has data.</div>

<!--
ulTaskNotifyTake(pdTRUE, ...) acts as a binary semaphore: two fast presses count as one. ulTaskNotifyTake(pdFALSE, ...) counts.
A button bounces: one press can give many edges in some milliseconds. Debounce in the task, not in the ISR.
The lab, TODO 2, is this scenario.
-->

---

## Scenarios · 4 of 8

# Wait for several conditions

<svg class="diagram" width="1150" height="220" viewBox="0 0 1150 220">
<defs>
<marker id="fc-ah4" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<rect class="node" x="20" y="10" width="200" height="40" rx="8"/><text class="sub" x="36" y="36">Wi-Fi is up</text>
<rect class="node" x="20" y="60" width="200" height="40" rx="8"/><text class="sub" x="36" y="86">time is synced</text>
<path class="edge" d="M220,30 C260,30 260,55 296,55" marker-end="url(#fc-ah4)"/>
<path class="edge" d="M220,80 C260,80 260,55 296,55" marker-end="url(#fc-ah4)"/>
<rect class="node node-ink" x="300" y="30" width="90" height="50" rx="25"/><text class="b on-ink" x="320" y="62">AND</text>
<path class="edge" d="M390,55 L446,55" marker-end="url(#fc-ah4)"/>
<rect class="node node-red" x="450" y="25" width="200" height="60" rx="12"/><text class="b" x="466" y="62">upload task</text>
<rect class="node" x="20" y="130" width="200" height="40" rx="8"/><text class="sub" x="36" y="156">a command comes</text>
<rect class="node" x="20" y="180" width="200" height="40" rx="8"/><text class="sub" x="36" y="206">a button press</text>
<path class="edge" d="M220,150 C260,150 260,175 296,175" marker-end="url(#fc-ah4)"/>
<path class="edge" d="M220,200 C260,200 260,175 296,175" marker-end="url(#fc-ah4)"/>
<rect class="node node-ink" x="300" y="150" width="90" height="50" rx="25"/><text class="b on-ink" x="327" y="182">OR</text>
<path class="edge" d="M390,175 L446,175" marker-end="url(#fc-ah4)"/>
<rect class="node node-red" x="450" y="145" width="200" height="60" rx="12"/><text class="b" x="466" y="182">control task</text>
<text class="sub" x="720" y="50">The upload task needs both, in any order.</text>
<text class="sub" x="720" y="74">A condition can become false again.</text>
<text class="sub" x="720" y="170">The control task wakes on either one,</text>
<text class="sub" x="720" y="194">and must know which one.</text>
</svg>

The solution must:
- wait for **all** of a set of conditions, or for **any** of them, without polling
- tell the task which condition is true

<!--
The lab dropped this scenario, so it is a good one for a room discussion.
-->

---

## Scenarios · 4 of 8

# Wait for several conditions: the options

<div class="cards">
<div class="card"><b>✅ Event group</b>One bit for each condition. Wait for all bits (AND) or any bit (OR). The bits stay set, so a task that starts to wait late still sees them.</div>
<div class="card"><b>✅ One queue, tagged items</b>OR only. Each source sends an item with a type to one queue: a command, or a button press. The task gets each item in order, with its data.</div>
<div class="card"><b>⚠️ Take semaphores one by one</b>AND only. When the task stops waiting on a timeout, it holds some tokens and not others. The state gets lost.</div>
</div>

<div class="tip"><strong>Pick:</strong> an event group for states. One queue with tagged items when each source sends data.</div>

<!--
For one known receiver, a task notification with eSetBits also works: each source sets its bit, and the task waits with xTaskNotifyWait().
Tagged item example: typedef struct { enum { EVT_CMD, EVT_BUTTON } type; cmd_t cmd; } event_t. The control task does one xQueueReceive() and a switch on type.
-->

---

## Scenarios · 5 of 8

# One event, many listeners

<svg class="diagram" width="1150" height="220" viewBox="0 0 1150 220">
<defs>
<marker id="fc-ah5" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<rect class="node node-ink" x="20" y="75" width="230" height="70" rx="12"/><text class="b on-ink" x="40" y="104">button task</text><text class="sub on-ink" x="40" y="128">"a press happened"</text>
<path class="edge" d="M250,110 L436,110" marker-end="url(#fc-ah5)"/>
<rect class="node" x="440" y="75" width="120" height="70" rx="35" style="stroke-dasharray: 8 6"/><text class="b" x="492" y="118">?</text>
<path class="edge" d="M560,100 C660,100 680,35 826,35" marker-end="url(#fc-ah5)"/>
<path class="edge" d="M560,110 L826,110" marker-end="url(#fc-ah5)"/>
<path class="edge" d="M560,120 C660,120 680,185 826,185" marker-end="url(#fc-ah5)"/>
<rect class="node" x="830" y="10" width="300" height="50" rx="10"/><text class="b" x="846" y="42">LED · fast</text>
<rect class="node" x="830" y="85" width="300" height="50" rx="10"/><text class="b" x="846" y="117">counter and log · fast</text>
<rect class="node node-red" x="830" y="160" width="300" height="50" rx="10"/><text class="b" x="846" y="192">cloud upload · 1.5 s</text>
</svg>

The solution must:
- let the sender **not know** the listeners: you can add a listener and not change the sender
- give each event to each listener, also when events come fast
- keep a slow listener from delaying the others

<!--
The lab, TODO 4, is this scenario.
-->

---

## Scenarios · 5 of 8

# One event, many listeners: the options

<div class="cards">
<div class="card"><b>✅ Event loop</b>Each listener registers a handler. The sender knows only the event. Handlers run one after another: move slow work to a task.</div>
<div class="card"><b>✅ A queue for each listener</b>Each listener is a task with its own queue, and works at its own speed. The sender must know all the queues.</div>
<div class="card"><b>⚠️ An event group bit</b>All waiters wake up. But fast events become one bit, and the first task that clears the bit hides it from the others.</div>
</div>

<div class="tip"><strong>Pick:</strong> the event loop. Give a slow listener its own task, or its own loop.</div>

<!--
Calling the three listeners directly from the button task is the worst option: the sender knows all the listeners, and the slow upload blocks the button task.
-->

---

## Scenarios · 6 of 8

# Tasks wait for each other

<svg class="diagram" width="1150" height="220" viewBox="0 0 1150 220">
<text class="b" x="0" y="36">camera init</text>
<text class="b" x="0" y="86">sensor init</text>
<text class="b" x="0" y="136">network init</text>
<text class="b" x="0" y="196">main</text>
<rect class="bar-ink" x="170" y="14" width="300" height="32" rx="6"/>
<rect class="bar-ink" x="170" y="64" width="170" height="32" rx="6"/>
<rect class="bar-ink" x="170" y="114" width="620" height="32" rx="6"/><text class="sub on-ink" x="186" y="136">takes a different time at each start</text>
<rect class="band" x="170" y="174" width="620" height="32"/><text class="red" x="186" y="197">waits: but for how long?</text>
<rect class="bar-ink" x="790" y="174" width="340" height="32" rx="6"/><text class="b on-ink" x="806" y="197">continues</text>
<line class="edge edge-red" x1="790" y1="6" x2="790" y2="214"/>
</svg>

The solution must:
- let `main` continue when **all** init tasks are done, not before, and not much later
- show which task is late, when one task does not finish

<!--
A second form is a barrier: N tasks must all reach a point, and then all continue at the same time. xEventGroupSync() does that.
-->

---

## Scenarios · 6 of 8

# Tasks wait for each other: the options

<div class="cards">
<div class="card"><b>✅ Event group</b>Each task sets its own bit. <code>main</code> waits for all the bits. After a timeout, the bits show which task is late. <code>xEventGroupSync()</code> makes a barrier.</div>
<div class="card"><b>✅ Count to N</b>Each task gives a counting semaphore, or notifies <code>main</code>. <code>main</code> takes N times. It counts, but it cannot show which task is late.</div>
<div class="card"><b>❌ A fixed delay</b><code>vTaskDelay(2000)</code> is a guess. Too short: it fails on a slow start. Too long: every start is slow.</div>
</div>

<div class="tip"><strong>Pick:</strong> an event group, with one bit for each task.</div>

<!--
Do not poll a "done" flag with a delay loop. The event group wakes main at the right time.
-->

---

## Scenarios · 7 of 8

# One shared resource

<svg class="diagram" width="1150" height="190" viewBox="0 0 1150 190">
<defs>
<marker id="fc-ah7" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<rect class="node node-ink" x="20" y="10" width="250" height="70" rx="12"/><text class="b on-ink" x="40" y="52">sensor task</text>
<rect class="node node-ink" x="20" y="110" width="250" height="70" rx="12"/><text class="b on-ink" x="40" y="152">display task</text>
<path class="edge" d="M270,45 C380,45 400,85 516,85" marker-end="url(#fc-ah7)"/>
<path class="edge" d="M270,145 C380,145 400,105 516,105" marker-end="url(#fc-ah7)"/>
<rect class="node node-red" x="520" y="55" width="260" height="80" rx="12"/><text class="b" x="540" y="90">I2C bus</text><text class="sub" x="540" y="114">two transfers at once: garbage</text>
<text class="sub" x="830" y="70">Other examples: one UART for logs,</text>
<text class="sub" x="830" y="94">a struct with the settings,</text>
<text class="sub" x="830" y="118">a counter (the lab, TODO 1).</text>
</svg>

The solution must:
- let only **one** task use the resource at a time
- not block a high-priority task for long, and not deadlock

<!--
The I2C master driver locks the bus for each operation ("Thread Safety" in i2c.rst). Check the documentation of each driver. A sequence of transfers (write a register address, then read) still needs your own lock.
-->

---

## Scenarios · 7 of 8

# One shared resource: the options

<div class="cards">
<div class="card"><b>✅ Mutex</b>Simple. Priority inheritance keeps high-priority tasks fast. Keep the locked part short. Not in an ISR.</div>
<div class="card"><b>✅ Gatekeeper task</b>One task owns the resource. Other tasks send requests to its queue. No lock, no deadlock. It costs a copy and a task switch.</div>
<div class="card"><b>✅ Critical section</b>Only for a few lines, or when an ISR also uses the data. For one integer, an atomic is enough.</div>
</div>

<div class="tip"><strong>Pick:</strong> a mutex for a bus or a driver. A critical section or an atomic for a few bytes of data.</div>

<!--
The gatekeeper task is the pattern of the RGB queue challenge: led_task owns the LED.
Atomics: #include <stdatomic.h>, then atomic_fetch_add(&counter, 1). They work from tasks, ISRs and both cores.
-->

---

## Scenarios · 8 of 8

# A pool of N items

<svg class="diagram" width="1150" height="200" viewBox="0 0 1150 200">
<defs>
<marker id="fc-ah8" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
<marker id="fc-ahr8" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head-red" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<rect class="node" x="420" y="30" width="330" height="130" rx="14"/>
<text class="b" x="436" y="20">4 DMA buffers</text>
<rect class="bar-ink" x="440" y="60" width="64" height="70" rx="6"/><text class="b on-ink" x="462" y="102">A</text>
<rect class="bar-ink" x="516" y="60" width="64" height="70" rx="6"/><text class="b on-ink" x="538" y="102">B</text>
<rect class="bar" x="592" y="60" width="64" height="70" rx="6"/><text class="b" x="614" y="102">C</text>
<rect class="bar" x="668" y="60" width="64" height="70" rx="6"/><text class="b" x="690" y="102">D</text>
<text class="sub" x="436" y="188">2 in use · 2 free</text>
<rect class="node node-ink" x="20" y="30" width="220" height="50" rx="10"/><text class="b on-ink" x="36" y="62">audio task</text>
<rect class="node node-ink" x="20" y="110" width="220" height="50" rx="10"/><text class="b on-ink" x="36" y="142">camera task</text>
<path class="edge" d="M240,55 C330,55 380,95 436,95" marker-end="url(#fc-ah8)"/>
<path class="edge" d="M240,135 C330,135 380,95 436,95" marker-end="url(#fc-ah8)"/>
<path class="edge edge-red" d="M876,95 L754,95" marker-end="url(#fc-ahr8)"/>
<rect class="node node-red" x="880" y="55" width="250" height="80" rx="12"/><text class="b" x="900" y="90">net task</text><text class="sub" x="900" y="114">needs one: which one?</text>
</svg>

The solution must:
- let at most N tasks have an item, and make the next task wait
- tell the task **which** item it has, and take it back after use

<!--
Other examples: at most 3 open HTTP connections, 2 slots in a hardware FIFO.
-->

---

## Scenarios · 8 of 8

# A pool of N items: the options

<div class="cards">
<div class="card"><b>✅ Counting semaphore</b>Counts the free items. Take waits at 0. It does not say <strong>which</strong> item: good for a limit, for example 3 connections.</div>
<div class="card"><b>✅ Queue of free items</b>The queue holds pointers to the free buffers. Receive takes a buffer, and send gives it back. You get the item itself.</div>
<div class="card"><b>⚠️ Mutex, array and counter</b>It works, but you write and test the code that a queue already has.</div>
</div>

<div class="tip"><strong>Pick:</strong> a counting semaphore for a limit. A queue of pointers for a pool of buffers.</div>

<!--
Queue of free items: at start, send the N buffer pointers to the queue. xQueueReceive() with a timeout gives a free buffer, or fails.
-->

---

## Scenarios

# Summary

| Scenario | First choice | Also good |
|---|---|---|
| 1. Producer → consumer | Queue | Stream buffer, ring buffer |
| 2. Request → response | Request queue + notification | Reply queue |
| 3. One signal, one listener | Task notification | Binary semaphore, queue |
| 4. Wait for several conditions | Event group | One queue, tagged items |
| 5. One event, many listeners | Event loop | A queue for each listener |
| 6. Tasks wait for each other | Event group | Counting semaphore |
| 7. One shared resource | Mutex | Gatekeeper task, critical section |
| 8. A pool of N items | Queue of free items | Counting semaphore |

<!--
The lab uses scenarios 7, 3, 1 and 5, in that order.
-->
