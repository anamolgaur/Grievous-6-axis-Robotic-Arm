#!/usr/bin/env python3
"""Turn a new export of the 3D arm into the simulator page of the website.

Usage:  python3 tools/sync_simulator.py [path/to/new/index.html]

With no path it rebuilds from simulator/original.html. With a path it first
copies that file there, so the repository always holds the untouched original.
Every change made for the website is listed below. If one of them no longer
matches the original, the script stops and says which one.
"""
import pathlib, shutil, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
ORIGINAL = ROOT / "simulator/original.html"
PAGE = ROOT / "website/simulator/index.html"

if len(sys.argv) > 1:
    shutil.copyfile(sys.argv[1], ORIGINAL)
page = ORIGINAL.read_text(encoding="utf-8")


def swap(old, new, count=1):
    global page
    found = page.count(old)
    if found != count:
        sys.exit(f"Expected {count} but found {found} of: {old[:90]}")
    page = page.replace(old, new)


def swap_between(start, end, new):
    global page
    a = page.index(start)
    b = page.index(end, a) + len(end)
    page = page[:a] + new + page[b:]


# 1. Everything loads from this website, not from other servers.
swap("https://cdn.jsdelivr.net/npm/three@0.128.0/build/three.min.js", "/simulator/vendor/three.min.js")
swap("https://cdn.jsdelivr.net/npm/three@0.128.0/examples/js/controls/OrbitControls.js", "/simulator/vendor/OrbitControls.js")
swap_between('<link rel="stylesheet" href="https://fonts.googleapis.com', ">", '<link rel="stylesheet" href="/assets/fonts/fonts.css">\n<link rel="icon" href="/assets/favicon.svg" type="image/svg+xml">')

# Vercel Web Analytics: counts visits. The script only exists on the live site.
swap("<title>Six-axis arm in 3D</title>", """<script>window.va=window.va||function(){(window.vaq=window.vaq||[]).push(arguments)}</script>
<script defer src="/_vercel/insights/script.js"></script>
<title>Six-axis arm in 3D</title>""")

# 2. Name and page details.
swap("<title>Six-axis arm in 3D</title>", "<title>Grievous simulator</title>")
swap_between('<meta name="claude:search"', ">", '<meta name="description" content="Move every joint of Grievous, an open-source six-axis robot arm, in your browser. Pull it apart, hang a weight on it and see how hard each motor works.">')
swap("<h1>Six-axis arm in 3D</h1>", "<h1>Grievous simulator</h1>")
swap("'Six-axis arm')", "'Grievous')", page.count("'Six-axis arm')"))
swap("'Six-axis arm'", "'Grievous'", page.count("'Six-axis arm'"))
# the logo in the title bar goes back to the website
swap('<div id="title"><svg', '<div id="title"><a href="/" id="home" title="Back to the website" aria-label="Back to the Grievous website"><svg')
swap('</svg><nav id="menus"', '</svg><span>Website</span></a><nav id="menus"')
swap("</style>", "#home{display:flex;align-items:center;gap:6px;color:inherit;text-decoration:none;padding:3px 8px 3px 2px;border-radius:3px}#home:hover{background:var(--hover)}\n"
     # used when the page is shown inside another page: only the arm, on a clear background
     ".embed,.embed body{background:none}.embed main{display:block;height:100dvh}.embed #top,.embed #left,.embed #task,.embed #foot,.embed #hud,.embed #triad,.embed #vname,.embed #tags,.embed #ctx,.embed #cut{display:none!important}.embed #stage{height:100dvh!important;min-height:0!important;background:none}\n</style>")

swap_between('aria-label="Back to the Grievous website"><svg', "</svg>", 'aria-label="Back to the Grievous website"><img src="/assets/favicon.svg" width="24" height="24" alt="">')

