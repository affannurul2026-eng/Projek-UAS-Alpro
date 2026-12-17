/* K06 demo web statis - logika mengikuti spesifikasi C++17 (bukan backend C++). */
const CSV_TEXT = `id,nama_fiktif,urgency_level,severity_level,vulnerability_level,waiting_minutes,service_need_level,resource_available_units,status,alasan_status,data_origin,seed
K06-001,DanuFiktif,0,0,0,0,0,20,VALID,,SYNTHETIC,42
K06-002,BimaFiktif,4,4,4,180,4,0,VALID,,SYNTHETIC,42
K06-003,SariFiktif,1,1,1,28,1,9,VALID,,SYNTHETIC,42
K06-004,NadiaFiktif,2,2,2,78,2,8,VALID,,SYNTHETIC,42
K06-005,RakaFiktif,0,0,0,8,0,13,VALID,,SYNTHETIC,42
K06-006,MikaFiktif,4,3,3,62,4,2,VALID,,SYNTHETIC,42
K06-007,WulanFiktif,3,4,4,126,3,6,VALID,,SYNTHETIC,42
K06-008,PutriFiktif,2,3,2,66,2,5,VALID,,SYNTHETIC,42
K06-009,HanaFiktif,1,0,1,37,0,10,VALID,,SYNTHETIC,42
K06-010,ArgaFiktif,2,1,2,57,2,8,VALID,,SYNTHETIC,42
K06-011,ArunaFiktif,2,2,2,57,2,7,VALID,,SYNTHETIC,42
K06-012,RizalFiktif,2,2,2,57,2,7,VALID,,SYNTHETIC,42
K06-013,FarahFiktif,2,3,1,60,3,6,VALID,,SYNTHETIC,42
K06-014,IntanFiktif,3,3,3,66,3,0,VALID,,SYNTHETIC,42
K06-015,ZahraFiktif,4,4,3,90,4,1,VALID,,SYNTHETIC,42
K06-016,GilangFiktif,0,1,0,28,1,14,VALID,,SYNTHETIC,42
K06-017,IndraFiktif,2,2,1,32,2,5,VALID,,SYNTHETIC,42
K06-018,GalihFiktif,1,0,1,10,1,10,VALID,,SYNTHETIC,42
K06-019,DewiFiktif,0,1,2,80,1,11,VALID,,SYNTHETIC,42
K06-020,LarasFiktif,4,3,3,63,4,1,VALID,,SYNTHETIC,42
K06-021,FajarFiktif,4,4,3,102,4,1,VALID,,SYNTHETIC,42
K06-022,AgusFiktif,3,2,2,61,3,4,VALID,,SYNTHETIC,42
K06-023,TiaFiktif,0,1,0,28,1,13,VALID,,SYNTHETIC,42
K06-024,BayuFiktif,4,3,3,100,4,1,VALID,,SYNTHETIC,42
K06-025,RaditFiktif,3,3,2,108,4,0,VALID,,SYNTHETIC,42
K06-026,EkaFiktif,3,4,2,64,3,0,VALID,,SYNTHETIC,42
K06-027,YogaFiktif,2,1,2,40,2,10,VALID,,SYNTHETIC,42
K06-028,CitraFiktif,1,2,1,58,2,7,VALID,,SYNTHETIC,42
K06-029,KevinFiktif,1,2,1,58,2,7,VALID,,SYNTHETIC,42
K06-030,JokoFiktif,0,0,2,3,0,17,VALID,,SYNTHETIC,42
`;

let allData = [];
let viewData = [];
let ranking = [];

function toNum(v) { if (v === '' || v === null || v === undefined) return NaN; const n = Number(v); return Number.isFinite(n) ? n : NaN; }
function isIntLevel(v){ return Number.isInteger(v) && v>=0 && v<=4; }

