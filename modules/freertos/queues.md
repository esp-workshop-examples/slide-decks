---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: FreeRTOS queues
footer: ESP-IDF Workshop · FreeRTOS queues
---

## Queues

# A queue copies the data

<svg class="diagram" width="1150" height="230" viewBox="0 0 1150 230">
<defs>
<marker id="fq-ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M250,120 L416,120" marker-end="url(#fq-ah)"/>
<text class="mono" x="258" y="104">xQueueSend()</text>
<text class="sub" x="276" y="150">copy in</text>
<path class="edge" d="M750,120 L926,120" marker-end="url(#fq-ah)"/>
<text class="mono" x="762" y="104">xQueueReceive()</text>
<text class="sub" x="800" y="150">copy out</text>
<rect class="node node-ink" x="20" y="80" width="230" height="80" rx="12"/>
<text class="b on-ink" x="40" y="114">sensor task</text>
<text class="sub on-ink" x="40" y="140">producer</text>
<text class="mono" x="420" y="44">q · 5 items</text>
<rect class="node" x="420" y="66" width="330" height="108" rx="12"/>
<rect class="bar" x="436" y="82" width="52" height="76" rx="6"/>
<rect class="bar" x="498" y="82" width="52" height="76" rx="6"/>
<rect class="bar-ink" x="560" y="82" width="52" height="76" rx="6"/>
<text class="b on-ink" x="578" y="128">9</text>
<rect class="bar-ink" x="622" y="82" width="52" height="76" rx="6"/>
<text class="b on-ink" x="640" y="128">8</text>
<rect class="bar-ink" x="684" y="82" width="52" height="76" rx="6"/>
<text class="b on-ink" x="702" y="128">7</text>
<text class="sub" x="420" y="204">first in, first out · 7 is the oldest</text>
<rect class="node node-ink" x="930" y="80" width="200" height="80" rx="12"/>
<text class="b on-ink" x="950" y="114">process task</text>
<text class="sub on-ink" x="950" y="140">consumer</text>
</svg>

- `xQueueSend()` **copies** the item into the queue. The sender can change its variable again at once.
- `xQueueReceive()` copies the **oldest** item out of the queue.
- Many tasks can send to one queue. Many tasks can receive from one queue.

<!--
The queue has a fixed number of items, and all items have the same size. xQueueCreate() allocates the storage from the heap.
Source: freertos_idf.rst, "Queue API" (generated from queue.h).
-->

---

<style scoped>
pre { font-size: 20px; padding: 12px 20px; }
</style>

## Queues

# Create, send and receive

```c
typedef struct {
    uint32_t seq;
    int32_t value;
} sample_t;

QueueHandle_t q = xQueueCreate(8, sizeof(sample_t));   // 8 items

// In the producer task
sample_t s = { .seq = n, .value = read_sensor() };
xQueueSend(q, &s, pdMS_TO_TICKS(10));                   // wait at most 10 ms for a free slot

// In the consumer task
sample_t r;
if (xQueueReceive(q, &r, portMAX_DELAY) == pdTRUE) {    // wait for an item
    handle(&r);
}
```

<!--
read_sensor() and handle() are example functions.
Both calls return pdTRUE on success. xQueueSend() returns errQUEUE_FULL when the timeout ends.
xQueueSend() is the same as xQueueSendToBack(). xQueueSendToFront() puts an urgent item at the head.
-->

---

## Queues

# A full or an empty queue blocks the task

