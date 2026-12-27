/*
  ===========================================================================
  Phone Draw: the web page
  by OLED Animator

  Website    : https://www.oledanimationmaker.com
  Free tools : make OLED animations, convert images and GIFs to Arduino code
  Instagram  : https://www.instagram.com/oled_animator
  YouTube    : https://www.youtube.com/@oled_animator
  Threads    : https://www.threads.net/@oled_animator
  Facebook   : https://www.facebook.com/profile.php?id=61592347571337
  GitHub     : https://github.com/AshishY794

  Built this? Tag @oled_animator, we would love to see it.
  ===========================================================================
*/

// The phone page. It keeps the picture (128 x 64 dots) and sends it to the chip after every change.
#pragma once
const char PAGE[] PROGMEM = R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#F5F6F8">
<title>Phone Draw</title>
<link rel="icon" href="data:,">
<style>
:root{--bg:#F5F6F8;--card:#FFFFFF;--ink:#1F2937;--muted:#6B7280;--line:#DDE1E7;--accent:#2563EB;--bad:#B91C1C;--good:#15803D;color-scheme:light}
*{box-sizing:border-box;margin:0}
html{-webkit-text-size-adjust:100%}
body{font:16px/1.5 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;background:var(--bg);color:var(--ink);
  padding:max(14px,env(safe-area-inset-top)) 14px calc(24px + env(safe-area-inset-bottom));-webkit-tap-highlight-color:transparent}
main{max-width:460px;margin-inline:auto}
header{display:flex;align-items:center;justify-content:space-between;gap:10px}
h1{font-size:20px;font-weight:600;line-height:1.3}
[hidden]{display:none!important}
#state{display:flex;align-items:center;gap:6px;font-size:14px;color:var(--muted)}
#state::before{content:"";width:8px;height:8px;border-radius:50%;background:var(--muted)}
#state.ok{color:var(--good)}#state.ok::before{background:var(--good)}
#state.bad{color:var(--bad)}#state.bad::before{background:var(--bad)}
.top{position:sticky;top:0;z-index:2;margin:0 -14px;padding:8px 14px;background:var(--bg)}
.glass{padding:6px;border-radius:14px;background:#111827;box-shadow:0 2px 8px rgba(17,24,39,.15)}
canvas{display:block;width:100%;aspect-ratio:2/1;image-rendering:pixelated;border-radius:8px}
#cv{touch-action:none;cursor:crosshair}
#other{display:flex;align-items:center;gap:10px;margin-top:8px;font-size:14px}#other span{flex:1}
button,textarea,input{font:inherit;color:inherit}
button{cursor:pointer;touch-action:manipulation;min-height:44px;padding:4px 10px;font-size:15px;background:var(--card);border:1px solid var(--line);border-radius:10px;transition:background .15s ease-out,color .15s ease-out}
button:disabled{opacity:.45;cursor:default}
button:not(:disabled):active{background:#E8EBF0}
button[aria-pressed=true],button[aria-pressed=true]:active,.main,.main:not(:disabled):active{background:var(--accent);color:#fff;border-color:var(--accent);font-weight:600}
.main{width:100%}
.danger{color:var(--bad)}
:focus-visible{outline:2px solid var(--accent);outline-offset:2px}
.seg{display:grid;grid-auto-flow:column;grid-auto-columns:1fr;gap:8px;margin-top:8px}
.seg button{padding:4px 2px}
#tabs{margin-top:12px;gap:0;border-bottom:1px solid var(--line)}
#tabs button{border:0;border-radius:0;background:none;color:var(--muted);border-bottom:3px solid transparent}
#tabs [aria-pressed=true]{color:var(--accent);border-bottom-color:var(--accent)}
section{margin-top:12px}
h2,label{display:block;font-size:14px;font-weight:600;color:var(--muted);margin:14px 0 0}
h2+*,label+*{margin-top:6px}
textarea,input[type=text]{display:block;width:100%;min-height:48px;padding:10px 12px;background:var(--card);border:1px solid var(--line);border-radius:10px}
textarea{min-height:72px;resize:vertical}
::placeholder{color:var(--muted);opacity:1}
input[type=range]{display:block;width:100%;height:44px;accent-color:var(--accent)}
.hint{color:var(--muted);font-size:14px;margin-top:8px}
.stickers{display:grid;grid-template-columns:repeat(8,1fr);gap:6px;margin-top:6px}
.stickers button{padding:0;display:grid;place-items:center}
.stickers svg{width:22px;height:22px}
.saved{list-style:none;padding:0;display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-top:8px}
.saved button{width:100%}.saved .pic{padding:4px;background:#111827;border-color:#111827;min-height:0}
.saved .del{min-height:36px;margin-top:4px;font-size:14px;color:var(--bad)}
.file{position:relative;display:grid;place-items:center;min-height:48px;margin:0;border-radius:10px;background:var(--accent);color:#fff;font-size:15px;cursor:pointer}
.file input{position:absolute;inset:0;opacity:0;width:100%;cursor:pointer}
.file:focus-within{outline:2px solid var(--accent);outline-offset:2px}
@media(prefers-reduced-motion:reduce){*{transition-duration:.01ms!important}}
</style>
</head>
<body>
<main>
  <header><h1>Phone Draw</h1><p id="state" role="status">Connecting...</p></header>
  <div class="top">
    <div class="glass"><canvas id="cv" width="128" height="64" aria-label="Drawing area, the same picture as the small screen"></canvas></div>
    <p id="other" hidden><span></span><button id="backpic">Back to drawing</button></p>
    <div class="seg"><button id="undo" disabled>Undo</button><button id="inv" aria-pressed="false">Invert</button><button class="danger" id="clear">Clear all</button></div>
  </div>
  <div class="seg" id="tabs"><button data-tab="draw">Draw</button><button data-tab="text">Text</button><button data-tab="photo">Photo</button><button data-tab="sign">Sign</button><button data-tab="more">More</button></div>

  <section data-panel="draw">
    <div class="seg"><button data-t="pen">Draw</button><button data-t="rub">Erase</button><button data-t="fill">Fill</button></div>
    <div class="seg"><button data-t="line">Line</button><button data-t="box">Box</button><button data-t="ring">Circle</button></div>
    <h2>Size</h2>
    <div class="seg"><button data-r="0">Thin</button><button data-r="1">Medium</button><button data-r="2">Thick</button></div>
    <h2>Mirror: draw on one side, the other sides copy you</h2>
    <div class="seg"><button data-m="0">Off</button><button data-m="1">2 sides</button><button data-m="2">4 sides</button></div>
    <h2>Stickers: pick one, then tap the picture</h2>
    <div class="stickers" id="stickers"></div>
  </section>

  <section data-panel="text" hidden>
    <label for="tx">Write</label>
    <textarea id="tx" maxlength="200" placeholder="Type here, it shows on the screen" autocomplete="off"></textarea>
    <div class="seg"><button data-f="10">Small</button><button data-f="14">Medium</button><button data-f="20">Big</button><button data-f="30">Huge</button></div>
    <p class="hint">Any language works. Drag the words on the picture to move them.</p>
  </section>

  <section data-panel="photo" hidden>
    <label class="file">Choose or take a photo<input type="file" id="file" accept="image/*"></label>
    <div id="tune" hidden><label for="bright">Darker or brighter</label><input type="range" id="bright" min="-100" max="100" value="0"></div>
    <p class="hint" id="photonote">The photo becomes black and white dots. Faces and simple shapes look best. You can draw on top of it.</p>
  </section>

  <section data-panel="sign" hidden>
    <label for="sg">Scrolling message</label>
    <input type="text" id="sg" maxlength="120" placeholder="Welcome to my desk!" autocomplete="off" enterkeyhint="go">
    <h2>Letters</h2>
    <div class="seg"><button data-z="24">Medium</button><button data-z="40">Big</button><button data-z="58">Huge</button></div>
    <h2>Speed</h2>
    <div class="seg"><button data-v="1">Slow</button><button data-v="2">Medium</button><button data-v="4">Fast</button></div>
    <button class="main" id="go" style="margin-top:12px">Start scrolling</button>
    <p class="hint">It keeps scrolling by itself, also when you close this page or switch the power off and on.</p>
  </section>

  <section data-panel="more" hidden>
    <button class="main" id="clock">Show a clock on the screen</button>
    <h2>This page's address</h2>
    <p id="addr">-</p>
    <div class="seg"><button id="info">Show it on the small screen</button></div>
    <p class="hint">Any phone on the same WiFi can open this address.</p>
    <h2>Saved pictures (kept on this phone)</h2>
    <div class="seg"><button id="save">Save this picture</button><button id="down">Download image</button></div>
    <p class="hint" id="nosaved">Nothing saved yet.</p>
    <ul class="saved" id="saved"></ul>
  </section>
</main>

<script>
const W=128,H=64,$=i=>document.getElementById(i),all=(q,f)=>document.querySelectorAll(q).forEach(f);
let ink=new Uint8Array(W*H),txt=new Uint8Array(W*H);         // what you drew, and the typed words
let tool='pen',rad=1,font=14,inv=false,tx=0,ty=0,undo=[],mirror=0,stick=0,tab='draw',size=40,speed=2;
let mode=0;                                                  // what the screen shows: 0 picture, 1 sign, 2 clock
const cv=$('cv'),cx=cv.getContext('2d'),im=cx.createImageData(W,H);im.data.fill(255);
const off=document.createElement('canvas');off.width=W;off.height=H;const ox=off.getContext('2d',{willReadFrequently:true});
const hex=b=>{let h='';for(const v of b)h+=(v<16?'0':'')+v.toString(16);return h},bytes=h=>Uint8Array.from(h.match(/../g),v=>parseInt(v,16));
const FONT='px system-ui,sans-serif';

// ---------- the typed words, as dots ----------
function words(){
  const s=$('tx').value;txt.fill(0);if(!s.trim())return;
  ox.fillStyle='#000';ox.fillRect(0,0,W,H);ox.fillStyle='#fff';ox.font='bold '+font+FONT;ox.textAlign='center';ox.textBaseline='middle';
  const rows=[],fits=t=>ox.measureText(t).width<=W-2;
  for(const para of s.split('\n')){let row='';
    for(let w of para.split(' ')){
      while(!fits(w)&&w.length>1){let n=w.length-1;while(n>1&&!fits(w.slice(0,n)))n--;if(row){rows.push(row);row=''}rows.push(w.slice(0,n));w=w.slice(n)}
      if(!row)row=w;else if(fits(row+' '+w))row+=' '+w;else{rows.push(row);row=w}}
    rows.push(row)}
  const lh=Math.round(font*1.15),top=(H-rows.length*lh)/2+lh/2;
  rows.forEach((r,i)=>ox.fillText(r,W/2+tx,Math.round(top+i*lh+ty)));
  const d=ox.getImageData(0,0,W,H).data;for(let i=0;i<W*H;i++)txt[i]=d[i*4]>110}

// ---------- showing and sending ----------
function paint(b){                                           // b: 1024 bytes, the way the screen keeps them
  for(let y=0;y<H;y++)for(let x=0;x<W;x++){const on=b[(y>>3)*W+x]>>(y&7)&1,o=(y*W+x)*4;im.data[o]=on?240:17;im.data[o+1]=on?246:24;im.data[o+2]=on?255:39}
  cx.putImageData(im,0,0)}
function pack(only){const b=new Uint8Array(1024);for(let y=0;y<H;y++)for(let x=0;x<W;x++)if(only?ink[y*W+x]:(ink[y*W+x]|txt[y*W+x])^inv)b[(y>>3)*W+x]|=1<<(y&7);return b}
const unpack=b=>{for(let y=0;y<H;y++)for(let x=0;x<W;x++)ink[y*W+x]=b[(y>>3)*W+x]>>(y&7)&1};
function show(send=true){
  $('undo').disabled=!undo.length;
  if(send){mode=0;dirty=true;push();clearTimeout(show.t);show.t=setTimeout(remember,400)}
  if(!mode)paint(pack());other()}
function other(){$('other').hidden=!mode;$('other').firstChild.textContent=mode==1?'The scrolling sign is on the screen.':'The clock is on the screen.'}
// the phone remembers the words and the drawing apart, so the words can still be changed after a reload
function remember(){try{localStorage.phonedraw=JSON.stringify({ink:hex(pack(1)),t:$('tx').value,tx,ty,font,inv})}catch(e){}}
function recall(b){                                          // b: the picture on the chip
  try{const m=JSON.parse(localStorage.phonedraw);unpack(bytes(m.ink));$('tx').value=$('tx').dataset.was=m.t;tx=m.tx;ty=m.ty;font=m.font;inv=m.inv;words();if(hex(pack())==hex(b))return}catch(e){}
  plain(b)}
function plain(b){unpack(b);$('tx').value=$('tx').dataset.was='';tx=ty=0;inv=false;words()}       // all of it is drawing now

let dirty=false,busy=false;
const state=(c,t)=>{$('state').className=c;$('state').textContent=t};
const wait=ms=>new Promise(r=>setTimeout(r,ms));
function ask(u,o){const c=new AbortController,t=setTimeout(()=>c.abort(),6000);return fetch(u,{...o,signal:c.signal,cache:'no-store'}).finally(()=>clearTimeout(t))}
async function push(){                                       // one at a time; always ends with the newest picture
  if(busy)return;busy=true;
  while(dirty){dirty=false;
    try{const r=await ask('/fb',{method:'POST',body:hex(pack())});if(!r.ok)throw 0;state('ok','Live')}
    catch(e){dirty=true;state('bad','Not connected');await wait(1200)}}
  busy=false}
async function order(u,body,b){                              // sign or clock; true = the screen does it now
  dirty=false;b.disabled=true;
  try{const r=await ask(u,{method:'POST',body});if(!r.ok)throw 0;state('ok','Live');return true}
  catch(e){state('bad','Not connected');return false}
  finally{b.disabled=false}}

// ---------- drawing with a finger ----------
let cur='pen';                                               // what the finger does in this stroke
function put(x,y,v){if(x>=0&&x<W&&y>=0&&y<H)ink[y*W+x]=v}
function dot(x,y,v){const big=cur=='rub',r=[0,1,2.3][rad]*(big?1.6:1)+(big?1:0),n=Math.ceil(r);
  for(let b=-n;b<=n;b++)for(let a=-n;a<=n;a++)if(a*a+b*b<=r*r+.3){const px=x+a,py=y+b;put(px,py,v);
    if(mirror){put(W-1-px,py,v);if(mirror>1){put(px,H-1-py,v);put(W-1-px,H-1-py,v)}}}}
function stroke(x0,y0,x1,y1,v){const dx=Math.abs(x1-x0),dy=-Math.abs(y1-y0),sx=x0<x1?1:-1,sy=y0<y1?1:-1;let e=dx+dy;
  for(;;){dot(x0,y0,v);if(x0==x1&&y0==y1)break;const e2=2*e;if(e2>=dy){e+=dy;x0+=sx}if(e2<=dx){e+=dx;y0+=sy}}}
function shape(a,b){const[x0,y0]=a,[x1,y1]=b;
  if(cur=='line')stroke(x0,y0,x1,y1,1);
  else if(cur=='box'){stroke(x0,y0,x1,y0,1);stroke(x1,y0,x1,y1,1);stroke(x1,y1,x0,y1,1);stroke(x0,y1,x0,y0,1)}
  else{const r=Math.hypot(x1-x0,y1-y0),n=Math.max(8,Math.ceil(r*7));for(let i=0;i<n;i++)dot(Math.round(x0+r*Math.cos(i*6.2832/n)),Math.round(y0+r*Math.sin(i*6.2832/n)),1)}}
function flood(x,y){const from=ink[y*W+x],st=[[x,y]];
  while(st.length){const[a,b]=st.pop();if(a<0||a>=W||b<0||b>=H||ink[b*W+a]!=from)continue;ink[b*W+a]=1-from;st.push([a+1,b],[a-1,b],[a,b+1],[a,b-1])}}
// [name, filled, shape in a 24 x 24 square]
const ST=[['Heart',1,'M12 21 3.5 12.5a5 5 0 0 1 7-7L12 7l1.5-1.5a5 5 0 0 1 7 7Z'],['Star',1,'M12 2l3 7 7.5.6-5.7 5 1.8 7.4L12 18l-6.6 4 1.8-7.4-5.7-5L9 9Z'],
['Smile',0,'M12 2a10 10 0 1 0 0 20 10 10 0 0 0 0-20M8 14s1.5 2.5 4 2.5 4-2.5 4-2.5M9 8.5v2M15 8.5v2'],['Moon',1,'M12 3a6 6 0 0 0 9 9 9 9 0 1 1-9-9Z'],
['Sun',0,'M12 8a4 4 0 1 0 0 8 4 4 0 0 0 0-8M12 2v2M12 20v2M4.9 4.9l1.4 1.4M17.7 17.7l1.4 1.4M2 12h2M20 12h2M6.3 17.7l-1.4 1.4M19.1 4.9l-1.4 1.4'],
['Lightning',1,'M13 2 3 14h9l-1 8 10-12h-9l1-8Z'],['Music',0,'M9 18a3 3 0 1 1-6 0 3 3 0 0 1 6 0M21 16a3 3 0 1 1-6 0 3 3 0 0 1 6 0M9 18V5l12-2v13'],
['Cat',0,'M4 9V3l5 3h6l5-3v6a8 8 0 0 1-16 0M9 11v1M15 11v1M10.5 15l1.5 1 1.5-1']];
function stamp(x,y){const s=[14,22,34][rad],[,f,p]=ST[stick],P=new Path2D(p);
  ox.fillStyle='#000';ox.fillRect(0,0,W,H);ox.setTransform(s/24,0,0,s/24,Math.round(x-s/2),Math.round(y-s/2));
  ox.fillStyle=ox.strokeStyle='#fff';ox.lineWidth=Math.max(2,34/s);ox.lineCap=ox.lineJoin='round';f?ox.fill(P):ox.stroke(P);ox.setTransform(1,0,0,1,0,0);
  const d=ox.getImageData(0,0,W,H).data;for(let i=0;i<W*H;i++)if(d[i*4]>110)ink[i]=1}

const keep=()=>{undo.push({ink:ink.slice(),t:$('tx').value,tx,ty,font});if(undo.length>30)undo.shift()};
const spot=e=>{const r=cv.getBoundingClientRect(),lim=(v,n)=>Math.max(0,Math.min(n-1,Math.floor(v)));return[lim((e.clientX-r.left)/r.width*W,W),lim((e.clientY-r.top)/r.height*H,H)]};
let last=null,from=null,base=null;
cv.onpointerdown=e=>{e.preventDefault();cv.setPointerCapture(e.pointerId);keep();cur=tab=='text'?'move':tool;last=from=spot(e);base=ink.slice();
  if(cur!='move'){gray=null;$('tune').hidden=true}
  if(cur=='pen'||cur=='rub')dot(last[0],last[1],cur=='pen'?1:0);else if(cur=='fill')flood(last[0],last[1]);else if(cur=='stamp')stamp(last[0],last[1]);else if(cur!='move')shape(from,last);
  show()};
cv.onpointermove=e=>{if(!last||cur=='fill'||cur=='stamp')return;
  const many=e.getCoalescedEvents?e.getCoalescedEvents():[];
  for(const ev of(many.length?many:[e])){const p=spot(ev);
    if(cur=='move'){tx+=p[0]-last[0];ty+=p[1]-last[1]}else if(cur=='pen'||cur=='rub')stroke(last[0],last[1],p[0],p[1],cur=='pen'?1:0);last=p}
  if(cur=='move')words();else if(cur!='pen'&&cur!='rub'){ink.set(base);shape(from,last)}
  show()};
cv.onpointerup=cv.onpointercancel=()=>{last=null};

// ---------- a photo, as dots ----------
let gray=null;
function photo(){if(!gray)return;const g=gray.slice(),k=+$('bright').value;
  for(let y=0;y<H;y++)for(let x=0;x<W;x++){const i=y*W+x,o=g[i]+k,n=o>127?255:0,e=o-n;ink[i]=n?1:0;
    if(x+1<W)g[i+1]+=e*7/16;if(y+1<H){if(x)g[i+W-1]+=e*3/16;g[i+W]+=e*5/16;if(x+1<W)g[i+W+1]+=e/16}}
  show()}
$('file').onchange=async e=>{const f=e.target.files[0];e.target.value='';if(!f)return;
  let img;try{img=await createImageBitmap(f)}catch(x){$('photonote').textContent='That file could not be opened as a picture. Try another one.';return}
  const s=Math.max(W/img.width,H/img.height),w=img.width*s,h=img.height*s;
  ox.fillStyle='#000';ox.fillRect(0,0,W,H);ox.imageSmoothingQuality='high';ox.drawImage(img,(W-w)/2,(H-h)/2,w,h);
  const d=ox.getImageData(0,0,W,H).data;gray=new Float32Array(W*H);for(let i=0;i<W*H;i++)gray[i]=.299*d[i*4]+.587*d[i*4+1]+.114*d[i*4+2];
  keep();$('bright').value=0;$('tune').hidden=false;photo()};
$('bright').oninput=photo;

// ---------- the scrolling sign and the clock ----------
function strip(t){const c=document.createElement('canvas'),g=c.getContext('2d');g.font='bold '+size+FONT;
  const w=Math.min(1024,Math.ceil(g.measureText(t).width)+2);c.width=w;c.height=H;
  g.fillStyle='#000';g.fillRect(0,0,w,H);g.fillStyle='#fff';g.font='bold '+size+FONT;g.textBaseline='middle';g.fillText(t,1,H/2+size*.04);
  const d=g.getImageData(0,0,w,H).data,b=new Uint8Array(w*8);
  for(let x=0;x<w;x++)for(let y=0;y<H;y++)if(d[(y*w+x)*4]>110)b[x*8+(y>>3)]|=1<<(y&7);
  return[w,b]}
let sign=null;                                               // the message that scrolls now, so the phone can scroll it too
try{const m=JSON.parse(localStorage.pdstrip);sign={w:m.w,s:m.s,b:bytes(m.h),x:0}}catch(e){}
function roll(){const f=new Uint8Array(1024),all=sign.w+W,o=sign.x%all;
  for(let x=0;x<W;x++){const c=o+x-W;if(c>=0&&c<sign.w)for(let p=0;p<8;p++)f[p*W+x]=sign.b[c*8+p]}
  sign.x=(sign.x+sign.s)%all;paint(f)}
$('go').onclick=async e=>{const t=$('sg').value.trim()||$('sg').placeholder,[w,b]=strip(t),h=hex(b),s=speed;try{localStorage.pdsign=$('sg').value}catch(x){}
  if(await order('/scroll?w='+w+'&speed='+s,h,e.currentTarget)){sign={w,s,b,x:0};try{localStorage.pdstrip=JSON.stringify({w,s,h})}catch(x){}mode=1;other();scrollTo(0,0)}};
$('sg').onkeydown=e=>{if(e.key=='Enter')$('go').click()};
$('clock').onclick=async e=>{const h12=new Intl.DateTimeFormat([],{hour:'numeric'}).resolvedOptions().hour12?1:0;
  if(await order('/clock?t='+Math.floor(Date.now()/1000)+'&tz='+-new Date().getTimezoneOffset()+'&h12='+h12,'',e.currentTarget)){mode=2;other()}};
$('backpic').onclick=()=>show();
$('info').onclick=e=>order('/info','',e.currentTarget);
const where=m=>{if(m.ip)$('addr').textContent='http://'+m.ip+'  or  http://'+m.name+'.local'};
let mine=false,synced=0;                                     // mine: the sign on the screen is the one this phone has
(async()=>{for(;;){                                          // sign or clock: the phone shows what the screen shows
  if(mode==1&&sign&&!document.hidden&&performance.now()-synced>1500){synced=performance.now();    // stays in step with the screen
    try{const m=await(await ask('/state')).json();mine=m.mode==1&&m.w==sign.w;if(mine)sign.x=m.x;if(m.mode!=mode&&!dirty&&!busy){mode=m.mode;show(false)}state('ok','Live')}catch(e){mine=false;state('bad','Not connected')}}
  if(mode==1&&sign&&mine&&!document.hidden){roll();await wait(30);continue}
  if(mode&&!document.hidden&&!busy)try{const b=new Uint8Array(await(await ask('/screen')).arrayBuffer());if(mode&&b.length==1024)paint(b);state('ok','Live')}catch(e){state('bad','Not connected')}
  await wait(mode==1?130:mode?500:300)}})();

// ---------- saved pictures ----------
let saved=[];try{saved=JSON.parse(localStorage.pdsaved)||[]}catch(e){}
function gallery(){try{localStorage.pdsaved=JSON.stringify(saved)}catch(e){}
  $('nosaved').hidden=!!saved.length;
  $('saved').replaceChildren(...saved.map((h,i)=>{const li=document.createElement('li'),b=document.createElement('button'),c=document.createElement('canvas'),d=document.createElement('button');
    c.width=W;c.height=H;paint(bytes(h));c.getContext('2d').drawImage(cv,0,0);b.className='pic';b.setAttribute('aria-label','Open saved picture '+(i+1));b.append(c);
    b.onclick=()=>{keep();plain(bytes(h));marks();show();scrollTo(0,0)};
    d.className='del';d.textContent='Remove';d.setAttribute('aria-label','Remove saved picture '+(i+1));d.onclick=()=>{saved.splice(i,1);gallery()};
    li.append(b,d);return li}));
  if(!mode)paint(pack())}
$('save').onclick=()=>{saved.unshift(hex(pack()));saved.length=Math.min(saved.length,12);gallery()};
$('down').onclick=()=>{const c=document.createElement('canvas'),g=c.getContext('2d');c.width=W*8;c.height=H*8;g.imageSmoothingEnabled=false;paint(pack());g.drawImage(cv,0,0,c.width,c.height);
  const a=document.createElement('a');a.download='phone-draw.png';a.href=c.toDataURL('image/png');a.click()};

// ---------- buttons ----------
$('stickers').innerHTML=ST.map(([n,f,p],i)=>`<button data-k="${i}" aria-label="${n} sticker"><svg viewBox="0 0 24 24" fill="${f?'currentColor':'none'}" stroke="${f?'none':'currentColor'}" stroke-width="2" stroke-linecap="round" stroke-linejoin="round"><path d="${p}"/></svg></button>`).join('');
const press=(q,k,v)=>all(q,b=>b.setAttribute('aria-pressed',b.dataset[k]==v));
function marks(){press('[data-t]','t',tool);press('[data-r]','r',rad);press('[data-f]','f',font);press('[data-m]','m',mirror);press('[data-k]','k',tool=='stamp'?stick:-1);
  press('[data-z]','z',size);press('[data-v]','v',speed);press('[data-tab]','tab',tab);$('inv').setAttribute('aria-pressed',inv);all('[data-panel]',p=>p.hidden=p.dataset.panel!=tab)}
all('[data-tab]',b=>b.onclick=()=>{tab=b.dataset.tab;marks()});
all('[data-t]',b=>b.onclick=()=>{tool=b.dataset.t;marks()});
all('[data-k]',b=>b.onclick=()=>{tool='stamp';stick=+b.dataset.k;marks()});
all('[data-r]',b=>b.onclick=()=>{rad=+b.dataset.r;marks()});
all('[data-m]',b=>b.onclick=()=>{mirror=+b.dataset.m;marks()});
all('[data-z]',b=>b.onclick=()=>{size=+b.dataset.z;marks()});
all('[data-v]',b=>b.onclick=()=>{speed=+b.dataset.v;marks()});
all('[data-f]',b=>b.onclick=()=>{keep();font=+b.dataset.f;marks();words();show()});
$('inv').onclick=()=>{inv=!inv;marks();show()};
$('undo').onclick=()=>{const u=undo.pop();if(!u)return;ink=u.ink;$('tx').value=$('tx').dataset.was=u.t;tx=u.tx;ty=u.ty;font=u.font;gray=null;$('tune').hidden=true;marks();words();show()};
$('clear').onclick=()=>{keep();ink.fill(0);$('tx').value=$('tx').dataset.was='';tx=ty=0;gray=null;$('tune').hidden=true;words();show()};
let typed=0;
$('tx').oninput=()=>{if(Date.now()-typed>1500)undo.push({ink:ink.slice(),t:$('tx').dataset.was||'',tx,ty,font});typed=Date.now();$('tx').dataset.was=$('tx').value;words();show()};
try{$('sg').value=localStorage.pdsign||''}catch(e){}

// ---------- start with what is on the screen now ----------
marks();gallery();show(false);
(async()=>{for(;;){
  try{const m=await(await ask('/state')).json(),r=await ask('/fb'),b=new Uint8Array(await r.arrayBuffer());if(!r.ok||b.length!=1024)throw 0;
    where(m);if(!dirty&&!undo.length){recall(b);mode=m.mode;marks();show(false)}
    state('ok','Live');return}
  catch(e){state('bad','Not connected');await wait(1500)}}})();
</script>
</body>
</html>
)HTML";
// More free OLED and ESP32 projects: https://www.oledanimationmaker.com