function validateRecord(r) {
  const reasons = [];
  if (!r.id) reasons.push('id kosong');
  if (!r.nama_fiktif) reasons.push('nama_fiktif kosong');
  const levelFields = ['urgency_level','severity_level','vulnerability_level','service_need_level'];
  for (const f of levelFields) {
    if (!Number.isFinite(r[f])) reasons.push(f + ' kosong/non-numerik');
    else if (!isIntLevel(r[f])) reasons.push(f + ' di luar rentang 0-4');
  }
  if (!Number.isFinite(r.waiting_minutes)) reasons.push('waiting_minutes kosong/non-numerik');
  else if (r.waiting_minutes < 0) reasons.push('waiting_minutes negatif');
  if (!Number.isFinite(r.resource_available_units)) reasons.push('resource_available_units kosong/non-numerik');
  else if (r.resource_available_units < 0) reasons.push('resource_available_units negatif');

  let status = 'VALID';
  // mirror C++: missing/empty => DATA_INCOMPLETE, out-of-range => INVALID (checked in order)
  const hasMissing = reasons.some(x => x.includes('kosong') || x.includes('non-numerik'));
  const hasRange = reasons.some(x => x.includes('di luar rentang') || x.includes('negatif'));
  if (hasMissing) status = 'DATA_INCOMPLETE';
  else if (hasRange) status = 'INVALID';
  // if both somehow, missing wins? C++ checks missing first then range sets invalid when parsed; but missing means not parsed/empty.
  // Our check: empty/non-numeric -> missing. If numeric but out of range -> range.
  r.status = status;
  r.alasan_status = reasons.join('; ');
  return r;
}

function parseCsv(text) {
  const lines = text.replace(/\r\n/g,'\n').replace(/\r/g,'\n').split('\n').filter(l => l.length>0);
  if (lines.length < 2) return [];
  const header = lines[0].split(',');
  const out = [];
  for (let i=1;i<lines.length;i++) {
    const cols = lines[i].split(','); // simple CSV (no quoted commas in our dataset)
    const o = {};
    for (let j=0;j<header.length;j++) o[header[j]] = (cols[j] ?? '').trim();
    const r = {
      id:o.id||'', nama_fiktif:o.nama_fiktif||'',
      urgency_level: toNum(o.urgency_level),
      severity_level: toNum(o.severity_level),
      vulnerability_level: toNum(o.vulnerability_level),
      waiting_minutes: toNum(o.waiting_minutes),
      service_need_level: toNum(o.service_need_level),
      resource_available_units: toNum(o.resource_available_units),
      status: o.status||'VALID', alasan_status:o.alasan_status||'', data_origin:o.data_origin||'SYNTHETIC', seed: toNum(o.seed)
    };
    // trust-but-validate status based on content rules
    validateRecord(r);
    out.push(r);
  }
  return out;
}

function skorOrdinalLevel(level){ return (level/4.0)*100.0; }
function skorUrgensi(v,minV,maxV){ if(maxV===minV) return 50.0; return 100.0*(v-minV)/(maxV-minV); }
function skorBiaya(v,minV,maxV){ if(maxV===minV) return 50.0; return 100.0*(maxV-v)/(maxV-minV); }
function hitungM1(c){ return 0.50*skorOrdinalLevel(c.urgency_level)+0.30*skorOrdinalLevel(c.severity_level)+0.20*skorOrdinalLevel(c.vulnerability_level); }
function hitungM2(c,ctx){ return 0.40*skorUrgensi(c.waiting_minutes,ctx.minW,ctx.maxW)+0.40*skorOrdinalLevel(c.service_need_level)+0.20*skorBiaya(c.resource_available_units,ctx.minR,ctx.maxR); }