<svg class="diagram" width="1150" height="190" viewBox="0 0 1150 190">
<defs>
<marker id="fq-ahr" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head-red" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<text class="b" x="20" y="24">Empty queue</text>
<rect class="node" x="20" y="50" width="250" height="80" rx="12"/>
<rect class="bar" x="34" y="64" width="40" height="52" rx="6"/><rect class="bar" x="80" y="64" width="40" height="52" rx="6"/><rect class="bar" x="126" y="64" width="40" height="52" rx="6"/><rect class="bar" x="172" y="64" width="40" height="52" rx="6"/><rect class="bar" x="218" y="64" width="40" height="52" rx="6"/>
<path class="edge edge-red" d="M270,90 L336,90" marker-end="url(#fq-ahr)"/>
<rect class="node node-red" x="340" y="50" width="220" height="80" rx="12"/>
<text class="b" x="356" y="84">consumer</text>
<text class="sub" x="356" y="110">Blocked in xQueueReceive()</text>
<text class="sub" x="20" y="168">It wakes up when an item comes.</text>
<text class="b" x="610" y="24">Full queue</text>
<rect class="node node-red" x="610" y="50" width="220" height="80" rx="12"/>
<text class="b" x="626" y="84">producer</text>
<text class="sub" x="626" y="110">Blocked in xQueueSend()</text>
<path class="edge edge-red" d="M830,90 L876,90" marker-end="url(#fq-ahr)"/>
<rect class="node" x="880" y="50" width="250" height="80" rx="12"/>
<rect class="bar-ink" x="894" y="64" width="40" height="52" rx="6"/><rect class="bar-ink" x="940" y="64" width="40" height="52" rx="6"/><rect class="bar-ink" x="986" y="64" width="40" height="52" rx="6"/><rect class="bar-ink" x="1032" y="64" width="40" height="52" rx="6"/><rect class="bar-ink" x="1078" y="64" width="40" height="52" rx="6"/>
<text class="sub" x="610" y="168">It wakes up when a slot is free.</text>
</svg>

| Timeout | What happens when the queue is empty or full |
|---|---|
| `0` | The call returns at once with a fail value |
| `pdMS_TO_TICKS(100)` | The task waits for 100 ms at most, then the call fails |
| `portMAX_DELAY` | The task waits with no time limit |

<!--
portMAX_DELAY waits with no limit because ESP-IDF sets INCLUDE_vTaskSuspend to 1 (FreeRTOSConfig.h).
When many tasks wait on one queue, the task with the highest priority gets the item first. Tasks with the same priority get it in the order that they started to wait.
A sensor task that runs at a fixed rate must not block on a full queue: it uses timeout 0 and counts the lost samples.
-->

---

## Queues

# Send the value, or a pointer?

<svg class="diagram" width="1150" height="200" viewBox="0 0 1150 200">
<defs>
<marker id="fq-ah3" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<text class="b" x="20" y="24">The value</text>
<rect class="node" x="20" y="44" width="500" height="80" rx="12"/>
<rect class="bar-ink" x="36" y="58" width="146" height="52" rx="6"/><text class="mono on-ink" x="48" y="91">{7, 412}</text>
<rect class="bar-ink" x="194" y="58" width="146" height="52" rx="6"/><text class="mono on-ink" x="206" y="91">{8, 415}</text>
<rect class="bar" x="352" y="58" width="152" height="52" rx="6"/>
<text class="sub" x="20" y="156">The queue holds a copy. Good for small items:</text>
<text class="sub" x="20" y="178">a sample, a command. There is no memory to free.</text>
<text class="b" x="610" y="24">A pointer</text>
<rect class="node" x="610" y="44" width="250" height="80" rx="12"/>
<rect class="bar-ink" x="626" y="58" width="68" height="52" rx="6"/><text class="mono on-ink" x="640" y="91">ptr</text>
<rect class="bar-ink" x="704" y="58" width="68" height="52" rx="6"/><text class="mono on-ink" x="718" y="91">ptr</text>
<rect class="bar" x="782" y="58" width="62" height="52" rx="6"/>
<path class="edge" d="M694,84 C760,10 880,20 926,40" marker-end="url(#fq-ah3)"/>
<path class="edge" d="M772,84 C840,120 880,110 926,100" marker-end="url(#fq-ah3)"/>
<rect class="node node-red" x="930" y="22" width="200" height="44" rx="8"/><text class="sub" x="946" y="50">1 KB buffer · heap</text>
<rect class="node node-red" x="930" y="80" width="200" height="44" rx="8"/><text class="sub" x="946" y="108">1 KB buffer · heap</text>
<text class="sub" x="610" y="156">The queue holds only the address. Good for large buffers.</text>
<text class="sub" x="610" y="178">The receiver owns the buffer, and frees it.</text>
</svg>

