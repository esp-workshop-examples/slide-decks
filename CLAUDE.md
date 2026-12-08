# Workshop slides

Marp decks for Espressif hands-on workshops. A presentation is a list of slide modules. All decks share one theme and one set of common images in `common/`.

## Layout

```
common/
  theme/espressif-workshop.css   shared Marp theme (colors, fonts, components)
  images/                        images that more than one deck uses (cover background)
  components/                    ESP-IDF components that starter projects share (status_led, wifi_connect)
modules/<module>/
  <section>.md                   one section of slides, previewable alone
  images/                        screenshots for this module only
  code/                          source files that students copy (starter and solution)
presentations/<deck>/
  <deck>.md                      cover, outline, part dividers, includes, challenge, Q&A
  <deck>.pdf                     rendered output (not committed)
scripts/build-deck.mjs           expands includes into build/<deck>.md, then renders the PDF
scripts/build-site.mjs           builds all decks into site/: PDFs, download files, index.html
scripts/site/                    style.css and site.js of the site index page (sidebar of workshops, one panel each)
presentations/order.txt          workshop order on the site index, one deck folder per line
scripts/stage-project.mjs        copies a project and the common components that it uses into one folder
.github/workflows/pages.yml      builds site/ and publishes it to GitHub Pages on each push to main
site/                            GitHub Pages output (not committed)
build/                           expanded presentations (not committed)
.marprc.yml                      Marp CLI config: theme set, HTML, local files
.vscode/settings.json            Marp for VS Code preview config
```

Modules:
- `idf-intro/`: what ESP-IDF is, and the code-to-LED flow.
- `eim/`: `eim` (why EIM, the Easy Installation steps) and `vscode-terminal` (the EIM terminal in VS Code).
- `blink/`: copy, configure, build and flash the Blink example.
- `rgb-queue/`: extra challenge. Three blink tasks send commands to a queue, and one LED task owns the LED. `code/rgb_queue_main.c` is the starter with `TODO 1` and `TODO 2`. `code/rgb_queue_solution.c` is the solution.
- `wifi/`: Wi-Fi and HTTP concepts, then one project with `TODO 1` scan, `TODO 2` connect and status LED, `TODO 3` HTTP GET. `code/wifi-starter/` is the starter project (zip). `code/wifi_solution.c` is the solution `main.c`. `http-server/` is the HTTP server and its projector page (Python standard library only).
- `mqtt/`: MQTT concepts, then one project with `TODO 1` hello, `TODO 2` LED color from the broker, `TODO 3` quiz buzzer. `code/mqtt-starter/` is the starter project (zip). `code/mqtt_solution.c` is the solution `main.c`. `mqtt-server/` is the broker and its projector page (`requirements.txt`).
- `idf-walkthrough/`: one file per section: `idf-folder`, `components`, `runtime`, `examples`, `project`, `dev-loop`.
- `freertos/`: one file per section: `tasks`, `queues`, `sync`, `events` (event groups and the event loop), `scenarios` (8 problems, each with a problem slide and an options slide), `lab`. `code/freertos-lab/` is the lab starter: `main.c` has `TODO 1` counter, `TODO 2` button, `TODO 3` sensor, `TODO 4` listeners. `main/lab.c` checks the result and logs `PASS` or `FAIL`. `code/freertos_lab_solution.c` is the solution `main.c`.

Presentations:
- `eim-idf-blink/`: Part 1 `eim/eim`, Part 2 `eim/vscode-terminal`, Part 3 the six `idf-walkthrough` sections (each with a `Part 3 · Section N of 6` divider), Part 4 `blink`, the challenges, Part 5 `rgb-queue`.
- `wifi-http-mqtt/`: Part 1 `wifi`, Part 2 `mqtt`.
- `freertos-primitives/`: Part 1 to Part 6: `tasks`, `queues`, `sync`, `events`, `scenarios`, `lab`.

`idf-intro/` is in no presentation now.

## Modules and presentations

A module holds content slides only. It has no cover, outline, part divider, part number, challenge or Q&A slide.
- Write the breadcrumb as `<Section> · Step 2 of 7`. Do not write `Part N`.
- Keep the front matter (below), so that the module previews alone. The build removes it.
- Do not put global directives (`<!-- footer: ... -->`) in a module. Use local `_` directives.

A presentation owns the cover, the outline, a `Part N` divider before each module, the challenge and Q&A.
Put each include on its own line, between slide separators:

```markdown
---

<!-- include: ../../modules/eim/eim.md -->

---
```

The include path is relative to the file that contains it. The build rebases relative image paths, so modules keep `images/x.png`.

To give students a file, put `<!-- download: code/<file> -->` on its own line, with a blank line before and after it. The build shows a link box with the file name at that position. The box links to `<site>/files/<file>`, and the Pages workflow publishes the file there. The path is relative to the file that contains it. Two downloads cannot have the same file name.

To give students a project, give a folder: `<!-- download: code/<folder> -->`. The build zips it as `<folder>.zip`, with the folder at the top level. The zip does not include `build/`, `managed_components/`, `sdkconfig` and `dependencies.lock`.

A starter project does not hold the common components. Name a common component in a `CMakeLists.txt` of the project (for example in `PRIV_REQUIRES`). The zip then has a copy in `<folder>/components/`, so that it builds alone.

