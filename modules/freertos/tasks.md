---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: FreeRTOS tasks
footer: ESP-IDF Workshop · FreeRTOS tasks
---

## Tasks

# A task: code, a stack and a TCB

<svg class="diagram" width="1150" height="330" viewBox="0 0 1150 330">
<defs>
<marker id="ft-ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M520,80 C440,80 420,130 334,130" marker-end="url(#ft-ah)"/>
<path class="edge" d="M520,240 C440,240 420,160 334,160" marker-end="url(#ft-ah)"/>
<rect class="node node-ink" x="20" y="90" width="310" height="110" rx="12"/>
<text class="mono on-ink" x="40" y="132">counter_task()</text>
<text class="sub on-ink" x="40" y="162">code in flash · one copy</text>
<rect class="node" x="520" y="10" width="610" height="140" rx="14"/>
<text class="b" x="540" y="44">task "count1"</text>
<rect class="node node-red" x="540" y="62" width="270" height="70" rx="10"/>
<text class="b" x="556" y="92">stack · 2048 bytes</text>
<text class="sub" x="556" y="116">its own local variables</text>
<rect class="node" x="830" y="62" width="280" height="70" rx="10" style="fill:#fff"/>
<text class="b" x="846" y="92">TCB</text>
<text class="sub" x="846" y="116">priority 5 · core 1 · state</text>
<rect class="node" x="520" y="170" width="610" height="140" rx="14"/>
<text class="b" x="540" y="204">task "count0"</text>
<rect class="node node-red" x="540" y="222" width="270" height="70" rx="10"/>
<text class="b" x="556" y="252">stack · 2048 bytes</text>
<text class="sub" x="556" y="276">its own local variables</text>
<rect class="node" x="830" y="222" width="280" height="70" rx="10" style="fill:#fff"/>
<text class="b" x="846" y="252">TCB</text>
<text class="sub" x="846" y="276">priority 5 · core 0 · state</text>
<rect class="node node-red" x="20" y="240" width="310" height="70" rx="12" style="stroke-dasharray: 9 6"/>
<text class="mono" x="40" y="272">static int s_counter;</text>
<text class="sub" x="40" y="296">global data · all tasks share it</text>
</svg>

- Two tasks can run the **same function**. Each task has its own stack, so each task has its own local variables.
- The **TCB** (task control block) holds the priority, the state and the core of the task.
- Global and `static` variables are **shared**. Part 3 shows why that is a risk.

<!--
The two tasks in the diagram are the counter tasks of the lab (TODO 1).
TCB: FreeRTOS keeps one TCB for each task in RAM. xTaskCreate() allocates the stack and the TCB from the heap.
Source: freertos_idf.rst, "Task Creation".
-->

---

## Tasks

# Task states

<svg class="diagram" width="1150" height="400" viewBox="0 0 1150 400">
<defs>
<marker id="ft-ah2" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
<marker id="ft-ahr2" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head-red" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M150,176 C150,90 300,46 459,46" marker-end="url(#ft-ah2)"/>
<text class="sub" x="40" y="96">the scheduler picks it</text>
<path class="edge" d="M500,88 C430,140 360,176 290,190" marker-end="url(#ft-ah2)"/>
<text class="sub" x="455" y="128">preempted, or taskYIELD()</text>
<path class="edge edge-red" d="M691,46 C850,46 1000,90 1000,176" marker-end="url(#ft-ahr2)"/>
<text class="sub" x="730" y="30">waits: vTaskDelay(), xQueueReceive() …</text>
<path class="edge" d="M866,222 L294,222" marker-end="url(#ft-ah2)"/>
<text class="sub" x="440" y="212">the event comes, or the timeout ends</text>
<path class="edge" d="M1000,268 C1000,330 900,352 694,352" marker-end="url(#ft-ah2)"/>
<text class="sub" x="830" y="384">vTaskSuspend(), from any state</text>
<path class="edge" d="M456,352 C300,352 180,330 180,272" marker-end="url(#ft-ah2)"/>
<text class="sub" x="230" y="384">vTaskResume()</text>
<rect class="node node-ink" x="465" y="14" width="220" height="64" rx="12"/>
<text class="b on-ink" x="530" y="54">Running</text>
<rect class="node" x="70" y="180" width="220" height="86" rx="12"/>
<text class="b" x="90" y="214">Ready</text>
<text class="sub" x="90" y="240">can run, waits for a core</text>
<rect class="node node-red" x="870" y="180" width="220" height="86" rx="12"/>
<text class="b" x="890" y="214">Blocked</text>
<text class="sub" x="890" y="240">waits for an event</text>
<rect class="node" x="465" y="322" width="220" height="60" rx="12" style="stroke-dasharray: 6 6"/>
<text class="b" x="510" y="360">Suspended</text>
</svg>

<p class="muted">A <strong>Blocked</strong> task uses no CPU time. Most tasks are Blocked most of the time. ESP32-S3 has two cores, so two tasks can be Running at the same time.</p>

<!--
Each blocking call has a timeout. When the timeout ends, the task goes to Ready, and the call returns a fail value (pdFALSE or errQUEUE_EMPTY).
A Suspended task does not wake up on events or timeouts. Use Suspended only when you have a clear reason. Blocking on a primitive is almost always better.
Source: FreeRTOS kernel documentation, "Task States". freertos_idf.rst, "Scheduling".
-->

---

<style scoped>
pre { font-size: 18px; padding: 10px 18px; margin: 8px 0; }
</style>

## Tasks

# Two cores: where does a task run?