<div class="warn"><strong>Do not touch a buffer after you send its pointer.</strong> The receiver can change or free it at any time.</div>

<!--
Rule of thumb: copy items up to some tens of bytes. For larger data, send a pointer, or use a ring buffer.
For a pointer: xQueueCreate(n, sizeof(uint8_t *)), then xQueueSend(q, &ptr, ...). The address of the pointer, not the pointer.
Never send the address of a local variable: the stack of the sender changes after the send.
-->

---

<style scoped>
pre { font-size: 18px; padding: 10px 18px; margin: 6px 0; }
</style>

## Queues

# Send from an interrupt

<svg class="diagram" width="1150" height="150" viewBox="0 0 1150 150">
<text class="b" x="0" y="40">Yield</text>
<rect class="bar" x="170" y="16" width="260" height="36" rx="6"/><text class="sub" x="186" y="40">low task</text>
<rect class="bar-red" x="430" y="10" width="30" height="48" rx="4"/>
<rect class="bar-ink" x="460" y="16" width="200" height="36" rx="6"/><text class="b on-ink" x="476" y="41">button task</text>
<rect class="bar" x="660" y="16" width="470" height="36" rx="6"/><text class="sub" x="676" y="40">low task</text>
<text class="b" x="0" y="104">No yield</text>
<rect class="bar" x="170" y="80" width="260" height="36" rx="6"/><text class="sub" x="186" y="104">low task</text>
<rect class="bar-red" x="430" y="74" width="30" height="48" rx="4"/>
<rect class="bar" x="460" y="80" width="330" height="36" rx="6"/><text class="sub" x="476" y="104">low task continues</text>
<rect class="bar-ink" x="790" y="80" width="200" height="36" rx="6"/><text class="b on-ink" x="806" y="105">button task</text>
<rect class="bar" x="990" y="80" width="140" height="36" rx="6"/>
<line class="edge edge-red" x1="790" y1="70" x2="790" y2="130"/>
<text class="sub" x="800" y="144">next tick</text>
<text class="red" x="410" y="144">ISR</text>
</svg>

```c
static void IRAM_ATTR on_edge(void *arg)
{
    BaseType_t woken = pdFALSE;
    uint32_t pin = (uint32_t)arg;
    xQueueSendFromISR(s_pin_queue, &pin, &woken);  // no timeout: an ISR never waits
    portYIELD_FROM_ISR(woken);                     // switch now if a higher-priority task woke up
}
```

<!--
In an ISR, use only the ...FromISR() functions. They never block.
"woken" becomes pdTRUE when the send wakes a task with a higher priority than the interrupted task. Without portYIELD_FROM_ISR(), that task runs at the next tick or the next context switch. With a 100 Hz tick, that is up to 10 ms later.
IRAM_ATTR puts the ISR in internal RAM, so that it runs while the flash cache is off.
This is the pattern of examples/peripherals/gpio/generic_gpio.
-->

---

## Queues

# A mailbox: keep only the latest value

