#pragma once

#include <Arduino.h>

static const char PORTAL_PAGE[] PROGMEM = R"ROVERPAGE(
<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<meta name="theme-color" content="#111827"><title>Rover control</title>
<style>
:root{color-scheme:dark;font:16px system-ui,sans-serif;background:#111827;color:#f3f4f6}
*{box-sizing:border-box}body{margin:0 auto;max-width:760px;padding:16px}
header,section{background:#1f2937;border-radius:14px;padding:16px;margin:0 0 14px}
h1{font-size:1.4rem;margin:0}h2{font-size:1.1rem;margin:0 0 12px}
.row{display:flex;gap:10px;align-items:center;justify-content:space-between;flex-wrap:wrap}
button,select,input{font:inherit;border:0;border-radius:9px;padding:11px;background:#374151;color:white}
button{min-width:70px;touch-action:manipulation;background:#2563eb}
button:active{background:#1d4ed8}.stop{background:#b91c1c;font-weight:700}
.drive{display:grid;grid-template-columns:1fr 1fr;gap:12px}
.pad{display:grid;grid-template-columns:repeat(3,1fr);gap:7px;max-width:260px;margin:auto}
.pad button{height:55px}.blank{visibility:hidden}
#joy{width:min(68vw,260px);height:min(68vw,260px);max-height:260px;max-width:260px;
border-radius:50%;background:#111827;border:2px solid #4b5563;position:relative;
touch-action:none;margin:auto;user-select:none}
#knob{width:32%;height:32%;position:absolute;left:34%;top:34%;border-radius:50%;
background:#2563eb;border:3px solid #bfdbfe;pointer-events:none}
label{display:block;margin:9px 0}input[type=range]{width:100%;padding:0}
input[type=text],input[type=password],input[type=number],select{width:100%;margin-top:4px}
.settings{display:grid;grid-template-columns:1fr 1fr;gap:8px}
.wide{grid-column:1/-1}.video{width:100%;min-height:120px;background:#030712;object-fit:contain}
small,.muted{color:#9ca3af}.status{min-height:1.4em}
@media(max-width:540px){.drive{grid-template-columns:1fr}.settings{grid-template-columns:1fr}}
</style></head><body>
<header class="row"><h1>Rover control</h1><button id="settingsToggle">Settings</button></header>
<section><div class="row"><h2>Administrator</h2><button id="logout" type="button" hidden>Log out</button></div>
<form id="loginForm" class="row"><label style="flex:1">Admin password
<input id="loginPassword" type="password" autocomplete="current-password" minlength="12" required></label>
<button type="submit">Log in</button></form><div id="loginStatus" class="status muted" role="status">Log in to enable driving, settings, and updates.</div></section>
<section><div class="row"><h2>Live camera</h2><button id="videoToggle">Start video</button></div>
<img id="video" class="video" alt="Camera stream is stopped">
<small>MJPEG uses local Wi-Fi bandwidth; stop video if controls feel delayed.</small></section>
<section><h2>Manual drive</h2><p class="muted">Move farther from center for more speed. Controls stop if commands stop arriving.</p>
<div class="drive"><div id="joy" aria-label="Touch joystick"><div id="knob"></div></div>
<div class="pad" id="pad"><span class="blank"></span><button data-x="0" data-y="1">Forward</button><span class="blank"></span>
<button data-x="-1" data-y="0">Left</button><button class="stop" data-stop="1">STOP</button>
<button data-x="1" data-y="0">Right</button><span class="blank"></span>
<button data-x="0" data-y="-1">Reverse</button><span class="blank"></span></div></div>
<label>Live speed: <output id="speedOut">100%</output> of saved limit
<input id="speed" type="range" min="10" max="100" value="100"></label>
<div id="status" class="status muted" role="status">Connecting to rover…</div></section>
<section id="settingsPanel" hidden><h2>Settings (admin login required)</h2>
<form id="settingsForm"><div class="settings">
<label>AP name<input name="apSsid" maxlength="32" required></label>
<label>New AP password<input name="apPassword" type="password" minlength="8" placeholder="Blank keeps current"></label>
<label>New admin password<input name="adminPassword" type="password" minlength="12" placeholder="Blank keeps current"></label>
<label>Max speed (%)<input name="maxSpeed" type="number" min="1" max="70"></label>
<label>Command timeout (ms)<input name="commandTimeoutMs" type="number" min="200" max="1500"></label>
<label>Acceleration ramp (%)<input name="rampPercentPerTick" type="number" min="1" max="20"></label>
<label>Left motor trim (%)<input name="leftTrimPercent" type="number" min="50" max="150"></label>
<label>Right motor trim (%)<input name="rightTrimPercent" type="number" min="50" max="150"></label>
<label>Camera size<select name="cameraSize"><option value="0">QVGA (320x240)</option>
<option value="1">VGA (640×480)</option><option value="2">SVGA (800×600)</option></select></label>
<label>Camera JPEG quality (lower is better)<input name="cameraQuality" type="number" min="10" max="30"></label>
<label class="wide">Home Wi-Fi SSID<input name="homeSsid" maxlength="32"></label>
<label class="wide">Home Wi-Fi password<input name="homePassword" type="password" minlength="8" maxlength="63" placeholder="Blank keeps current"></label>
<label><input name="clearHome" type="checkbox" value="1"> Clear saved home Wi-Fi</label>
<label><input name="openHome" type="checkbox" value="1"> Home Wi-Fi is open (no password)</label>
<label><input name="invertLeft" type="checkbox" value="1"> Invert left motor</label>
<label><input name="invertRight" type="checkbox" value="1"> Invert right motor</label>
<button class="wide" type="submit">Save and restart</button></div></form>
<p><small>Passwords are write-only. A blank password field keeps the saved value. Saved changes restart the rover.</small></p>
<form id="updateForm" method="post" action="/update" enctype="multipart/form-data">
<h2>Firmware update</h2><label>Compiled firmware `.bin`<input type="file" name="firmware" accept=".bin,application/octet-stream" required></label>
<button type="submit">Upload firmware</button></form>
<form id="resetForm"><h2>Factory reset</h2><button class="stop" type="submit">Clear settings and reset</button></form>
</section>
<script>
const statusEl=document.querySelector('#status'),joy=document.querySelector('#joy'),knob=document.querySelector('#knob');
let x=0,y=0,active=false,videoOn=false,lastSend=0,speedScale=1,authHeader='';
function setStatus(s){statusEl.textContent=s}
function setLoginStatus(s){document.querySelector('#loginStatus').textContent=s}
function apiFetch(url,options={}){
  const headers=new Headers(options.headers||{});
  if(authHeader)headers.set('Authorization',authHeader);
  return fetch(url,{...options,headers});
}
function makeAdminAuth(password){
  const bytes=new TextEncoder().encode('admin:'+password);
  let binary='';for(const byte of bytes)binary+=String.fromCharCode(byte);
  return 'Basic '+btoa(binary);
}
function authRequired(){
  authHeader='';document.querySelector('#logout').hidden=true;
  setLoginStatus('Authentication required. Enter the administrator password.');
  document.querySelector('#loginPassword').focus();
}
document.querySelector('#loginForm').onsubmit=async e=>{
  e.preventDefault();const password=document.querySelector('#loginPassword').value;
  let candidate;
  try{candidate=makeAdminAuth(password);}catch(err){setLoginStatus('Could not encode administrator password.');return;}
  try{
    const r=await fetch('/api/settings',{headers:{'Authorization':candidate}});
    if(r.status===401){setLoginStatus('Incorrect administrator password.');return;}
    if(!r.ok)throw Error(r.status);
    authHeader=candidate;document.querySelector('#loginPassword').value='';
    document.querySelector('#logout').hidden=false;setLoginStatus('Logged in for this page session.');
    setStatus('Administrator authenticated.');
  }catch(err){setLoginStatus('Could not contact rover: '+err.message);}
};
document.querySelector('#logout').onclick=async()=>{
  await MotorStopRequest();authHeader='';document.querySelector('#logout').hidden=true;
  setLoginStatus('Logged out.');
};
async function MotorStopRequest(){
  try{const r=await apiFetch('/api/stop',{method:'POST'});
    if(r.status===401)authRequired();
    else if(!r.ok)setStatus('Stop request failed; rover stops on timeout.');
  }catch(e){setStatus('Stop request failed; rover stops on timeout.');}
}
async function sendDrive(force=false){
  const now=Date.now(); if(!force&&now-lastSend<90)return; lastSend=now;
  try{const r=await apiFetch('/api/drive',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},
    body:new URLSearchParams({x:String(x*speedScale),y:String(y*speedScale)})}); if(!r.ok)throw Error(r.status);
    const d=await r.json();setStatus(d.motorReady?'Controls active':'Pin map required: motor output disabled');
  }catch(e){if(String(e.message)==='401')authRequired();else setStatus('Control request failed; rover stops on timeout.');}
}
function point(e){const r=joy.getBoundingClientRect(),cx=r.left+r.width/2,cy=r.top+r.height/2;
  const radius=r.width*.34,dx=e.clientX-cx,dy=e.clientY-cy,len=Math.hypot(dx,dy),scale=len>radius?radius/len:1;
  x=Math.max(-1,Math.min(1,dx*scale/radius));y=Math.max(-1,Math.min(1,-dy*scale/radius));
  if(Math.hypot(x,y)<.08)x=y=0;knob.style.transform=`translate(${x*105}%,${-y*105}%)`;active=true;sendDrive();}
joy.addEventListener('pointerdown',e=>{joy.setPointerCapture(e.pointerId);point(e)});
joy.addEventListener('pointermove',e=>{if(joy.hasPointerCapture(e.pointerId))point(e)});
function releaseJoy(){active=false;x=y=0;knob.style.transform='';sendDrive(true)}
joy.addEventListener('pointerup',releaseJoy);joy.addEventListener('pointercancel',releaseJoy);
document.querySelectorAll('#pad button').forEach(b=>{
  const down=e=>{e.preventDefault();if(b.dataset.stop){active=false;x=y=0;MotorStopRequest();return;}active=true;x=+b.dataset.x;y=+b.dataset.y;sendDrive(true)};
  const up=e=>{e.preventDefault();active=false;x=y=0;if(!b.dataset.stop)sendDrive(true)};
  b.addEventListener('pointerdown',down);b.addEventListener('pointerup',up);b.addEventListener('pointercancel',up);b.addEventListener('pointerleave',e=>{if(active)up(e)});
});
document.addEventListener('keydown',e=>{if(e.repeat||e.target.matches('input,textarea,select'))return;const k=e.key.toLowerCase();
  if(['arrowup','w'].includes(k)){x=0;y=1;active=true;}else if(['arrowdown','s'].includes(k)){x=0;y=-1;active=true;}
  else if(['arrowleft','a'].includes(k)){x=-1;y=0;active=true;}else if(['arrowright','d'].includes(k)){x=1;y=0;active=true;}
  else if(k===' '){x=y=0;active=false;e.preventDefault();MotorStopRequest();return;}else return;e.preventDefault();sendDrive(true)});
document.addEventListener('keyup',e=>{if(['arrowup','arrowdown','arrowleft','arrowright','w','a','s','d'].includes(e.key.toLowerCase())){x=y=0;active=false;sendDrive(true)}});
setInterval(()=>{if(active)sendDrive(true)},120);
window.addEventListener('pagehide',()=>{apiFetch('/api/stop',{method:'POST',keepalive:true})});
document.querySelector('#speed').addEventListener('input',e=>{speedScale=e.target.value/100;document.querySelector('#speedOut').value=e.target.value+'%';if(active)sendDrive(true)});
document.querySelector('#videoToggle').onclick=()=>{videoOn=!videoOn;const img=document.querySelector('#video');
  if(videoOn){img.src=`http://${location.hostname}:81/stream`;document.querySelector('#videoToggle').textContent='Stop video';}
  else{img.src='';document.querySelector('#videoToggle').textContent='Start video';}};
document.querySelector('#settingsToggle').onclick=async()=>{
  const panel=document.querySelector('#settingsPanel');panel.hidden=!panel.hidden;if(panel.hidden)return;
  try{const r=await apiFetch('/api/settings');if(r.status===401){authRequired();return;}if(!r.ok)throw Error(r.status);const s=await r.json();
    const f=document.querySelector('#settingsForm');for(const [k,v] of Object.entries(s)){if(f.elements[k]){if(k==='invertLeft'||k==='invertRight')f.elements[k].checked=v;else f.elements[k].value=v;}}
  }catch(e){setStatus('Settings could not be loaded: '+e.message);}};
document.querySelector('#settingsForm').onsubmit=async e=>{e.preventDefault();const f=e.currentTarget,d=new FormData(f);
  const body=new URLSearchParams();for(const k of ['apSsid','apPassword','adminPassword','maxSpeed','commandTimeoutMs','rampPercentPerTick','leftTrimPercent','rightTrimPercent','cameraQuality','cameraSize','homeSsid','homePassword'])
    if(d.has(k))body.set(k,d.get(k));for(const k of ['invertLeft','invertRight','clearHome','openHome'])body.set(k,d.has(k)?'1':'0');
  try{const r=await apiFetch('/api/settings',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body});
    if(r.status===401){authRequired();return;}
    if(!r.ok)throw Error(await r.text());alert('Settings saved. Rover is restarting.');}catch(err){alert('Could not save settings: '+err.message);}};
document.querySelector('#updateForm').onsubmit=async e=>{
  e.preventDefault();if(!authHeader){authRequired();return;}
  const form=e.currentTarget,button=form.querySelector('button[type=submit]');
  button.disabled=true;button.textContent='Uploading…';
  try{const r=await apiFetch('/update',{method:'POST',body:new FormData(form)});
    const message=await r.text();if(r.status===401){authRequired();throw Error('Administrator authentication required.');}
    if(!r.ok)throw Error(message);
    setLoginStatus('Firmware uploaded successfully; rover is rebooting.');
  }catch(err){alert('Firmware update failed: '+err.message);button.disabled=false;button.textContent='Upload firmware';}
};
document.querySelector('#resetForm').onsubmit=async e=>{e.preventDefault();if(!confirm('Factory reset settings and reboot?'))return;
  try{const r=await apiFetch('/api/factory-reset',{method:'POST'});if(r.status===401){authRequired();return;}if(!r.ok)throw Error(await r.text());setStatus('Resetting. New credentials will be printed to Serial.');}catch(err){setStatus('Reset request failed: '+err.message);}};
fetch('/api/status').then(r=>r.json()).then(d=>{document.querySelector('#speed').max=100;setStatus((d.motorReady?'Connected; motor control enabled':'Connected; motor output disabled until pin map is configured')+(!d.cameraReady?' | camera disabled until pin map is configured':'')+(d.staConnected?' | Home Wi-Fi: '+d.staIp:''));}).catch(()=>setStatus('Waiting for rover…'));
</script></body></html>
)ROVERPAGE";
