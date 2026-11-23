---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Anatomy of a project
footer: ESP-IDF Workshop · Anatomy of a project
---

<style scoped>
pre { font-size: 19px; padding: 12px 18px; }
</style>

## Anatomy of a project

# The Blink project, after one build

```text
blink/
├── CMakeLists.txt              You    The project file
├── main/                       You    The "main" component
│   ├── CMakeLists.txt          You    Registers the source files
│   ├── blink_example_main.c    You    Your code
│   ├── Kconfig.projbuild       You    The "Example Configuration" menu
│   └── idf_component.yml       You    Registry dependencies
├── sdkconfig.defaults*         You    Your default options
├── sdkconfig                   Tool   All options. menuconfig writes it
├── dependencies.lock           Tool   Exact component versions
├── managed_components/         Tool   Downloaded components
└── build/                      Tool   All the build output
```

<p class="muted">Optional: a <code>components/</code> folder for your own components.</p>

<!--
Source: docs/en/api-guides/build-system.rst, "Example Project".
Commit to Git: everything marked "You", plus sdkconfig (optional) and dependencies.lock. Do not commit build/ or managed_components/.
-->

---

## Anatomy of a project

# The two `CMakeLists.txt` files

<span class="os">BLINK/CMAKELISTS.TXT · THE PROJECT</span>

```cmake
cmake_minimum_required(VERSION 3.22)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(blink)
```

<span class="os">BLINK/MAIN/CMAKELISTS.TXT · ONE COMPONENT</span>

```cmake
idf_component_register(SRCS "blink_example_main.c"
                       INCLUDE_DIRS ".")
```

<div class="tip">When you add a <code>.c</code> file, add it to <code>SRCS</code>. Add <code>REQUIRES</code> or <code>PRIV_REQUIRES</code> to use another component.</div>

<!--
The Blink project file also has idf_build_set_property(MINIMAL_BUILD ON). It builds only main and the components that main needs.
The order of the three project lines is fixed. project.cmake must come before project().
-->

---

## Anatomy of a project

# Where the build looks for components

If two components have the same name, the build uses the one higher in this list:

1. **Project components:** `<project>/components/` and `main/`
2. **Extra folders:** the folders in `EXTRA_COMPONENT_DIRS`
3. **Managed components:** `<project>/managed_components/`
4. **ESP-IDF components:** `IDF_PATH/components/`

<div class="tip">To change an ESP-IDF component, copy it to <code>&lt;project&gt;/components/</code> and edit the copy. Your ESP-IDF folder stays clean.</div>

<p class="muted">After you move a component, run <code>idf.py reconfigure</code> or delete the <code>build/</code> folder.</p>

<!--
Source: docs/en/api-guides/build-system.rst, "Multiple Components with the Same Name".
-->
