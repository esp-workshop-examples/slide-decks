---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Event groups and the event loop
footer: ESP-IDF Workshop · Event groups and the event loop
---

## Events

# Event group: bits that tasks wait for

<svg class="diagram" width="1150" height="260" viewBox="0 0 1150 260">
<defs>
<marker id="fe-ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
<marker id="fe-ahr" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head-red" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M250,40 C330,40 340,100 416,100" marker-end="url(#fe-ah)"/>
<path class="edge" d="M250,130 L416,130" marker-end="url(#fe-ah)"/>
<path class="edge" d="M250,220 C330,220 340,160 416,160" marker-end="url(#fe-ah)"/>
<text class="sub" x="270" y="118">set or clear</text>
<rect class="node node-ink" x="20" y="14" width="230" height="52" rx="10"/><text class="b on-ink" x="36" y="47">Wi-Fi handler</text>
<rect class="node node-ink" x="20" y="104" width="230" height="52" rx="10"/><text class="b on-ink" x="36" y="137">SNTP callback</text>
<rect class="node node-ink" x="20" y="194" width="230" height="52" rx="10"/><text class="b on-ink" x="36" y="227">sensor task</text>
<rect class="node" x="420" y="60" width="330" height="140" rx="14"/>
<text class="mono" x="420" y="44">s_events · 24 bits</text>
<rect class="bar-ink" x="436" y="78" width="96" height="60" rx="6"/><text class="b on-ink" x="472" y="116">1</text>
<rect class="bar" x="538" y="78" width="96" height="60" rx="6"/><text class="b" x="574" y="116">0</text>
<rect class="bar-ink" x="640" y="78" width="96" height="60" rx="6"/><text class="b on-ink" x="676" y="116">1</text>
<text class="sub" x="440" y="162">WIFI_UP</text><text class="sub" x="542" y="162">TIME_OK</text><text class="sub" x="644" y="162">SENSOR_OK</text>
<text class="sub" x="440" y="186">bit 0</text><text class="sub" x="542" y="186">bit 1</text><text class="sub" x="644" y="186">bit 2</text>
<path class="edge" d="M754,100 C820,100 820,60 856,60" marker-end="url(#fe-ah)"/>
<path class="edge edge-red" d="M754,160 C820,160 820,190 856,190" marker-end="url(#fe-ahr)"/>
<rect class="node node-ink" x="860" y="26" width="270" height="70" rx="12"/>
<text class="b on-ink" x="876" y="56">LED task</text>
<text class="sub on-ink" x="876" y="80">waits for WIFI_UP · runs</text>
<rect class="node node-red" x="860" y="156" width="270" height="70" rx="12"/>
<text class="b" x="876" y="186">upload task</text>
<text class="sub" x="876" y="210">WIFI_UP and TIME_OK · Blocked</text>
</svg>

- Each bit is a **condition**: true or false. On ESP-IDF, an event group has 24 bits.
- Any task can set or clear a bit. Many tasks can wait for the same bits.

<!--
24 bits: the event group uses the size of TickType_t (32 bits on ESP-IDF), and the kernel keeps the top 8 bits. Source: event_groups.h.
The names are examples. SNTP is the time sync of ESP-IDF (esp_netif_sntp).
-->

---

<style scoped>
pre { font-size: 19px; padding: 10px 18px; margin: 6px 0; }
</style>

## Events

# Wait for all, or for any

```c
#define WIFI_UP  BIT0
#define TIME_OK  BIT1

EventBits_t bits = xEventGroupWaitBits(s_events,
                                       WIFI_UP | TIME_OK,  // the bits to wait for
                                       pdFALSE,            // xClearOnExit
                                       pdTRUE,             // xWaitForAllBits
                                       portMAX_DELAY);
```

| Argument | `pdTRUE` | `pdFALSE` |
|---|---|---|
| `xWaitForAllBits` | **AND**: wait until all the bits are 1 | **OR**: wait until one bit is 1 |
| `xClearOnExit` | Clear the bits: the task **uses up** the event | Keep the bits: they show a **state** |

