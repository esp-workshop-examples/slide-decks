---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: FreeRTOS primitives with ESP-IDF
footer: ESP-IDF Workshop · FreeRTOS primitives
---

<!-- _class: cover -->
<!-- _paginate: false -->
<!-- _footer: "" -->

![bg](../../common/images/cover-bg.jpg)

## Hands-on Workshop

# FreeRTOS primitives<br>with ESP-IDF

Tasks, queues, locks and events.<br>Eight common problems, and how to solve them.<br>A lab where you pick the tools.

<!--
This workshop follows "Getting Started with ESP-IDF". Students must know idf.py build flash monitor, and how to create a task.
Plan for about 100 minutes of slides and 45 minutes of lab.
-->

---

## Course Outline

# What you learn today

<div class="cards">
<div class="card"><span class="n">1</span><b>Tasks</b>States, two cores, stack size.</div>
<div class="card"><span class="n">2</span><b>Queues</b>Copy data between tasks and ISRs.</div>
<div class="card"><span class="n">3</span><b>Synchronization</b>Semaphores, mutexes, notifications, spinlocks.</div>
<div class="card"><span class="n">4</span><b>Events</b>Event groups and the ESP-IDF event loop.</div>
<div class="card"><span class="n">5</span><b>Scenarios</b>Eight problems, and the tools that solve them.</div>
<div class="card"><span class="n">6</span><b>Lab</b>Fix four bugs with the tools of your choice.</div>
</div>

<!--
Ask students to plug in the devkit before Part 6. The lab needs only the devkit: the RGB LED and the BOOT button.
-->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 1

# Tasks

States · two cores · stack size

---

<!-- include: ../../modules/freertos/tasks.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 2

# Queues

Copy · block · ISR · mailbox

---

<!-- include: ../../modules/freertos/queues.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 3

# Synchronization

Semaphores · mutexes · notifications · spinlocks

---

<!-- include: ../../modules/freertos/sync.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 4

# Events

Event groups · the ESP-IDF event loop

---

<!-- include: ../../modules/freertos/events.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 5

# Scenarios

Eight problems · the options · the verdict

---

<!-- include: ../../modules/freertos/scenarios.md -->

---

<!-- _class: divider -->
<!-- _paginate: false -->

## Part 6

# Lab

Four bugs · your choice of tools

---

<!-- include: ../../modules/freertos/lab.md -->

---

<!-- _class: cover -->
<!-- _paginate: false -->
<!-- _footer: "" -->

![bg](../../common/images/cover-bg.jpg)

# Q & A

Thank You