# 3. Wording that only made sense for the first builder.
swap("drawn from your own board", "drawn from the board used in this build")
swap("The printed parts are my own design", "The printed parts are this project's own design")
swap("each?inr(each):'Yours'", "each?inr(each):'Not priced'")
swap("each?inr(n*each):'0'", "each?inr(n*each):''")
swap("'','','You already have these'", "'','','Not in the total. A 30-pin ESP32 DevKit'")
swap("'A pack of 40. The arm uses 15, so use the ones from your robot car if you can spare them'", "'A pack of 40. The arm uses 15'")
swap("'My price estimate'", "'Price is an estimate'", page.count("'My price estimate'"))
swap("My price estimate.", "Price is an estimate.", page.count("My price estimate."))
swap("grip limit are my estimates", "grip limit are estimates")
swap("I found no maker’s drawing for", "No maker’s drawing was found for")
swap("This browser won't let the page read a controller here. Try the simulator on the Grievous website.", "This browser doesn't support game controllers. Try Chrome or Edge.")

swap('<span id="bomT"></span>', '<span id="bomT"></span><a href="https://github.com/anamolgaur/Grievous-6-axis-Robotic-Arm/blob/main/PARTS.md" target="_blank" rel="noopener">Open on GitHub</a>')

# 4. /simulator/#parts opens the parts list, and ?embed shows the arm, for the home page.
swap("const start=d=>{(d.v||[])", """if(new URLSearchParams(location.search).has('embed')){const q=new URLSearchParams(location.search);
  document.documentElement.classList.add('embed');$('stage').classList.remove('dark');
  Object.assign(showing,{Ruler:false,Dials:false,Grid:false});gridOn();backdrop='light';theme();
  if(q.has('only'))parts.forEach(p=>{if(p.section===S6||p.trunk||p.kind==='cable')hideP(p,true)});
  if(PRINT[q.get('colour')])printCol=q.get('colour');if(STYLES[q.get('style')])style=q.get('style');paint();
  if(!q.has('apart'))parts.forEach(p=>{if(p.name==='Table clamps')hideP(p,true)});
  orbit.enabled=false;canvas.style.pointerEvents='none';                // the camera stays put, and the page still scrolls over it
  const near=()=>{const [x,y,z,d]=(q.get('view')||'.42,.24,.84,900').split(',').map(Number),[tx,ty,tz]=(q.get('at')||'40,205,0').split(',').map(Number);orbit.target.set(tx,ty,tz);cam.position.copy(V(x,y,z).normalize().multiplyScalar(d*Math.max(1,(+q.get('fit')||1)/cam.aspect)).add(orbit.target));size.done=1;dirty=true};
  if(POSES[q.get('pose')])J.forEach((j,i)=>j.v=j.x=POSES[q.get('pose')][i]);if(q.has('apart'))setE(+q.get('apart'));pose();size();near();
  let turning=q.has('spin')&&!matchMedia('(prefers-reduced-motion:reduce)').matches,angle=0,before=0;
  addEventListener('resize',()=>{near();const d=cam.position.clone().sub(orbit.target).applyAxisAngle(V(0,1,0),angle);cam.position.copy(orbit.target).add(d)});
  if(turning){const spin=t=>{requestAnimationFrame(spin);const a=turning?Math.min(.05,(t-before)/1000)*2*PI/+q.get('spin'):0;before=t;if(!a)return;angle+=a;cam.position.sub(orbit.target).applyAxisAngle(V(0,1,0),a).add(orbit.target);dirty=true};requestAnimationFrame(spin)}
  // the home page sends {pose:'Reach out'} or {turning:false}, and hears 'arm ready'
  addEventListener('message',ev=>{if(ev.source!==parent)return;const d=ev.data||{};if(typeof d.pose==='string'&&POSES[d.pose])poseTo(d.pose);if(typeof d.turning==='boolean'&&q.has('spin'))turning=d.turning&&!matchMedia('(prefers-reduced-motion:reduce)').matches});
  setTimeout(()=>parent.postMessage('arm ready','*'),400);
  window.grievous={pose:poseTo,colour:n=>{printCol=n;paint()},joint:(i,v)=>{J[i].to=v}}}
if(location.hash==='#parts')setTimeout(()=>sheet('bom'));
const start=d=>{(d.v||[])""")

PAGE.parent.mkdir(parents=True, exist_ok=True)
PAGE.write_text(page, encoding="utf-8")
print(f"Wrote {PAGE.relative_to(ROOT)} ({len(page) // 1024} KB)")
