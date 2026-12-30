// The two films on the home page, and the timeline from /data/timeline.json.
{
  const still = matchMedia('(prefers-reduced-motion:reduce)').matches;
  // Fetches a film and swaps it in for the picture underneath once it can play.
  const film = box => {
    const v = box.querySelector('video');
    v.addEventListener('playing', () => box.classList.add('live'));
    v.addEventListener('seeked', () => box.classList.add('live'));
    // The whole file is fetched first, so jumping between poses never waits for the network.
    let got = null;
    const load = () => got ??= fetch(v.dataset.src).then(r => r.ok ? r.blob() : Promise.reject()).then(b => { v.src = URL.createObjectURL(b); }, () => { v.src = v.dataset.src; });
    return { v, load, play: () => load().then(() => v.play()).catch(() => {}) };
  };
  // Each film plays only while it is on screen.
  const onScreen = (f, wanted) => new IntersectionObserver(([x]) => {
    if (still) return;
    if (x.isIntersecting && wanted()) f.play(); else if (!x.isIntersecting) f.v.pause();
  }, { rootMargin: '150px' }).observe(f.v);

  // hero.mp4 goes Ready, pose, Ready for each pose in turn, 2.9 seconds each: 0.9 to move, 0.8 to hold, 0.9 to return.
  const SEG = 2.9, UP = 1.2, HOME = 2.65;
  const arm = film(document.getElementById('arm')), v = arm.v, buttons = [...document.querySelectorAll('.poses button')];
  let goal = null, wait = 0;                                   // goal: the chosen pose, or null while the film just plays
  const mark = n => buttons.forEach((b, i) => b.setAttribute('aria-pressed', i === n));
  const step = () => {
    cancelAnimationFrame(wait);
    const seg = Math.floor(v.currentTime / SEG) % 4, t = v.currentTime % SEG;
    if (goal === null) mark(t > .45 && t < 2.2 ? seg + 1 : 0);
    else if (goal === 0 ? t >= HOME || t < .06 : seg + 1 === goal && t >= UP - .1 && t < 1.6) return v.pause();
    else if (goal && (t >= HOME || (t < .06 && seg + 1 !== goal))) v.currentTime = (goal - 1) * SEG + .07;
    if (!v.paused) wait = requestAnimationFrame(step);
  };
  v.addEventListener('play', step);
  onScreen(arm, () => goal === null);
  buttons.forEach((b, i) => b.onclick = () => {
    goal = i; mark(i);
    if (still) { arm.load().then(() => { v.currentTime = i ? (i - 1) * SEG + UP : 0; }); return; }
    v.defaultPlaybackRate = v.playbackRate = 1.5; arm.play();
  });

  onScreen(film(document.getElementById('apart')), () => true);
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
