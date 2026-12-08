#!/usr/bin/env node
// Build every presentation into site/: the PDFs, the download files and an index page.
import { readdirSync, readFileSync, existsSync, mkdirSync, rmSync, copyFileSync, writeFileSync, statSync } from 'node:fs';
import { dirname, basename, extname, resolve, join } from 'node:path';
import { buildDeck, siteUrl, writeDownload, FILES_DIR } from './build-deck.mjs';

const ROOT = resolve(dirname(new URL(import.meta.url).pathname), '..');
const SITE = join(ROOT, 'site');
const ORDER_FILE = join(ROOT, 'presentations', 'order.txt');
const ORDER = existsSync(ORDER_FILE)
  ? readFileSync(ORDER_FILE, 'utf8').split('\n').map((l) => l.trim()).filter((l) => l && !l.startsWith('#'))
  : [];

const rank = (name) => (ORDER.includes(name) ? ORDER.indexOf(name) : ORDER.length);
const decks = readdirSync(join(ROOT, 'presentations'), { withFileTypes: true })
  .filter((d) => d.isDirectory() && existsSync(join(ROOT, 'presentations', d.name, `${d.name}.md`)))
  .map((d) => d.name)
  .sort((a, b) => rank(a) - rank(b) || a.localeCompare(b))
  .map((name) => join(ROOT, 'presentations', name, `${name}.md`));

rmSync(SITE, { recursive: true, force: true });
mkdirSync(join(SITE, FILES_DIR), { recursive: true });

const files = new Map();
const built = [];
for (const deck of decks) {
  const { pdf, downloads, outline } = buildDeck(deck);
  copyFileSync(pdf, join(SITE, basename(pdf)));
  built.push({ pdf: basename(pdf), ...outline });
  for (const [fileName, path] of downloads) {
    if (files.has(fileName) && files.get(fileName) !== path) throw new Error(`Two downloads have the name ${fileName}`);
    files.set(fileName, path);
  }
}
for (const [fileName, path] of files) writeDownload(path, join(SITE, FILES_DIR, fileName));
copyFileSync(join(ROOT, 'common/images/cover-bg.jpg'), join(SITE, 'cover-bg.jpg'));
for (const f of ['style.css', 'site.js']) copyFileSync(join(ROOT, 'scripts/site', f), join(SITE, f));

const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' })[c]);
const size = (path) => {
  const b = statSync(path).size;
  return b < 1024 * 1024 ? `${Math.max(1, Math.round(b / 1024))} KB` : `${(b / 1024 / 1024).toFixed(1)} MB`;
};
const kind = (name) => ({ '.zip': 'Project', '.c': 'Source', '.h': 'Header', '.py': 'Script' })[extname(name)] ?? extname(name).slice(1).toUpperCase();

const NEW_TAB = 'target="_blank" rel="noopener"';

const fileRow = (deck, f) => `
          <li class="file">
            <a class="file-name" href="${FILES_DIR}/${esc(f.name)}" download>${esc(f.name)}</a>
            <span class="file-meta"><span class="badge">${kind(f.name)}</span>${size(join(SITE, FILES_DIR, f.name))}</span>
            <a class="file-slide" href="${esc(deck.pdf)}#page=${f.slide}" ${NEW_TAB}>Slide ${f.slide} · ${esc(f.heading)}</a>
          </li>`;

const fileList = (deck, list) => (list.length ? `
        <ul class="files">${list.map((f) => fileRow(deck, f)).join('')}
        </ul>` : '');

const partRow = (deck, p) => `
      <li class="part${p.files.length ? ' has-files' : ''}">
        <a class="part-head" href="${esc(deck.pdf)}#page=${p.slide}" ${NEW_TAB}>
          <span class="part-n">${p.n}</span>
          <span class="part-title">${esc(p.title)}${p.tag ? ` <span class="tag">${esc(p.tag)}</span>` : ''}</span>
          <span class="part-slide">Slide ${p.slide}</span>
        </a>${fileList(deck, p.files)}
      </li>`;

const id = (deck) => basename(deck.pdf, '.pdf');
const fileCount = (deck) => deck.parts.reduce((n, p) => n + p.files.length, deck.loose.length);
const plural = (n, word) => `${n} ${word}${n === 1 ? '' : 's'}`;

const navItem = (deck, i) => `
    <a class="nav-item" href="#${esc(id(deck))}" data-deck="${esc(id(deck))}"${i ? '' : ' aria-current="page"'}>
      <span class="nav-n">${i + 1}</span>
      <span class="nav-text"><b>${esc(deck.title)}</b><small>${plural(deck.parts.length, 'part')} · ${plural(fileCount(deck), 'file')}</small></span>
    </a>`;

const deckPanel = (deck, i) => `
  <article class="deck" data-deck="${esc(id(deck))}"${i ? ' hidden' : ''}>
    <header class="deck-head">
      <p class="eyebrow">Workshop ${i + 1}</p>
      <h2>${esc(deck.title)}</h2>
      <p class="lead">${esc(deck.subtitle)}</p>
      <div class="actions">
        <a class="button" href="${esc(deck.pdf)}" ${NEW_TAB}>Open the slides</a>
        <span class="meta">PDF · ${deck.slides} slides · ${size(join(SITE, deck.pdf))}</span>
      </div>${fileList(deck, deck.loose)}
    </header>
    <section class="deck-body">
      <h3>Parts and files</h3>
      <ol class="parts">${deck.parts.map((p) => partRow(deck, p)).join('')}
      </ol>
    </section>
  </article>`;

writeFileSync(join(SITE, 'index.html'), `<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP-IDF Workshops</title>
<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=Noto+Sans+SC:wght@400;700&family=Roboto+Mono:wght@400;700&display=swap">
<link rel="stylesheet" href="style.css">
<script src="site.js" defer></script>
</head>
<body>
<header class="hero">
  <div class="hero-text">
    <p class="eyebrow">Espressif · Hands-on workshops</p>
    <h1>ESP-IDF Workshops</h1>
    <p>Select a workshop to get its slides and the files that you download during the session. Each file links to the slide that uses it.</p>
  </div>
</header>
<div class="layout">
  <nav class="sidebar" aria-label="Workshops">
    <p class="nav-label">Workshops</p>${built.map(navItem).join('')}
  </nav>
  <main class="panel">${built.map(deckPanel).join('\n')}
  </main>
</div>
<footer class="foot">Built ${new Date().toISOString().slice(0, 10)}</footer>
</body>
</html>
`);
writeFileSync(join(SITE, '.nojekyll'), '');
console.log(`Site in site/ for ${siteUrl() ?? 'a relative URL'}: ${built.length} PDFs, ${files.size} files`);
