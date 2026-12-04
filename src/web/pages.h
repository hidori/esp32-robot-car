// Web pages served by the car

#pragma once

namespace web {

// Settings page (setup mode)
constexpr const char kSetupPage[] = R"HTML(<!doctype html>
<html lang="ja">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Robot Car 設定</title>
<style>
body{font-family:sans-serif;margin:1em auto;max-width:30em;padding:0 1em}
label{display:block;margin-top:1em}
input,select,button{font-size:1em;width:100%;padding:.5em;box-sizing:border-box}
button{margin-top:1em}
#toast{position:fixed;left:50%;bottom:2em;transform:translateX(-50%);max-width:90%;padding:.7em 1.2em;border-radius:.5em;background:#333;color:#fff;opacity:0;transition:opacity .3s;pointer-events:none}
#toast.show{opacity:.9}
.pw{position:relative}
.pw input{padding-right:2.8em}
#eye{position:absolute;top:0;right:0;bottom:0;width:2.6em;margin:0;padding:0;border:none;background:none;color:#555;cursor:pointer}
#eye svg{display:block;margin:auto}
#eye:not(.on) .slash{display:none}
</style>
</head>
<body>
<h1>Robot Car 設定</h1>
<p>STA MAC: <span id="sta_mac">-</span></p>
<button id="scan">周囲の AP を検索</button>
<label>検索結果<select id="list"><option value="">（未検索）</option></select></label>
<label>SSID<input id="ssid" maxlength="32" autocomplete="off"></label>
<label for="password">パスワード</label>
<div class="pw">
<input id="password" type="password" maxlength="63">
<button type="button" id="eye" aria-label="パスワードを表示" aria-pressed="false"><svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round"><path d="M1 12s4-7 11-7 11 7 11 7-4 7-11 7S1 12 1 12z"/><circle cx="12" cy="12" r="3"/><line class="slash" x1="3" y1="3" x2="21" y2="21"/></svg></button>
</div>
<button id="save">保存</button>
<div id="toast"></div>
<p>保存したあと、本体ボタンを 2 秒長押しすると走行モードに切り替わります。</p>
<p>走行モードでは、同じ Wi-Fi につないだスマホや PC から、次のリンクで操作ページを開けます。<br><a id="control" href="#">-</a></p>
<script>
const $ = (id) => document.getElementById(id);
// Toast: replaces the previous one; hides after kToastMs unless sticky
const kToastMs = 3000;
let toastTimer = null;
const say = (text, sticky = false) => {
  const toast = $('toast');
  toast.textContent = text;
  toast.classList.add('show');
  clearTimeout(toastTimer);
  if (!sticky) { toastTimer = setTimeout(() => toast.classList.remove('show'), kToastMs); }
};
$('scan').onclick = async () => {
  say('検索中...', true);
  try {
    const res = await fetch('/api/scan');
    const json = await res.json();
    if (!json.ok) { say('検索できませんでした: ' + json.error); return; }
    const list = $('list');
    list.textContent = '';
    for (const ap of json.networks) {
      const option = document.createElement('option');
      option.value = ap.ssid;
      option.textContent = ap.ssid + ' (' + ap.rssi + ' dBm)';
      list.appendChild(option);
    }
    if (json.networks.length > 0) { $('ssid').value = json.networks[0].ssid; }
    say(json.networks.length + ' 件見つかりました');
  } catch (e) {
    say('検索できませんでした');
  }
};
(async () => {
  try {
    const json = await (await fetch('/api/status')).json();
    if (json.ok) {
      $('sta_mac').textContent = json.sta_mac;
      const url = 'http://' + json.hostname + '.local/';
      $('control').href = url;
      $('control').textContent = url;
    }
  } catch (e) {}
  try {
    const json = await (await fetch('/api/config')).json();
    if (json.ok) { $('ssid').value = json.ssid; $('password').value = json.password; }
  } catch (e) {}
})();
$('eye').onclick = () => {
  const visible = $('password').type === 'password';
  $('password').type = visible ? 'text' : 'password';
  $('eye').classList.toggle('on', visible);
  $('eye').setAttribute('aria-pressed', String(visible));
  $('eye').setAttribute('aria-label', visible ? 'パスワードを隠す' : 'パスワードを表示');
};
$('list').onchange = () => { $('ssid').value = $('list').value; };
$('save').onclick = async () => {
  const body = new URLSearchParams({ssid: $('ssid').value, password: $('password').value});
  try {
    const res = await fetch('/api/config', {method: 'POST', body});
    const json = await res.json();
    say(json.ok ? '保存しました' : '保存できませんでした: ' + json.error);
  } catch (e) {
    say('保存できませんでした');
  }
};
</script>
</body>
</html>
)HTML";

// Control page (running mode)
constexpr const char kControlPage[] = R"HTML(<!doctype html>
<html lang="ja">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Robot Car</title>
<style>
body{font-family:sans-serif;margin:1em auto;max-width:24em;padding:0 1em;text-align:center}
.grid{display:grid;grid-template-columns:repeat(3,1fr);gap:.5em;margin:1em 0}
button{font-size:1.2em;padding:1em .2em}
button.on{outline:3px solid #2a2}
.icon{width:1em;height:1em;vertical-align:-.15em;margin-right:.25em}
</style>
</head>
<body>
<h1>Robot Car</h1>
<div class="grid">
<span></span><button data-action="forward"><svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M12 20V4M5 11l7-7 7 7"/></svg>前進</button><span></span>
<button data-action="left"><svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M3.5 15a9 9 0 1 0 2.1-9.4L1 10"/><path d="M1 4v6h6"/></svg>左旋回</button><button data-action="stop"><svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><rect x="5" y="5" width="14" height="14" rx="1.5" fill="currentColor" stroke="none"/></svg>停止</button><button data-action="right"><svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M20.5 15a9 9 0 1 1-2.1-9.4L23 10"/><path d="M23 4v6h-6"/></svg>右旋回</button>
<span></span><button data-action="backward"><svg class="icon" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.5" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M12 4v16M5 13l7 7 7-7"/></svg>後進</button><span></span>
</div>
<div class="grid">
<button data-speed="low">低速</button><button data-speed="medium">中速</button><button data-speed="high">高速</button>
</div>
<p id="message"></p>
<script>
const say = (text) => { document.getElementById('message').textContent = text; };
const show = (json) => {
  if (!json.ok) { say('エラー: ' + json.error); return; }
  for (const b of document.querySelectorAll('[data-action]')) { b.classList.toggle('on', b.dataset.action === json.action); }
  for (const b of document.querySelectorAll('[data-speed]')) { b.classList.toggle('on', b.dataset.speed === json.speed); }
  say(json.error ? '本体でエラーが起きています' : '');
};
const post = async (path, params) => {
  try {
    const res = await fetch(path, {method: 'POST', body: new URLSearchParams(params)});
    show(await res.json());
  } catch (e) {
    say('通信できませんでした');
  }
};
for (const b of document.querySelectorAll('[data-action]')) { b.onclick = () => post('/api/drive', {action: b.dataset.action}); }
for (const b of document.querySelectorAll('[data-speed]')) { b.onclick = () => post('/api/speed', {value: b.dataset.speed}); }
fetch('/api/status').then((res) => res.json()).then(show).catch(() => say('通信できませんでした'));
</script>
</body>
</html>
)HTML";

}  // namespace web