function computeAll() {
  // find min/max among VALID only (mirrors C++)
  let minW=Infinity,maxW=-Infinity,minR=Infinity,maxR=-Infinity, hasValid=false;
  for (const c of allData) {
    if (c.status !== 'VALID') { c.m1=c.m2=c.s=NaN; continue; }
    hasValid=true;
    if (c.waiting_minutes<minW) minW=c.waiting_minutes;
    if (c.waiting_minutes>maxW) maxW=c.waiting_minutes;
    if (c.resource_available_units<minR) minR=c.resource_available_units;
    if (c.resource_available_units>maxR) maxR=c.resource_available_units;
  }
  const ctx={minW,maxW,minR,maxR};
  for (const c of allData) {
    if (c.status !== 'VALID') continue;
    c.m1 = hitungM1(c);
    c.m2 = hitungM2(c,ctx);
    c.s = 0.50*c.m1 + 0.50*c.m2;
  }
  // build ranking (VALID only) - selection sort manual (descending S, M1, ID asc)
  const arr = allData.filter(c => c.status==='VALID').map(c => ({...c}));
  // selection sort
  for (let i=0;i<arr.length-1;i++){
    let best=i;
    for (let j=i+1;j<arr.length;j++){
      if (lebihPrioritas(arr[j], arr[best])) best=j;
    }
    if (best!==i){ const t=arr[i]; arr[i]=arr[best]; arr[best]=t; }
  }
  ranking = arr.map((c,idx)=>({rank:idx+1, ...c}));
  return hasValid;
}

function lebihPrioritas(a,b){
  if (a.s !== b.s) return a.s > b.s;
  if (a.m1 !== b.m1) return a.m1 > b.m1;
  return a.id < b.id; // asc
}

