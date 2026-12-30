// The live arms on the home page, and the timeline from /data/timeline.json.
{
  // Loads the simulator in its "embed" form and swaps it in for the still picture.
  const live = (box, title) => new Promise(done => {
    const f = document.createElement('iframe');
    f.title = title;
    f.tabIndex = -1;
    f.src = box.dataset.src;
    addEventListener('message', e => {
      if (e.source !== f.contentWindow || e.data !== 'arm ready') return;    // no WebGL: the picture stays
      setTimeout(() => { box.classList.add('live'); done(m => f.contentWindow.postMessage(m, '*')); }, 300);
    });
    box.append(f);
  });
  const arm = document.getElementById('arm'), poses = document.querySelectorAll('.poses button');
  let ready = null;
  const wake = () => ready ??= live(arm, 'Live 3D model of the arm');
  poses.forEach(b => b.onclick = async () => {
    poses.forEach(x => x.setAttribute('aria-pressed', x === b));
    (await wake())({ pose: b.textContent });
  });
  // Phones only load this one when a pose is tapped.
  if (matchMedia('(min-width:901px) and (pointer:fine)').matches) addEventListener('load', wake);

  // The pulled-apart arm loads when it comes near the screen, and turns only while it is visible.
  const apart = document.getElementById('apart');
  let turn = null, seen = false;
  const watch = new IntersectionObserver(([x]) => {
    seen = x.isIntersecting;
    if (seen && !turn) (turn = live(apart, 'The arm pulled apart, slowly turning')).then(send => send({ turning: seen }));
    else turn?.then(send => send({ turning: seen }));
  }, { rootMargin: '200px' });
  watch.observe(apart);
}
{
  const list = document.getElementById('steps'), when = d => new Date(d + 'T00:00').toLocaleDateString('en-GB', { day: 'numeric', month: 'short', year: 'numeric' });
  const make = (tag, cls, text) => { const n = document.createElement(tag); if (cls) n.className = cls; if (text) n.textContent = text; return n; };
  fetch('/data/timeline.json').then(r => r.json()).then(({ steps, status, updated }) => {
    document.getElementById('status').textContent = status;
    document.getElementById('updated').textContent = 'Last updated ' + when(updated) + '.';
    let last = '';
    list.replaceChildren(...steps.map(s => {
      const li = make('li', s.state), text = make('div', 'text');
      const label = s.date ? when(s.date) : s.state === 'now' ? 'Working on it' : 'Next';
      text.append(make('h3', '', s.title), make('p', '', s.text));
      li.append(make('span', 'when', label === last ? '' : label), make('span', 'dot'), text);
      last = label;
      return li;
    }));
  }).catch(() => { list.innerHTML = '<li><span></span><span></span><p>The timeline could not load. Reload the page to try again.</p></li>'; });
}
