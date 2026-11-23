---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: Components and dependencies
footer: ESP-IDF Workshop · Components and dependencies
---

## Components and dependencies

# Components depend on other components

<svg class="diagram" width="1150" height="375" viewBox="0 0 1150 375">
<defs>
<marker id="ah" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head" d="M0,0 L10,5 L0,10 z"/></marker>
<marker id="ahr" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="7" markerHeight="7" orient="auto"><path class="head-red" d="M0,0 L10,5 L0,10 z"/></marker>
</defs>
<path class="edge edge-red" d="M250,160 C340,160 350,90 436,90" marker-end="url(#ahr)"/>
<text class="mono red" x="282" y="102">^3.0.0</text>
<path class="edge" d="M250,200 C340,200 350,270 436,270" marker-end="url(#ah)"/>
<text class="sub" x="290" y="262">automatic</text>
<path class="edge" d="M710,78 L856,52" marker-end="url(#ah)"/>
<path class="edge" d="M710,102 L856,148" marker-end="url(#ah)"/>
<path class="edge" d="M710,270 L856,270" marker-end="url(#ah)"/>
<rect class="node node-ink" x="20" y="143" width="230" height="74" rx="12"/>
<text class="b on-ink" x="40" y="176">main</text>
<text class="sub on-ink" x="40" y="200">your project</text>
<rect class="node node-red" x="440" y="53" width="270" height="74" rx="12"/>
<text class="b" x="460" y="86">espressif/led_strip</text>
<text class="sub" x="460" y="110">registry · needs idf &gt;=5.2</text>
<rect class="node" x="440" y="233" width="270" height="74" rx="12"/>
<text class="b" x="460" y="266">esp_driver_gpio</text>
<text class="sub" x="460" y="290">IDF_PATH/components</text>
<rect class="node" x="860" y="18" width="270" height="64" rx="12"/>
<text class="b" x="880" y="57">esp_driver_rmt</text>
<rect class="node" x="860" y="118" width="270" height="64" rx="12"/>
<text class="b" x="880" y="157">esp_driver_spi</text>
<rect class="node" x="860" y="238" width="270" height="64" rx="12"/>
<text class="b" x="880" y="277">esp_hal_gpio</text>
<line class="edge edge-red" x1="20" y1="338" x2="70" y2="338"/>
<text class="sub" x="80" y="343">idf_component.yml: name and version range</text>
<line class="edge" x1="470" y1="338" x2="520" y2="338"/>
<text class="sub" x="530" y="343">CMakeLists.txt REQUIRES: name only</text>
</svg>

<p class="muted">The Blink project. The build starts at <code>main</code> and follows each arrow. Blink sets <code>MINIMAL_BUILD</code>, so the firmware gets only the components that <code>main</code> reaches.</p>

<!--
Edges come from blink/main/idf_component.yml, the led_strip 3.1.1 CMakeLists.txt and idf_component.yml, and components/esp_driver_gpio/CMakeLists.txt.
"automatic": main requires all other components in the build, so main does not need REQUIRES (build-system.rst, "Main Component Requirements").
Each of these components also has its own requirements. The diagram stops at the second level.
-->

---

## Components and dependencies

# Two places to list a dependency

<div class="cards" style="grid-template-columns: 1fr 1fr;">
<div class="card"><b>CMakeLists.txt · <code>REQUIRES</code></b>
<pre><code>idf_component_register(
  SRCS "led_strip_api.c"
  INCLUDE_DIRS "include"
  REQUIRES esp_driver_rmt)</code></pre>
Finds a component <b style="display:inline;font-size:inherit">by name</b>, in the folders on disk. No version. No download.</div>
<div class="card"><b>idf_component.yml · <code>dependencies</code></b>
<pre><code>dependencies:
  espressif/led_strip: "^3.0.0"
  idf: "&gt;=5.2"</code></pre>
Finds a component <b style="display:inline;font-size:inherit">by namespace, name and version range</b> in the Component Registry. Downloads it to <code>managed_components/</code>.</div>
</div>

<p class="muted"><code>REQUIRES</code>: your public headers include its headers. <code>PRIV_REQUIRES</code>: only your <code>.c</code> files include its headers.</p>

<!--
A registry component needs both: idf_component.yml to download it, and REQUIRES in a non-main component to use its headers.
The "idf" entry is a version range for ESP-IDF itself. The Component Manager checks it against your installed version.
Source: build-system.rst, "Component Requirements", and tools/idf-component-manager.rst.
-->

---

## Components and dependencies

# One version for each component

Two components ask for `espressif/led_strip`. The project gets **one** copy.

<svg class="diagram" width="1150" height="250" viewBox="0 0 1150 250">
<rect class="band" x="515" y="8" width="220" height="200" rx="10"/>
<text class="sub" x="20" y="44">main</text>
<text class="mono" x="20" y="66">^3.0.0</text>
<rect class="bar" x="350" y="30" width="720" height="34" rx="17"/>
<text class="sub" x="20" y="124">my_display</text>
<text class="mono" x="20" y="146">~3.0.1</text>
<rect class="bar" x="520" y="110" width="210" height="34" rx="17"/>
<line class="axis" x1="180" y1="185" x2="1110" y2="185"/>
<circle cx="200" cy="185" r="6" class="head"/><text class="mono" x="168" y="220">2.5.5</text>
<circle cx="370" cy="185" r="6" class="head"/><text class="mono" x="338" y="220">3.0.0</text>
<circle cx="540" cy="185" r="6" class="head"/><text class="mono" x="508" y="220">3.0.1</text>
<circle cx="710" cy="185" r="11" class="head-red"/><text class="mono red" x="678" y="220">3.0.3</text>
<circle cx="880" cy="185" r="6" class="head"/><text class="mono" x="848" y="220">3.1.0</text>
<circle cx="1050" cy="185" r="6" class="head"/><text class="mono" x="1018" y="220">3.1.1</text>
<text class="sub" x="1000" y="245">newest in registry</text>
<text class="red" x="660" y="245">selected</text>
</svg>

1. The Component Manager reads all the `idf_component.yml` files.
2. It keeps the versions that **all** ranges allow: `3.0.1` and `3.0.3`.
3. It selects the **newest** of these: `3.0.3`. It writes the result to `dependencies.lock`.

<!--
my_display is an example component in <project>/components/. The versions on the axis are the real led_strip releases.
^3.0.0 allows >=3.0.0 and <4.0.0. ~3.0.1 allows >=3.0.1 and <3.1.0. Checked with idf_component_tools.semver.
The solver sorts the allowed versions newest first (idf-component-manager 2.5, version_solver/helper.py).
If no version fits all ranges, the build stops with a version solving error.
Later builds use dependencies.lock until an idf_component.yml changes. Run idf.py update-dependencies to solve again.
-->