function fmt(x){ return Number.isFinite(x) ? x.toFixed(2) : '-'; }
function esc(s){ return String(s).replace(/[&<>"]/g, m=>({ '&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;' }[m])); }

function render() {
  const tbody = document.getElementById('tbodyData');
  tbody.innerHTML = viewData.map(c => {
    const cls = c.status==='VALID'?'st-valid':(c.status==='DATA_INCOMPLETE'?'st-incomplete':'st-invalid');
    return `<tr>
      <td>${esc(c.id)}</td><td>${esc(c.nama_fiktif)}</td>
      <td>${numCell(c.urgency_level)}</td><td>${numCell(c.severity_level)}</td><td>${numCell(c.vulnerability_level)}</td>
      <td>${numCell(c.waiting_minutes)}</td><td>${numCell(c.service_need_level)}</td><td>${numCell(c.resource_available_units)}</td>
      <td class="${cls}">${esc(c.status)}</td><td class="reason">${esc(c.alasan_status||'')}</td>
      <td>${fmt(c.m1)}</td><td>${fmt(c.m2)}</td><td>${fmt(c.s)}</td>
    </tr>`;
  }).join('');
  const tr = document.getElementById('tbodyRank');
  tr.innerHTML = ranking.map(r => `<tr><td>${r.rank}</td><td>${esc(r.id)}</td><td>${esc(r.nama_fiktif)}</td><td>${fmt(r.m1)}</td><td>${fmt(r.m2)}</td><td>${fmt(r.s)}</td></tr>`).join('');
  updateStats();
}
function numCell(v){ return Number.isFinite(v) ? (Number.isInteger(v)? String(v):String(v)) : '<span class="muted">-</span>'; }

function updateStats(){
  const total=allData.length;
  const valid=allData.filter(c=>c.status==='VALID').length;
  const inc=allData.filter(c=>c.status==='DATA_INCOMPLETE').length;
  const inv=allData.filter(c=>c.status==='INVALID').length;
  document.getElementById('statTotal').textContent=total;
  document.getElementById('statValid').textContent=valid;
  document.getElementById('statIncomplete').textContent=inc;
  document.getElementById('statInvalid').textContent=inv;
  document.getElementById('statRanked').textContent=ranking.length;
}

function setMsg(text, kind='info'){
  const el=document.getElementById('message'); el.textContent=text; el.className='message '+kind;
}

function applyFilter(){
  const f=document.getElementById('filterStatus').value;
  viewData = allData.filter(c => f==='ALL' ? true : c.status===f);
  render();
}

document.getElementById('btnLoad').addEventListener('click', ()=>{
  allData = parseCsv(CSV_TEXT);
  ranking = [];
  // reset scores
  for(const c of allData){ c.m1=c.m2=c.s=NaN; }
  viewData = [...allData];
  setMsg(`Dataset dimuat: ${allData.length} record (sintetis). Klik "Hitung Skor & Ranking".`, 'ok');
  applyFilter();
});

document.getElementById('btnScore').addEventListener('click', ()=>{
  if(allData.length===0){ setMsg('Muat data dulu.', 'warn'); return; }
  const has = computeAll();
  applyFilter();
  if(!has) setMsg('Tidak ada record VALID untuk dihitung.', 'warn');
  else setMsg(`Skor dihitung. Ranking berisi ${ranking.length} record VALID (DATA_INCOMPLETE/INVALID dikecualikan).`, 'ok');
});

document.getElementById('btnSearchId').addEventListener('click', ()=>{
  const q=document.getElementById('searchId').value.trim();
  if(!q){ setMsg('Masukkan ID.', 'warn'); return; }
  // linear search manual
  let found=null;
  for(let i=0;i<allData.length;i++){ if(allData[i].id===q){ found=allData[i]; break; } }
  if(found){ viewData=[found]; render(); setMsg(`Ditemukan (linear search): ${found.id} - ${found.nama_fiktif} [${found.status}]`, 'ok'); }
  else { viewData=[]; render(); setMsg(`ID '${q}' tidak ditemukan.`, 'warn'); }
});

document.getElementById('btnSearchName').addEventListener('click', ()=>{
  const q=document.getElementById('searchName').value.trim().toLowerCase();
  if(!q){ setMsg('Masukkan nama.', 'warn'); return; }
  const res=[];
  for(let i=0;i<allData.length;i++){ if(allData[i].nama_fiktif.toLowerCase().includes(q)) res.push(allData[i]); }
  viewData=res; render();
  setMsg(res.length?`Ditemukan ${res.length} record (linear search nama).`:`Nama '${q}' tidak ditemukan.`, res.length?'ok':'warn');
});

document.getElementById('btnReset').addEventListener('click', ()=>{ document.getElementById('searchId').value=''; document.getElementById('searchName').value=''; document.getElementById('filterStatus').value='ALL'; viewData=[...allData]; render(); setMsg('Tampilan direset.','info'); });
document.getElementById('filterStatus').addEventListener('change', applyFilter);

document.getElementById('formAdd').addEventListener('submit', (e)=>{
  e.preventDefault();
  const fd=new FormData(e.target);
  const r={
    id:String(fd.get('id')||'').trim(),
    nama_fiktif:String(fd.get('nama_fiktif')||'').trim(),
    urgency_level: toNum(fd.get('urgency_level')),
    severity_level: toNum(fd.get('severity_level')),
    vulnerability_level: toNum(fd.get('vulnerability_level')),
    waiting_minutes: toNum(fd.get('waiting_minutes')),
    service_need_level: toNum(fd.get('service_need_level')),
    resource_available_units: toNum(fd.get('resource_available_units')),
    data_origin:'SYNTHETIC', seed:42
  };
  // empty string from number input becomes NaN via toNum('') -> NaN which is good (treated as missing)
  // but FormData gives "" for empty; toNum handles.
  validateRecord(r);
  // replace if same ID exists
  let idx=-1; for(let i=0;i<allData.length;i++){ if(allData[i].id===r.id){ idx=i; break; } }
  if(idx>=0) allData[idx]=r; else allData.push(r);
  // invalidate ranking (must recompute)
  ranking=[]; for(const c of allData){ if(c.status!=='VALID'){ c.m1=c.m2=c.s=NaN; } else { c.m1=c.m2=c.s=NaN; } }
  viewData=[...allData]; render();
  setMsg(`Record ${r.id} disimpan (status: ${r.status}${r.alasan_status?'; alasan: '+r.alasan_status:''}). Hitung ulang skor untuk memperbarui ranking.`, r.status==='VALID'?'ok':'warn');
  e.target.reset();
});
