#!/usr/bin/env node
// Copy an ESP-IDF project and the common components that it uses into one standalone folder.
import { cpSync, copyFileSync, readdirSync, readFileSync, rmSync, statSync } from 'node:fs';
import { basename, dirname, join, resolve } from 'node:path';

const ROOT = resolve(dirname(new URL(import.meta.url).pathname), '..');
const COMMON = join(ROOT, 'common', 'components');
const SKIP = new Set(['build', 'managed_components', 'sdkconfig', 'sdkconfig.old', 'dependencies.lock', '.DS_Store', '__pycache__']);
const keep = (p) => !SKIP.has(basename(p));

function cmakeText(dir) {
  return readdirSync(dir, { withFileTypes: true }).filter((e) => keep(e.name)).map((e) => {
    const p = join(dir, e.name);
    if (e.isDirectory()) return cmakeText(p);
    return e.name === 'CMakeLists.txt' ? readFileSync(p, 'utf8') : '';
  }).join('\n');
}

// A common component is used when a CMakeLists.txt of the project, or of a used component, names it.
function usedComponents(dir, found = new Set()) {
  const text = cmakeText(dir);
  for (const name of readdirSync(COMMON)) {
    if (found.has(name) || !statSync(join(COMMON, name)).isDirectory()) continue;
    if (new RegExp(`\\b${name}\\b`).test(text)) {
      found.add(name);
      usedComponents(join(COMMON, name), found);
    }
  }
  return found;
}

// Make dest a standalone copy of src, with the used common components in dest/components/.
export function stageProject(src, dest, mainFile) {
  rmSync(dest, { recursive: true, force: true });
  cpSync(src, dest, { recursive: true, filter: keep });
  for (const name of usedComponents(src)) {
    cpSync(join(COMMON, name), join(dest, 'components', name), { recursive: true, filter: keep });
  }
  if (mainFile) copyFileSync(mainFile, join(dest, 'main', 'main.c'));
  return dest;
}

if (process.argv[1] && resolve(process.argv[1]) === resolve(new URL(import.meta.url).pathname)) {
  const [src, dest, mainFile] = process.argv.slice(2);
  if (!src || !dest) {
    console.error('Usage: node scripts/stage-project.mjs <project> <dest> [<file to use as main/main.c>]');
    process.exit(1);
  }
  stageProject(resolve(src), resolve(dest), mainFile && resolve(mainFile));
  console.log(`Staged ${src} => ${dest}`);
}