<svg class="diagram" width="1150" height="200" viewBox="0 0 1150 200">
<text class="b" x="0" y="54">Core 0</text>
<text class="b" x="0" y="124">Core 1</text>
<rect class="bar-ink" x="120" y="30" width="250" height="40" rx="6"/>
<text class="b on-ink" x="136" y="57">A · core 0</text>
<rect class="bar" x="370" y="30" width="20" height="40" rx="6"/>
<rect class="node node-red" x="390" y="30" width="270" height="40" rx="6"/>
<text class="b" x="406" y="57">C · any core</text>
<rect class="bar-ink" x="660" y="30" width="250" height="40" rx="6"/>
<text class="b on-ink" x="676" y="57">A wakes up</text>
<rect class="bar" x="910" y="30" width="220" height="40" rx="6"/>
<text class="sub" x="924" y="56">IDLE0</text>
<rect class="bar-red" x="120" y="100" width="200" height="40" rx="6"/>
<text class="b on-ink" x="136" y="127">B · core 1</text>
<rect class="bar" x="320" y="100" width="350" height="40" rx="6"/>
<text class="sub" x="336" y="126">IDLE1</text>
<rect class="node node-red" x="670" y="100" width="220" height="40" rx="6"/>
<text class="b" x="686" y="127">C moves</text>
<rect class="bar" x="890" y="100" width="240" height="40" rx="6"/>
<text class="sub" x="904" y="126">IDLE1</text>
<line class="axis" x1="120" y1="162" x2="1130" y2="162"/>
<text class="sub" x="120" y="190">A and B have priority 5. C has priority 3. When A wakes up, A takes core 0 back, and C continues on core 1.</text>
</svg>

```c
xTaskCreatePinnedToCore(task_a, "A", 4096, NULL, 5, NULL, 0);               // core 0 only
xTaskCreatePinnedToCore(task_b, "B", 4096, NULL, 5, NULL, 1);               // core 1 only
xTaskCreatePinnedToCore(task_c, "C", 4096, NULL, 3, NULL, tskNO_AFFINITY);  // any core
```

<p class="muted"><code>xTaskCreate()</code> is the same as <code>tskNO_AFFINITY</code>. Each core runs the highest-priority Ready task that it can run.</p>

<!--
ESP-IDF FreeRTOS is SMP: one scheduler, two cores, one list of Ready tasks.
"Do not assume that the two highest priority ready-state tasks are always run by the scheduler, as a task's core affinity must also be accounted for."
Source: freertos_idf.rst, "Task Creation" and "Scheduling".
Time slicing between tasks of the same priority is "best effort" on two cores. Do not design code that needs exact round robin.
-->

---

## Tasks

# Two cores change the rules

<div class="cards">
<div class="card"><span class="n">1</span><b>Real parallel code</b>On one core, tasks take turns. On two cores, two tasks run <strong>at the same time</strong>. They can change one variable at the same moment.</div>
<div class="card"><span class="n">2</span><b>Interrupts off is not a lock</b>Interrupts off stops only <strong>your</strong> core. The other core continues. A critical section on ESP-IDF takes a <strong>spinlock</strong>.</div>
<div class="card"><span class="n">3</span><b>Some tasks get pinned</b>A task that uses <code>float</code> is pinned to its core. <code>vTaskSuspendAll()</code> stops the scheduler on one core only.</div>
</div>

<div class="tip">To compare with one core, set <code>CONFIG_FREERTOS_UNICORE</code>. The application then runs on core 0 only.</div>

<!--
Card 2: "In an SMP system, disabling interrupts is not a valid method of ensuring mutual exclusion. Critical sections that utilize a spinlock should be used instead."
Card 3: FPU registers use lazy context switching, so IDF FreeRTOS pins a task that uses float. double is software, so it does not pin the task.
"Scheduler suspension is NOT a valid method of ensuring mutual exclusion between tasks."
Source: freertos_idf.rst, "Critical Sections", "Floating Point Usage", "Scheduler Suspension", "Single-Core Mode".
-->

---

## Tasks

# Give each task enough stack

<svg class="diagram" width="1150" height="150" viewBox="0 0 1150 150">
<text class="sub" x="20" y="22">the stack grows →</text>
<rect class="bar-ink" x="20" y="36" width="300" height="50" rx="6"/>
<text class="b on-ink" x="36" y="68">used now</text>
<rect class="bar-red" x="320" y="36" width="260" height="50" rx="0"/>
<text class="b on-ink" x="336" y="68">used at the peak</text>
<rect class="bar" x="580" y="36" width="520" height="50" rx="0"/>
<text class="b" x="596" y="68">never used</text>
<rect class="node node-red" x="1100" y="36" width="30" height="50" rx="4"/>
<line class="axis" x1="580" y1="100" x2="1100" y2="100"/>
<line class="axis" x1="580" y1="94" x2="580" y2="106"/>
<line class="axis" x1="1100" y1="94" x2="1100" y2="106"/>
<text class="sub" x="590" y="128">high water mark: the smallest free space so far</text>
<text class="sub" x="960" y="22">canary bytes ↓</text>
</svg>

1. Start with **4096 bytes**. In ESP-IDF, the stack size is in bytes, not words.
2. Run all code paths. Then call `uxTaskGetStackHighWaterMark(NULL)`. It returns the high water mark, in bytes.
3. Make the stack smaller, but keep a margin of some hundred bytes.

<div class="warn"><strong>Do not ignore this error.</strong> <code>***ERROR*** A stack overflow in task sensor has been detected.</code></div>

<!--
The default check (CONFIG_FREERTOS_CHECK_STACKOVERFLOW) puts canary bytes at the end of the stack. FreeRTOS checks them at each context switch.
The check cannot find all overflows: the stack pointer can skip over the canary and corrupt other RAM.
printf() and ESP_LOG with many arguments use much stack.
Source: api-guides/performance/ram-usage.rst, "Measuring Stack Size" and "Stack Canary Bytes". The error string is in the port.c of freertos.
-->