<svg class="diagram" width="1150" height="190" viewBox="0 0 1150 190">
<defs>
<marker id="fq-ah4" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M250,95 L466,95" marker-end="url(#fq-ah4)"/>
<text class="mono" x="262" y="80">xQueueOverwrite()</text>
<path class="edge" d="M640,80 C720,80 740,40 856,40" marker-end="url(#fq-ah4)"/>
<path class="edge" d="M640,110 C720,110 740,150 856,150" marker-end="url(#fq-ah4)"/>
<text class="mono" x="680" y="98">xQueuePeek()</text>
<rect class="node node-ink" x="20" y="60" width="230" height="70" rx="12"/>
<text class="b on-ink" x="40" y="102">sensor task</text>
<rect class="node" x="470" y="50" width="170" height="90" rx="12"/>
<rect class="bar-ink" x="486" y="66" width="138" height="58" rx="6"/>
<text class="mono on-ink" x="506" y="102">23.5 °C</text>
<text class="sub" x="470" y="168">length 1 · new value replaces old</text>
<rect class="node" x="860" y="10" width="270" height="60" rx="12"/>
<text class="b" x="880" y="48">display task</text>
<rect class="node" x="860" y="120" width="270" height="60" rx="12"/>
<text class="b" x="880" y="158">logger task</text>
</svg>

- Make a queue of length **1**. `xQueueOverwrite()` never blocks: it replaces the old value.
- `xQueuePeek()` reads the value, but does not remove it. Each reader gets the latest value.

<p class="muted">Use a mailbox for a state, for example the current temperature. Do not use it for events: an overwrite loses the old value.</p>

<!--
xQueueOverwrite() is only for queues of length 1. Source: queue.h, xQueueOverwrite().
-->

---

## Queues

# Stream buffer: a queue of bytes

<svg class="diagram" width="1150" height="250" viewBox="0 0 1150 250">
<text class="b" x="0" y="32">Queue</text><text class="sub" x="0" y="54">an item = sizeof(sample_t)</text>
<rect class="node" x="230" y="8" width="410" height="60" rx="10"/>
<rect class="bar-ink" x="242" y="18" width="124" height="40" rx="6"/><text class="mono on-ink" x="254" y="44">{7, 412}</text>
<rect class="bar-ink" x="374" y="18" width="124" height="40" rx="6"/><text class="mono on-ink" x="386" y="44">{8, 415}</text>
<rect class="bar" x="506" y="18" width="124" height="40" rx="6"/>
<text class="sub" x="680" y="44">Receive gives one whole item</text>
<text class="b" x="0" y="122">Stream buffer</text><text class="sub" x="0" y="144">an item = 1 byte</text>
<rect class="node" x="230" y="98" width="410" height="60" rx="10"/>
<g class="bar-ink"><rect x="240" y="108" width="28" height="40" rx="4"/><rect x="272" y="108" width="28" height="40" rx="4"/><rect x="304" y="108" width="28" height="40" rx="4"/><rect x="336" y="108" width="28" height="40" rx="4"/><rect x="368" y="108" width="28" height="40" rx="4"/><rect x="400" y="108" width="28" height="40" rx="4"/><rect x="432" y="108" width="28" height="40" rx="4"/><rect x="464" y="108" width="28" height="40" rx="4"/></g>
<g class="bar"><rect x="496" y="108" width="28" height="40" rx="4"/><rect x="528" y="108" width="28" height="40" rx="4"/><rect x="560" y="108" width="28" height="40" rx="4"/><rect x="592" y="108" width="28" height="40" rx="4"/></g>
<text class="mono on-ink" x="248" y="134">h</text><text class="mono on-ink" x="280" y="134">e</text><text class="mono on-ink" x="312" y="134">l</text><text class="mono on-ink" x="344" y="134">l</text><text class="mono on-ink" x="376" y="134">o</text><text class="mono on-ink" x="408" y="134">a</text><text class="mono on-ink" x="440" y="134">b</text><text class="mono on-ink" x="472" y="134">c</text>
<text class="sub" x="680" y="122">Two sends: "hello", then "abc"</text>
<text class="sub" x="680" y="144">Receive up to 64 bytes gives "helloabc": no limits between sends</text>
<text class="b" x="0" y="212">Message buffer</text><text class="sub" x="0" y="234">a stream + a length</text>
<rect class="node" x="230" y="188" width="410" height="60" rx="10"/>
<g class="bar-red"><rect x="240" y="198" width="28" height="40" rx="4"/><rect x="432" y="198" width="28" height="40" rx="4"/></g>
<g class="bar-ink"><rect x="272" y="198" width="28" height="40" rx="4"/><rect x="304" y="198" width="28" height="40" rx="4"/><rect x="336" y="198" width="28" height="40" rx="4"/><rect x="368" y="198" width="28" height="40" rx="4"/><rect x="400" y="198" width="28" height="40" rx="4"/><rect x="464" y="198" width="28" height="40" rx="4"/><rect x="496" y="198" width="28" height="40" rx="4"/><rect x="528" y="198" width="28" height="40" rx="4"/></g>
<rect class="bar" x="560" y="198" width="60" height="40" rx="4"/>
<text class="mono on-ink" x="248" y="224">5</text><text class="mono on-ink" x="280" y="224">h</text><text class="mono on-ink" x="312" y="224">e</text><text class="mono on-ink" x="344" y="224">l</text><text class="mono on-ink" x="376" y="224">l</text><text class="mono on-ink" x="408" y="224">o</text><text class="mono on-ink" x="440" y="224">3</text><text class="mono on-ink" x="472" y="224">a</text><text class="mono on-ink" x="504" y="224">b</text><text class="mono on-ink" x="536" y="224">c</text>
<text class="sub" x="680" y="224">Receive gives one whole message: "hello"</text>
</svg>

- A stream buffer is a **queue where each item is one byte**. Send copies N bytes in. Receive copies up to N bytes out, and returns the count.
- The reader wakes up when the buffer holds the **trigger level** of bytes, for example 1, or when the timeout ends.

<!--
Create: xStreamBufferCreate(size in bytes, trigger level). Send: xStreamBufferSend(sb, data, len, timeout). Receive: xStreamBufferReceive(sb, buf, max_len, timeout) returns the number of bytes.
Message buffer: each message also stores its length, sizeof(size_t) = 4 bytes. The diagram shows the length as one red cell to keep it simple.
Both have one writer and one reader only. Source: stream_buffer.h and message_buffer.h.
Use a stream buffer for data with no item limits: serial data, audio. Use a message buffer for packets of different lengths.
-->

---

<style scoped>
pre { font-size: 19px; padding: 12px 20px; }
</style>

## Queues

# Create, send and receive bytes

```c
#include "freertos/stream_buffer.h"

StreamBufferHandle_t sb = xStreamBufferCreate(1024, 1);    // 1024 bytes, trigger level 1

// In the writer: one task, or one ISR with xStreamBufferSendFromISR()
size_t sent = xStreamBufferSend(sb, data, len, pdMS_TO_TICKS(10));   // can be less than len

// In the reader: one task
uint8_t buf[64];
size_t n = xStreamBufferReceive(sb, buf, sizeof(buf), portMAX_DELAY);  // n bytes, 1 to 64
parse(buf, n);
```

<p class="muted">The size is in bytes. To put the storage in PSRAM, use <code>xStreamBufferCreateWithCaps(1024, 1, MALLOC_CAP_SPIRAM)</code>.</p>

<!--
data, len and parse() are example names.
xStreamBufferSend() returns the number of bytes that it wrote. When the timeout ends with too little free space, it writes only the bytes that fit.
xStreamBufferReceive() returns 0 only when the timeout ends with no bytes.
Static allocation: xStreamBufferCreateStatic(sizeof(storage), 1, storage, &sb_struct).
Message buffer: xMessageBufferCreate(1024), xMessageBufferSend(), xMessageBufferReceive(). It has no trigger level.
xStreamBufferCreateWithCaps() and vStreamBufferDeleteWithCaps() are ESP-IDF additions (freertos/idf_additions.h).
Source: stream_buffer.h, idf_additions.h.
-->

---

## Queues

# Other ways to move data

| Primitive | It carries | Writers · readers | Use it for |
|---|---|---|---|
| **Queue** | Items of one size, by copy | many · many | Commands, samples, events with data |
| **Stream buffer** | A stream of bytes, by copy | one · one | Serial data, audio |
| **Message buffer** | Messages of different lengths | one · one | Frames, packets |
| **Ring buffer** (ESP-IDF) | Items or bytes, read in place | many · many | Large or variable items, less copying |

<div class="tip">Stream and message buffers have no lock inside. With two writers, put a mutex around the send.</div>

<!--
Stream buffers: "it is not safe to have multiple different writers or multiple different readers" (stream_buffer.h).
Ring buffer: items are retrieved by reference, and each item must be returned with vRingbufferReturnItem(). Source: freertos_additions.rst, "Ring Buffers".
-->
