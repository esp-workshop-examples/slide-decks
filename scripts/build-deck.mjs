#!/usr/bin/env node
// Expand <!-- include: path --> lines in a presentation, then render it to PDF with Marp.
// <!-- download: path --> lines become links to the file on the GitHub Pages site. A folder becomes a zip.
import { readFileSync, writeFileSync, mkdirSync, mkdtempSync, statSync, rmSync, copyFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { dirname, basename, resolve, relative, join, sep } from 'node:path';
import { spawnSync } from 'node:child_process';
import { stageProject } from './stage-project.mjs';

const ROOT = resolve(dirname(new URL(import.meta.url).pathname), '..');
const OUT_DIR = join(ROOT, 'build');
const INCLUDE = /^<!--\s*include:\s*(\S+)\s*-->\s*$/;
const DOWNLOAD = /^<!--\s*download:\s*(\S+)\s*-->\s*$/;
const FRONT_MATTER = /^---\r?\n[\s\S]*?\r?\n---\r?\n/;
const LINK = /(\]\(|\b(?:src|href)=")([^)"\s]+)/g;
export const FILES_DIR = 'files';

const isDir = (p) => statSync(p).isDirectory();

// Copy a download to dest. A folder becomes a standalone zip, with the folder at its top level.
export function writeDownload(path, dest) {
  if (!isDir(path)) return copyFileSync(path, dest);
  const tmp = mkdtempSync(join(tmpdir(), 'workshop-zip-'));
  try {
    stageProject(path, join(tmp, basename(path)));
    rmSync(dest, { force: true });
    const r = spawnSync('zip', ['-r', '-X', '-q', dest, basename(path)], { cwd: tmp, stdio: 'inherit' });
    if (r.status !== 0) throw new Error(`zip failed for ${path}`);
  } finally {
    rmSync(tmp, { recursive: true, force: true });
  }
}

