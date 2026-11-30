#pragma once
#include <pgmspace.h>

// Página servida pelo ESP32 em "/".
// Marcadores substituídos em handleRoot(): {{NOME_MODO}}, {{CLASSE_MANUAL}},
// {{CLASSE_ALTO}}, {{CLASSE_MEDIO}} e {{CLASSE_SERVO}}.
const char PAGINA_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="pt-BR">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#0a0e16">
<title>Nivela · Controle do Projetor</title>
<style>
:root{
  --bg:#0a0e16;
  --card:rgba(22,29,44,.72);
  --card-solid:#151c2b;
  --field:#0e1420;
  --line:rgba(148,163,184,.12);
  --line-strong:rgba(148,163,184,.22);
  --text:#e8edf7;
  --muted:#8391ab;
  --dim:#56627a;
  --accent:#3b82f6;
  --accent2:#22d3ee;
  --ok:#34d399;
  --warn:#fbbf24;
  --bad:#f87171;
  --radius:20px;
}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
html,body{margin:0}
body{
  min-height:100vh;
  font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,Helvetica,Arial,sans-serif;
  background:
    radial-gradient(900px 420px at 50% -120px,rgba(59,130,246,.22),transparent 70%),
    radial-gradient(600px 300px at 100% 100%,rgba(34,211,238,.07),transparent 70%),
    var(--bg);
  background-attachment:fixed;
  color:var(--text);
  display:flex;
  justify-content:center;
  -webkit-font-smoothing:antialiased;
}
.wrap{width:100%;max-width:440px;padding:calc(20px + env(safe-area-inset-top)) 16px calc(28px + env(safe-area-inset-bottom))}
svg{display:block}

/* Cabeçalho */
header{display:flex;align-items:center;justify-content:space-between;margin-bottom:20px}
.brand{display:flex;align-items:center;gap:12px}
.logo{
  width:42px;height:42px;border-radius:13px;
  display:grid;place-items:center;
  background:linear-gradient(135deg,var(--accent),var(--accent2));
  box-shadow:0 8px 22px rgba(59,130,246,.35);
}
.brand h1{margin:0;font-size:20px;font-weight:800;letter-spacing:2px;line-height:1}
.brand p{margin:4px 0 0;font-size:12.5px;color:var(--muted)}
.conn{
  display:flex;align-items:center;gap:7px;
  font-size:12px;font-weight:600;color:var(--muted);
  padding:7px 11px;border-radius:999px;
  background:var(--field);border:1px solid var(--line);
}
.conn i{width:8px;height:8px;border-radius:50%;background:var(--dim)}
.conn.online i{background:var(--ok);box-shadow:0 0 8px var(--ok)}
.conn.offline i{background:var(--bad);box-shadow:0 0 8px var(--bad)}

/* Cartões */
.card{
  background:var(--card);
  border:1px solid var(--line);
  border-radius:var(--radius);
  padding:18px;
  margin-bottom:14px;
  backdrop-filter:blur(10px);
  -webkit-backdrop-filter:blur(10px);
  box-shadow:0 10px 30px rgba(0,0,0,.25);
}
.card-head{display:flex;align-items:center;justify-content:space-between;margin-bottom:14px}
.label{font-size:11.5px;text-transform:uppercase;letter-spacing:1.6px;color:var(--muted);font-weight:600}

