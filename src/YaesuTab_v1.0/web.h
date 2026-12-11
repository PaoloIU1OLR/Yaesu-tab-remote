// ============================================================================
//  web.h  -  YaesuTab  -  IU1OLR
//  Pagina web completa (servita dal M5Stack Tab5). Nessuna libreria esterna:
//  funziona anche in modalita' Access Point senza internet.
//  Si adatta al modello collegato (bande, modi, filtri, ATT/AMP); la tabella
//  del menu del modello arriva da /menu.js?m=<modello> (menus.h).
//  Italiano / English: pulsante IT/EN in alto (stessa lingua del Tab5).
//  Memorie rapide: 6 pulsanti personalizzabili (sezione richiudibile).
// ============================================================================
#pragma once

static const char WEB_PAGE[] = R"HTMLPAGE(<!DOCTYPE html>
<html lang="it"><head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
<title>YaesuTab</title>
<style>
:root{--bg:#0b0e13;--pn:#151a22;--pn2:#1d2430;--tx:#e6e9ef;--dim:#8b93a3;--ac:#ffd400;--ac2:#00d8ff;--ok:#2ecc71;--bad:#ff4d4d}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--tx);font:15px/1.35 system-ui,-apple-system,Segoe UI,Roboto,sans-serif}
header{display:flex;align-items:center;gap:12px;padding:10px 14px;background:var(--pn);position:sticky;top:0;z-index:5}
header b{font-size:19px}#dot{width:12px;height:12px;border-radius:50%;background:var(--bad);flex:none}
#msg{color:var(--dim);flex:1;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}
#txb{display:none;background:var(--bad);color:#fff;border-radius:6px;padding:2px 8px;font-weight:700}
main{display:grid;grid-template-columns:1fr 380px;gap:12px;padding:12px}
@media(max-width:950px){main{grid-template-columns:1fr}}
.card{background:var(--pn);border-radius:12px;padding:12px;margin-bottom:12px}
button{background:var(--pn2);color:var(--tx);border:1px solid #2c3544;border-radius:9px;padding:8px 10px;font-size:14px;cursor:pointer}
button.on{background:#0b5f87;border-color:#1586bb}button:active{transform:scale(.97)}button.w{width:100%}
button.warn{border-color:#8a5a00}
h3{margin:4px 0 8px;font-size:14px;color:var(--dim);text-transform:uppercase;letter-spacing:.06em}
.row{display:flex;gap:6px;margin:6px 0;align-items:center;flex-wrap:wrap}
input,select{background:#0b0e13;color:var(--tx);border:1px solid #2c3544;border-radius:8px;padding:7px;font-size:14px;width:100%}
input[type=range]{padding:0;border:0;background:none;accent-color:var(--ac2)}
label{font-size:12px;color:var(--dim)}
.g2{display:grid;grid-template-columns:1fr 1fr;gap:6px}.g3{display:grid;grid-template-columns:repeat(3,1fr);gap:6px}
.g4{display:grid;grid-template-columns:repeat(4,1fr);gap:6px}.g6{display:grid;grid-template-columns:repeat(6,1fr);gap:5px}
@media(max-width:500px){.g6{grid-template-columns:repeat(4,1fr)}}
#freq{font:700 46px/1.1 ui-monospace,Consolas,monospace;color:var(--ac);text-align:center;letter-spacing:1px;user-select:none;cursor:ns-resize;touch-action:none}
#mode{color:var(--ac2);font-weight:700;text-align:center;font-size:18px}
#fb{color:var(--dim);text-align:center;font-family:ui-monospace,Consolas,monospace}
.meter{height:14px;background:#06080b;border-radius:7px;overflow:hidden;margin:3px 0 8px}
.meter div{height:100%;width:0;background:linear-gradient(90deg,#2ecc71,#ffd400 60%,#ff4d4d);transition:width .15s}
.sl{display:grid;grid-template-columns:92px 1fr 64px;gap:8px;align-items:center;margin:5px 0}
.sl span{text-align:right;font-family:ui-monospace,Consolas,monospace;color:var(--ac2)}
pre{background:#06080b;border-radius:8px;padding:8px;height:200px;overflow:auto;font-size:12px;margin:6px 0;white-space:pre-wrap}
details{margin-top:10px}summary{cursor:pointer;color:var(--ac2);font-weight:600;padding:4px 0}
.note{font-size:12px;color:var(--dim)}
.tabs{display:flex;gap:5px;flex-wrap:wrap;margin-bottom:8px}.tabs button{padding:6px 9px;font-size:13px}
.mi{display:grid;grid-template-columns:1fr 170px;gap:8px;align-items:center;padding:7px 4px;border-bottom:1px solid #222a36}
.mi b{font-size:13px;font-family:ui-monospace,Consolas,monospace}.mi small{display:block;color:var(--dim);font-size:12px}
.mi .chg{color:var(--ac)}
.pb{padding:7px 6px;line-height:1.2}.pb b{display:block;font-size:15px;white-space:nowrap;overflow:hidden;text-overflow:ellipsis}.pb small{color:var(--dim);font-size:12px}
.pb.on small{color:#cfe9f5}
.prow{display:grid;grid-template-columns:30px 1.2fr 1fr 1fr 80px auto auto;gap:5px;align-items:center;margin:6px 0}
.prow b{color:var(--ac);font-family:ui-monospace,Consolas,monospace}
@media(max-width:640px){.prow{grid-template-columns:30px 1fr 1fr 1fr;padding-bottom:7px;border-bottom:1px solid #222a36}
.prow .pn{grid-column:2/4}.prow .pf{grid-column:4}.prow .pm{grid-column:2;grid-row:2}.prow .pp{grid-column:3;grid-row:2}
.prow .pr{grid-column:4;grid-row:2;padding:8px 4px}.prow .px{grid-column:1;grid-row:2;padding:7px 0}}
@media(max-width:500px){.mi{grid-template-columns:1fr}}
</style></head><body>
<header><div id="dot"></div><b>YaesuTab</b><span id="beta" style="display:none;background:#5a4500;color:#ffd400;border-radius:6px;padding:1px 6px;font-size:12px">beta</span><span id="msg">...</span><span id="txb">TX</span><button id="bLang" onclick="setLang(lang=='en'?'it':'en')" style="padding:4px 9px">EN</button></header>
<main>
<section>
 <div class="card">
  <div id="freq" title="rotella o trascina su/giu' per sintonizzare">--.---.---</div>
  <div id="mode">-</div>
  <div id="fb">VFO-B -</div>
  <div class="row" style="justify-content:center">
   <button onclick="tune(-1)">&laquo;</button>
   <select id="step" style="width:auto"><option value="10">10 Hz</option><option value="100" selected>100 Hz</option><option value="500">500 Hz</option><option value="1000">1 kHz</option><option value="5000">5 kHz</option><option value="10000">10 kHz</option></select>
   <button onclick="tune(1)">&raquo;</button>
   <input id="iF" style="width:130px" inputmode="decimal" placeholder="MHz o kHz" onkeydown="if(event.key=='Enter')setF()">
   <button onclick="setF()">Vai</button>
  </div>
  <div class="g4"><button onclick="vfo('AB;')">A &rarr; B</button><button onclick="vfo('BA;')">B &rarr; A</button><button onclick="vfo('SV;')">A &harr; B</button><button id="bLK" onclick="tog('LK')">Lock</button></div>
 </div>

 <div class="card">
  <details id="pdet" style="margin-top:0"><summary>Memorie rapide</summary>
   <div class="g3" id="pbtn" style="margin-top:8px"></div>
   <div class="row"><button id="pEditB" onclick="pEdit(!pEditing)">Modifica</button></div>
   <div id="pedit" style="display:none"></div>
  </details>
 </div>

 <div class="card">
  <h3>Bande</h3><div class="g6" id="bands"></div>
  <h3 style="margin-top:12px">Modo</h3><div class="g6" id="modes"></div>
 </div>

 <div class="card">
  <h3>Misure</h3>
  <div id="mRX"><label>S-meter <span id="vS"></span></label><div class="meter"><div id="mS"></div></div></div>
  <div id="mTX" style="display:none">
   <label>Potenza (PO)</label><div class="meter"><div id="mPO"></div></div>
   <label>SWR</label><div class="meter"><div id="mSWR"></div></div>
   <label>ALC</label><div class="meter"><div id="mALC"></div></div>
  </div>
  <p class="note">Valori grezzi della radio (0-255): l'S-meter in unita' S e' indicativo.</p>
 </div>

 <div class="card">
  <details id="mdet" style="margin-top:0"><summary>Menu radio</summary>
  <div class="tabs" id="mtabs"></div>
  <div class="row"><button onclick="readGroup(curG)">Rileggi gruppo</button><button onclick="backup()">Salva profilo (file)</button>
   <button onclick="$('fRest').click()">Carica profilo</button><input type="file" id="fRest" accept=".json" style="display:none" onchange="restore(this)"></div>
  <p class="note" id="mnote"></p>
  <div id="mlist"></div>
  </details>
 </div>
</section>

<aside>
 <div class="card">
  <h3>Livelli</h3><div id="sliders"></div>
 </div>
 <div class="card">
  <h3>Ricezione</h3>
  <div class="g3" id="tg1"></div>
  <h3 style="margin-top:12px">AGC</h3><div class="g3" id="agc"></div>
  <h3 style="margin-top:12px">DSP e filtri</h3><div class="g3" id="tg2"></div>
  <div id="sliders2" style="margin-top:8px"></div>
 </div>
 <div class="card">
  <h3>CW, VOX, tuner</h3>
  <div class="g3" id="tg3"></div>
  <div id="sliders3" style="margin-top:8px"></div>
 </div>
 <div class="card">
  <details><summary>Console CAT</summary>
   <pre id="con"></pre>
   <div class="row"><input id="iC" placeholder="comando (es. FA; MD0; EX0506;)" onkeydown="if(event.key=='Enter')sendC()"><button onclick="sendC()">Invia</button></div>
   <p class="note">La trasmissione (TX1/TX2), il cambio di 05-06 e il reset 17-01 sono bloccati.</p>
  </details>
  <details><summary>WiFi</summary>
   <p class="note" id="wInfo"></p>
   <button class="w" onclick="wscan()">Cerca reti</button>
   <div id="wList" style="margin:6px 0"></div>
   <label>Rete (SSID)</label><input id="wS"><label>Password</label><input id="wP" type="password">
   <div class="g2" style="margin-top:6px"><button onclick="wsave()">Salva e riavvia</button><button onclick="if(confirm(L('Dimenticare la rete salvata?')))api('wifi?forget=1')">Dimentica</button></div>
  </details>
  <p class="note" id="fwv"></p>
 </div>
</aside>
</main>
<script>
const $=id=>document.getElementById(id);
const P=(n,d)=>String(Math.abs(Math.round(n))).padStart(d,'0');
const sleep=ms=>new Promise(r=>setTimeout(r,ms));
let st={},conFrom=0,curG=-1,exv={},exg=-1,dragging=null;
// ---------- lingua IT / EN ----------
let lang='it';
const EN={'rotella o trascina su/giu\' per sintonizzare':'mouse wheel or drag up/down to tune','MHz o kHz':'MHz or kHz','Vai':'Go',
 'Bande':'Bands','Modo':'Mode','Misure':'Meters','Potenza (PO)':'Power (PO)',
 'Valori grezzi della radio (0-255): l\'S-meter in unita\' S e\' indicativo.':'Raw radio values (0-255): the S-meter in S units is approximate.',
 'Menu radio':'Radio menu','Rileggi gruppo':'Read group again','Salva profilo (file)':'Save profile (file)','Carica profilo':'Load profile',
 'Livelli':'Levels','Ricezione':'Receive','DSP e filtri':'DSP and filters','CW, VOX, tuner':'CW, VOX, tuner',
 'comando (es. FA; MD0; EX0506;)':'command (e.g. FA; MD0; EX0506;)','Invia':'Send',
 'La trasmissione (TX1/TX2), il cambio di 05-06 e il reset 17-01 sono bloccati.':'Transmit (TX1/TX2), changing 05-06 and the 17-01 reset are blocked.',
 'Console CAT':'CAT console','Memorie rapide':'Quick memories','Modifica':'Edit','Chiudi modifica':'Close editor','vuota':'empty',
 'Nome':'Name','Da radio':'From radio','Salva memorie':'Save memories','Memorie salvate':'Memories saved','Errore di salvataggio':'Save error',
 'Frequenza non valida: memoria ':'Invalid frequency: memory ','Potenza 5-100 W o vuota: memoria ':'Power 5-100 W or empty: memory ',
 'Potenza vuota = resta quella della radio. "Da radio" copia frequenza e modo attuali.':'Empty power = keep the radio setting. "From radio" copies the current frequency and mode.','Cerca reti':'Scan networks','Rete (SSID)':'Network (SSID)','Salva e riavvia':'Save and restart','Dimentica':'Forget',
 'Dimenticare la rete salvata?':'Forget the saved network?',
 'Potenza W':'Power W','Volume AF':'AF volume','Larghezza':'Width','NB livello':'NB level','NR livello':'NR level','CW velocita\'':'CW speed',
 'Avviare l\'accordatura del tuner esterno? La radio trasmette una portante.':'Start tuning with the external tuner? The radio transmits a carrier.',
 '05-06 CAT RATE va cambiato dalla radio (e poi nelle impostazioni del Tab5).':'05-06 CAT RATE must be changed on the radio (and then in the Tab5 settings).',
 'Lettura di tutto il menu dalla radio...':'Reading the whole menu from the radio...','Errore di lettura':'Read error',
 'Nome del profilo (es. POTA SSB, FT8, CW portatile):':'Profile name (e.g. POTA SSB, FT8, portable CW):','Profilo salvato: ':'Profile saved: ',
 'File non valido':'Invalid file','Caricare il profilo':'Load profile','CAT RATE / TOT / RTS non vengono toccati.':'CAT RATE / TOT / RTS are not changed.',
 'Scrittura ':'Writing ','Profilo caricato. Rilettura...':'Profile loaded. Reading back...','Profilo caricato:':'Profile loaded:',
 'Ricerca...':'Scanning...','Salvato. Il Tab5 si riavvia e si collega a ':'Saved. The Tab5 restarts and joins ',
 '. Poi apri http://yaesutab.local oppure l\'IP che compare sul Tab5.':'. Then open http://yaesutab.local or the IP shown on the Tab5.',
 'Nessuna risposta CAT':'No CAT reply',' collegata':' connected','Radio non riconosciuta (ID ':'Unknown radio (ID ','): solo controlli di base':'): basic controls only',
 'Menu disponibile quando la radio e\' riconosciuta.':'The menu is available once the radio is recognized.',
 'Questo profilo e\' di un\'altra radio: ':'This profile belongs to another radio: ','La velocita\' CAT va cambiata dalla radio.':'The CAT rate must be changed on the radio.',
 'beta: non ancora provata su questa radio':'beta: not yet tested on this radio',
 'Radio non collegata alla USB-A del Tab5':'Radio not connected to the Tab5 USB-A',
 'Scegli un gruppo: i valori vengono letti dalla radio. Ogni modifica e\' scritta subito.':'Choose a group: values are read from the radio. Every change is written immediately.'};
const L=t=>lang=='en'&&EN[t]!=null?EN[t]:t;
const NOTR='script,#con,#mlist,#pbtn,#pedit,#pEditB,#wList,#msg,#freq,#mode,#fb,#vS,#mnote,#fwv,#wInfo,#mtabs,.sl span,#bLang';
const ORIG=new WeakMap();
function applyLang(l){
 lang=l;document.documentElement.lang=l;
 const w=document.createTreeWalker(document.body,NodeFilter.SHOW_TEXT);let n;
 while(n=w.nextNode()){if(n.parentNode.closest(NOTR))continue;
  if(!ORIG.has(n))ORIG.set(n,n.nodeValue);const o=ORIG.get(n),k=o.trim();if(!k)continue;
  n.nodeValue=(lang=='en'&&EN[k]!=null)?o.replace(k,EN[k]):o}
 document.querySelectorAll('[placeholder],[title]').forEach(e=>['placeholder','title'].forEach(a=>{if(!e.hasAttribute(a)||e.closest(NOTR))return;
  const ka='o'+a;if(e.dataset[ka]==null)e.dataset[ka]=e.getAttribute(a);const o=e.dataset[ka];e.setAttribute(a,lang=='en'&&EN[o]!=null?EN[o]:o)}));
 $('bLang').textContent=lang=='en'?'IT':'EN';
 $('mnote').textContent=L('Scegli un gruppo: i valori vengono letti dalla radio. Ogni modifica e\' scritta subito.');
 if(typeof mkTabs=='function'){mkTabs();renderMenu(true)}
 if(typeof pRender=='function')pRender();
}
function setLang(l){api('lang?l='+l);applyLang(l)}

async function api(p){try{const r=await fetch('/api/'+p);return await r.json()}catch(e){return null}}
function cmd(s,r){let q='cmd?';if(s)q+='s='+encodeURIComponent(s);if(r)q+=(s?'&':'')+'r='+encodeURIComponent(r);return api(q)}
function sendC(){const v=$('iC').value.trim();if(v){api('cmd?q='+encodeURIComponent(v));$('iC').value=''}}
function fmtF(hz){const s=P(hz,9);return (+s.slice(0,3))+'.'+s.slice(3,6)+'.'+s.slice(6)}

// ---------- frequenza ----------
function setHz(hz){hz=Math.max(30000,Math.min(CF.fmax,Math.round(hz)));st.fa=hz;$('freq').textContent=fmtF(hz);cmd('FA'+P(hz,9)+';','FA;')}
let tuneT=0,tuneAcc=0;
function tune(n){const s=+$('step').value;const base=Math.round((st.fa||0)/s)*s;setHz(base+n*s)}
function setF(){let v=parseFloat($('iF').value.replace(',','.'));if(!v)return;setHz(v<100?v*1e6:v*1e3);$('iF').value=''}
$('freq').addEventListener('wheel',e=>{e.preventDefault();tune(e.deltaY<0?1:-1)},{passive:false});
let ty=null;$('freq').addEventListener('pointerdown',e=>{ty=e.clientY;$('freq').setPointerCapture(e.pointerId)});
$('freq').addEventListener('pointermove',e=>{if(ty==null)return;const d=ty-e.clientY;if(Math.abs(d)>12){tune(d>0?1:-1);ty=e.clientY}});
$('freq').addEventListener('pointerup',()=>ty=null);
function vfo(c){cmd(c,'FA;,FB;,MD0;')}

// ---------- modelli: bande, modi, filtri, ATT/AMP ----------
const BHF=[["160",0,1800000,2000000],["80",1,3500000,4000000],["40",3,7000000,7300000],["30",4,10100000,10150000],["20",5,14000000,14350000],["17",6,18068000,18168000],
 ["15",7,21000000,21450000],["12",8,24890000,24990000],["10",9,28000000,29700000],["6",10,50000000,54000000],["GEN",11,0,0],["MW",12,0,0]];
const B991=BHF.concat([["AIR",14,108000000,137000000],["2m",15,144000000,148000000],["70cm",16,430000000,450000000]]);
const MBASE=[["LSB","1"],["USB","2"],["CW-U","3"],["CW-L","7"],["AM","5"],["AM-N","D"],["FM","4"],["FM-N","B"],["DATA-U","C"],["DATA-L","8"],["RTTY-L","6"],["RTTY-U","9"],["DATA-FM","A"]];
const M991=MBASE.concat([["C4FM","E"]]),MNEW=MBASE.concat([["PSK","E"],["DATA-FM-N","F"]]);
const A2=['OFF','ON'],A4=['OFF','6 dB','12 dB','18 dB'],P2=['IPO','AMP'],P3=['IPO','AMP1','AMP2'];
// fmax, prefisso larghezza (SH) e IF shift (IS), larghezza max, IF shift max, livelli ATT/AMP, potenza max
const CFG={
 '891':{fmax:56e6,shP:'SH0',shMax:21,isP:'IS0',isMax:1000,att:A2,amp:P2,pmax:100,bands:BHF,modes:MBASE},
 '991':{fmax:470e6,shP:'SH0',shMax:21,isP:'IS0',isMax:1000,att:A2,amp:P3,pmax:100,bands:B991,modes:M991},
 'dx10':{fmax:75e6,shP:'SH00',shMax:23,isP:'IS00',isMax:1200,att:A4,amp:P3,pmax:100,bands:BHF,modes:MNEW},
 'dx101':{fmax:75e6,shP:'SH00',shMax:21,isP:'IS00',isMax:1200,att:A4,amp:P3,pmax:100,bands:BHF,modes:MNEW},
 '710':{fmax:75e6,shP:'SH00',shMax:23,isP:'IS00',isMax:1200,att:A4,amp:P3,pmax:100,bands:BHF,modes:MNEW}};
let CF=CFG['891'],curModel=null,MN={},BANDS=[],MODES=[];
function buildBM(){
 BANDS=CF.bands.map(b=>b.slice());MODES=CF.modes.map(m=>m.slice());MN={};MODES.forEach(m=>MN[m[1]]=m[0]);
 $('bands').innerHTML='';$('modes').innerHTML='';
 BANDS.forEach(b=>{const e=document.createElement('button');e.textContent=b[0];e.onclick=()=>cmd('BS'+P(b[1],2)+';','FA;,MD0;');b.el=e;$('bands').appendChild(e)});
 MODES.forEach(m=>{const e=document.createElement('button');e.textContent=m[0];e.onclick=()=>cmd('MD0'+m[1]+';','MD0;,SH0;,NA0;');m.el=e;$('modes').appendChild(e)});
}

// ---------- controlli ----------
// slider: [etichetta, chiave stato, min, max, passo, set(v), lettura, mostra(v)]
const SL1=[["Potenza W","pc",5,100,1,v=>'PC'+P(v,3)+';','PC;'],["Volume AF","ag",0,255,1,v=>'AG0'+P(v,3)+';','AG0;'],["RF gain","rg",0,255,1,v=>'RG0'+P(v,3)+';','RG0;'],
 ["Squelch","sq",0,100,1,v=>'SQ0'+P(v,3)+';','SQ0;'],["Mic gain","mg",0,100,1,v=>'MG'+P(v,3)+';','MG;']];
const SL2=[["Larghezza","sh",0,21,1,v=>CF.shP+P(v,2)+';','SH0;',v=>'#'+v],["IF shift","is",-1000,1000,20,v=>CF.isP+(v<0?'-':'+')+P(v,4)+';','IS0;',v=>v+' Hz'],
 ["NB livello","nl",0,10,1,v=>'NL0'+P(v,3)+';','NL0;'],["NR livello","rl",1,15,1,v=>'RL0'+P(v,2)+';','RL0;'],
 ["Notch freq","bpF",1,320,1,v=>'BP01'+P(v,3)+';','BP01;',v=>(v*10)+' Hz'],["Contour freq","coF",10,3200,10,v=>'CO01'+P(v,4)+';','CO01;',v=>v+' Hz']];
const SL3=[["CW velocita'","ks",4,60,1,v=>'KS'+P(v,3)+';','KS;',v=>v+' wpm'],["CW pitch","kp",0,75,1,v=>'KP'+P(v,2)+';','KP;',v=>(300+10*v)+' Hz']];
// interruttori: [etichetta, chiave, comando on, comando off, lettura]
const TG1=[["Narrow","na","NA01;","NA00;","NA0;,SH0;"]];
const TG2=[["NB","nb","NB01;","NB00;","NB0;"],["DNR","nr","NR01;","NR00;","NR0;"],["DNF","bc","BC01;","BC00;","BC0;"],
 ["Notch","bpOn","BP00001;","BP00000;","BP00;"],["Contour","coOn","CO000001;","CO000000;","CO00;"],["APF","apfOn","CO020001;","CO020000;","CO02;"]];
const TG3=[["VOX","vx","VX1;","VX0;","VX;"],["Tuner","ac","AC001;","AC000;","AC;"]];
const AGC=[["OFF",0],["FAST",1],["MID",2],["SLOW",3],["AUTO",4]];
const allSl=[],allTg=[];
function mkSl(list,host){list.forEach(s=>{const d=document.createElement('div');d.className='sl';
 d.innerHTML='<label>'+s[0]+'</label><input type="range" min="'+s[2]+'" max="'+s[3]+'" step="'+s[4]+'"><span>-</span>';
 const r=d.querySelector('input'),sp=d.querySelector('span');let t=0;
 const show=v=>sp.textContent=s[7]?s[7](+v):v;
 r.addEventListener('pointerdown',()=>dragging=r);r.addEventListener('pointerup',()=>setTimeout(()=>{if(dragging==r)dragging=null},800));
 r.addEventListener('input',()=>{show(r.value);clearTimeout(t);t=setTimeout(()=>cmd(s[5](+r.value),s[6]),150)});
 r.addEventListener('change',()=>{clearTimeout(t);cmd(s[5](+r.value),s[6])});
 allSl.push({s,r,show});$(host).appendChild(d)})}
function mkTg(list,host){list.forEach(t=>{const e=document.createElement('button');e.textContent=t[0];
 e.onclick=()=>{const on=st[t[1]]>0;cmd(on?t[3]:t[2],t[4])};allTg.push({t,e});$(host).appendChild(e)})}
// ATT e IPO/AMP: un tocco passa al livello successivo (2 o 4 livelli secondo la radio)
const bAtt=document.createElement('button'),bAmp=document.createElement('button');
bAtt.onclick=()=>{const n=CF.att.length;cmd('RA0'+(((st.ra>=0?st.ra:0)+1)%n)+';','RA0;')};
bAmp.onclick=()=>{const n=CF.amp.length;cmd('PA0'+(((st.pa>=0?st.pa:0)+1)%n)+';','PA0;')};
$('tg1').append(bAmp,bAtt);
mkSl(SL1,'sliders');mkSl(SL2,'sliders2');mkSl(SL3,'sliders3');mkTg(TG1,'tg1');mkTg(TG2,'tg2');mkTg(TG3,'tg3');
{const e=document.createElement('button');e.textContent='TUNE';e.className='warn';e.onclick=()=>{if(confirm(L('Avviare l\'accordatura del tuner esterno? La radio trasmette una portante.')))cmd('AC002;','AC;')};$('tg3').appendChild(e)}
AGC.forEach(a=>{const e=document.createElement('button');e.textContent=a[0];e.onclick=()=>cmd('GT0'+a[1]+';','GT0;');a.el=e;$('agc').appendChild(e)});
function tog(k){const on=st.lk>0;cmd(on?'LK0;':'LK1;','LK;')}
function slLimits(){allSl.forEach(o=>{const k=o.s[1];
 if(k=='sh')o.r.max=CF.shMax;if(k=='is'){o.r.min=-CF.isMax;o.r.max=CF.isMax}if(k=='pc')o.r.max=CF.pmax})}
// cambio di modello: bande, modi, limiti e tabella del menu
function applyModel(m,mname){
 curModel=m;CF=CFG[m]||CFG['891'];CF=Object.assign({},CF);if(mname=='FTDX101MP')CF.pmax=200;
 buildBM();slLimits();
 MENUDEF=null;MENU=[];curG=-1;exv={};exg=-1;renderMenu(true);mkTabs();
 if(m){const sc=document.createElement('script');sc.src='/menu.js?m='+m;sc.onload=()=>{if(window.MENUDEF&&MENUDEF.model==curModel){MENU=MENUDEF.items;mkTabs();renderMenu(true)}};document.body.appendChild(sc)}
}
buildBM();

// ---------- aggiornamento stato ----------
function bar(id,v){$(id).style.width=Math.max(0,Math.min(100,v/255*100))+'%'}
function sUnits(v){if(v<=130)return 'S'+Math.round(v/130*9);return 'S9+'+Math.round((v-130)/125*60)+' dB'}
async function poll(){
 const s=await api('state');if(!s)return;st=s;
 $('dot').style.background=s.ok?'var(--ok)':(s.usb?'var(--ac)':'var(--bad)');
 if((s.model||null)!==curModel)applyModel(s.model||null,s.mname);
 $('msg').textContent=s.ok?(s.mname?s.mname+L(' collegata'):(s.id?L('Radio non riconosciuta (ID ')+s.id+L('): solo controlli di base'):L('Nessuna risposta CAT'))):(s.usb?(s.msg||L('Nessuna risposta CAT')):L('Radio non collegata alla USB-A del Tab5'));
 const beta=!!(s.ok&&s.model&&s.model!='891');$('beta').style.display=beta?'inline':'none';$('beta').title=L('beta: non ancora provata su questa radio');
 if(s.lang&&s.lang!=lang)applyLang(s.lang);
 $('txb').style.display=s.tx?'inline':'none';
 $('fwv').textContent='YaesuTab '+s.fw+' - IU1OLR - '+s.net;$('wInfo').textContent=s.net;
 if(s.fa&&ty==null)$('freq').textContent=fmtF(s.fa);
 $('mode').textContent=MN[s.md]||'-';$('fb').textContent='VFO-B '+(s.fb?fmtF(s.fb):'-');
 BANDS.forEach(b=>b.el.classList.toggle('on',s.fa>=b[2]&&s.fa<=b[3]));
 MODES.forEach(m=>m.el.classList.toggle('on',s.md==m[1]));
 AGC.forEach(a=>a.el.classList.toggle('on',a[1]==4?s.gt>=4:s.gt==a[1]));
 $('bLK').classList.toggle('on',s.lk>0);
 allTg.forEach(o=>o.e.classList.toggle('on',s[o.t[1]]>0));
 bAtt.textContent='ATT: '+(s.ra>=0?(CF.att[s.ra]||s.ra):'-');bAtt.classList.toggle('on',s.ra>0);
 bAmp.textContent=s.pa>=0?(CF.amp[s.pa]||('AMP'+s.pa)):'IPO / AMP';bAmp.classList.toggle('on',s.pa>0);
 allSl.forEach(o=>{const v=s[o.s[1]];if(v==null||v<-9000||(v<0&&o.s[2]>=0))return;if(dragging!==o.r&&document.activeElement!==o.r){o.r.value=v;o.show(v)}});
 $('mRX').style.display=s.tx?'none':'block';$('mTX').style.display=s.tx?'block':'none';
 pMark();
 bar('mS',s.sm);$('vS').textContent=sUnits(s.sm)+' ('+s.sm+')';bar('mPO',s.po);bar('mSWR',s.swr);bar('mALC',s.alc);
 if(s.exg!=exg){exg=s.exg;const r=await api('exv');if(r&&r.m===curModel){exv=r.v;renderMenu(false)}}
 const c=await api('console?from='+conFrom);
 if(c&&c.t){const p=$('con');p.textContent+=c.t;if(p.textContent.length>20000)p.textContent=p.textContent.slice(-15000);p.scrollTop=p.scrollHeight}if(c)conFrom=c.next;
}
setInterval(poll,450);

// ---------- menu radio (EX) ----------
// tabella del modello caricata da /menu.js: MENUDEF={model,name,exLen,items,groups,nowrite,norestore}
// voce: [codice, NOME, cifre, tipo, descrIT?, descrEN?]
// tipi: ['L',[opzioni],base] | ['N',min,max,passo,unita',divisore] | ['S',min,max,unita',passo] | ['F',codMax,base,passo,unita']
var MENUDEF=null;let MENU=[];
function optList(t){if(t[0]=='L')return t[1].map((o,i)=>[i+(t[2]||0),o]);
 if(t[0]=='F'){const a=[[0,'OFF']];for(let n=1;n<=t[1];n++)a.push([n,(t[2]+(n-1)*t[3])+' '+t[4]]);return a}return null}
function enc(m,v){const t=m[3],d=m[2];if(t[0]=='S')return (v<0?'-':'+')+P(v,d-1);return P(v,d)}
function dec(m,s){return parseInt(s,10)}
function fmtCode(c){return c.length==4?c.slice(0,2)+'-'+c.slice(2):c.length==6?c.slice(0,2)+'-'+c.slice(2,4)+'-'+c.slice(4):c}
function grpName(g){return (MENUDEF&&MENUDEF.exLen==4?g[0].slice(0,2)+' ':'')+(lang=='en'?g[3]:g[2])}
function mkTabs(){$('mtabs').innerHTML='';
 if(!MENUDEF||MENUDEF.model!==curModel){$('mnote').textContent=L('Menu disponibile quando la radio e\' riconosciuta.');return}
 MENUDEF.groups.forEach((g,i)=>{const e=document.createElement('button');e.textContent=grpName(g);e.classList.toggle('on',i==curG);e.onclick=()=>openGroup(i);e.dataset.g=i;$('mtabs').appendChild(e)})}
function groupItems(i){const g=MENUDEF&&MENUDEF.groups[i];if(!g)return[];return MENU.filter(m=>m[0]>=g[0]&&m[0]<=g[1])}
function openGroup(i){curG=i;document.querySelectorAll('#mtabs button').forEach(b=>b.classList.toggle('on',+b.dataset.g==i));renderMenu(true);readGroup(i)}
async function readList(list){for(let i=0;i<list.length;i+=12){await api('ex?r='+list.slice(i,i+12).join(','));await sleep(i+12<list.length?900:0)}}
function readGroup(i){if(i<0)return;readList(groupItems(i).map(m=>m[0]))}
function writeItem(m,v){if(MENUDEF.nowrite.includes(m[0])){alert(L('La velocita\' CAT va cambiata dalla radio.'));renderMenu(true);return}
 cmd('EX'+m[0]+enc(m,v)+';','EX'+m[0]+';')}
function renderMenu(full){
 const host=$('mlist');
 if(curG<0||!MENUDEF){host.innerHTML='';return}
 if(full){host.innerHTML='';groupItems(curG).forEach(m=>{
  const d=document.createElement('div');d.className='mi';d.id='m'+m[0];
  const desc=lang=='en'?(m[5]||''):(m[4]||'');
  d.innerHTML='<div><b></b><small></small></div><div class="ctl"></div>';
  d.querySelector('b').textContent=fmtCode(m[0])+' '+m[1];d.querySelector('small').textContent=desc;
  const c=d.querySelector('.ctl'),ol=optList(m[3]);
  if(ol){const s=document.createElement('select');s.innerHTML='<option value="">...</option>'+ol.map(o=>'<option value="'+o[0]+'">'+o[1]+'</option>').join('');
   s.onchange=()=>{if(s.value!=='')writeItem(m,+s.value)};c.appendChild(s)}
  else{const t=m[3],row=document.createElement('div');row.className='row';row.style.margin='0';row.style.flexWrap='nowrap';
   const i=document.createElement('input');i.type='number';i.min=t[1];i.max=t[2];i.step=(t[0]=='S'?(t[4]||1):t[3]);i.style.width='90px';
   const u=document.createElement('span');u.className='note';u.textContent=(t[0]=='N'&&t[5])?'(x'+t[5]+')':(t[0]=='S'?t[3]:t[4]);
   const b=document.createElement('button');b.textContent='OK';b.onclick=()=>{let v=parseInt(i.value,10);if(isNaN(v))return;v=Math.max(t[1],Math.min(t[2],v));writeItem(m,v)};
   row.append(i,u,b);c.appendChild(row)}
  host.appendChild(d)})}
 groupItems(curG).forEach(m=>{const d=$('m'+m[0]);if(!d)return;const raw=exv[m[0]];if(raw==null)return;const v=dec(m,raw);
  const s=d.querySelector('select');if(s&&document.activeElement!==s){s.value=String(v)}
  const i=d.querySelector('input');if(i&&document.activeElement!==i){i.value=v}})
}

// ---------- profilo: salva e carica tutto il menu ----------
async function backup(){
 if(!MENUDEF){alert(L('Menu disponibile quando la radio e\' riconosciuta.'));return}
 $('mnote').textContent=L('Lettura di tutto il menu dalla radio...');
 await readList(MENU.map(m=>m[0]));await sleep(1500);
 const r=await api('exv');if(!r){$('mnote').textContent=L('Errore di lettura');return}
 const v={};let n=0;MENU.forEach(m=>{if(r.v[m[0]]!=null){v[m[0]]=r.v[m[0]];n++}});
 const name=prompt(L('Nome del profilo (es. POTA SSB, FT8, CW portatile):'),MENUDEF.name);if(name===null){$('mnote').textContent='';return}
 const o={app:'YaesuAdv',model:MENUDEF.model,radio:st.mname||MENUDEF.name,name:name,date:new Date().toISOString(),values:v};
 const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(o,null,1)],{type:'application/json'}));
 a.download='YaesuAdv_'+String(o.radio).replace(/[^A-Za-z0-9_-]+/g,'')+'_'+name.replace(/[^A-Za-z0-9_-]+/g,'_')+'.json';a.click();
 $('mnote').textContent=L('Profilo salvato: ')+n+' / '+MENU.length;
}
async function restore(inp){
 const f=inp.files[0];inp.value='';if(!f)return;
 let o;try{o=JSON.parse(await f.text())}catch(e){alert(L('File non valido'));return}
 if(!o||!o.values){alert(L('File non valido'));return}
 if(!MENUDEF){alert(L('Menu disponibile quando la radio e\' riconosciuta.'));return}
 const fm=o.model||(o.app=='891Adv'?'891':'');          // profili salvati con 891Adv: FT-891
 if(fm!==MENUDEF.model){alert(L('Questo profilo e\' di un\'altra radio: ')+(o.radio||fm||'?'));return}
 const keys=Object.keys(o.values).filter(k=>!MENUDEF.norestore.includes(k)&&MENU.some(m=>m[0]==k)&&/^[+-]?\d{1,5}$/.test(o.values[k]));
 if(!confirm(L('Caricare il profilo')+' "'+(o.name||'')+'" ('+keys.length+') ?\n'+L('CAT RATE / TOT / RTS non vengono toccati.')))return;
 for(let i=0;i<keys.length;i++){$('mnote').textContent=L('Scrittura ')+(i+1)+' / '+keys.length+'...';
  await cmd('EX'+keys[i]+o.values[keys[i]]+';');await sleep(90)}
 $('mnote').textContent=L('Profilo caricato. Rilettura...');await readList(keys);
 $('mnote').textContent=L('Profilo caricato:')+' "'+(o.name||'')+'"';
}

// ---------- memorie rapide ----------
const PN=6;let presets=[],pEditing=false,pBtns=[];
function parseF(t){const v=parseFloat(String(t).replace(',','.'));if(!v)return 0;const hz=Math.round(v<100?v*1e6:v*1e3);return hz>=30000&&hz<=56000000?hz:0}
function fmtM(hz){let s=(hz/1e6).toFixed(6).replace(/0+$/,'');if(s.endsWith('.'))s+='0';return s}
async function pLoad(){const r=await api('presets');presets=Array.isArray(r)?r.slice(0,PN):[];while(presets.length<PN)presets.push({});pRender()}
function pRender(){
 const h=$('pbtn');h.innerHTML='';pBtns=[];
 presets.forEach((p,i)=>{const b=document.createElement('button');b.className='pb';
  if(p.f){b.innerHTML='<b></b><small></small>';b.querySelector('b').textContent=p.n||('M'+(i+1));
   b.querySelector('small').textContent=fmtM(p.f)+' '+(MN[p.m]||'')+(p.p?' - '+p.p+' W':'');b.onclick=()=>pGo(p)}
  else{b.textContent='M'+(i+1)+' - '+L('vuota');b.disabled=true;b.style.opacity=.45}
  pBtns.push(b);h.appendChild(b)});
 $('pEditB').textContent=pEditing?L('Chiudi modifica'):L('Modifica');
 $('pedit').style.display=pEditing?'block':'none';if(pEditing)pEditRender();pMark()}
function pMark(){pBtns.forEach((b,i)=>{const p=presets[i];b.classList.toggle('on',!!(p&&p.f&&st.fa==p.f&&st.md==p.m))})}
async function pGo(p){await cmd('FA'+P(p.f,9)+';','FA;');await cmd('MD0'+p.m+';','MD0;,SH0;,NA0;');if(p.p)await cmd('PC'+P(p.p,3)+';','PC;')}
function pEdit(on){pEditing=on;pRender()}
function pEditRender(){
 const h=$('pedit');h.innerHTML='';
 presets.forEach((p,i)=>{const d=document.createElement('div');d.className='prow';
  d.innerHTML='<b>M'+(i+1)+'</b><input class="pn" maxlength="14"><input class="pf" inputmode="decimal"><select class="pm"></select><input class="pp" type="number" min="5" max="100" inputmode="numeric"><button class="pr"></button><button class="px" title="X">&#x2715;</button>';
  const q=c=>d.querySelector(c);
  q('.pn').placeholder=L('Nome');q('.pn').value=p.n||'';
  q('.pf').placeholder=L('MHz o kHz');q('.pf').value=p.f?fmtM(p.f):'';
  q('.pm').innerHTML=MODES.map(m=>'<option value="'+m[1]+'">'+m[0]+'</option>').join('');q('.pm').value=p.m||'2';
  q('.pp').placeholder='W';q('.pp').value=p.p||'';
  q('.pr').textContent=L('Da radio');q('.pr').onclick=()=>{if(st.fa){q('.pf').value=fmtM(st.fa);if(MN[st.md])q('.pm').value=st.md}};
  q('.px').onclick=()=>{q('.pn').value='';q('.pf').value='';q('.pp').value=''};
  h.appendChild(d)});
 const n=document.createElement('p');n.className='note';n.textContent=L('Potenza vuota = resta quella della radio. "Da radio" copia frequenza e modo attuali.');h.appendChild(n);
 const b=document.createElement('button');b.className='w';b.textContent=L('Salva memorie');b.onclick=pSave;h.appendChild(b);
}
async function pSave(){
 const out=[];const rows=[...$('pedit').querySelectorAll('.prow')];
 for(let i=0;i<rows.length;i++){const r=rows[i],q=c=>r.querySelector(c);
  const ft=q('.pf').value.trim(),pt=q('.pp').value.trim();
  if(!ft){out.push({});continue}
  const f=parseF(ft);if(!f){alert(L('Frequenza non valida: memoria ')+(i+1));return}
  let pw=0;if(pt){pw=parseInt(pt,10);if(!(pw>=5&&pw<=100)){alert(L('Potenza 5-100 W o vuota: memoria ')+(i+1));return}}
  const o={n:q('.pn').value.trim().slice(0,14),f:f,m:q('.pm').value};if(pw)o.p=pw;out.push(o)}
 try{const r=await fetch('/api/presets',{method:'POST',body:JSON.stringify(out)});if(!r.ok)throw 0}catch(e){alert(L('Errore di salvataggio'));return}
 presets=out;pEditing=false;pRender();
}
try{if(localStorage.getItem('yapdet')=='1')$('pdet').open=true}catch(e){}
$('pdet').addEventListener('toggle',()=>{try{localStorage.setItem('yapdet',$('pdet').open?'1':'0')}catch(e){}});
pLoad();

applyLang('it');poll();

// ---------- WiFi ----------
async function wscan(){$('wList').textContent=L('Ricerca...');const r=await api('wifiscan');$('wList').innerHTML='';if(!r)return;
 r.forEach(n=>{const b=document.createElement('button');b.style.margin='2px';b.textContent=n.ssid+' ('+n.rssi+')';b.onclick=()=>$('wS').value=n.ssid;$('wList').appendChild(b)})}
function wsave(){const s=$('wS').value;if(!s)return;api('wifi?ssid='+encodeURIComponent(s)+'&pass='+encodeURIComponent($('wP').value));alert(L('Salvato. Il Tab5 si riavvia e si collega a ')+s+L('. Poi apri http://yaesutab.local oppure l\'IP che compare sul Tab5.'))}
</script></body></html>)HTMLPAGE";
