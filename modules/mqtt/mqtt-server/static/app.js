const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({'&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;'}[c]));
const post = (path) => fetch(path, {method: 'POST'});
const dot = (c) => `<span class="dot" style="background:${/^#[0-9a-f]{6}$/i.test(c || '') ? c : '#fff'}"></span>`;
document.getElementById('devices').addEventListener('click', (e) => {
  const button = e.target.closest('button[data-name]');
  if (button) post(`/color/${encodeURIComponent(button.dataset.name)}`);
});

new EventSource('/events').onmessage = (e) => {
  const s = JSON.parse(e.data);
  document.getElementById('broker').textContent = s.broker;
  document.getElementById('chat').innerHTML = s.chat.slice().reverse().map((m) =>
    `<div class="msg"><i>${m.time}</i> <b>${esc(m.name)}</b> ${esc(m.text)}</div>`).join('');
  const ids = Object.keys(s.devices).sort();
  document.getElementById('count').textContent = `(${ids.filter((id) => s.devices[id].online).length} online)`;
  document.getElementById('devices').innerHTML = ids.map((id) =>
    `<tr><td>${dot(s.devices[id].color)}</td><td class="${s.devices[id].online ? '' : 'off'}">${esc(id)}</td>`
    + `<td><button class="small" data-name="${esc(id)}" title="Send a random color to ${esc(id)}">🎲</button></td></tr>`).join('');
  document.getElementById('colors').innerHTML = `${dot(s.colors.current)} Random colors: ${s.colors.on ? 'ON' : 'OFF'}`;
  const b = s.quiz.buzzes;
  document.getElementById('quiz').innerHTML = (s.quiz.open ? '<p>Round open. Press <b>BOOT</b>!</p>' : '<p>Round closed.</p>')
    + (b.length ? `<div class="winner">🏆 ${esc(b[0].name)}</div>` : '')
    + b.slice(1).map((x, i) => `<div class="msg">${i + 2}. ${esc(x.name)} <i>+${x.ms - b[0].ms} ms</i></div>`).join('');
};
