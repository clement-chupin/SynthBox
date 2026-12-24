// MODE_XFER's Wi-Fi and web server, the board only (include/wifi_xfer.h). The synth makes its own access point ("GRV-mini-XXXX", WPA2, a
// password made from the chip's MAC: shown on the screen, nothing stored), the page at http://192.168.4.1. ESP-IDF's esp_http_server
// runs the requests one at a time on its own task, its stack in PSRAM (no internal RAM: ~17 KB are free after boot); the Wi-Fi's and
// lwIP's buffers go to PSRAM too (the framework's CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP). Started at the mode's entry, stopped at its
// exit (the driver's memory given back). WiFi.persistent(false): the access point's settings are not written to the NVS.
#if defined(GRVEP_HWV2) && defined(ESP_PLATFORM) && !defined(SIMULATOR) && defined(GRVEP_WIFI_XFER)   // (transfer.inc: off by default, its RAM)
#include <Arduino.h>
#include <WiFi.h>
#include <esp_http_server.h>
#include <esp_heap_caps.h>
#include <esp_mac.h>
#include "wifi_xfer.h"

static httpd_handle_t s_srv = nullptr;
static char s_err[48] = "";
static bool s_on = false;

const char* xfWifiError() { return s_err; }
int xfWifiClients() { return s_on ? WiFi.softAPgetStationNum() : 0; }

