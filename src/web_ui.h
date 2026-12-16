#pragma once

static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>赛博鱼缸 Pro</title>
<style>
  :root{--bg:#09111a;--card:#101c28;--bd:#1e3448;--acc:#5ce1b8;--acc2:#2a9d8f;--txt:#e8f1f5;--mut:#7c97aa;--dng:#e05a6d}
  *{box-sizing:border-box;font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif}
  body{margin:0;background:var(--bg);color:var(--txt);padding:12px 12px 76px}
  .wrap{max-width:440px;margin:0 auto}
  .hdr{display:flex;justify-content:space-between;align-items:center;margin-bottom:10px}
  .hdr h2{margin:0;font-size:18px;color:var(--acc)}
  .pill{font-size:12px;background:#152838;border:1px solid var(--bd);padding:4px 10px;border-radius:99px;color:var(--mut)}
  .card{background:var(--card);border:1px solid var(--bd);border-radius:14px;padding:14px;margin-bottom:12px}
  .row{display:flex;gap:8px;align-items:center;justify-content:space-between}
  .btn{border:none;border-radius:10px;padding:10px 14px;font-size:14px;font-weight:600;cursor:pointer;color:#06131a;background:var(--acc);transition:.15s}
  .btn:active{transform:scale(.97)}
  .btn-sec{background:#182b3b;color:var(--txt);border:1px solid var(--bd)}
  .btn-dng{background:#2d161e;color:#ff8a98;border:1px solid #592632}
  .btn-sm{padding:6px 10px;font-size:12px;border-radius:8px}
  .bar-bg{height:7px;background:#0a131c;border-radius:99px;overflow:hidden;margin:6px 0}
  .bar-fg{height:100%;background:linear-gradient(90deg,var(--acc2),var(--acc));border-radius:99px;transition:.3s}
  .bar-hun{background:linear-gradient(90deg,#e07a38,#f4b942)}
  .pet{background:#0c1722;border:1px solid var(--bd);border-radius:12px;padding:12px;margin-top:10px}
  .pet-top{display:flex;justify-content:space-between;align-items:center;margin-bottom:6px}
  .pet-name{font-weight:700;font-size:15px}
  .pet-sub{font-size:12px;color:var(--mut)}
  .grid{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-top:8px}
  .chip{background:#0d1824;border:1px solid var(--bd);border-radius:10px;padding:9px 4px;text-align:center;font-size:13px;cursor:pointer;color:var(--txt)}
  .chip.on{border-color:var(--acc);background:#122e33;color:var(--acc);font-weight:600}
  .cols{display:grid;grid-template-columns:repeat(5,1fr);gap:8px;margin-top:8px}
  .col-btn{display:flex;flex-direction:column;align-items:center;gap:4px;background:#0d1824;border:1px solid var(--bd);border-radius:10px;padding:8px 2px;font-size:11px;cursor:pointer;color:var(--mut)}
  .col-btn.on{border-color:var(--acc);color:var(--acc)}
  .dot{width:18px;height:18px;border-radius:50%;border:1px solid rgba(255,255,255,.25)}
  .nav{position:fixed;bottom:0;left:0;right:0;background:#0b1520;border-top:1px solid var(--bd);display:flex;justify-content:space-around;padding:8px 0 10px}
  .nav button{background:none;border:none;color:var(--mut);font-size:13px;font-weight:600;padding:6px 18px;border-radius:10px;cursor:pointer}
  .nav button.on{color:var(--acc);background:#132633}
  .hide{display:none}
  input[type=text],input[type=password]{width:100%;padding:10px;border-radius:10px;border:1px solid var(--bd);background:#09111a;color:var(--txt);margin-top:8px;font-size:14px}
  input[type=range]{width:100%;accent-color:var(--acc);margin:10px 0}
</style>
</head>
<body>
<div class="wrap">
  <div class="hdr">
    <h2>赛博鱼缸 Pro</h2>
    <span class="pill" id="scenePill">水草溪流</span>
  </div>

  <!-- TAB 0: 鱼缸 -->
  <div id="tab0">
    <div class="card">
      <div class="row">
        <div>
          <div style="font-size:13px;color:var(--mut)">溶氧度 <b id="oxyVal" style="color:var(--acc)">85%</b></div>
        </div>
        <div class="row">
          <button class="btn btn-sec btn-sm" id="airBtn" onclick="api('/api/air')">开启打氧</button>
          <button class="btn btn-sm" onclick="api('/api/feed')">投喂饲料</button>
        </div>
      </div>
      <div class="bar-bg"><div class="bar-fg" id="oxyBar" style="width:85%"></div></div>
    </div>

    <div class="card">
      <div class="row">
        <span style="font-weight:700">当前宠物 (<span id="petCnt">0</span>/6)</span>
        <button class="btn btn-sec btn-sm" onclick="goTab(1)">+ 添加宠物</button>
      </div>
      <div id="petList"></div>
    </div>
  </div>

  <!-- TAB 1: 添加宠物 -->
  <div id="tab1" class="hide">
    <div class="card">
      <div class="row">
        <span style="font-weight:700">选择品种</span>
        <button class="btn btn-sec btn-sm" onclick="api('/api/ysy');goTab(0)">一键《有兽焉》全明星</button>
      </div>
      <div class="grid" id="spGrid"></div>

      <div style="font-weight:700;margin-top:14px">选择颜色</div>
      <div class="cols" id="colGrid"></div>

      <input type="text" id="petName" maxlength="12" placeholder="起个昵称（留空则用默认品种名）">
      <button class="btn" style="width:100%;margin-top:12px" onclick="addPet()">放入鱼缸</button>
    </div>
  </div>

  <!-- TAB 2: 场景与设置 -->
  <div id="tab2" class="hide">
    <div class="card">
      <div style="font-weight:700">棱镜像素场景</div>
      <div class="grid" id="scGrid"></div>
    </div>
    <div class="card">
      <div class="row">
        <span style="font-weight:700">屏幕亮度</span>
        <span id="briVal" style="color:var(--acc)">220</span>
      </div>
      <input type="range" id="briRange" min="20" max="255" value="220"
        oninput="document.getElementById('briVal').innerText=this.value"
        onchange="api('/api/bri?v='+this.value)">
      <div class="row" style="margin-top:6px">
        <button class="btn btn-sec" style="flex:1" onclick="api('/api/rot')">棱镜方向 (<span id="rotVal">4</span>)</button>
        <button class="btn btn-sec" style="flex:1" onclick="api('/api/inv')">反色切换</button>
      </div>
      <button class="btn btn-sec" style="width:100%;margin-top:8px" id="clkBtn" onclick="api('/api/clk')">时钟与天气挂件: 开</button>
    </div>
    <div class="card">
      <div class="row">
        <span style="font-weight:700">天气地区 (中央气象台)</span>
        <span class="pill" id="stnPill">MEcHR</span>
      </div>
      <div class="grid" style="margin-top:8px">
        <div class="chip" onclick="setStn('MEcHR')">南海区</div>
        <div class="chip" onclick="setStn('YOyIv')">佛山市</div>
        <div class="chip" onclick="setStn('cgdeV')">顺德区</div>
        <div class="chip" onclick="setStn('DwzZf')">广州市</div>
        <div class="chip" onclick="setStn('AhpEU')">深圳市</div>
        <div class="chip" onclick="setStn('cqsJg')">东莞市</div>
      </div>
      <div class="row" style="margin-top:8px">
        <input type="text" id="stnInput" maxlength="12" placeholder="自定义站点ID (如 MEcHR)" style="margin-top:0;flex:1">
        <button class="btn btn-sm" onclick="setStn(document.getElementById('stnInput').value.trim())">保存</button>
      </div>
    </div>
    <div class="card">
      <div class="row">
        <span style="font-weight:700">连接家庭 Wi-Fi</span>
        <span class="pill" id="ipPill">AP 模式</span>
      </div>
      <input type="text" id="wifiSsid" maxlength="32" placeholder="输入 2.4G Wi-Fi 名称 (SSID)">
      <input type="password" id="wifiPass" maxlength="64" placeholder="输入 Wi-Fi 密码">
      <button class="btn" style="width:100%;margin-top:10px" onclick="saveWifi()">保存并连接</button>
    </div>
    <div class="card">
      <div class="row">
        <span style="font-weight:700">固件无线升级 (Web OTA)</span>
        <span class="pill" id="otaStatus">选择 .bin</span>
      </div>
      <input type="file" id="otaFile" accept=".bin" style="margin-top:10px;width:100%;color:var(--mut);font-size:13px">
      <div class="bar-bg"><div class="bar-fg" id="otaBar" style="width:0%"></div></div>
      <button class="btn btn-sec" style="width:100%;margin-top:6px" onclick="uploadOta()">上传并升级固件</button>
    </div>
  </div>
</div>

<div class="nav">
  <button id="nb0" class="on" onclick="goTab(0)">鱼缸</button>
  <button id="nb1" onclick="goTab(1)">添加宠物</button>
  <button id="nb2" onclick="goTab(2)">场景设置</button>
</div>

<script>
const SPECIES=["金鱼","斗鱼","小丑鱼","水母","海龟","章鱼","天禄","辟邪","四不像","吐宝鼠","兔爷","财财"];
const COLORS=[
  ["自然色","linear-gradient(135deg,#ff9a3c,#38d8ff)"],
  ["金橙","#ff9a2e"],["玫红","#f43f8e"],["海蓝","#2ca8ff"],["薄荷绿","#4ef2a1"],
  ["淡紫","#b86bff"],["珊瑚橙","#ff6b4a"],["柠檬黄","#ffe640"],["冰白","#f0f6fc"],["墨绿","#18a854"]
];
const SCENES=["水草溪流","珊瑚礁","沉船遗迹","海底火山","冰晶洞穴","失落神殿"];
let selSp=0, selCol=0;

function initUI(){
  document.getElementById('spGrid').innerHTML=SPECIES.map((n,i)=>
    `<div class="chip ${i===0?'on':''}" onclick="pickSp(${i},this)">${n}</div>`).join('');
  document.getElementById('colGrid').innerHTML=COLORS.map((c,i)=>
    `<div class="col-btn ${i===0?'on':''}" onclick="pickCol(${i},this)"><span class="dot" style="background:${c[1]}"></span>${c[0]}</div>`).join('');
}
function pickSp(i,el){selSp=i;document.querySelectorAll('#spGrid .chip').forEach(e=>e.classList.remove('on'));el.classList.add('on');}
function pickCol(i,el){selCol=i;document.querySelectorAll('#colGrid .col-btn').forEach(e=>e.classList.remove('on'));el.classList.add('on');}

function goTab(t){
  [0,1,2].forEach(i=>{
    document.getElementById('tab'+i).classList.toggle('hide',i!==t);
    document.getElementById('nb'+i).classList.toggle('on',i===t);
  });
}

async function api(url){
  await fetch(url);
  loadState();
}

async function addPet(){
  const nm=encodeURIComponent(document.getElementById('petName').value.trim());
  const r=await fetch(`/api/pet/add?sp=${selSp}&col=${selCol}&name=${nm}`);
  if(!r.ok){alert(await r.text());return;}
  document.getElementById('petName').value='';
  goTab(0);
  loadState();
}

async function renamePet(idx){
  const n=prompt("输入新名字（最多12字）：");
  if(n===null)return;
  await fetch(`/api/pet/rename?i=${idx}&name=${encodeURIComponent(n.trim())}`);
  loadState();
}

async function saveWifi(){
  const s=document.getElementById('wifiSsid').value.trim();
  const p=document.getElementById('wifiPass').value;
  if(!s){alert("请输入 Wi-Fi 名称");return;}
  await fetch(`/api/wifi?ssid=${encodeURIComponent(s)}&pass=${encodeURIComponent(p)}`);
  alert("已保存！鱼缸正在连接新 Wi-Fi，连接成功后屏幕上会显示 IP 地址（也可尝试 http://cyberfish.local）");
}

async function setStn(s){
  if(!s){alert("请输入站点ID");return;}
  await fetch('/api/weather?stn='+encodeURIComponent(s));
  setTimeout(loadState,1500);
}

function uploadOta(){
  const f=document.getElementById('otaFile').files[0];
  if(!f){alert("请先选择 firmware.bin 文件");return;}
  const st=document.getElementById('otaStatus');
  const bar=document.getElementById('otaBar');
  const xhr=new XMLHttpRequest();
  xhr.open('POST','/api/ota',true);
  xhr.upload.onprogress=(e)=>{
    if(e.lengthComputable){
      const pct=Math.round((e.loaded/e.total)*100);
      bar.style.width=pct+'%';
      st.innerText=pct+'%';
    }
  };
  xhr.onload=()=>{
    if(xhr.status===200){
      st.innerText='升级成功，重启中...';
      setTimeout(()=>location.reload(),4500);
    }else{
      st.innerText='升级失败';
    }
  };
  xhr.onerror=()=>{st.innerText='网络错误';};
  st.innerText='上传中...';
  const fd=new FormData();
  fd.append('firmware',f);
  xhr.send(fd);
}

async function loadState(){
  try{
    const d=await (await fetch('/api/state')).json();
    document.getElementById('scenePill').innerText=SCENES[d.sc]||SCENES[0];
    document.getElementById('oxyVal').innerText=Math.round(d.oxy)+'%';
    document.getElementById('oxyBar').style.width=Math.round(d.oxy)+'%';
    document.getElementById('airBtn').innerText=d.air?'关闭打氧':'开启打氧';
    document.getElementById('airBtn').style.borderColor=d.air?'var(--acc)':'var(--bd)';
    document.getElementById('petCnt').innerText=d.pets.length;
    document.getElementById('briRange').value=d.bri;
    document.getElementById('briVal').innerText=d.bri;
    document.getElementById('rotVal').innerText=d.rot;
    document.getElementById('clkBtn').innerText='时钟与天气挂件: '+(d.clk?'开':'关');
    document.getElementById('stnPill').innerText=d.wstn||'MEcHR';
    document.getElementById('ipPill').innerText=d.ip||'AP 模式';

    document.getElementById('scGrid').innerHTML=SCENES.map((s,i)=>
      `<div class="chip ${i===d.sc?'on':''}" onclick="api('/api/scene?id=${i}')">${s}</div>`).join('');

    document.getElementById('petList').innerHTML=d.pets.map((p,i)=>`
      <div class="pet">
        <div class="pet-top">
          <div>
            <span class="pet-name">${p.n}</span>
            <span class="pet-sub"> · ${SPECIES[p.sp]} (${COLORS[p.col][0]})</span>
          </div>
          <span class="pill">Lv.${p.lv} (${p.exp}/50)</span>
        </div>
        <div class="row" style="font-size:12px;color:var(--mut)">
          <span>饱食度</span><span>${Math.round(p.hun)}%</span>
        </div>
        <div class="bar-bg"><div class="bar-fg bar-hun" style="width:${Math.round(p.hun)}%"></div></div>
        <div class="row" style="margin-top:8px">
          <button class="btn btn-sec btn-sm" style="flex:1" onclick="api('/api/pet/interact?i=${i}')">互动</button>
          <button class="btn btn-sec btn-sm" style="flex:1" onclick="renamePet(${i})">改名</button>
          <button class="btn btn-dng btn-sm" style="flex:1" onclick="api('/api/pet/remove?i=${i}')">放生</button>
        </div>
      </div>
    `).join('');
  }catch(e){}
}

initUI();
loadState();
setInterval(loadState, 4000);
</script>
</body>
</html>
)rawliteral";
