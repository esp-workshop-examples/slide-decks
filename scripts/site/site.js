// Show the workshop that the URL hash names, else the first one.
const panels = [...document.querySelectorAll('.deck')];
const links = [...document.querySelectorAll('.nav-item')];

function show() {
  const want = decodeURIComponent(location.hash.slice(1));
  const id = panels.some((p) => p.dataset.deck === want) ? want : panels[0]?.dataset.deck;
  for (const p of panels) p.hidden = p.dataset.deck !== id;
  for (const a of links) {
    if (a.dataset.deck === id) a.setAttribute('aria-current', 'page');
    else a.removeAttribute('aria-current');
  }
}

addEventListener('hashchange', show);
show();