<p class="muted">The return value holds the bits at the time the call returned. After a timeout, check it to see which bits are missing.</p>

<!--
Keep the bits (pdFALSE) for a state such as "Wi-Fi is up". The bit stays 1 until the code that owns the state clears it.
Clear on exit (pdTRUE) for a one-time event. The clear and the return are one atomic step.
Other calls: xEventGroupSetBits(), xEventGroupClearBits(), xEventGroupGetBits().
-->

---

## Events

# A bit is a state, not a count

<svg class="diagram" width="1150" height="240" viewBox="0 0 1150 240">
<defs>
<marker id="fe-ah3" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<text class="b" x="0" y="24">Two sets, one wake-up</text>
<text class="sub" x="0" y="74">set</text>
<text class="sub" x="0" y="134">bit</text>
<text class="sub" x="0" y="194">task</text>
<rect class="bar-red" x="120" y="52" width="16" height="34" rx="4"/>
<rect class="bar-red" x="220" y="52" width="16" height="34" rx="4"/>
<rect class="bar" x="70" y="112" width="50" height="34" rx="6"/><text class="mono" x="84" y="136">0</text>
<rect class="bar-ink" x="120" y="112" width="250" height="34" rx="6"/><text class="mono on-ink" x="136" y="136">1</text>
<rect class="bar" x="370" y="112" width="140" height="34" rx="6"/><text class="mono" x="386" y="136">0</text>
<rect class="bar" x="70" y="172" width="300" height="34" rx="6"/><text class="sub" x="86" y="195">busy</text>
<rect class="bar-ink" x="370" y="172" width="140" height="34" rx="6"/><text class="b on-ink" x="384" y="196">runs once</text>
<text class="b" x="640" y="24">One set, all waiters wake up</text>
<path class="edge" d="M820,120 C880,120 880,62 946,62" marker-end="url(#fe-ah3)"/>
<path class="edge" d="M820,120 L946,120" marker-end="url(#fe-ah3)"/>
<path class="edge" d="M820,120 C880,120 880,178 946,178" marker-end="url(#fe-ah3)"/>
<rect class="node node-ink" x="640" y="92" width="180" height="56" rx="10"/><text class="b on-ink" x="656" y="127">set bit 0</text>
<rect class="node" x="950" y="40" width="180" height="44" rx="10"/><text class="b" x="966" y="69">task 1 wakes</text>
<rect class="node" x="950" y="98" width="180" height="44" rx="10"/><text class="b" x="966" y="127">task 2 wakes</text>
<rect class="node" x="950" y="156" width="180" height="44" rx="10"/><text class="b" x="966" y="185">task 3 wakes</text>
</svg>

- Two sets before the wait count as **one** event. To count events, use a semaphore or a queue.
- One set wakes **all** the tasks that wait for that bit. A semaphore wakes one task only.

<div class="tip"><code>xEventGroupSetBitsFromISR()</code> does not set the bit at once. It sends the job to the timer task (<code>Tmr Svc</code>), which sets the bit some time later.</div>

<!--
Source: event_groups.h, xEventGroupSetBitsFromISR(): "will result in a message being sent to the timer daemon task". The function fails if the timer command queue is full.
For a fast ISR to task signal, a task notification is better.
-->

---

## Events

# A sync point: `xEventGroupSync()`

