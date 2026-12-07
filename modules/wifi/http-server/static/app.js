const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]));
let lastCalls = {};

async function refresh() {
  const state = await (await fetch('/api/visitors')).json();
  document.getElementById('url').textContent = state.url;
  const rows = Object.entries(state.visitors).sort((a, b) => b[1].number - a[1].number);
  document.getElementById('count').textContent = `(${rows.length})`;
  document.getElementById('visitors').innerHTML = rows.map(([name, v]) =>
    `<tr class="${lastCalls[name] === v.calls ? '' : 'new'}"><td>${v.number}</td><td>${esc(name)}</td>`
    + `<td>${v.calls}</td><td>${v.time}</td><td>${esc(v.ip)}</td></tr>`).join('');
  lastCalls = Object.fromEntries(rows.map(([name, v]) => [name, v.calls]));
}

refresh();
setInterval(() => refresh().catch(() => {}), 1000);