const isRelative = (p) => !/^([a-z][a-z0-9+.-]*:|\/|#)/i.test(p);

function pagesUrl(owner, repo) {
  owner = owner.toLowerCase();
  return repo.toLowerCase() === `${owner}.github.io` ? `https://${owner}.github.io` : `https://${owner}.github.io/${repo}`;
}

// The site URL: PAGES_URL, else from GITHUB_REPOSITORY (set in GitHub Actions), else from the origin remote.
export function siteUrl() {
  if (process.env.PAGES_URL) return process.env.PAGES_URL.replace(/\/+$/, '');
  const repo = process.env.GITHUB_REPOSITORY?.match(/^([^/]+)\/(.+)$/);
  if (repo) return pagesUrl(repo[1], repo[2]);
  const git = spawnSync('git', ['remote', 'get-url', 'origin'], { cwd: ROOT, encoding: 'utf8' });
  const m = git.stdout?.trim().match(/github\.com[:/]([^/]+)\/(.+?)(\.git)?$/);
  return m ? pagesUrl(m[1], m[2]) : null;
}

// Rewrite relative image and link paths so that they resolve from OUT_DIR.
function rebase(line, fromDir) {
  return line.replace(LINK, (m, lead, target) => {
    if (!isRelative(target)) return m;
    return lead + relative(OUT_DIR, resolve(fromDir, target)).split(sep).join('/');
  });
}

function expand(file, downloads, filesUrl, stack = []) {
  if (stack.includes(file)) throw new Error(`Include loop: ${[...stack, file].join(' -> ')}`);
  const dir = dirname(file);
  let text = readFileSync(file, 'utf8');
  if (stack.length) text = text.replace(FRONT_MATTER, '').trim();

  let fence = false;
  return text.split('\n').map((line) => {
    if (/^\s*(```|~~~)/.test(line)) fence = !fence;
    if (fence) return line;
    const inc = line.match(INCLUDE);
    if (inc) return expand(resolve(dir, inc[1]), downloads, filesUrl, [...stack, file]);
    const dl = line.match(DOWNLOAD);
    if (dl) {
      const path = resolve(dir, dl[1]);
      const fileName = isDir(path) ? `${basename(path)}.zip` : basename(path);
      if (downloads.has(fileName) && downloads.get(fileName) !== path) {
        throw new Error(`Two downloads have the name ${fileName}`);
      }
      downloads.set(fileName, path);
      const url = `${filesUrl}/${fileName}`;
      return `<a class="download" href="${url}">📎 ${fileName}</a>`;
    }
    return rebase(line, dir);
  }).join('\n');
}

const clean = (s) => s.replace(/<br\s*\/?>/gi, ' ').replace(/<[^>]+>/g, '').replace(/\*\*|__/g, '').replace(/\s+/g, ' ').trim();

// Read the outline of an expanded presentation: cover text, parts, and the slide of each download.
function outline(text) {
  const title = text.match(FRONT_MATTER)?.[0].match(/^title:\s*(.+)$/m)?.[1].trim();
  const lines = text.replace(FRONT_MATTER, '').split('\n');
  const parts = [];
  const loose = [];
  let slide = 1, fence = false, comment = false, divider = false, h2 = '', heading = '', subtitle = '';
  for (const line of lines) {
    if (/^\s*(```|~~~)/.test(line)) fence = !fence;
    if (fence) continue;
    if (comment) { comment = !line.includes('-->'); continue; }
    if (/^\s*<!--/.test(line)) {
      if (/_class:\s*divider/.test(line)) divider = true;
      comment = !line.includes('-->');
      continue;
    }
    if (/^---\s*$/.test(line)) { slide++; divider = false; h2 = heading = ''; continue; }
    if (line.startsWith('## ')) { h2 = clean(line.slice(3)); continue; }
    if (line.startsWith('# ')) {
      heading = clean(line.slice(2));
      const part = divider && h2.match(/^Part (\d+)(?:\s*·\s*(.+))?$/);
      if (part && Number(part[1]) !== parts.at(-1)?.n) {
        parts.push({ n: Number(part[1]), tag: part[2] ?? '', title: heading, slide, files: [] });
      }
      continue;
    }
    if (slide === 1 && heading && !subtitle && line.trim() && !/^[!<]/.test(line.trim())) subtitle = clean(line);
    const dl = line.match(/class="download" href="[^"]*?([^"/]+)"/);
    if (dl) (parts.at(-1)?.files ?? loose).push({ name: dl[1], slide, heading });
  }
  return { title, subtitle, slides: slide, parts, loose };
}

// Render one presentation. Returns the PDF path, the files that its slides link to, and its outline.
export function buildDeck(src) {
  const srcPath = resolve(src);
  const name = basename(srcPath, '.md');
  const mdOut = join(OUT_DIR, `${name}.md`);
  const pdfOut = join(dirname(srcPath), `${name}.pdf`);

  const site = siteUrl();
  if (!site) console.warn('No PAGES_URL and no GitHub origin remote: download links are relative.');
  const filesUrl = site ? `${site}/${FILES_DIR}` : FILES_DIR;

  const downloads = new Map();
  const text = expand(srcPath, downloads, filesUrl).replaceAll('{{FILES_URL}}', filesUrl);
  mkdirSync(OUT_DIR, { recursive: true });
  writeFileSync(mdOut, text);
  console.log(`Expanded ${relative(ROOT, srcPath)} => ${relative(ROOT, mdOut)}`);

  const r = spawnSync('npx', ['-y', '@marp-team/marp-cli@4.1.2', '--no-stdin', '--pdf', mdOut, '-o', pdfOut],
    { cwd: ROOT, stdio: 'inherit' });
  if (r.status !== 0) throw new Error(`Marp failed for ${relative(ROOT, srcPath)}`);
  return { pdf: pdfOut, downloads, outline: outline(text) };
}

if (process.argv[1] && resolve(process.argv[1]) === resolve(new URL(import.meta.url).pathname)) {
  if (!process.argv[2]) {
    console.error('Usage: node scripts/build-deck.mjs presentations/<deck>/<deck>.md');
    process.exit(1);
  }
  buildDeck(process.argv[2]);
}
