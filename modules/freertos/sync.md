---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: FreeRTOS synchronization
footer: ESP-IDF Workshop · FreeRTOS synchronization
---

## Synchronization

# Three jobs: signal, protect, count

<div class="cards">
<div class="card"><span class="n">1</span><b>Signal</b>"It happened." One task or ISR wakes a task that waits.<br><br><strong>Tools:</strong> binary semaphore, task notification</div>
<div class="card"><span class="n">2</span><b>Protect</b>"One at a time." Only one task uses a shared resource at a time.<br><br><strong>Tools:</strong> mutex, critical section</div>
<div class="card"><span class="n">3</span><b>Count</b>"How many?" A task takes one of N resources, or counts events.<br><br><strong>Tools:</strong> counting semaphore</div>
</div>

<p class="muted">Part 4 adds event groups and the ESP-IDF event loop.</p>

<!--
The same object can do more than one job. For example, a task notification can count. The slides show the main use of each tool.
-->

---

## Synchronization

# A race condition

<svg class="diagram" width="1150" height="250" viewBox="0 0 1150 250">
<text class="b" x="0" y="50">Core 0</text>
<text class="b" x="0" y="120">Core 1</text>
<text class="mono" x="0" y="200">s_counter</text>
<rect class="node" x="160" y="26" width="150" height="40" rx="8"/><text class="b" x="176" y="53">read 41</text>
<rect class="node" x="320" y="26" width="150" height="40" rx="8"/><text class="b" x="336" y="53">41 + 1</text>
<rect class="node node-ink" x="480" y="26" width="150" height="40" rx="8"/><text class="b on-ink" x="496" y="53">write 42</text>
<rect class="node" x="230" y="96" width="150" height="40" rx="8"/><text class="b" x="246" y="123">read 41</text>
<rect class="node" x="390" y="96" width="150" height="40" rx="8"/><text class="b" x="406" y="123">41 + 1</text>
<rect class="node node-red" x="550" y="96" width="150" height="40" rx="8"/><text class="b" x="566" y="123">write 42</text>
<rect class="bar" x="160" y="176" width="470" height="40" rx="6"/><text class="mono" x="176" y="202">41</text>
<rect class="bar-ink" x="630" y="176" width="70" height="40" rx="0"/><text class="mono on-ink" x="646" y="202">42</text>
<rect class="bar-red" x="700" y="176" width="430" height="40" rx="6"/><text class="mono on-ink" x="716" y="202">42</text>
<text class="red" x="790" y="202">must be 43: one add is lost</text>
<line class="axis" x1="160" y1="236" x2="1130" y2="236"/>
<text class="sub" x="1080" y="230">time</text>
</svg>

- `s_counter++` is three steps: **read**, **add**, **write**. The other core can run between the steps.
- The read, the add and the write must be **one step**: nothing else may use `s_counter` between them.

<!--
On one core, the same bug happens when the scheduler preempts a task between the read and the write. Two cores make it happen much more often.
volatile does not fix it. volatile only makes the compiler read and write the memory each time.
The lab, TODO 1, has this bug.
-->

---

## Synchronization

# Binary semaphore: a signal

<svg class="diagram" width="1150" height="200" viewBox="0 0 1150 200">
<defs>
<marker id="fs-ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M270,90 L466,90" marker-end="url(#fs-ah)"/>
<text class="mono" x="286" y="74">xSemaphoreGive()</text>
<path class="edge" d="M680,90 L856,90" marker-end="url(#fs-ah)"/>
<text class="mono" x="690" y="74">xSemaphoreTake()</text>
<rect class="node node-ink" x="20" y="50" width="250" height="80" rx="12"/>
<text class="b on-ink" x="40" y="86">button ISR</text>
<text class="sub on-ink" x="40" y="112">or a task</text>
<rect class="node" x="470" y="40" width="210" height="100" rx="50"/>
<circle cx="575" cy="90" r="26" class="bar-red"/>
<text class="b on-ink" x="568" y="98">1</text>
<text class="sub" x="470" y="170">one token, or none</text>
<rect class="node node-red" x="860" y="50" width="270" height="80" rx="12"/>
<text class="b" x="880" y="86">handler task</text>
<text class="sub" x="880" y="112">Blocked until the token comes</text>
</svg>

