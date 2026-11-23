# ESP-IDF workshop slides

Slides for Espressif hands-on workshops, written in [Marp](https://marp.app/) Markdown.

The slides and the files for the students are on the GitHub Pages site:
https://esp-workshop-examples.github.io/slide-decks/

## Layout

| Folder | Contents |
|---|---|
| `modules/` | Slide modules. Each module is one topic. |
| `presentations/` | Decks. A deck has a cover, part dividers, and includes of modules |
| `common/` | The shared Marp theme and the shared images |
| `scripts/` | The build scripts |

## Build

You need [Node.js](https://nodejs.org/) 20 or later and Google Chrome.
Run the commands from the repository root.

Build one deck to `presentations/<deck>/<deck>.pdf`:

```bash
node scripts/build-deck.mjs presentations/eim-idf-blink/eim-idf-blink.md
```

Build the full site to `site/`:

```bash
node scripts/build-site.mjs
```

To see one module while you write it, open it in VS Code with the [Marp for VS Code](https://marketplace.visualstudio.com/items?itemName=marp-team.marp-vscode) extension.

## Publish

Each push to `main` starts the workflow in `.github/workflows/pages.yml`.
The workflow builds all decks and publishes them to GitHub Pages.

## Write slides

See [CLAUDE.md](CLAUDE.md) for the slide rules, the theme components, and how to give files to students.