To build a project, stage it first. Do not build in `modules/`:

```bash
node scripts/stage-project.mjs modules/wifi/code/wifi-starter /tmp/wifi-solution modules/wifi/code/wifi_solution.c
cd /tmp/wifi-solution && idf.py set-target esp32s3 build
```

The third argument is optional. It replaces `main/main.c`, for example with the solution.

## Starter projects and challenges

- A starter `main.c` has empty functions, the calls in `app_main()`, fixed values (topics, Kconfig names) and `TODO` comments. It has no solution code.
- A challenge slide says what to do, links to the documentation and an ESP-IDF example (`<strong>Read:</strong>`), and says when the step is done (`<strong>Done when:</strong>`). It shows no API calls and no code.
- Put the solution summary and the help for stuck students in the speaker notes. Put the full solution in `code/<name>_solution.c`.
- Link to the API reference and the guides with `/en/stable/esp32s3/`. Link to an example with the latest stable release tag, for example `/tree/v6.1.1/` (`gh api repos/espressif/esp-idf/releases/latest`). For `espressif/mqtt`, use its docs `/en/stable/` and its latest release tag.
- A Python server that needs packages has a `requirements.txt`. Put its HTML, CSS and JavaScript in `static/`, not in Python strings.

In slide text and code blocks, write `{{FILES_URL}}` for the files URL, for example `curl -o main/x.c {{FILES_URL}}/x.c`. The build replaces it.

The site URL comes from the `PAGES_URL` variable. Without it, the build makes the GitHub Pages URL from `GITHUB_REPOSITORY` (set in GitHub Actions), then from the `origin` remote. Without a GitHub remote, the links are relative and do not work in the PDF.

## Front matter

Use this front matter in modules and presentations:

```yaml
---
marp: true
theme: espressif-workshop
size: 16:9
paginate: true
html: true
title: <Deck title>
footer: ESP-IDF Workshop · <Short title>
---
```

Refer to common images with `../../common/images/<file>`.

Do not put a `style:` block in the front matter. Put shared styles in the theme. Use `<style scoped>` only for a fix on one slide, for example a smaller code font.

## Render

Run from the repository root, so that Marp reads `.marprc.yml`.

Render a presentation to `presentations/<deck>/<deck>.pdf`:

```bash
node scripts/build-deck.mjs presentations/<deck>/<deck>.md
```

Build the GitHub Pages site in `site/`, as the workflow does:

```bash
PAGES_URL=https://<owner>.github.io/<repo> node scripts/build-site.mjs
```

Render one module to check it:

```bash
npx -y @marp-team/marp-cli@4.1.2 --no-stdin --pdf modules/<module>/<section>.md -o /tmp/<section>.pdf
```

- Always pass `--no-stdin`. Without it, Marp waits for stdin in a non-interactive shell and never finishes.
- Use `-o <path>` to write the PDF to a different place.
- To check one slide, rasterize it: `pdftoppm -png -r 60 -f <n> -l <n> presentations/<deck>/<deck>.pdf /tmp/slide`.

## Theme components

| Element | Use |
|---|---|
| `<!-- _class: cover -->` + `![bg](../../common/images/cover-bg.jpg)` | First and last slide. Also set `_paginate: false` and `_footer: ""` |
| `<!-- _class: divider -->` | Section divider slide (gradient background). Set `_paginate: false` |
| `## ...` before `# ...` | `h2` is the red breadcrumb line, for example `EIM · Step 3 of 5`, or `Part 2` on a divider. `h1` is the slide title |
| `<div class="tip">` | Gray note box |
| `<div class="warn">` | Red warning box. Start with `<strong>` in the imperative |
| `<p class="muted">` | Small gray secondary text |
| `<div class="cards">` + `<div class="card">` | 3-column card grid. Add `<span class="n">1</span>` for a numbered circle |
| `<div class="flow">` | Horizontal process flow with `<span>→</span>` between steps |
| `<span class="os">WINDOWS · POWERSHELL</span>` | Label above a code block for one OS |
| `<!-- download: code/<file> -->` | Link box to the file on the GitHub Pages site. A folder becomes a zip. Only the presentation build makes it |
| `![bg right:55% contain](images/x.png)` | Screenshot on the right half, steps on the left. Keep the breadcrumb short, so that it fits on one line |

Colors are CSS variables on `:root` in the theme: `--red` (#E63432, Espressif red), `--ink`, `--body`, `--muted`, `--tint`, `--line`.

## Content rules

- Write slide text and speaker notes in ASD-STE100: active voice, one instruction per numbered step, short sentences.
- One step per slide. Number the steps in the breadcrumb (`Step 2 of 7`).
- Use placeholders for values that change per student: `<your-project-folder>`, `<port>`, `<version>`, `<path-to>`.
- Show commands for Windows (PowerShell) and macOS (Terminal) when they differ. Linux follows macOS.
- For install steps, send students to the official download page and the GUI. Do not give install commands.
- Put presenter detail and open items in speaker notes (`<!-- ... -->`). Mark open items with `TODO:`.
- Check facts with the Espressif documentation, not from memory. Note the source in the speaker notes when it is not obvious.
- Before you finish, render the deck and look at each changed slide for text that overflows into the footer.