<svg class="diagram" width="1150" height="230" viewBox="0 0 1150 230">
<rect class="band" x="330" y="14" width="420" height="44"/>
<rect class="band" x="560" y="74" width="190" height="44"/>
<text class="b" x="0" y="42">task 1</text>
<text class="b" x="0" y="102">task 2</text>
<text class="b" x="0" y="162">task 3</text>
<rect class="bar-ink" x="120" y="20" width="210" height="32" rx="6"/><text class="sub on-ink" x="134" y="42">phase 1</text>
<rect class="bar-ink" x="120" y="80" width="440" height="32" rx="6"/><text class="sub on-ink" x="134" y="102">phase 1</text>
<rect class="bar-ink" x="120" y="140" width="630" height="32" rx="6"/><text class="sub on-ink" x="134" y="162">phase 1</text>
<text class="red" x="350" y="42">waits</text>
<text class="red" x="580" y="102">waits</text>
<rect class="bar" x="750" y="20" width="380" height="32" rx="6"/><text class="sub" x="766" y="42">phase 2</text>
<rect class="bar" x="750" y="80" width="380" height="32" rx="6"/><text class="sub" x="766" y="102">phase 2</text>
<rect class="bar" x="750" y="140" width="380" height="32" rx="6"/><text class="sub" x="766" y="162">phase 2</text>
<line class="edge edge-red" x1="750" y1="6" x2="750" y2="190"/>
<text class="red" x="640" y="218">all 3 bits are set: all tasks continue</text>
</svg>

```c
xEventGroupSync(s_events, MY_BIT, TASK1_BIT | TASK2_BIT | TASK3_BIT, portMAX_DELAY);
```

<p class="muted">Each task sets its own bit, then waits for all the bits. The last task to arrive releases all the tasks.</p>

<!--
The set and the wait are one atomic step. That is why xEventGroupSync() exists: a separate set, then a wait, can miss a release.
MY_BIT is TASK1_BIT in task 1, TASK2_BIT in task 2, and so on. The call clears the bits when it releases the tasks.
Do not call xEventGroupSync() from an ISR.
-->

---

## Events

# The ESP-IDF event loop