- `xSemaphoreCreateBinary()` makes it **empty**. Give puts the token in. Take takes it out, or waits.
- It holds **one** token. Two gives before one take count as one.
- Any task or ISR can give it. Use it as a **signal**, not as a lock.

<!--
From an ISR: xSemaphoreGiveFromISR(sem, &woken), then portYIELD_FROM_ISR(woken).
A task notification does the same job with less RAM, when only one known task waits. See the task notification slide.
-->

---

## Synchronization

# Counting semaphore: a pool of N

<svg class="diagram" width="1150" height="220" viewBox="0 0 1150 220">
<defs>
<marker id="fs-ah2" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
<marker id="fs-ahr2" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head-red" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<rect class="node" x="420" y="50" width="310" height="110" rx="14"/>
<text class="b" x="436" y="36">3 connection slots</text>
<circle cx="490" cy="105" r="28" class="bar"/>
<circle cx="575" cy="105" r="28" class="bar"/>
<circle cx="660" cy="105" r="28" class="bar"/>
<text class="sub" x="436" y="190">count = 0 · all slots taken</text>
<path class="edge" d="M416,70 C330,70 320,30 254,30" marker-end="url(#fs-ah2)"/>
<path class="edge" d="M416,105 L254,105" marker-end="url(#fs-ah2)"/>
<path class="edge" d="M416,140 C330,140 320,180 254,180" marker-end="url(#fs-ah2)"/>
<rect class="node node-ink" x="20" y="8" width="230" height="44" rx="10"/><text class="b on-ink" x="36" y="38">task 1 · has a slot</text>
<rect class="node node-ink" x="20" y="83" width="230" height="44" rx="10"/><text class="b on-ink" x="36" y="113">task 2 · has a slot</text>
<rect class="node node-ink" x="20" y="158" width="230" height="44" rx="10"/><text class="b on-ink" x="36" y="188">task 3 · has a slot</text>
<path class="edge edge-red" d="M856,105 L734,105" marker-end="url(#fs-ahr2)"/>
<rect class="node node-red" x="860" y="65" width="270" height="80" rx="12"/>
<text class="b" x="880" y="100">task 4</text>
<text class="sub" x="880" y="126">Blocked until a task gives</text>
</svg>

- `xSemaphoreCreateCounting(3, 3)`: at most 3 tokens, and 3 at the start.
- Take subtracts 1, or waits at 0. Give adds 1.
- To **count events**, start at 0. Each give is one event. Gives do not get lost, up to the maximum.

<!--
Example: an HTTP client that may open at most 3 connections at a time.
The semaphore counts only. It does not tell the task which slot it has. To get a slot ID or a buffer pointer, use a queue that holds the free slots (Scenario 8).
-->

---

<style scoped>
pre { font-size: 19px; padding: 10px 18px; margin: 6px 0; }
</style>

## Synchronization

# Mutex: a lock with an owner