/* Painel de inclinação */
.badge{
  display:inline-flex;align-items:center;gap:8px;
  font-size:12px;font-weight:700;letter-spacing:.6px;
  padding:6px 11px;border-radius:999px;
  color:#a7f3d0;background:rgba(52,211,153,.1);border:1px solid rgba(52,211,153,.25);
}
.badge i{width:7px;height:7px;border-radius:50%;background:var(--ok);box-shadow:0 0 8px var(--ok)}
.auto .badge{color:#bfdbfe;background:rgba(59,130,246,.12);border-color:rgba(59,130,246,.3)}
.auto .badge i{background:var(--accent2);box-shadow:0 0 8px var(--accent2);animation:pulse 1.4s ease-in-out infinite}
@keyframes pulse{50%{opacity:.35;transform:scale(.8)}}
.gauge{position:relative;margin:2px auto 0;max-width:300px}
.gauge svg{width:100%;height:auto}
#needle{transform-origin:150px 150px;transition:transform .45s cubic-bezier(.2,.8,.2,1)}
.readout{position:absolute;left:0;right:0;bottom:14px;text-align:center}
.readout b{font-size:40px;font-weight:800;letter-spacing:-1px;font-variant-numeric:tabular-nums}
.readout b small{font-size:22px;font-weight:700;color:var(--muted);margin-left:2px}
.readout span{display:block;font-size:12px;color:var(--muted);margin-top:2px}

/* Seleção de modo */
.modes{display:grid;gap:10px}
.mode{
  display:flex;align-items:center;gap:14px;
  text-decoration:none;color:var(--text);
  background:var(--field);
  border:1px solid var(--line);
  border-radius:16px;
  padding:13px 14px;
  transition:transform .1s,border-color .2s,background .2s,box-shadow .2s;
}
.mode:hover{border-color:var(--line-strong)}
.mode:active{transform:scale(.98)}
.mode .ico{
  flex:none;width:40px;height:40px;border-radius:12px;
  display:grid;place-items:center;
  background:rgba(148,163,184,.08);color:var(--muted);
  transition:background .2s,color .2s;
}
.mode .txt{flex:1;min-width:0}
.mode .txt b{display:block;font-size:15.5px;font-weight:650}
.mode .txt span{display:block;font-size:12.5px;color:var(--muted);margin-top:2px}
.mode .radio{
  flex:none;width:20px;height:20px;border-radius:50%;
  border:2px solid var(--line-strong);
  transition:border-color .2s,background .2s;
}
.mode.on{
  background:linear-gradient(135deg,rgba(59,130,246,.18),rgba(34,211,238,.08));
  border-color:rgba(59,130,246,.55);
  box-shadow:0 8px 22px rgba(59,130,246,.18),inset 0 0 0 1px rgba(59,130,246,.15);
}
.mode.on .ico{background:linear-gradient(135deg,var(--accent),#2563eb);color:#fff}
.mode.on .radio{border-color:var(--accent);background:radial-gradient(circle,var(--accent) 0 4px,transparent 5px)}

/* Controle do servo */
.lock{display:none;align-items:center;gap:6px;font-size:12px;font-weight:600;color:var(--warn)}
.off .lock{display:flex}
.pad{display:grid;grid-template-columns:1fr 1fr;gap:12px}
.big{
  position:relative;overflow:hidden;
  display:flex;flex-direction:column;align-items:center;justify-content:center;gap:10px;
  text-decoration:none;color:var(--text);
  background:var(--field);
  border:1px solid var(--line);
  border-radius:18px;
  padding:24px 10px 20px;
  user-select:none;-webkit-user-select:none;
  transition:transform .08s,background .2s,border-color .2s,opacity .2s;
}
.big .arrow{
  width:52px;height:52px;border-radius:50%;
  display:grid;place-items:center;
  background:rgba(59,130,246,.12);color:#93c5fd;
  transition:background .2s,color .2s;
}
.big span{font-size:14px;font-weight:650;color:var(--muted)}
.big:hover{border-color:var(--line-strong)}
.big:active,.big.press{transform:scale(.96);background:#152036;border-color:rgba(59,130,246,.5)}
.big:active .arrow,.big.press .arrow{background:var(--accent);color:#fff}
.off .big{opacity:.38;pointer-events:none;filter:grayscale(.6)}
.hint{margin:14px 0 0;text-align:center;font-size:12px;color:var(--dim)}
.off .hint{color:var(--muted)}

footer{text-align:center;font-size:11.5px;color:var(--dim);margin-top:18px}
</style>
</head>
<body>
<div class="wrap{{CLASSE_SERVO}}" id="app">
  <header>
    <div class="brand">
      <div class="logo">
        <svg width="24" height="24" viewBox="0 0 24 24" fill="none" stroke="#fff" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><rect x="2" y="8" width="20" height="9" rx="2.5"/><circle cx="15.5" cy="12.5" r="2.2"/><path d="M6 12.5h3"/><path d="M5 20h14"/></svg>
      </div>
      <div>
        <h1>NIVELA</h1>
        <p>Controle do Projetor</p>
      </div>
    </div>
    <div class="conn" id="conn"><i></i><span>Conectando</span></div>
  </header>

  <section class="card">
    <div class="card-head">
      <div class="label">Inclinação</div>
      <div class="badge"><i></i><span id="nomeModo">{{NOME_MODO}}</span></div>
    </div>
    <div class="gauge">
      <svg viewBox="0 0 300 175" aria-hidden="true">
        <defs>
          <linearGradient id="arc" x1="0" x2="1">
            <stop offset="0" stop-color="#3b82f6"/>
            <stop offset=".5" stop-color="#22d3ee"/>
            <stop offset="1" stop-color="#3b82f6"/>
          </linearGradient>
        </defs>
        <path d="M30 150 A120 120 0 0 1 270 150" fill="none" stroke="rgba(148,163,184,.12)" stroke-width="14" stroke-linecap="round"/>
        <path d="M30 150 A120 120 0 0 1 270 150" fill="none" stroke="url(#arc)" stroke-width="3" stroke-linecap="round" opacity=".8"/>
        <g stroke="rgba(148,163,184,.45)" stroke-width="2" stroke-linecap="round">
          <line x1="150" y1="18" x2="150" y2="30"/>
          <line x1="56.7" y1="56.7" x2="65.1" y2="65.1"/>
          <line x1="243.3" y1="56.7" x2="234.9" y2="65.1"/>
          <line x1="18" y1="150" x2="30" y2="150"/>
          <line x1="282" y1="150" x2="270" y2="150"/>
        </g>
        <g fill="#56627a" font-size="10" font-family="inherit" text-anchor="middle">
          <text x="150" y="64">0°</text>
          <text x="82" y="88">-45°</text>
          <text x="218" y="88">45°</text>
          <text x="48" y="140">-90°</text>
          <text x="252" y="140">90°</text>
        </g>
        <g id="needle">
          <line x1="150" y1="14" x2="150" y2="46" stroke="#e8edf7" stroke-width="4" stroke-linecap="round"/>
          <circle cx="150" cy="30" r="7" fill="#22d3ee" stroke="#0a0e16" stroke-width="3"/>
        </g>
      </svg>
      <div class="readout"><b id="pitch">--<small>°</small></b><span>ângulo atual (pitch)</span></div>
    </div>
  </section>

  <section class="card">
    <div class="card-head"><div class="label">Selecionar modo</div></div>
    <div class="modes">
      <a class="mode{{CLASSE_MANUAL}}" href="/manual" data-modo="manual">
        <div class="ico"><svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M18 11V6a2 2 0 0 0-4 0v5"/><path d="M14 10V4a2 2 0 0 0-4 0v6"/><path d="M10 10.5V6a2 2 0 0 0-4 0v8"/><path d="M18 8a2 2 0 1 1 4 0v6a8 8 0 0 1-8 8h-2c-2.8 0-4.5-.86-5.99-2.34l-3.6-3.6a2 2 0 0 1 2.83-2.82L7 15"/></svg></div>
        <div class="txt"><b>Manual</b><span>Ajuste a altura pelos botões</span></div>
        <div class="radio"></div>
      </a>
      <a class="mode{{CLASSE_ALTO}}" href="/autoAlto" data-modo="autoAlto">
        <div class="ico"><svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="m17 11-5-5-5 5"/><path d="m17 18-5-5-5 5"/></svg></div>
        <div class="txt"><b>Automático Alto</b><span>Nivela na posição alta</span></div>
        <div class="radio"></div>
      </a>
      <a class="mode{{CLASSE_MEDIO}}" href="/autoMedio" data-modo="autoMedio">
        <div class="ico"><svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="M5 9h14"/><path d="M5 15h14"/></svg></div>
        <div class="txt"><b>Automático Médio</b><span>Volta à posição inicial</span></div>
        <div class="radio"></div>
      </a>
    </div>
  </section>

  <section class="card">
    <div class="card-head">
      <div class="label">Controle do servo</div>
      <div class="lock"><svg width="14" height="14" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round"><rect x="4" y="11" width="16" height="10" rx="2"/><path d="M8 11V7a4 4 0 0 1 8 0v4"/></svg>Bloqueado</div>
    </div>
    <div class="pad">
      <a class="big" href="/up" data-cmd="/up">
        <div class="arrow"><svg width="26" height="26" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round"><path d="m6 15 6-6 6 6"/></svg></div>
        <span>Subir</span>
      </a>
      <a class="big" href="/down" data-cmd="/down">
        <div class="arrow"><svg width="26" height="26" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.6" stroke-linecap="round" stroke-linejoin="round"><path d="m6 9 6 6 6-6"/></svg></div>
        <span>Descer</span>
      </a>
    </div>
    <p class="hint">Disponível apenas no modo manual</p>
  </section>

  <footer>Nivela · ESP32</footer>
</div>

<script>
(function () {
  var app = document.getElementById('app');
  var conn = document.getElementById('conn');
  var pitchEl = document.getElementById('pitch');
  var needle = document.getElementById('needle');

  if (!document.querySelector('.mode.on[data-modo="manual"]')) app.classList.add('auto');

  function setConn(ok) {
    conn.className = 'conn ' + (ok ? 'online' : 'offline');
    conn.lastChild.textContent = ok ? 'Online' : 'Offline';
  }

  function showPitch(v) {
    pitchEl.firstChild.textContent = v.toFixed(1);
    var a = Math.max(-90, Math.min(90, v));
    needle.style.transform = 'rotate(' + a + 'deg)';
  }

  function poll() {
    fetch('/pitch', { cache: 'no-store' })
      .then(function (r) { if (!r.ok) throw 0; return r.text(); })
      .then(function (t) { var v = parseFloat(t); if (!isNaN(v)) showPitch(v); setConn(true); })
      .catch(function () { setConn(false); })
      .then(function () { setTimeout(poll, 600); });
  }
  poll();

  document.querySelectorAll('.big').forEach(function (el) {
    el.addEventListener('click', function (e) {
      e.preventDefault();
      if (app.classList.contains('off')) return;
      el.classList.add('press');
      setTimeout(function () { el.classList.remove('press'); }, 150);
      if (navigator.vibrate) navigator.vibrate(15);
      fetch(el.dataset.cmd, { cache: 'no-store', redirect: 'manual' }).catch(function () { setConn(false); });
    });
  });
})();
</script>
</body>
</html>)rawliteral";