// ---- the page ----
static const char kPage[] = R"HTML(<!DOCTYPE html><html lang="fr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>GRV-mini</title><style>
body{font-family:system-ui,sans-serif;background:#16181d;color:#e8e8e8;margin:0;padding:12px;max-width:820px;margin:auto}
h1{font-size:20px;margin:4px 0 10px}h1 span{color:#5ad;font-weight:400;font-size:14px}
#path{background:#262a33;padding:8px;border-radius:6px;word-break:break-all;margin-bottom:8px}
#path a{color:#e8c070;text-decoration:none}
table{width:100%;border-collapse:collapse}td{padding:7px 6px;border-bottom:1px solid #2a2e37}
td.s{text-align:right;color:#9aa;white-space:nowrap;font-size:13px}
a.d{color:#e8c070;text-decoration:none;font-weight:600}a.f{color:#7ec8e8;text-decoration:none}
button{background:#333a46;color:#eee;border:0;border-radius:6px;padding:8px 12px;font-size:14px;cursor:pointer}
button.x{background:none;color:#c66;padding:4px 8px}
#drop{border:2px dashed #4a5262;border-radius:8px;padding:18px;text-align:center;margin:10px 0;color:#aab}
#drop.on{border-color:#5ad;color:#fff}
#bar{height:8px;background:#262a33;border-radius:4px;overflow:hidden;margin:6px 0}#bar div{height:100%;width:0;background:#5ad}
#msg{font-size:13px;color:#aab;min-height:18px}.row{display:flex;gap:8px;flex-wrap:wrap}
</style></head><body>
<h1>GRV-mini <span>transfert de fichiers</span></h1>
<div id="path"></div>
<div id="drop">Glisse des fichiers ici, ou<br><br><div class="row" style="justify-content:center">
<button onclick="document.getElementById('fi').click()">Envoyer des fichiers</button>
<button onclick="mk()">Nouveau dossier</button></div>
<input type="file" id="fi" multiple style="display:none"></div>
<div id="bar"><div></div></div><div id="msg"></div>
<table id="t"></table>
<script>
let cur='/';const E=encodeURIComponent,$=i=>document.getElementById(i);
function sz(n){return n<1024?n+' o':n<1048576?(n/1024).toFixed(0)+' Ko':(n/1048576).toFixed(1)+' Mo'}
function join(a,b){return (a=='/'?'':a)+'/'+b}
function msg(s){$('msg').textContent=s}
function esc(s){return s.replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/"/g,'&quot;')}
async function ls(p){
 const r=await fetch('/ls?p='+E(p));if(!r.ok){msg('Dossier illisible');return}
 const j=await r.json();cur=j.path;let h='',acc='';
 h+='<a href="#" onclick="ls(\'/\');return false">carte</a>';
 cur.split('/').filter(x=>x).forEach(x=>{acc+='/'+x;h+=' / <a href="#" data-p="'+encodeURI(acc)+'">'+esc(x)+'</a>'});
 if(j.free>=0)h+='<span style="float:right;color:#9aa">libre : '+sz(j.free*1024)+'</span>';
 $('path').innerHTML=h;
 $('path').querySelectorAll('a[data-p]').forEach(a=>a.onclick=e=>{e.preventDefault();ls(decodeURI(a.dataset.p))});
 let t='';
 if(cur!='/'){const up=cur.substring(0,cur.lastIndexOf('/'))||'/';t+='<tr><td colspan=3><a class="d" href="#" data-p="'+encodeURI(up)+'">..</a></td></tr>'}
 j.dirs.sort((a,b)=>a.localeCompare(b)).forEach(d=>{t+='<tr><td><a class="d" href="#" data-p="'+encodeURI(join(cur,d))+'">'+esc(d)+'/</a></td><td></td><td><button class="x" data-r="'+encodeURI(join(cur,d))+'">&#10005;</button></td></tr>'});
 j.files.sort((a,b)=>a[0].localeCompare(b[0])).forEach(f=>{const p=join(cur,f[0]);
  t+='<tr><td><a class="f" href="/dl?p='+E(p)+'" download="'+esc(f[0])+'">'+esc(f[0])+'</a></td><td class="s">'+sz(f[1])+'</td><td><button class="x" data-r="'+encodeURI(p)+'">&#10005;</button></td></tr>'});
 if(!j.dirs.length&&!j.files.length)t+='<tr><td colspan=3 style="color:#778">dossier vide</td></tr>';
 $('t').innerHTML=t;
 $('t').querySelectorAll('a[data-p]').forEach(a=>a.onclick=e=>{e.preventDefault();ls(decodeURI(a.dataset.p))});
 $('t').querySelectorAll('button[data-r]').forEach(b=>b.onclick=()=>rm(decodeURI(b.dataset.r)));
}
async function rm(p){if(!confirm('Supprimer '+p+' ?'))return;
 const r=await fetch('/rm?p='+E(p),{method:'POST'});msg(r.ok?'Supprimé : '+p:'Suppression refusée (dossier non vide ?)');ls(cur)}
async function mk(){const n=prompt('Nom du nouveau dossier');if(!n)return;
 const r=await fetch('/mk?p='+E(join(cur,n)),{method:'POST'});msg(r.ok?'Dossier créé':'Création refusée');ls(cur)}
function put(f,i,n){return new Promise(ok=>{const x=new XMLHttpRequest();
 x.open('POST','/up?p='+E(join(cur,f.name)));
 x.upload.onprogress=e=>{if(e.lengthComputable){$('bar').firstChild.style.width=(100*e.loaded/e.total)+'%';msg('Envoi '+(i+1)+'/'+n+' : '+f.name+' '+sz(e.loaded)+' / '+sz(e.total))}};
 x.onload=()=>ok(x.status==200);x.onerror=()=>ok(false);x.send(f)})}
async function send(fs){let bad=0;for(let i=0;i<fs.length;i++)if(!await put(fs[i],i,fs.length))bad++;
 $('bar').firstChild.style.width='0';msg(bad?bad+' fichier(s) refusé(s)':fs.length+' fichier(s) envoyé(s)');ls(cur)}
$('fi').onchange=e=>{send([...e.target.files]);e.target.value=''};
const d=$('drop');d.ondragover=e=>{e.preventDefault();d.classList.add('on')};d.ondragleave=()=>d.classList.remove('on');
d.ondrop=e=>{e.preventDefault();d.classList.remove('on');send([...e.dataTransfer.files].filter(f=>f.size>0||f.type))};
ls('/');
</script></body></html>)HTML";

// ---- the requests ----
static bool argPath(httpd_req_t* r, char* out, size_t n) {   // ?p=..., percent-decoded, checked
    char q[600], v[400];
    if (httpd_req_get_url_query_str(r, q, sizeof q) != ESP_OK || httpd_query_key_value(q, "p", v, sizeof v) != ESP_OK) return false;
    size_t k = 0;
    for (const char* s = v; *s && k + 1 < n; s++) {
        if (*s == '%' && isxdigit((unsigned char)s[1]) && isxdigit((unsigned char)s[2])) {
            const char h[3] = {s[1], s[2], 0};
            out[k++] = (char)strtol(h, nullptr, 16);
            s += 2;
        } else out[k++] = *s;
    }
    out[k] = 0;
    return xfPathOk(out);
}
static esp_err_t hPage(httpd_req_t* r) {
    httpd_resp_set_type(r, "text/html; charset=utf-8");
    return httpd_resp_send(r, kPage, HTTPD_RESP_USE_STRLEN);
}
static esp_err_t hList(httpd_req_t* r) {
    char p[256];
    if (!argPath(r, p, sizeof p)) return httpd_resp_send_err(r, HTTPD_400_BAD_REQUEST, "path");
    const size_t cap = 48 * 1024;
    char* out = (char*)xfBigAlloc(cap);
    if (!out) return httpd_resp_send_err(r, HTTPD_500_INTERNAL_SERVER_ERROR, "mem");
    const int n = xfListJson(p, out, cap);
    esp_err_t e;
    if (n < 0) e = httpd_resp_send_err(r, HTTPD_404_NOT_FOUND, "dir");
    else { httpd_resp_set_type(r, "application/json"); httpd_resp_set_hdr(r, "Cache-Control", "no-store"); e = httpd_resp_send(r, out, n); }
    xfBigFree(out);
    return e;
}
static const char* mimeOf(const char* p) {
    const char* x = strrchr(p, '.');
    if (!x) return "application/octet-stream";
    if (!strcasecmp(x, ".wav")) return "audio/wav";
    if (!strcasecmp(x, ".mp3")) return "audio/mpeg";
    if (!strcasecmp(x, ".txt")) return "text/plain";
    if (!strcasecmp(x, ".bmp")) return "image/bmp";
    if (!strcasecmp(x, ".jpg") || !strcasecmp(x, ".jpeg")) return "image/jpeg";
    if (!strcasecmp(x, ".png")) return "image/png";
    return "application/octet-stream";
}
static esp_err_t hDownload(httpd_req_t* r) {
    char p[256];
    uint32_t size = 0;
    if (!argPath(r, p, sizeof p)) return httpd_resp_send_err(r, HTTPD_400_BAD_REQUEST, "path");
    if (!xfDlOpen(p, &size)) return httpd_resp_send_err(r, HTTPD_404_NOT_FOUND, "file");
    httpd_resp_set_type(r, mimeOf(p));
    const char* base = strrchr(p, '/');
    char cd[300];
    snprintf(cd, sizeof cd, "attachment; filename=\"%s\"", base ? base + 1 : p);
    httpd_resp_set_hdr(r, "Content-Disposition", cd);
    const size_t bn = 8192;
    char* b = (char*)xfBigAlloc(bn);
    bool ok = b != nullptr;
    while (ok) {
        const int n = xfDlRead(b, bn);
        if (n < 0) { ok = false; break; }
        if (n == 0) break;
        if (httpd_resp_send_chunk(r, b, n) != ESP_OK) { ok = false; break; }
    }
    xfDlClose(ok);
    xfBigFree(b);
    if (ok) return httpd_resp_send_chunk(r, nullptr, 0);
    return ESP_FAIL;   // (the connection closed: the browser shows the download failed)
}
static esp_err_t hUpload(httpd_req_t* r) {
    char p[256];
    if (!argPath(r, p, sizeof p)) return httpd_resp_send_err(r, HTTPD_400_BAD_REQUEST, "path");
    if (!xfUpBegin(p, (uint32_t)r->content_len)) return httpd_resp_send_err(r, HTTPD_500_INTERNAL_SERVER_ERROR, "open");
    const size_t bn = 8192;
    char* b = (char*)xfBigAlloc(bn);
    bool ok = b != nullptr;
    size_t left = r->content_len;
    int timeouts = 0;
    while (ok && left > 0) {
        const int n = httpd_req_recv(r, b, left < bn ? left : bn);
        if (n == HTTPD_SOCK_ERR_TIMEOUT && ++timeouts < 5) continue;
        if (n <= 0) { ok = false; break; }
        timeouts = 0;
        if (!xfUpWrite(b, (size_t)n)) ok = false;
        left -= (size_t)n;
    }
    xfBigFree(b);
    ok = xfUpEnd(ok) && ok;
    if (!ok) return httpd_resp_send_err(r, HTTPD_500_INTERNAL_SERVER_ERROR, "write");
    return httpd_resp_sendstr(r, "ok");
}
static esp_err_t hRemove(httpd_req_t* r) {
    char p[256];
    if (!argPath(r, p, sizeof p) || !xfRemove(p)) return httpd_resp_send_err(r, HTTPD_500_INTERNAL_SERVER_ERROR, "rm");
    return httpd_resp_sendstr(r, "ok");
}
static esp_err_t hMkdir(httpd_req_t* r) {
    char p[256];
    if (!argPath(r, p, sizeof p) || !xfMkdir(p)) return httpd_resp_send_err(r, HTTPD_500_INTERNAL_SERVER_ERROR, "mkdir");
    return httpd_resp_sendstr(r, "ok");
}

bool xfWifiStart(char* ssid, size_t ssidN, char* pass, size_t passN, char* ip, size_t ipN) {
    s_err[0] = 0;
    uint8_t mac[6] = {0};
    esp_read_mac(mac, ESP_MAC_WIFI_SOFTAP);
    snprintf(ssid, ssidN, "GRV-mini-%02X%02X", mac[4], mac[5]);
    uint32_t h = 2166136261u;   // the password: 8 digits from the MAC (FNV-1a), the same at each start
    for (int i = 0; i < 6; i++) { h ^= mac[i]; h *= 16777619u; }
    snprintf(pass, passN, "%08lu", (unsigned long)(h % 100000000u));
    const size_t before = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
    WiFi.persistent(false);
    if (!WiFi.mode(WIFI_AP) || !WiFi.softAP(ssid, pass, 6, 0, 3)) {
        snprintf(s_err, sizeof s_err, "WI-FI REFUSE");
        WiFi.mode(WIFI_OFF);
        return false;
    }
    s_on = true;
    snprintf(ip, ipN, "%s", WiFi.softAPIP().toString().c_str());
    httpd_config_t c = HTTPD_DEFAULT_CONFIG();
    c.stack_size = 8192;
    c.task_caps = MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT;   // (its stack in PSRAM: it never writes the flash)
    c.task_priority = 2;                                 // (under loop()'s 3)
    c.core_id = 0;
    c.max_open_sockets = 4;
    c.max_uri_handlers = 8;
    c.lru_purge_enable = true;
    c.recv_wait_timeout = 10;
    c.send_wait_timeout = 10;
    if (httpd_start(&s_srv, &c) != ESP_OK) {
        snprintf(s_err, sizeof s_err, "SERVEUR REFUSE");
        s_srv = nullptr;
        xfWifiStop();
        return false;
    }
    static const httpd_uri_t uris[] = {
        {"/", HTTP_GET, hPage, nullptr},
        {"/ls", HTTP_GET, hList, nullptr},
        {"/dl", HTTP_GET, hDownload, nullptr},
        {"/up", HTTP_POST, hUpload, nullptr},
        {"/rm", HTTP_POST, hRemove, nullptr},
        {"/mk", HTTP_POST, hMkdir, nullptr},
    };
    for (const auto& u : uris) httpd_register_uri_handler(s_srv, &u);
    Serial.printf("[WIFI] access point %s on %s; internal free %u -> %u, PSRAM free %u\n", ssid, ip, (unsigned)before,
                  (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL), (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    return true;
}
void xfWifiScanPrint() {   // the serial port's "xfscan" (xfer_main.cpp): the radio's own view, to check it receives and what it sends at
    const wifi_mode_t m = WiFi.getMode();
    if (m == WIFI_AP) WiFi.mode(WIFI_AP_STA);
    const int n = WiFi.scanNetworks(false, true);
    Serial.printf("[WIFI] scan: %d networks, tx power %d (0.25 dBm), channel %d, mode %d\n", n, (int)WiFi.getTxPower(), (int)WiFi.channel(), (int)WiFi.getMode());
    for (int i = 0; i < n && i < 12; i++) Serial.printf("[WIFI]   %s ch %d %d dBm\n", WiFi.SSID(i).c_str(), (int)WiFi.channel(i), (int)WiFi.RSSI(i));
    WiFi.scanDelete();
    if (m == WIFI_AP) WiFi.mode(WIFI_AP);
}
void xfWifiStop() {
    if (s_srv) { httpd_stop(s_srv); s_srv = nullptr; }
    if (s_on) { WiFi.softAPdisconnect(true); WiFi.mode(WIFI_OFF); s_on = false; }
    Serial.printf("[WIFI] off; internal free %u\n", (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
}
#endif
