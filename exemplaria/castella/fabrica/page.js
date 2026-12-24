{
const $ = i => document.getElementById(i), KEY = 'ruin-workbench-1';
const PLANS = ['any', 'ring', 'spur', 'crag', 'shore', 'watch', 'tower'], NAMES = { ring: 'Ring on a knoll', spur: 'Wall across a spur', crag: 'Tower on a crag', shore: 'Fort on the shore', watch: 'Lone watchtower', tower: 'Test piece' };
const START = { owner: 'any', yard: 100, season: 'summer', seed: 8, plan: 'spur', stone: 'granite', bands: 'brick', courses: 12, thick: 5, tower: 6, size: 34, water: 45, rob: 30, falls: 4, lean: 35, rubble: 55, growth: 65, age: 10 };
const FATE = [
  ['water', 'Weather', 0, 100, '%', 'Rain opens the wall tops first. Bare core goes faster than faced stone.'],
  ['rob', 'Stone robbing', 0, 100, '%', 'People take the cut stone from the ground up, corners first.'],
  ['falls', 'Great falls', 0, 8, '', 'Whole stretches come down where the wall is weakest.'],
  ['lean', 'Leaning', 0, 100, '%', 'A length of wall settles and tips as one piece.'],
  ['rubble', 'Rubble left', 0, 100, '%', 'How much of the fallen stone still lies there.'],
  ['growth', 'Overgrowth', 0, 100, '%', 'Moss, then turf and ferns, then climbers and brambles, then trees.']
];
const MADE = [
  ['courses', 'Wall height', 7, 20, ' ft', 'Towers stand six feet higher.', v => v * 2],
  ['thick', 'Wall thickness', 3, 8, ' ft', '', v => v * 2],
  ['tower', 'Tower width', 4, 9, ' ft', '', v => v * 4],
  ['size', 'Size of the site', 24, 52, ' ft across', '', v => Math.round(v * 4 / 10) * 10]
];
const BUSY = [['yard', 'How much was built inside', 0, 100, '%', '', 0]];
const WAYS = {
  'Left alone': { water: 50, rob: 0, falls: 4, lean: 35, rubble: 85, growth: 70 },
  'Quarried': { water: 25, rob: 95, falls: 4, lean: 15, rubble: 25, growth: 35 },
  'Blown up': { water: 20, rob: 10, falls: 8, lean: 85, rubble: 95, growth: 30 },
  'Tended': { water: 28, rob: 20, falls: 2, lean: 0, rubble: 5, growth: 0 }
};
let cfg = { ...START };
const good = o => { const c = { ...START }; for (const k in START) if (o && typeof o[k] === typeof START[k]) c[k] = o[k]; for (const [k, , a, b] of [...FATE, ...MADE, ...BUSY, ['age', '', 0, 16]]) c[k] = Math.min(b, Math.max(a, Math.round(c[k]) || 0)); if (!muri.STONES[c.stone]) c.stone = 'granite'; if (!['brick', 'slab', 'none'].includes(c.bands)) c.bands = 'brick'; if (!PLANS.includes(c.plan)) c.plan = 'ring'; if (!['any', 'lord', 'garrison', 'horse'].includes(c.owner)) c.owner = 'any'; if (!ruin.YEAR[c.season]) c.season = 'summer'; c.seed = Math.min(1e6, Math.max(0, Math.floor(c.seed) || 0)); return c; };
const hot = window.claude && window.claude.hot;
try { cfg = good(JSON.parse(localStorage.getItem(KEY))); } catch (e) { /* no memory here */ }
if (hot && hot.data) cfg = good(hot.data);
const keep = () => { try { localStorage.setItem(KEY, JSON.stringify(cfg)); } catch (e) { /* fine */ } if (hot && hot.snapshot) hot.snapshot(() => cfg); };

const slider = ([k, name, a, b, u, why]) => `<div class="s"><label for="${k}"><div>${name}<output id="${k}-o"></output></div></label><input type="range" id="${k}" min="${a}" max="${b}" step="1">${why ? `<small>${why}</small>` : ''}</div>`;
$('fate').innerHTML = FATE.map(slider).join(''); $('made').innerHTML = MADE.map(slider).join(''); $('busy').innerHTML = BUSY.map(slider).join('');
$('presets').innerHTML = Object.keys(WAYS).map(k => `<button data-way="${k}">${k}</button>`).join('');

let stage = $('stage'), gl;
try { gl = new THREE.WebGLRenderer({ antialias: true, alpha: true }); } catch (e) { $('wait').textContent = 'This browser cannot draw 3D, so the castle cannot be shown.'; throw e; }
gl.outputEncoding = THREE.sRGBEncoding; gl.toneMapping = THREE.ACESFilmicToneMapping; gl.toneMappingExposure = .92;
gl.shadowMap.enabled = true; gl.shadowMap.type = THREE.PCFSoftShadowMap; gl.setClearColor(0, 0);
gl.setPixelRatio(Math.min(2, devicePixelRatio || 1)); stage.prepend(gl.domElement);
const cam = new THREE.PerspectiveCamera(38, 1, 1, 900), orbit = new THREE.OrbitControls(cam, gl.domElement);
orbit.enableDamping = true; orbit.maxPolarAngle = 1.52; orbit.minDistance = 10; orbit.maxDistance = 260;
let one = null, tiles = null, dirty = true, playing = 0, framed = '';

const at3 = new THREE.Vector3();
function tag(w, h) { const el = $('tags').children; one.site.parts.forEach((o, i) => { if (!el[i]) return; at3.set(o.x, (o.eave && cfg.age < 5 ? o.eave + o.rise : one.site.ground.at(o.x, o.z) + 3) + 1, o.z).project(cam); el[i].style.transform = `translate(${(at3.x + 1) / 2 * w}px,${(1 - at3.y) / 2 * h}px) translate(-50%,-100%)`; }); }
function paint() {
  const w = stage.clientWidth, h = stage.clientHeight; if (!w || !h) return;
  const bar = $('time').offsetHeight;
  gl.setScissorTest(false); gl.clear();
  if (!tiles) { if (!one) return; cam.aspect = w / h; cam.setViewOffset(w, h, 0, bar / 2, w, h); cam.updateProjectionMatrix(); gl.setViewport(0, 0, w, h); gl.render(one.scene, cam); tag(w, h); return; }
  const cols = innerWidth <= 760 ? 3 : 4, rows = 12 / cols, H = h - bar, tw = w / cols, th = H / rows; gl.setScissorTest(true);
  const c = cam.clone(); c.clearViewOffset(); c.aspect = tw / th; c.updateProjectionMatrix();
  tiles.forEach((p, i) => { if (!p) return; const x = i % cols * tw, y = h - (Math.floor(i / cols) + 1) * th; gl.setViewport(x, y, tw, th); gl.setScissor(x, y, tw, th);
    const wide = a => Math.max(1, Math.min(2, 1.15 / a)), off = cam.position.clone().sub(orbit.target), len = off.length() / one.r / wide(w / H) * wide(tw / th), home = p.view(c); c.position.copy(home).add(off.normalize().multiplyScalar(len * p.r)); c.lookAt(home); gl.render(p.scene, c); });
}
function loop() { requestAnimationFrame(loop); if (orbit.update()) dirty = true; if (dirty) { dirty = false; paint(); } }
new ResizeObserver(() => { gl.setSize(stage.clientWidth, stage.clientHeight, false); dirty = true; }).observe(stage);
orbit.addEventListener('change', () => { dirty = true; });

function readout() {
  for (const [k, , , , u, , f] of [...FATE, ...MADE, ...BUSY]) { $(k).value = cfg[k]; $(k + '-o').textContent = (f ? f(cfg[k]) : cfg[k]) + u; }
  $('age').value = cfg.age; $('seed').value = cfg.seed; $('size').closest('.s').hidden = cfg.plan === 'watch' || cfg.plan === 'tower';
  stage.style.background = `linear-gradient(${ruin.YEAR[cfg.season].sky[0]},${ruin.YEAR[cfg.season].sky[1]} 72%,${ruin.YEAR[cfg.season].sky[2]})`;
  $('when').textContent = cfg.age === 0 ? 'Newly built' : cfg.age === 1 ? 'One generation after it was left' : cfg.age + ' generations after it was left';
  document.querySelectorAll('[data-k]').forEach(b => b.setAttribute('aria-pressed', cfg[b.dataset.k] === b.dataset.v));
  document.querySelectorAll('[data-way]').forEach(b => b.setAttribute('aria-pressed', Object.entries(WAYS[b.dataset.way]).every(([k, v]) => cfg[k] === v)));
  if (!one) return;
  const s = one.site, c = { stand: 0, fallen: 0, taken: 0 }; for (const w of s.works) { const x = muri.tally(w.states[cfg.age]); for (const k in c) c[k] += x[k]; }
  $('what').textContent = NAMES[s.kind];
  $('parts').innerHTML = (s.household ? `<li class="soft">${s.household}</li>` : '') + s.parts.map(o => `<li><b>${o.name}</b>${cfg.age < 5 ? 'It stands ' + o.why + '.' : 'What is left: ' + o.left + '.'}</li>`).join('');
  $('tags').innerHTML = named && !tiles ? s.parts.map(o => `<span>${o.name}</span>`).join('') : '';
  const  pc = v => Math.round(v / s.built * 100);
  const part = [['standing', pc(c.stand), '#cfc7cf'], ['fallen', pc(c.fallen), '#96796c'], ['carried off', pc(c.taken), '#d9e06b']];
  $('bar').innerHTML = part.map(p => `<i style="width:${p[1]}%;background:${p[2]}"></i>`).join('');
  $('tally').innerHTML = part.map(p => `<span><b>${p[1]}%</b>${p[0]}</span>`).join('');
  $('log').innerHTML = s.events.map(e => `<li class="${e.t > cfg.age ? 'later' : ''}"><b>${e.t}</b><span>${e.text}</span></li>`).join('') || '<li><b>0</b><span>Nothing has touched it.</span></li>';
}
const shape = () => cfg.plan + cfg.seed + cfg.size;
let todo = 0, tileTodo = 0;
function rebuild() {
  cancelAnimationFrame(todo);
  todo = requestAnimationFrame(() => {
    if (one) one.drop(); one = new ruin.Place(cfg, 2048); one.show(cfg.age);
    if (framed.replace(/in$/, '') !== shape()) { const into = framed.endsWith('in'); framed = shape() + (into ? 'in' : ''); cam.aspect = stage.clientWidth / Math.max(1, stage.clientHeight - $('time').offsetHeight); orbit.target.copy(into ? one.peek(cam) : one.view(cam)); orbit.update(); }
    $('wait').hidden = true; $('wait').style.display = 'none'; readout(); if (tiles) { clearTimeout(tileTodo); tileTodo = setTimeout(() => { if (tiles) twelve(true); }, 250); } dirty = true;
  });
}
let named = false, run = 0;
function twelve(on) {
  run++; if (tiles) tiles.forEach(p => p && p.drop()); tiles = null;
  $('twelve').setAttribute('aria-pressed', !!on); $('twelve').textContent = on ? 'Back to one' : 'Show me 12 seeds'; $('sheet').style.display = on ? 'grid' : 'none'; $('what').hidden = $('tags').hidden = !!on; $('sheet').style.bottom = $('time').offsetHeight + 'px'; dirty = true;
  if (!on) return;
  tiles = new Array(12).fill(null); const mine = run, first = cfg.seed;
  $('sheet').innerHTML = tiles.map((_, i) => `<button data-seed="${first + i}" aria-label="Open seed ${first + i}">${first + i}</button>`).join('');
  let i = 0; const step = () => { if (mine !== run) return; tiles[i] = new ruin.Place({ ...cfg, seed: first + i }, 1024); tiles[i].show(cfg.age); dirty = true; if (++i < 12) setTimeout(step, 0); }; step();
}
function age(t) { cfg.age = t; if (one) one.show(t); if (tiles) tiles.forEach(p => p && p.show(t)); readout(); keep(); dirty = true; }
function stop() { clearInterval(playing); playing = 0; $('play').textContent = 'Let time pass'; }
function set(o) { Object.assign(cfg, o); cfg = good(cfg); keep(); readout(); rebuild(); }

for (const [k] of [...FATE, ...MADE, ...BUSY]) $(k).addEventListener('input', e => { set({ [k]: +e.target.value }); });
$('age').addEventListener('input', e => { stop(); age(+e.target.value); });
$('play').addEventListener('click', () => { if (playing) return stop(); if (cfg.age >= 16) age(0); $('play').textContent = 'Pause'; playing = setInterval(() => { if (cfg.age >= 16) return stop(); age(cfg.age + 1); }, 650); });
$('next').addEventListener('click', () => set({ seed: cfg.seed + (tiles ? 12 : 1) }));
$('prev').addEventListener('click', () => set({ seed: Math.max(0, cfg.seed - (tiles ? 12 : 1)) }));
$('seed').addEventListener('change', e => set({ seed: +e.target.value || 0 }));
$('peek').addEventListener('click', () => { if (!one) return; if (tiles) twelve(false); orbit.target.copy(framed.endsWith('in') ? one.view(cam) : one.peek(cam)); framed = shape() + (framed.endsWith('in') ? '' : 'in'); $('peek').textContent = framed.endsWith('in') ? 'See the whole castle' : 'Look into the yard'; orbit.update(); dirty = true; });
$('names').addEventListener('click', () => { named = !named; $('names').setAttribute('aria-pressed', named); readout(); dirty = true; });
$('twelve').addEventListener('click', () => twelve(!tiles));
$('sheet').addEventListener('click', e => { const b = e.target.closest('button'); if (b) { twelve(false); set({ seed: +b.dataset.seed }); } });
document.addEventListener('click', e => { const b = e.target.closest('[data-k],[data-way]'); if (!b) return; if (b.dataset.way) set(WAYS[b.dataset.way]); else set({ [b.dataset.k]: b.dataset.v }); });
$('copy').addEventListener('click', async () => { const s = JSON.stringify(cfg); try { await navigator.clipboard.writeText(s); $('copy').textContent = 'Copied'; } catch (e) { $('copy').textContent = 'Select and copy: ' + s; $('copy').style.userSelect = 'text'; } setTimeout(() => { if ($('copy').textContent === 'Copied') $('copy').textContent = 'Copy settings'; }, 1600); });
$('reset').addEventListener('click', () => { stop(); twelve(false); framed = ''; set({ ...START }); });
readout(); rebuild(); loop();
}
