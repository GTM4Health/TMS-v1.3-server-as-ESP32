// Auto-generated offline HTML templates for ESP32-S3 TMS Server
#pragma once
#include <Arduino.h>

const char DISPLAY_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>GTM4Health TMS - Main Display</title>
<style>
*{margin:0;padding:0;box-sizing:border-box;}
html,body{height:100%;overflow:hidden;font-family:Arial,"Segoe UI",sans-serif;background:#eef6fb;color:#12314d;}
.page{height:100vh;display:flex;flex-direction:column;overflow:hidden;}
.header{width:100%;height:80px;background:#0b4f7c;color:white;display:flex;align-items:center;justify-content:space-between;padding:0 3vw;box-shadow:0 3px 12px rgba(0,0,0,.15);flex-shrink:0;}
.header-left{display:flex;align-items:center;gap:15px;}
.brand-title{font-size:24px;font-weight:700;letter-spacing:1px;color:#fff;}
.badge{background:#1683c4;padding:4px 10px;border-radius:6px;font-size:12px;font-weight:600;}
.clock-display{font-size:18px;font-weight:600;letter-spacing:1px;color:#d5e9f5;}
.display-content{flex:1;min-height:0;display:grid;grid-template-columns:1.6fr 0.8fr;gap:24px;padding:20px 3vw;align-items:stretch;}
.current-section{background:white;border-radius:14px;display:flex;flex-direction:column;justify-content:center;align-items:center;padding:30px;border:4px solid #0b4f7c;box-shadow:0 6px 24px rgba(12,68,105,.08);text-align:center;}
.display-label{color:#607080;font-size:20px;letter-spacing:4px;font-weight:700;}
.display-token{font-size:clamp(100px, 16vw, 200px);font-weight:800;color:#0b4f7c;line-height:1;margin:15px 0;}
.proceed{color:#31556e;font-size:26px;font-weight:500;}
.proceed-target{font-size:36px;font-weight:800;color:#0b4f7c;display:inline-block;margin-left:6px;background:#eaf4fa;padding:4px 16px;border-radius:8px;}
.multi-counter-bar{width:100%;margin-top:25px;border-top:2px dashed #c8d9e6;padding-top:15px;}
.multi-counter-title{font-size:13px;letter-spacing:2px;color:#7a8d9e;font-weight:700;margin-bottom:10px;text-transform:uppercase;}
.counter-chips{display:flex;flex-wrap:wrap;gap:10px;justify-content:center;}
.chip{background:#f0f6fa;border:1px solid #c9ddec;border-radius:8px;padding:8px 14px;display:flex;align-items:center;gap:8px;}
.chip-name{font-size:13px;color:#556b7d;font-weight:600;}
.chip-token{font-size:16px;color:#0b4f7c;font-weight:800;}
.queue-section{background:#0b4f7c;color:white;border-radius:14px;padding:25px;display:flex;flex-direction:column;max-height:100%;overflow:hidden;}
.queue-header{display:flex;justify-content:space-between;align-items:center;padding-bottom:15px;border-bottom:1px solid rgba(255,255,255,.2);flex-shrink:0;}
.queue-title{font-size:18px;letter-spacing:2px;font-weight:700;}
.queue-badge{background:rgba(255,255,255,.2);padding:4px 10px;border-radius:6px;font-size:13px;font-weight:600;}
.queue-list{margin-top:16px;display:flex;flex-direction:column;gap:10px;overflow-y:auto;scrollbar-width:thin;}
.queue-token{background:rgba(255,255,255,.12);padding:14px 18px;border-radius:8px;font-size:28px;font-weight:700;letter-spacing:2px;display:flex;justify-content:space-between;align-items:center;}
.queue-token span{font-size:13px;opacity:.7;font-weight:normal;}
.queue-empty{text-align:center;padding:40px 10px;opacity:.7;font-size:16px;}
.footer{height:42px;background:#073554;color:#a5c7de;display:flex;align-items:center;justify-content:space-between;padding:0 3vw;font-size:12px;flex-shrink:0;}
.toast{display:none;position:fixed;top:95px;left:50%;transform:translateX(-50%);background:#0b4f7c;color:white;padding:12px 28px;border-radius:8px;box-shadow:0 4px 16px rgba(0,0,0,.25);font-size:16px;font-weight:600;z-index:999;}
.nav-links{display:flex;gap:10px;}
.nav-links a{color:#d5e9f5;text-decoration:none;font-size:13px;font-weight:600;padding:6px 12px;border-radius:6px;background:rgba(255,255,255,.1);}
.nav-links a:hover{background:rgba(255,255,255,.25);color:white;}
@media(max-width:850px){
  .display-content{grid-template-columns:1fr;overflow-y:auto;}
  .current-section{padding:20px;}
  .display-token{font-size:100px;}
}
</style>
</head>
<body>
<div class="page">
  <div class="header">
    <div class="header-left">
      <div class="brand-title">GTM4Health TMS</div>
      <div class="badge">STANDALONE SERVER</div>
    </div>
    <div class="clock-display" id="clock">--:--:--</div>
    <div class="nav-links">
      <a href="/operator">Doctor Unit</a>
      <a href="/kiosk">Dispenser</a>
      <a href="/admin">Admin</a>
    </div>
  </div>

  <div class="display-content">
    <div class="current-section">
      <div class="display-label">NOW SERVING</div>
      <div class="display-token" id="serving">---</div>
      <div class="proceed" id="serving-counter">Please wait for the next call</div>
      
      <div class="multi-counter-bar">
        <div class="multi-counter-title">All Active Counters</div>
        <div class="counter-chips" id="counter-chips">
          <span style="color:#8898a6;font-size:13px;">No active calls</span>
        </div>
      </div>
    </div>

    <div class="queue-section">
      <div class="queue-header">
        <div class="queue-title">WAITING QUEUE</div>
        <div class="queue-badge" id="queue-count">0 WAITING</div>
      </div>
      <div class="queue-list" id="queue-list">
        <div class="queue-empty">Queue is empty</div>
      </div>
    </div>
  </div>

  <div class="footer">
    <span>Server: ESP32-S3 Standalone (192.168.4.1)</span>
    <span>Offline Ecosystem &bull; Zero Cloud Dependency</span>
  </div>
</div>

<div class="toast" id="toast">Queue Reset!</div>

<script>
function updateClock(){
  const d = new Date();
  document.getElementById('clock').textContent = d.toLocaleTimeString([], {hour:'2-digit', minute:'2-digit', second:'2-digit'});
}
setInterval(updateClock, 1000);
updateClock();

function playChime(){
  try{
    const ctx = new (window.AudioContext || window.webkitAudioContext)();
    const now = ctx.currentTime;
    const o1 = ctx.createOscillator(), g1 = ctx.createGain();
    o1.frequency.setValueAtTime(659.25, now);
    g1.gain.setValueAtTime(0.25, now);
    g1.gain.exponentialRampToValueAtTime(0.001, now + 0.35);
    o1.connect(g1); g1.connect(ctx.destination);
    o1.start(now); o1.stop(now + 0.35);

    const o2 = ctx.createOscillator(), g2 = ctx.createGain();
    o2.frequency.setValueAtTime(523.25, now + 0.18);
    g2.gain.setValueAtTime(0.25, now + 0.18);
    g2.gain.exponentialRampToValueAtTime(0.001, now + 0.55);
    o2.connect(g2); g2.connect(ctx.destination);
    o2.start(now + 0.18); o2.stop(now + 0.55);
  }catch(e){}
}

let speechQueue = [];
let isSpeaking = false;
function formatToken(t){
  return (t || '').split('').join(' ');
}
function processSpeech(){
  if(isSpeaking || speechQueue.length === 0) return;
  if(!('speechSynthesis' in window)) return;
  isSpeaking = true;
  const item = speechQueue.shift();
  playChime();
  setTimeout(() => {
    const text = 'Token ' + formatToken(item.token) + (item.counter ? ('. Please proceed to ' + item.counter) : '. Please proceed to the room.');
    const u = new SpeechSynthesisUtterance(text);
    u.rate = 0.85; u.pitch = 1.0;
    u.onend = () => { isSpeaking = false; setTimeout(processSpeech, 300); };
    u.onerror = () => { isSpeaking = false; setTimeout(processSpeech, 300); };
    window.speechSynthesis.speak(u);
  }, 400);
}
function speakToken(token, counter){
  speechQueue.push({token, counter});
  processSpeech();
}

async function loadCurrent(){
  try{
    const res = await fetch('/current');
    if(res.ok){
      const data = await res.json();
      if(data.token && data.token !== '---'){
        document.getElementById('serving').textContent = data.token;
        document.getElementById('serving-counter').innerHTML = 'Please proceed to <span class="proceed-target">' + (data.counter || 'Room') + '</span>';
      }
    }
  }catch(e){}
}

async function loadWaiting(){
  try{
    const res = await fetch('/waiting');
    if(res.ok){
      const list = await res.json();
      const el = document.getElementById('queue-list');
      document.getElementById('queue-count').textContent = list.length + ' WAITING';
      if(list.length === 0){
        el.innerHTML = '<div class="queue-empty">Queue is empty</div>';
      } else {
        el.innerHTML = list.map((tok, i) => 
          '<div class="queue-token">' + tok + '<span>#' + (i+1) + '</span></div>'
        ).join('');
      }
    }
  }catch(e){}
}

async function loadServingAll(){
  try{
    const res = await fetch('/serving_all');
    if(res.ok){
      const items = await res.json();
      const el = document.getElementById('counter-chips');
      if(items.length === 0){
        el.innerHTML = '<span style="color:#8898a6;font-size:13px;">No active calls</span>';
      } else {
        el.innerHTML = items.map(c => 
          '<div class="chip"><span class="chip-name">' + (c.counter || 'Counter') + '</span><span class="chip-token">' + c.token + '</span></div>'
        ).join('');
      }
    }
  }catch(e){}
}

function showToast(msg){
  const t = document.getElementById('toast');
  t.textContent = msg || 'Queue Reset!';
  t.style.display = 'block';
  setTimeout(() => { t.style.display = 'none'; }, 2500);
}

let ws;
function initWS(){
  const proto = window.location.protocol === 'https:' ? 'wss:' : 'ws:';
  ws = new WebSocket(proto + '//' + window.location.host + '/ws');
  ws.onmessage = function(ev){
    try{
      const d = JSON.parse(ev.data);
      if(d.event === 'serving_changed'){
        document.getElementById('serving').textContent = d.token;
        document.getElementById('serving-counter').innerHTML = 'Please proceed to <span class="proceed-target">' + (d.counter || 'Room') + '</span>';
        speakToken(d.token, d.counter);
        loadWaiting();
        loadServingAll();
      } else if(d.event === 'new_token'){
        loadWaiting();
      } else if(d.event === 'queue_reset'){
        document.getElementById('serving').textContent = '---';
        document.getElementById('serving-counter').textContent = 'Queue has been reset';
        showToast('Queue Reset Successfully');
        loadWaiting();
        loadServingAll();
      }
    }catch(e){}
  };
  ws.onclose = function(){ setTimeout(initWS, 2000); };
}

window.addEventListener('DOMContentLoaded', () => {
  loadCurrent();
  loadWaiting();
  loadServingAll();
  initWS();
});
</script>
</body>
</html>
)rawliteral";

const char ADMIN_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>GTM4Health TMS - Device & Queue Admin</title>
<style>
*{margin:0;padding:0;box-sizing:border-box;}
body{font-family:Arial,"Segoe UI",sans-serif;background:#eef6fb;color:#12314d;padding-bottom:40px;}
.header{width:100%;height:75px;background:#0b4f7c;color:white;display:flex;align-items:center;justify-content:space-between;padding:0 4vw;box-shadow:0 3px 12px rgba(0,0,0,.15);}
.header h1{font-size:20px;letter-spacing:1px;}
.nav-links{display:flex;gap:10px;}
.nav-links a{color:#d5e9f5;text-decoration:none;font-size:13px;font-weight:600;padding:6px 12px;border-radius:6px;background:rgba(255,255,255,.1);}
.nav-links a:hover{background:rgba(255,255,255,.25);color:white;}
.container{max-width:1100px;margin:25px auto;padding:0 20px;}
.grid{display:grid;grid-template-columns:2fr 1fr;gap:20px;}
.card{background:white;border-radius:12px;padding:24px;box-shadow:0 4px 16px rgba(0,0,0,.06);border-top:4px solid #0b4f7c;margin-bottom:20px;}
.card h2{font-size:17px;color:#0b4f7c;margin-bottom:15px;display:flex;justify-content:space-between;align-items:center;}
table{width:100%;border-collapse:collapse;margin-top:10px;}
th,td{padding:12px 14px;text-align:left;border-bottom:1px solid #e1ecf3;font-size:14px;}
th{background:#f4f9fd;color:#536d82;font-size:12px;letter-spacing:1px;text-transform:uppercase;}
.badge-unit{background:#e1f0fa;color:#0b4f7c;padding:3px 8px;border-radius:4px;font-weight:700;font-size:12px;}
.badge-disp{background:#fdf3e7;color:#b26300;padding:3px 8px;border-radius:4px;font-weight:700;font-size:12px;}
.btn{background:#0b4f7c;color:white;border:none;padding:10px 16px;border-radius:6px;cursor:pointer;font-weight:600;font-size:14px;}
.btn:hover{background:#11679f;}
.btn-danger{background:#c0392b;}
.btn-danger:hover{background:#a93226;}
.btn-sm{padding:6px 10px;font-size:12px;}
input[type=text],input[type=number]{width:100%;padding:10px 12px;border:1px solid #c9ddec;border-radius:6px;font-size:14px;margin-top:4px;box-sizing:border-box;}
label{font-size:12px;color:#556b7d;font-weight:700;text-transform:uppercase;margin-top:10px;display:block;}
.status-pill{display:inline-block;width:9px;height:9px;border-radius:50%;background:#27ae60;margin-right:6px;}
.status-offline{background:#bdc3c7;}
.actions{display:flex;gap:6px;}
</style>
</head>
<body>
<div class="header">
  <h1>GTM4Health TMS - System Admin</h1>
  <div class="nav-links">
    <a href="/display">Main Display</a>
    <a href="/operator">Doctor Unit</a>
    <a href="/kiosk">Dispenser</a>
  </div>
</div>

<div class="container">
  <div class="grid">
    <div>
      <div class="card">
        <h2>Registered Devices (Calling Units & Dispensers)</h2>
        <table>
          <thead>
            <tr>
              <th>Type</th>
              <th>MAC ID</th>
              <th>Unit Name</th>
              <th>Room / Target</th>
              <th>Status</th>
              <th>Actions</th>
            </tr>
          </thead>
          <tbody id="devices-body">
            <tr><td colspan="6" style="text-align:center;color:#8898a6;">Loading devices...</td></tr>
          </tbody>
        </table>
      </div>
    </div>

    <div>
      <div class="card">
        <h2>Queue Operations</h2>
        <div style="margin-bottom:18px;">
          <label>Manual Call Specific Token</label>
          <div style="display:flex;gap:8px;margin-top:5px;">
            <input type="text" id="call-token" placeholder="e.g. 025" style="margin-top:0;">
            <button class="btn btn-sm" onclick="callSpecificToken()">Call</button>
          </div>
        </div>

        <div style="margin-bottom:18px;">
          <label>Emergency Queue Reset</label>
          <p style="font-size:12px;color:#7a8d9e;margin:6px 0 10px 0;">Clears all waiting and completed tokens back to 000.</p>
          <button class="btn btn-danger" style="width:100%;" onclick="confirmResetQueue()">Reset Entire Queue</button>
        </div>

        <div>
          <label>Server Info</label>
          <div style="font-size:13px;line-height:1.6;color:#495f72;background:#f4f9fd;padding:12px;border-radius:6px;margin-top:6px;">
            <div><strong>Host:</strong> ESP32-S3 Standalone</div>
            <div><strong>Wi-Fi AP:</strong> GTM-TMS-SERVER</div>
            <div><strong>Server IP:</strong> 192.168.4.1</div>
            <div><strong>Protocol:</strong> Local WebSocket + REST</div>
          </div>
        </div>
      </div>
    </div>
  </div>
</div>

<script>
async function loadDevices(){
  try{
    const res = await fetch('/api/devices');
    if(!res.ok) return;
    const devices = await res.json();
    const tbody = document.getElementById('devices-body');
    if(devices.length === 0){
      tbody.innerHTML = '<tr><td colspan="6" style="text-align:center;color:#8898a6;padding:25px;">No devices registered yet.<br>Turn on Calling Units or Token Dispensers to auto-register.</td></tr>';
      return;
    }
    tbody.innerHTML = devices.map(d => {
      const isCall = d.device_type === 'calling_unit';
      const badge = isCall ? '<span class="badge-unit">Calling Unit</span>' : '<span class="badge-disp">Dispenser</span>';
      return `<tr>
        <td>${badge}</td>
        <td style="font-family:monospace;font-size:12px;">${d.device_id || ''}</td>
        <td><strong>${d.unit_name || ''}</strong></td>
        <td>${d.proceed_text || ''}</td>
        <td><span class="status-pill"></span>Online</td>
        <td class="actions">
          <button class="btn btn-sm" onclick="editDevice('${d.device_id}','${d.unit_name}','${d.proceed_text}')">Edit</button>
          <button class="btn btn-danger btn-sm" onclick="deleteDevice('${d.device_id}')">Del</button>
        </td>
      </tr>`;
    }).join('');
  }catch(e){}
}

async function editDevice(id, name, text){
  const newName = prompt('Enter Unit Name:', name);
  if(newName === null) return;
  const newText = prompt('Enter Room / Target (e.g. Room 102):', text);
  if(newText === null) return;
  await fetch('/api/device/update', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({device_id: id, unit_name: newName, proceed_text: newText})
  });
  loadDevices();
}

async function deleteDevice(id){
  if(!confirm('Remove this device from the server registry?')) return;
  await fetch('/api/device/delete', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({device_id: id})
  });
  loadDevices();
}

async function callSpecificToken(){
  const tok = document.getElementById('call-token').value.trim();
  if(!tok) return;
  await fetch('/call_specific', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({token: tok, counter: 'Counter 1'})
  });
  alert('Token ' + tok + ' called!');
  document.getElementById('call-token').value = '';
}

async function confirmResetQueue(){
  if(!confirm('Are you sure you want to RESET the queue? All tokens will restart from 001!')) return;
  await fetch('/reset', {method: 'POST'});
  alert('Queue reset successfully!');
}

let ws;
function initWS(){
  const proto = window.location.protocol === 'https:' ? 'wss:' : 'ws:';
  ws = new WebSocket(proto + '//' + window.location.host + '/ws');
  ws.onmessage = function(ev){
    try{
      const d = JSON.parse(ev.data);
      if(d.event === 'devices_updated'){
        loadDevices();
      }
    }catch(e){}
  };
  ws.onclose = () => setTimeout(initWS, 2000);
}

window.addEventListener('DOMContentLoaded', () => {
  loadDevices();
  initWS();
});
</script>
</body>
</html>
)rawliteral";

const char KIOSK_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>GTM4Health TMS - Token Dispenser</title>
<style>
*{margin:0;padding:0;box-sizing:border-box;}
html,body{height:100%;overflow:hidden;font-family:Arial,"Segoe UI",sans-serif;background:#eef6fb;color:#12314d;}
.page{height:100vh;display:flex;flex-direction:column;justify-content:space-between;}
.header{width:100%;height:80px;background:#0b4f7c;color:white;display:flex;align-items:center;justify-content:space-between;padding:0 4vw;box-shadow:0 3px 12px rgba(0,0,0,.15);}
.header h1{font-size:22px;letter-spacing:1px;}
.nav-links{display:flex;gap:10px;}
.nav-links a{color:#d5e9f5;text-decoration:none;font-size:13px;font-weight:600;padding:6px 12px;border-radius:6px;background:rgba(255,255,255,.1);}
.main-content{flex:1;display:flex;flex-direction:column;justify-content:center;align-items:center;padding:20px;}
.card{background:white;border-radius:18px;border:5px solid #0b4f7c;padding:50px 40px;text-align:center;max-width:550px;width:90%;box-shadow:0 8px 30px rgba(11,79,124,.12);}
.label{color:#607080;font-size:18px;letter-spacing:3px;font-weight:700;}
.token-num{font-size:clamp(90px, 15vw, 160px);font-weight:800;color:#0b4f7c;line-height:1;margin:20px 0;}
.msg{color:#607080;font-size:18px;margin-bottom:25px;}
.btn-gen{background:#0b4f7c;color:white;border:none;padding:18px 36px;border-radius:12px;font-size:22px;font-weight:700;cursor:pointer;box-shadow:0 4px 15px rgba(11,79,124,.3);transition:transform .1s;}
.btn-gen:active{transform:scale(0.96);}
.footer{height:45px;background:#073554;color:#a5c7de;display:flex;align-items:center;justify-content:center;font-size:13px;}
</style>
</head>
<body>
<div class="page">
  <div class="header">
    <h1>TOKEN DISPENSER</h1>
    <div class="nav-links">
      <a href="/display">Main Display</a>
      <a href="/operator">Doctor Unit</a>
      <a href="/admin">Admin</a>
    </div>
  </div>

  <div class="main-content">
    <div class="card">
      <div class="label">YOUR TOKEN NUMBER</div>
      <div class="token-num" id="token">000</div>
      <div class="msg">Press the button below or on the physical unit to get a token.</div>
      <button class="btn-gen" onclick="generateToken()">GENERATE TOKEN</button>
    </div>
  </div>

  <div class="footer">
    <span>GTM4Health Standalone Token Dispenser</span>
  </div>
</div>

<script>
async function generateToken(){
  try{
    const res = await fetch('/generate', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify({device_id: 'WEB-DISPENSER'})
    });
    if(res.ok){
      const data = await res.json();
      if(data.token){
        document.getElementById('token').textContent = data.token;
        if(localStorage.getItem('printPopup') !== '0'){
          window.open('/print/' + encodeURIComponent(data.token), '_blank', 'width=380,height=600');
        }
      }
    }
  }catch(e){}
}

async function loadLatestToken(){
  try{
    const res = await fetch('/latest');
    if(res.ok){
      const data = await res.json();
      if(data.token) document.getElementById('token').textContent = data.token;
    }
  }catch(e){}
}

let ws;
function initWS(){
  const proto = window.location.protocol === 'https:' ? 'wss:' : 'ws:';
  ws = new WebSocket(proto + '//' + window.location.host + '/ws');
  ws.onmessage = function(ev){
    try{
      const d = JSON.parse(ev.data);
      if(d.event === 'new_token'){
        document.getElementById('token').textContent = d.token;
      } else if(d.event === 'queue_reset'){
        document.getElementById('token').textContent = '000';
      }
    }catch(e){}
  };
  ws.onclose = () => setTimeout(initWS, 2000);
}

window.addEventListener('DOMContentLoaded', () => {
  loadLatestToken();
  initWS();
});
</script>
</body>
</html>
)rawliteral";

const char OPERATOR_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>GTM4Health TMS - Doctor / Operator Unit</title>
<style>
*{margin:0;padding:0;box-sizing:border-box;}
body{font-family:Arial,"Segoe UI",sans-serif;background:#eef6fb;color:#12314d;min-height:100vh;display:flex;flex-direction:column;}
.header{width:100%;height:75px;background:#0b4f7c;color:white;display:flex;align-items:center;justify-content:space-between;padding:0 4vw;box-shadow:0 3px 12px rgba(0,0,0,.15);}
.header h1{font-size:20px;letter-spacing:1px;}
.nav-links{display:flex;gap:10px;}
.nav-links a{color:#d5e9f5;text-decoration:none;font-size:13px;font-weight:600;padding:6px 12px;border-radius:6px;background:rgba(255,255,255,.1);}
.container{flex:1;max-width:600px;width:92%;margin:25px auto;display:flex;flex-direction:column;gap:20px;}
.card{background:white;border-radius:14px;padding:30px;box-shadow:0 5px 20px rgba(11,79,124,.08);border-top:4px solid #0b4f7c;text-align:center;}
.counter-select{width:100%;padding:12px;border:1px solid #c9ddec;border-radius:8px;font-size:16px;font-weight:700;color:#0b4f7c;margin-bottom:20px;}
.serving-label{color:#607080;font-size:15px;letter-spacing:3px;font-weight:700;}
.serving-token{font-size:90px;font-weight:800;color:#0b4f7c;margin:10px 0;}
.button-grid{display:grid;grid-template-columns:1fr 1fr;gap:14px;margin-top:20px;}
.btn{background:#0b4f7c;color:white;border:none;padding:16px 20px;border-radius:10px;font-size:16px;font-weight:700;cursor:pointer;box-shadow:0 4px 12px rgba(11,79,124,.2);}
.btn:hover{background:#11679f;}
.btn:active{transform:scale(0.97);}
.btn-again{background:#1683c4;}
.btn-again:hover{background:#1f95db;}
.btn-next{grid-column:span 2;background:#27ae60;font-size:20px;padding:20px;}
.btn-next:hover{background:#2ecc71;}
.waiting-badge{margin-top:15px;font-size:14px;font-weight:600;color:#7a8d9e;}
</style>
</head>
<body>
<div class="header">
  <h1>DOCTOR / OPERATOR CALLING UNIT</h1>
  <div class="nav-links">
    <a href="/display">Display</a>
    <a href="/kiosk">Dispenser</a>
    <a href="/admin">Admin</a>
  </div>
</div>

<div class="container">
  <div class="card">
    <label style="font-size:12px;color:#7a8d9e;font-weight:700;text-transform:uppercase;margin-bottom:6px;display:block;">Select Your Room / Counter</label>
    <select class="counter-select" id="counter-picker" onchange="onCounterChange()">
      <option value="Room 1">Room 1 (Doctor 1)</option>
      <option value="Room 2">Room 2 (Doctor 2)</option>
      <option value="Room 3">Room 3 (Doctor 3)</option>
      <option value="Counter 1">Counter 1</option>
      <option value="Counter 2">Counter 2</option>
    </select>

    <div class="serving-label">CURRENT PATIENT TOKEN</div>
    <div class="serving-token" id="serving">---</div>
    <div class="waiting-badge" id="waiting-count">0 Patients in Waiting Queue</div>

    <div class="button-grid">
      <button class="btn btn-next" onclick="callNext()">&#9654; CALL NEXT PATIENT</button>
      <button class="btn btn-again" onclick="callAgain()">&#8635; REPEAT CALL</button>
      <button class="btn" onclick="callSpecific()"># CALL SPECIFIC</button>
    </div>
  </div>
</div>

<script>
function getCounter(){
  return document.getElementById('counter-picker').value;
}
function onCounterChange(){
  localStorage.setItem('operator_counter', getCounter());
  loadCurrent();
}

async function callNext(){
  try{
    const res = await fetch('/next', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify({counter: getCounter()})
    });
    if(res.ok){
      const d = await res.json();
      if(d.token) document.getElementById('serving').textContent = d.token;
      loadWaiting();
    }
  }catch(e){}
}

async function callAgain(){
  try{
    const res = await fetch('/call_again', {
      method: 'POST',
      headers: {'Content-Type': 'application/json'},
      body: JSON.stringify({counter: getCounter()})
    });
    if(res.ok){
      const d = await res.json();
      if(d.token) document.getElementById('serving').textContent = d.token;
    }
  }catch(e){}
}

async function callSpecific(){
  const tok = prompt('Enter Token Number to call (e.g. 015):');
  if(!tok) return;
  await fetch('/call_specific', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({token: tok, counter: getCounter()})
  });
  document.getElementById('serving').textContent = tok.padStart(3, '0');
}

async function loadCurrent(){
  try{
    const res = await fetch('/current?counter=' + encodeURIComponent(getCounter()));
    if(res.ok){
      const d = await res.json();
      document.getElementById('serving').textContent = d.token || '---';
    }
  }catch(e){}
}

async function loadWaiting(){
  try{
    const res = await fetch('/waiting');
    if(res.ok){
      const list = await res.json();
      document.getElementById('waiting-count').textContent = list.length + ' Patients in Waiting Queue';
    }
  }catch(e){}
}

let ws;
function initWS(){
  const proto = window.location.protocol === 'https:' ? 'wss:' : 'ws:';
  ws = new WebSocket(proto + '//' + window.location.host + '/ws');
  ws.onmessage = function(ev){
    try{
      const d = JSON.parse(ev.data);
      if(d.event === 'new_token' || d.event === 'serving_changed' || d.event === 'queue_reset'){
        loadWaiting();
        if(d.event === 'queue_reset') document.getElementById('serving').textContent = '---';
      }
    }catch(e){}
  };
  ws.onclose = () => setTimeout(initWS, 2000);
}

window.addEventListener('DOMContentLoaded', () => {
  const saved = localStorage.getItem('operator_counter');
  if(saved) document.getElementById('counter-picker').value = saved;
  loadCurrent();
  loadWaiting();
  initWS();
});
</script>
</body>
</html>
)rawliteral";

const char PRINT_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<title>Print Token</title>
<style>
body{font-family:Arial,sans-serif;width:280px;margin:auto;text-align:center;padding:15px;}
.logo{font-size:22px;font-weight:bold;margin-top:10px;color:#0b4f7c;}
h1{font-size:65px;margin:15px 0;font-weight:800;color:#0b4f7c;}
.line{border-top:1px dashed #444;margin:12px 0;}
.small{font-size:13px;letter-spacing:1px;color:#555;}
@media print{body{width:80mm;}}
</style>
</head>
<body onload="doPrint()">
<div class="logo">GTM4Health</div>
<div class="line"></div>
<div class="small">TOKEN NUMBER</div>
<h1 id="tokenNumber">---</h1>
<div class="line"></div>
<p style="font-size:13px;line-height:1.6;">
Date: <span id="date"></span><br>
Time: <span id="time"></span>
</p>
<div class="line"></div>
<p style="font-size:13px;color:#333;">Please wait until your token is called on the main display.</p>
<div class="line"></div>
<p style="font-size:12px;font-weight:bold;">Thank You</p>
<script>
function doPrint(){
  const parts = window.location.pathname.split('/');
  const tok = parts[parts.length - 1] || '---';
  document.getElementById('tokenNumber').textContent = tok;
  const now = new Date();
  document.getElementById('date').textContent = now.toLocaleDateString();
  document.getElementById('time').textContent = now.toLocaleTimeString();
  setTimeout(() => {
    window.print();
    setTimeout(() => { window.close(); }, 500);
  }, 200);
}
</script>
</body>
</html>
)rawliteral";

