#!/usr/bin/env node
// Build every presentation into site/: the PDFs, the download files and an index page.
import { readdirSync, existsSync, mkdirSync, rmSync, copyFileSync, writeFileSync } from 'node:fs';
import { dirname, basename, resolve, join } from 'node:path';
import { buildDeck, siteUrl, writeDownload, FILES_DIR } from './build-deck.mjs';

const ROOT = resolve(dirname(new URL(import.meta.url).pathname), '..');
const SITE = join(ROOT, 'site');

const decks = readdirSync(join(ROOT, 'presentations'), { withFileTypes: true })
  .filter((d) => d.isDirectory() && existsSync(join(ROOT, 'presentations', d.name, `${d.name}.md`)))
  .map((d) => join(ROOT, 'presentations', d.name, `${d.name}.md`));

rmSync(SITE, { recursive: true, force: true });
mkdirSync(join(SITE, FILES_DIR), { recursive: true });

const files = new Map();
const pdfs = [];
for (const deck of decks) {
  const { pdf, downloads } = buildDeck(deck);
  copyFileSync(pdf, join(SITE, basename(pdf)));
  pdfs.push(basename(pdf));
  for (const [fileName, path] of downloads) {
    if (files.has(fileName) && files.get(fileName) !== path) throw new Error(`Two downloads have the name ${fileName}`);
    files.set(fileName, path);
  }
}
for (const [fileName, path] of files) writeDownload(path, join(SITE, FILES_DIR, fileName));

const list = (items, dir = '') => items.map((n) => `<li><a href="${dir}${n}">${n}</a></li>`).join('\n');
writeFileSync(join(SITE, 'index.html'), `<!DOCTYPE html>
<html lang="en">
<head><meta charset="utf-8"><title>ESP-IDF Workshop</title></head>
<body style="font-family: sans-serif; max-width: 40em; margin: 2em auto;">
<h1>ESP-IDF Workshop</h1>
<h2>Slides</h2>
<ul>
${list(pdfs)}
</ul>
<h2>Files</h2>
<ul>
${list([...files.keys()], `${FILES_DIR}/`)}
</ul>
</body>
</html>
`);
writeFileSync(join(SITE, '.nojekyll'), '');
console.log(`Site in site/ for ${siteUrl() ?? 'a relative URL'}: ${pdfs.length} PDFs, ${files.size} files`);
