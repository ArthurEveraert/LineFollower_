// Webpagina van de lijnvolger. Staat in een eigen .h-bestand, omdat PlatformIO
// de JavaScript-code in een .ino-bestand niet goed kan verwerken.
#ifndef WEBPAGE_H
#define WEBPAGE_H

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="nl">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Line follower</title>
<style>
  body { font-family: sans-serif; margin: 16px; background: #f4f4f4; color: #222; }
  h1 { font-size: 22px; margin: 0 0 12px; }
  h2 { font-size: 18px; margin: 0 0 8px; }
  .card { background: #fff; border-radius: 10px; padding: 14px; margin-bottom: 12px; box-shadow: 0 1px 3px rgba(0,0,0,.1); }
  label { display: flex; justify-content: space-between; font-size: 16px; margin-top: 10px; }
  input[type=range] { width: 100%; }
  .buttons { display: flex; gap: 10px; }
  button { flex: 1; font-size: 16px; padding: 12px; border: 0; border-radius: 8px; color: #fff; background: #345; cursor: pointer; }
  button:active { transform: scale(.98); }
  #toggle.run { background: #c0392b; }
  #toggle.stop { background: #2a9d4b; }
  #reset { background: #777; }
  .small { font-size: 14px; color: #555; }
  #calmsg { font-size: 15px; font-weight: bold; }
  #calmsg.ok { color: #2a9d4b; }
  #calmsg.warn { color: #c0392b; }
  .pill { display: inline-block; padding: 4px 10px; border-radius: 12px; font-size: 14px; color: #fff; background: #888; }
  .pill.run { background: #2a9d4b; }
  .pill.lost { background: #c0392b; }
  .sensors { display: flex; gap: 6px; margin-top: 8px; }
  .col { flex: 1; text-align: center; font-size: 12px; }
  .track { position: relative; height: 120px; background: #e6e6e6; border-radius: 6px; overflow: hidden; }
  .fill { position: absolute; left: 0; right: 0; bottom: 0; height: 0; background: #345; transition: height .15s; }
  .fill.on { background: #2a9d4b; }
  .thrline { position: absolute; left: 0; right: 0; height: 2px; background: #c0392b; }
  .num { margin-top: 4px; font-variant-numeric: tabular-nums; }
  .mrow { display: flex; align-items: center; gap: 8px; margin: 6px 0; font-size: 14px; }
  .mrow .lab { width: 70px; }
  .mtrack { position: relative; flex: 1; height: 18px; background: #e6e6e6; border-radius: 9px; overflow: hidden; }
  .mtrack::after { content: ''; position: absolute; left: 50%; top: 0; bottom: 0; width: 2px; background: #999; }
  .mfill { position: absolute; top: 0; bottom: 0; background: #345; }
  .mnum { width: 50px; text-align: right; font-variant-numeric: tabular-nums; }
  canvas { width: 100%; height: 150px; background: #fafafa; border-radius: 6px; display: block; }
  .legend { font-size: 13px; color: #555; margin: 4px 0 10px; }
  .dot { display: inline-block; width: 10px; height: 10px; border-radius: 50%; margin: 0 4px 0 10px; vertical-align: middle; }
</style>
</head>
<body>
<h1>Line follower</h1>

<div class="card">
  <div class="buttons">
    <button id="toggle" class="stop" onclick="toggle()">Start</button>
  </div>
  <p class="small">status: <span class="pill" id="pill">-</span> &nbsp; <span class="small">(spatiebalk = start/stop)</span></p>
</div>

<div class="card">
  <h2>Kalibratie</h2>
  <div class="buttons">
    <button onclick="calib('white')">Stap 1: wit</button>
    <button onclick="calib('black')">Stap 2: zwart</button>
  </div>
  <p id="calmsg">-</p>
</div>

<div class="card">
  <h2>Positie van de lijn</h2>
  <canvas id="chPos" width="600" height="150"></canvas>
  <p class="legend">
    <span class="dot" style="background:#345"></span>positie
    <span class="dot" style="background:#c0392b"></span>instelpunt
  </p>
  <p class="small">positie <b id="pos">-</b> &nbsp; instelpunt <b id="spnum">-</b> &nbsp; fout <b id="err">-</b> &nbsp; integraal <b id="int">-</b></p>
</div>

<div class="card">
  <h2>Sturing en motoren</h2>
  <canvas id="chCorr" width="600" height="150"></canvas>
  <p class="legend"><span class="dot" style="background:#2a9d4b"></span>correctie</p>
  <div class="mrow"><span class="lab">Links</span><span class="mtrack"><div class="mfill" id="mL"></div></span><span class="mnum" id="nL">0</span></div>
  <div class="mrow"><span class="lab">Rechts</span><span class="mtrack"><div class="mfill" id="mR"></div></span><span class="mnum" id="nR">0</span></div>
  <p class="small">correctie <b id="corr">-</b></p>
</div>

<div class="card">
  <h2>Sensoren</h2>
  <div class="sensors" id="sensors"></div>
  <p class="small">Rode streep = drempel. Groen = sensor ziet de lijn. Sensor 1 links, sensor 8 rechts.</p>
</div>

<div class="card">
  <h2>Instellingen</h2>
  <label>Instelpunt (positie) <span id="v_sp"></span></label>
  <input type="range" min="-7" max="7" step="0.1" id="sp" oninput="show('sp')" onchange="send('sp')">
  <p class="small">0 = midden tussen de sensoren. Negatief stuurt naar links, positief naar rechts.</p>
  <label>Basissnelheid <span id="v_base"></span></label>
  <input type="range" min="0" max="255" step="1" id="base" oninput="show('base')" onchange="send('base')">
  <label>Maximale snelheid <span id="v_max"></span></label>
  <input type="range" min="0" max="255" step="1" id="max" oninput="show('max')" onchange="send('max')">
  <label>Gevoeligheid lijn (drempel) <span id="v_thr"></span></label>
  <input type="range" min="0" max="1000" step="10" id="thr" oninput="show('thr')" onchange="send('thr')">
  <p class="small">Hoger = minder gevoelig. Een sensor telt als lijn vanaf deze waarde.</p>
  <label>Witreferentie <span id="v_woff"></span></label>
  <input type="range" min="-800" max="800" step="10" id="woff" oninput="show('woff')" onchange="send('woff')">
  <label>Zwartreferentie <span id="v_boff"></span></label>
  <input type="range" min="-800" max="800" step="10" id="boff" oninput="show('boff')" onchange="send('boff')">
  <p class="small">Witreferentie omhoog: wit blijft zekerder 0. Zwartreferentie omlaag: de lijn wordt makkelijker herkend.</p>
  <label>KP (sturen) <span id="v_kp"></span></label>
  <input type="range" min="0" max="40" step="0.5" id="kp" oninput="show('kp')" onchange="send('kp')">
  <label>KI (integraal) <span id="v_ki"></span></label>
  <input type="range" min="0" max="1" step="0.01" id="ki" oninput="show('ki')" onchange="send('ki')">
  <label>KD (demping) <span id="v_kd"></span></label>
  <input type="range" min="0" max="30" step="0.5" id="kd" oninput="show('kd')" onchange="send('kd')">
  <div class="buttons" style="margin-top:14px">
    <button id="reset" onclick="resetDefaults()">Terug naar standaard</button>
  </div>
  <p class="small">De kalibratie blijft bewaard bij een reset.</p>

  <h3>Motortest <span class="small">(robot moet stilstaan, 1,5 seconde)</span></h3>
  <label>Testsnelheid <span id="v_ts"></span></label>
  <input type="range" min="50" max="255" step="5" value="150" id="ts" oninput="show('ts')">
  <div class="buttons">
    <button onclick="motorTest('L','f')">Links vooruit</button>
    <button onclick="motorTest('L','b')">Links achteruit</button>
    <button onclick="motorTest('R','f')">Rechts vooruit</button>
    <button onclick="motorTest('R','b')">Rechts achteruit</button>
    <button onclick="motorTest('B','f')">Beide vooruit</button>
  </div>
</div>

<script>
const HIST = 150;
const hist = { pos: [], sp: [], corr: [] };
const keys = ['sp', 'base', 'max', 'thr', 'woff', 'boff', 'kp', 'ki', 'kd'];
const dec = { sp: 1, kp: 1, ki: 2, kd: 1 };
const timers = {};
let lastRunning = false;

function show(k) {
  const v = document.getElementById(k).value;
  document.getElementById('v_' + k).textContent = dec[k] !== undefined ? Number(v).toFixed(dec[k]) : v;
}
function send(k) {
  clearTimeout(timers[k]);
  timers[k] = setTimeout(() => fetch('/set?' + k + '=' + document.getElementById(k).value).catch(() => {}), 120);
}
function loadValues() {
  fetch('/values').then(r => r.json()).then(v => {
    keys.forEach(k => { document.getElementById(k).value = v[k]; show(k); });
  });
}
function toggle() {
  fetch(lastRunning ? '/stop' : '/start').then(r => r.text().then(t => { if (!r.ok) alert(t); }));
}
function calib(side) {
  fetch('/calib?side=' + side).then(r => r.text().then(t => alert(t)));
}
function motorTest(m, d) {
  const s = document.getElementById('ts').value;
  fetch('/motortest?m=' + m + '&d=' + d + '&s=' + s).then(r => r.text().then(t => { if (!r.ok) alert(t); }));
}
function resetDefaults() {
  if (!confirm('Instellingen terugzetten naar de standaardwaarden?')) return;
  fetch('/reset').then(r => r.text().then(t => { alert(t); loadValues(); }));
}

// Spatiebalk = start/stop (niet als je in een invoerveld zit)
document.addEventListener('keydown', e => {
  if (e.code === 'Space' && !['INPUT', 'TEXTAREA', 'BUTTON'].includes(e.target.tagName)) {
    e.preventDefault();
    toggle();
  }
});

// Sensorkolommen maken
let colHtml = '';
for (let i = 0; i < 8; i++) {
  colHtml += '<div class="col"><div class="track"><div class="fill" id="f' + i + '"></div>' +
             '<div class="thrline" id="t' + i + '"></div></div>' +
             '<div class="num" id="n' + i + '">-</div><div>' + (i + 1) + '</div></div>';
}
document.getElementById('sensors').innerHTML = colHtml;

function drawChart(id, series, yMin, yMax) {
  const c = document.getElementById(id);
  const ctx = c.getContext('2d');
  const w = c.width, h = c.height;
  ctx.clearRect(0, 0, w, h);
  ctx.strokeStyle = '#e5e5e5';
  ctx.lineWidth = 1;
  for (let g = 0; g <= 4; g++) {
    const y = h * g / 4;
    ctx.beginPath(); ctx.moveTo(0, y); ctx.lineTo(w, y); ctx.stroke();
  }
  // nul-lijn
  const y0 = h - (0 - yMin) / (yMax - yMin) * h;
  ctx.strokeStyle = '#bbb';
  ctx.beginPath(); ctx.moveTo(0, y0); ctx.lineTo(w, y0); ctx.stroke();

  series.forEach(s => {
    ctx.strokeStyle = s.color;
    ctx.lineWidth = s.width || 2;
    ctx.setLineDash(s.dash || []);
    ctx.beginPath();
    s.data.forEach((v, i) => {
      const x = i * (w / (HIST - 1));
      const y = h - (v - yMin) / (yMax - yMin) * h;
      if (i === 0) ctx.moveTo(x, y); else ctx.lineTo(x, y);
    });
    ctx.stroke();
  });
  ctx.setLineDash([]);
}

function setMotor(id, numId, speed) {
  const el = document.getElementById(id);
  const pct = Math.min(Math.abs(speed) / 255, 1) * 50;
  el.style.background = speed < 0 ? '#c0392b' : '#345';
  if (speed >= 0) { el.style.left = '50%'; el.style.right = 'auto'; }
  else { el.style.right = '50%'; el.style.left = 'auto'; }
  el.style.width = pct + '%';
  document.getElementById(numId).textContent = speed;
}

function update() {
  fetch('/status').then(r => r.json()).then(s => {
    lastRunning = s.running;
    const btn = document.getElementById('toggle');
    btn.textContent = s.running ? 'Stop' : 'Start';
    btn.className = s.running ? 'run' : 'stop';

    const pill = document.getElementById('pill');
    if (s.running) { pill.textContent = s.seen ? 'rijdt' : 'rijdt, lijn kwijt'; pill.className = 'pill ' + (s.seen ? 'run' : 'lost'); }
    else { pill.textContent = 'gestopt'; pill.className = 'pill'; }

    const msg = document.getElementById('calmsg');
    msg.textContent = s.calMsg;
    msg.className = s.calOk ? 'ok' : 'warn';

    for (let i = 0; i < 8; i++) {
      const f = document.getElementById('f' + i);
      f.style.height = (s.norm[i] / 10) + '%';
      f.className = 'fill' + (s.line[i] ? ' on' : '');
      document.getElementById('t' + i).style.bottom = (s.thr / 10) + '%';
      document.getElementById('n' + i).textContent = s.norm[i];
    }

    setMotor('mL', 'nL', s.left);
    setMotor('mR', 'nR', s.right);

    document.getElementById('pos').textContent = s.pos.toFixed(2);
    document.getElementById('spnum').textContent = s.sp.toFixed(1);
    document.getElementById('err').textContent = s.error.toFixed(2);
    document.getElementById('int').textContent = s.integral.toFixed(1);
    document.getElementById('corr').textContent = s.correction.toFixed(1);

    hist.pos.push(s.pos); hist.sp.push(s.sp); hist.corr.push(s.correction);
    ['pos', 'sp', 'corr'].forEach(k => { if (hist[k].length > HIST) hist[k].shift(); });
    drawChart('chPos', [
      { data: hist.pos, color: '#345', width: 2 },
      { data: hist.sp, color: '#c0392b', width: 2, dash: [6, 4] }
    ], -8, 8);
    drawChart('chCorr', [
      { data: hist.corr, color: '#2a9d4b', width: 2 }
    ], -255, 255);
  }).catch(() => {});
}

loadValues();
setInterval(update, 200);
</script>
</body>
</html>
)rawliteral";

#endif