<svg class="diagram" width="1150" height="130" viewBox="0 0 1150 130">
<defs>
<marker id="fs-ah3" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M270,65 L456,65" marker-end="url(#fs-ah3)"/>
<text class="sub" x="300" y="52">owns the mutex</text>
<path class="edge" d="M680,65 L836,65" marker-end="url(#fs-ah3)"/>
<rect class="node node-ink" x="20" y="25" width="250" height="80" rx="12"/>
<text class="b on-ink" x="40" y="60">sensor task</text>
<text class="sub on-ink" x="40" y="86">took the mutex</text>
<rect class="node" x="460" y="25" width="220" height="80" rx="12"/>
<text class="b" x="480" y="60">s_i2c_mutex</text>
<text class="sub" x="480" y="86">taken · others wait</text>
<rect class="node" x="840" y="25" width="290" height="80" rx="12"/>
<text class="b" x="860" y="60">I2C bus</text>
<text class="sub" x="860" y="86">one transfer at a time</text>
</svg>

```c
if (xSemaphoreTake(s_i2c_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {
    i2c_read_sensor();                 // only one task at a time runs this
    xSemaphoreGive(s_i2c_mutex);
}
```

- Only the task that took the mutex gives it back. **Do not use a mutex in an ISR.**
- A mutex has **priority inheritance**. The next two slides show why that is important.

<!--
Create it with xSemaphoreCreateMutex(). It starts available.
If one task must take the same mutex two times (a function calls another function that also locks), use xSemaphoreCreateRecursiveMutex() with xSemaphoreTakeRecursive() and xSemaphoreGiveRecursive().
"Mutex type semaphores cannot be used from within interrupt service routines." Source: semphr.h.
i2c_read_sensor() is an example function.
-->

---

## Synchronization

# Priority inversion

<svg class="diagram" width="1150" height="260" viewBox="0 0 1150 260">
<rect class="band" x="330" y="14" width="560" height="52"/>
<text class="b" x="0" y="48">H</text><text class="sub" x="30" y="48">prio 10</text>
<text class="b" x="0" y="118">M</text><text class="sub" x="30" y="118">prio 5</text>
<text class="b" x="0" y="188">L</text><text class="sub" x="30" y="188">prio 1</text>
<rect class="bar-ink" x="250" y="22" width="80" height="36" rx="6"/>
<text class="red" x="480" y="47">H waits for M, a lower priority</text>
<rect class="bar-ink" x="890" y="22" width="160" height="36" rx="6"/><text class="b on-ink" x="904" y="47">takes lock</text>
<rect class="bar-ink" x="400" y="92" width="420" height="36" rx="6"/><text class="b on-ink" x="416" y="117">M runs a long job</text>
<rect class="bar" x="120" y="162" width="130" height="36" rx="6"/><text class="sub" x="134" y="186">takes lock</text>
<rect class="bar" x="330" y="162" width="70" height="36" rx="6"/>
<rect class="bar" x="820" y="162" width="70" height="36" rx="6"/><text class="sub" x="830" y="186">gives</text>
<line class="axis" x1="120" y1="222" x2="1130" y2="222"/>
<text class="sub" x="236" y="248">H wakes up</text>
<text class="sub" x="390" y="248">M wakes up</text>
</svg>

1. L takes a lock that is a **binary semaphore**. Then H wakes up, and waits for the lock.
2. M has nothing to do with the lock, but M has a higher priority than L. M runs, and L cannot give the lock.
3. H, the most important task, waits for M.

<!--
The diagram shows one core. On two cores the same problem happens when the tasks are on the same core.
A real case: the Mars Pathfinder lander reset again and again in 1997 because of priority inversion. The fix was to turn on priority inheritance.
-->

---

## Synchronization

# A mutex fixes it: priority inheritance

<svg class="diagram" width="1150" height="260" viewBox="0 0 1150 260">
<rect class="band" x="330" y="14" width="70" height="52"/>
<text class="b" x="0" y="48">H</text><text class="sub" x="30" y="48">prio 10</text>
<text class="b" x="0" y="118">M</text><text class="sub" x="30" y="118">prio 5</text>
<text class="b" x="0" y="188">L</text><text class="sub" x="30" y="188">prio 1</text>
<rect class="bar-ink" x="250" y="22" width="80" height="36" rx="6"/>
<rect class="bar-ink" x="400" y="22" width="160" height="36" rx="6"/><text class="b on-ink" x="414" y="47">takes lock</text>
<rect class="bar-ink" x="560" y="92" width="420" height="36" rx="6"/><text class="b on-ink" x="576" y="117">M runs a long job</text>
<rect class="bar" x="120" y="162" width="130" height="36" rx="6"/><text class="sub" x="134" y="186">takes lock</text>
<rect class="bar-red" x="330" y="162" width="70" height="36" rx="6"/>
<text class="red" x="410" y="188">L runs at prio 10, then gives</text>
<line class="axis" x1="120" y1="222" x2="1130" y2="222"/>
<text class="sub" x="236" y="248">H wakes up</text>
<text class="sub" x="390" y="248">M wakes up</text>
</svg>

1. H waits for the **mutex** that L holds. FreeRTOS gives L the priority of H for a short time.
2. M cannot preempt L now. L finishes, and gives the mutex. L goes back to priority 1.
3. H gets the mutex at once. M runs after H.

<div class="tip">Use a <strong>mutex</strong> for a lock. Use a <strong>binary semaphore</strong> for a signal.</div>

<!--
Priority inheritance makes the wait short. It does not make it zero: H still waits while L finishes its locked part. Keep the locked part short.
"This type of semaphore does not use a priority inheritance mechanism. For an alternative that does use priority inheritance see xSemaphoreCreateMutex()." Source: semphr.h, xSemaphoreCreateBinary().
-->

---

## Synchronization

# Deadlock

<svg class="diagram" width="1150" height="250" viewBox="0 0 1150 250">
<defs>
<marker id="fs-ah4" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
<marker id="fs-ahr4" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head-red" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M460,40 C360,40 330,70 270,100" marker-end="url(#fs-ah4)"/>
<text class="sub" x="300" y="44">held by</text>
<path class="edge edge-red" d="M270,160 C330,190 360,210 456,210" marker-end="url(#fs-ahr4)"/>
<text class="red" x="250" y="232">waits for</text>
<path class="edge" d="M690,210 C790,210 820,180 880,150" marker-end="url(#fs-ah4)"/>
<text class="sub" x="790" y="232">held by</text>
<path class="edge edge-red" d="M880,100 C820,70 790,40 694,40" marker-end="url(#fs-ahr4)"/>
<text class="red" x="800" y="44">waits for</text>
<rect class="node node-ink" x="20" y="90" width="250" height="80" rx="12"/>
<text class="b on-ink" x="40" y="124">task A</text>
<text class="sub on-ink" x="40" y="150">Blocked</text>
<rect class="node" x="460" y="10" width="230" height="60" rx="12"/>
<text class="b" x="480" y="48">mutex 1 · I2C</text>
<rect class="node" x="460" y="180" width="230" height="60" rx="12"/>
<text class="b" x="480" y="218">mutex 2 · SPI</text>
<rect class="node node-ink" x="880" y="90" width="250" height="80" rx="12"/>
<text class="b on-ink" x="900" y="124">task B</text>
<text class="sub on-ink" x="900" y="150">Blocked</text>
</svg>

1. Take the locks in the **same order** in all tasks: first 1, then 2.
2. Use a timeout, not `portMAX_DELAY`. When the take fails, give back what you hold, and try again.
3. Better: hold only **one lock** at a time, or give the resource to one owner task.

<!--
A takes mutex 1, then wants mutex 2. B takes mutex 2, then wants mutex 1. Each task waits for the other one, for ever.
Fix 3 is the gatekeeper pattern of Scenario 7: one task owns the resource, and other tasks send requests to it in a queue.
-->

---

## Synchronization

# Task notifications: the light signal

<svg class="diagram" width="1150" height="150" viewBox="0 0 1150 150">
<defs>
<marker id="fs-ah5" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M270,40 C420,40 440,75 596,75" marker-end="url(#fs-ah5)"/>
<path class="edge" d="M270,115 C420,115 440,75 596,75" marker-end="url(#fs-ah5)"/>
<rect class="node node-ink" x="20" y="10" width="250" height="60" rx="12"/><text class="b on-ink" x="40" y="48">ISR</text>
<rect class="node node-ink" x="20" y="85" width="250" height="60" rx="12"/><text class="b on-ink" x="40" y="123">other task</text>
<rect class="node" x="600" y="10" width="530" height="130" rx="14"/>
<text class="b" x="620" y="44">button task</text>
<rect class="node node-red" x="620" y="62" width="280" height="60" rx="10"/>
<text class="mono" x="636" y="98">notify value · 32 bits</text>
<text class="sub" x="918" y="88">in the TCB: no extra</text>
<text class="sub" x="918" y="110">object, no extra RAM</text>
</svg>

| Use it as | Send | Receive |
|---|---|---|
| A binary or counting semaphore | `xTaskNotifyGive()` | `ulTaskNotifyTake()` |
| Event bits | `xTaskNotify(task, BIT, eSetBits)` | `xTaskNotifyWait()` |
| A mailbox of 32 bits | `xTaskNotify(task, v, eSetValueWithOverwrite)` | `xTaskNotifyWait()` |

<p class="muted">Limit: only <strong>one</strong> task receives, and the sender must know its handle. A task cannot wait for a notification and a queue at the same time.</p>

<!--
ulTaskNotifyTake(pdTRUE, ...) clears the value: binary semaphore. ulTaskNotifyTake(pdFALSE, ...) subtracts 1: counting semaphore.
From an ISR: vTaskNotifyGiveFromISR() and xTaskNotifyFromISR().
ESP-IDF has one notification index by default. CONFIG_FREERTOS_TASK_NOTIFICATION_ARRAY_ENTRIES gives up to 32 (the ...Indexed() API).
Source: freertos_idf.rst, "Task API", and FreeRTOS kernel documentation, "Task Notifications".
-->

---

<style scoped>
pre { font-size: 19px; padding: 10px 18px; margin: 6px 0; }
</style>

## Synchronization

# Critical section: a spinlock

<svg class="diagram" width="1150" height="130" viewBox="0 0 1150 130">
<text class="b" x="0" y="44">Core 0</text>
<text class="b" x="0" y="104">Core 1</text>
<rect class="bar" x="120" y="20" width="150" height="36" rx="6"/>
<rect class="bar-ink" x="270" y="20" width="300" height="36" rx="6"/><text class="b on-ink" x="286" y="45">critical · interrupts off</text>
<rect class="bar" x="570" y="20" width="560" height="36" rx="6"/>
<rect class="bar" x="120" y="80" width="210" height="36" rx="6"/>
<rect class="node node-red" x="330" y="80" width="240" height="36" rx="6" style="stroke-dasharray: 6 4"/><text class="b" x="346" y="105">spins: waits</text>
<rect class="bar-ink" x="570" y="80" width="300" height="36" rx="6"/><text class="b on-ink" x="586" y="105">critical · interrupts off</text>
<rect class="bar" x="870" y="80" width="260" height="36" rx="6"/>
</svg>

```c
static portMUX_TYPE s_lock = portMUX_INITIALIZER_UNLOCKED;

taskENTER_CRITICAL(&s_lock);     // in an ISR: taskENTER_CRITICAL_ISR(&s_lock)
s_total += value;
taskEXIT_CRITICAL(&s_lock);
```

<div class="warn"><strong>Keep a critical section very short.</strong> Do not call a FreeRTOS function or a blocking function in it.</div>

<!--
The core turns off its interrupts (up to configMAX_SYSCALL_INTERRUPT_PRIORITY), then spins on the lock with an atomic compare-and-set.
The other core does not sleep while it waits: it spins and does no other work. Interrupts on both cores wait. So a critical section is only for a few lines.
A critical section is the only lock that works between a task and an ISR.
Source: freertos_idf.rst, "Critical Sections", "Implementation" and "Restrictions and Considerations".
-->

---

## Synchronization

# Which tool for which job?

| You need to | Use |
|---|---|
| Wake one task from an ISR, with no data | Task notification |
| Send data to a task | Queue |
| Let tasks share a resource, for example a bus | Mutex |
| Protect a few lines from the other core or an ISR | Critical section |
| Limit the users of N resources | Counting semaphore |
| Wait for several conditions, or wake many tasks | Event group (Part 4) |

<p class="muted">Start with the simplest tool that does the job. Part 5 compares the tools in eight scenarios.</p>

<!--
For a single integer, C11 atomics (stdatomic.h) also work, from tasks, from ISRs and on two cores. Example: atomic_fetch_add(&s_counter, 1).
-->