<svg class="diagram" width="1150" height="290" viewBox="0 0 1150 290">
<defs>
<marker id="fe-ah5" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge" d="M210,45 C280,45 280,120 336,120" marker-end="url(#fe-ah5)"/>
<path class="edge" d="M210,135 L336,135" marker-end="url(#fe-ah5)"/>
<path class="edge" d="M210,225 C280,225 280,150 336,150" marker-end="url(#fe-ah5)"/>
<text class="sub" x="20" y="280">each source calls esp_event_post()</text>
<rect class="node node-ink" x="20" y="18" width="190" height="54" rx="10"/><text class="b on-ink" x="36" y="52">Wi-Fi driver</text>
<rect class="node node-ink" x="20" y="108" width="190" height="54" rx="10"/><text class="b on-ink" x="36" y="142">IP stack</text>
<rect class="node node-ink" x="20" y="198" width="190" height="54" rx="10"/><text class="b on-ink" x="36" y="232">your code</text>
<rect class="node" x="340" y="30" width="470" height="210" rx="16"/>
<text class="b" x="360" y="62">event loop</text>
<rect class="bar-ink" x="360" y="96" width="60" height="70" rx="6"/>
<rect class="bar-ink" x="428" y="96" width="60" height="70" rx="6"/>
<rect class="bar" x="496" y="96" width="60" height="70" rx="6"/>
<text class="sub" x="360" y="192">queue of events</text>
<text class="sub" x="360" y="214">base + ID + a copy of the data</text>
<path class="edge" d="M560,131 L606,131" marker-end="url(#fe-ah5)"/>
<rect class="node node-red" x="610" y="96" width="180" height="70" rx="10"/>
<text class="b" x="626" y="126">loop task</text>
<text class="sub" x="626" y="150">sys_evt · prio 20</text>
<path class="edge" d="M790,115 C840,115 840,52 896,52" marker-end="url(#fe-ah5)"/>
<path class="edge" d="M790,131 L896,131" marker-end="url(#fe-ah5)"/>
<path class="edge" d="M790,147 C840,147 840,210 896,210" marker-end="url(#fe-ah5)"/>
<rect class="node" x="900" y="26" width="230" height="52" rx="10"/><text class="mono" x="916" y="58">on_wifi()</text>
<rect class="node" x="900" y="105" width="230" height="52" rx="10"/><text class="mono" x="916" y="137">on_ip()</text>
<rect class="node" x="900" y="184" width="230" height="52" rx="10"/><text class="mono" x="916" y="216">on_button()</text>
</svg>

- An event has a **base** (a group, for example `WIFI_EVENT`) and an **ID** (for example `WIFI_EVENT_STA_CONNECTED`).
- The poster does not know the handlers. The loop task calls **each** handler that is registered for the event.

<!--
Inside, the event loop is a FreeRTOS queue and a task. esp_event_post() copies the data, so the poster can use its variable again at once.
The default loop task: name "sys_evt", priority ESP_TASKD_EVENT_PRIO = 25 - 5 = 20, pinned to core 0, queue of CONFIG_ESP_SYSTEM_EVENT_QUEUE_SIZE = 32 events. Source: esp_event/default_event_loop.c and esp_system/include/esp_task.h.
Handlers are called in the order of registration. Source: esp_event.rst, "Handler Registration and Handler Dispatch Order".
-->

---

<style scoped>
pre { font-size: 17px; padding: 10px 18px; margin: 6px 0; }
</style>

## Events

# Register, post, handle

```c
ESP_EVENT_DEFINE_BASE(BUTTON_EVENT);
enum { BUTTON_EVENT_PRESS, BUTTON_EVENT_LONG_PRESS };

static void on_press(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    int count = *(int *)data;                   // the loop's copy of the data
    ESP_LOGI(TAG, "press %d", count);
}

void app_main(void)
{
    esp_event_loop_create_default();
    esp_event_handler_register(BUTTON_EVENT, BUTTON_EVENT_PRESS, on_press, NULL);

    int count = 3;
    esp_event_post(BUTTON_EVENT, BUTTON_EVENT_PRESS, &count, sizeof(count), portMAX_DELAY);
}
```

<!--
To get all IDs of a base, register with ESP_EVENT_ANY_ID. To get all events, also use ESP_EVENT_ANY_BASE.
Put ESP_EVENT_DECLARE_BASE(BUTTON_EVENT) in a header, so that other files can register handlers.
esp_event_loop_create_default() returns ESP_ERR_INVALID_STATE if the default loop exists already, for example when wifi_connect() made it.
From an ISR: esp_event_isr_post(). It needs CONFIG_ESP_EVENT_POST_FROM_ISR (default y).
Source: esp_event.rst and esp_event.h.
-->

---

## Events

# Handlers run one after another

<svg class="diagram" width="1150" height="190" viewBox="0 0 1150 190">
<text class="b" x="0" y="34">press</text>
<text class="b" x="0" y="104">loop task</text>
<rect class="bar-red" x="160" y="12" width="14" height="34" rx="3"/><text class="sub" x="180" y="35">event 1</text>
<rect class="bar-red" x="420" y="12" width="14" height="34" rx="3"/><text class="sub" x="440" y="35">event 2</text>
<rect class="bar-ink" x="160" y="82" width="60" height="36" rx="6"/><text class="sub on-ink" x="168" y="106">LED</text>
<rect class="bar-ink" x="220" y="82" width="60" height="36" rx="6"/><text class="sub on-ink" x="228" y="106">log</text>
<rect class="node node-red" x="280" y="82" width="560" height="36" rx="6"/><text class="b" x="296" y="107">upload · 1.5 s</text>
<rect class="bar-ink" x="840" y="82" width="60" height="36" rx="6"/><text class="sub on-ink" x="848" y="106">LED</text>
<rect class="bar-ink" x="900" y="82" width="60" height="36" rx="6"/><text class="sub on-ink" x="908" y="106">log</text>
<rect class="band" x="427" y="130" width="413" height="30"/>
<text class="red" x="440" y="151">event 2 waits: the LED is late</text>
<line class="axis" x1="160" y1="176" x2="1130" y2="176"/>
</svg>

<div class="warn"><strong>Do not block in an event handler.</strong> A slow handler delays all other handlers on the same loop. On the default loop, it also delays the Wi-Fi events.</div>

<p class="muted">Send slow work to a task of its own, or to a loop of its own.</p>

<!--
The loop task runs one handler at a time. It takes the next event only after all handlers of the current event return.
This is the problem of the lab, TODO 4.
-->

---

## Events

# The default loop, or your own loop

| | Default loop | User loop |
|---|---|---|
| Create | `esp_event_loop_create_default()` | `esp_event_loop_create(&args, &loop)` |
| Users | Wi-Fi, IP, Ethernet, and your code | Your code only |
| Task | `sys_evt`, priority 20, core 0 | Your name, priority, stack and core |
| Queue | 32 events | Your size |
| Post | `esp_event_post()` | `esp_event_post_to(loop, ...)` |

<p class="muted">A user loop with no task is also possible: set <code>task_name</code> to <code>NULL</code>, and call <code>esp_event_loop_run()</code> from your own task.</p>

<!--
"Other than the API difference and the special designation to which system events are posted, there is no difference in how default event loops and user event loops behave."
Source: esp_event.rst, "Default Event Loop", and esp_event.h, esp_event_loop_args_t.
Example: examples/system/esp_event/user_event_loops.
-->

---

## Events

# A real example: `wifi_connect`

<svg class="diagram" width="1150" height="200" viewBox="0 0 1150 200">
<defs>
<marker id="fe-ah9" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<rect class="node node-ink" x="20" y="60" width="180" height="70" rx="12"/><text class="b on-ink" x="36" y="102">Wi-Fi driver</text>
<path class="edge" d="M200,95 L246,95" marker-end="url(#fe-ah9)"/>
<rect class="node" x="250" y="60" width="180" height="70" rx="12"/><text class="b" x="266" y="92">default loop</text><text class="sub" x="266" y="116">"got IP" event</text>
<path class="edge" d="M430,95 L476,95" marker-end="url(#fe-ah9)"/>
<rect class="node" x="480" y="60" width="190" height="70" rx="12"/><text class="mono" x="496" y="102">on_wifi_event()</text>
<path class="edge" d="M670,95 L716,95" marker-end="url(#fe-ah9)"/>
<rect class="node node-red" x="720" y="60" width="180" height="70" rx="12"/><text class="b" x="736" y="92">event group</text><text class="sub" x="736" y="116">GOT_IP_BIT = 1</text>
<path class="edge" d="M900,95 L946,95" marker-end="url(#fe-ah9)"/>
<rect class="node node-ink" x="950" y="60" width="180" height="70" rx="12"/><text class="mono on-ink" x="966" y="92">wifi_connect()</text><text class="sub on-ink" x="966" y="116">returns</text>
<text class="sub" x="250" y="166">the event: "it happened"</text>
<text class="sub" x="720" y="166">the bit: "it is true now"</text>
</svg>

1. The Wi-Fi driver posts `IP_EVENT_STA_GOT_IP` to the default loop.
2. The handler `on_wifi_event()` sets `GOT_IP_BIT` in an event group.
3. `wifi_connect()` waits for `GOT_IP_BIT` with `xEventGroupWaitBits()`. Then it returns to `app_main()`.

<!--
This is common/components/wifi_connect/wifi_connect.c, from the Wi-Fi workshop.
The event loop delivers the event to the handler. The event group keeps the state, so a task can wait for it, also if it starts to wait after the event.
-->

---

## Events

# Event group, event loop or queue?

| | Event group | Event loop | Queue |
|---|---|---|---|
| It carries | Bits: a state | Events with data | Items with data |
| Who gets it | All tasks that wait | All handlers of the event | One task for each item |
| Two fast events | Become one bit | Both arrive | Both arrive |
| Your code runs in | Your task | The loop task | Your task |
| From an ISR | Through `Tmr Svc` | `esp_event_isr_post()` | `xQueueSendFromISR()` |

<!--
Rule of thumb: a state that tasks wait for is an event group. A notice to many independent modules is an event loop. Data for one consumer is a queue.
-->
