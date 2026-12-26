// grv_micro.js — the web simulator's microphone and recordings (2026-12-25, the owner: "pour le site web accessible via
// téléphone/tablette, on puisse enregistrer et utiliser le micro"). Shared by docs/grvmini/index.html and docs/grvmini/tel/ (build.sh
// copies it to docs/grvmini/). The microphone goes into the audio worklet's input (simulator/audio_out_web.c: Module.grvAudioNode,
// Module._grvMicSet), so SAMPL, LOOP, SLICER, GRANU, DUO, RACK's IN... record it as the board records its codec's input.
// The recordings live on the simulator's card in the browser's memory: GrvMicro.files() lists them to download (lost at a reload).
var GrvMicro = (function () {
  var CARD = '/home/web_user/Music';
  var stream = null, src = null;

  function on() { return !!stream; }

  // Ask the browser for the microphone and plug it in. say(text) tells the user. A gesture must have started the audio first.
  function start(say) {
    if (stream) return Promise.resolve(true);
    if (!Module.grvAudioNode || !Module.grvAudioCtx) { say('Le son n\'a pas encore démarré : touchez l\'écran, puis réessayez.'); return Promise.resolve(false); }
    if (!navigator.mediaDevices || !navigator.mediaDevices.getUserMedia) {
      say(window.isSecureContext ? 'Ce navigateur ne donne pas accès au micro.' : 'Le micro demande une page https.');
      return Promise.resolve(false);
    }
    // the raw sound, as the board's input: no echo cancellation / noise suppression / automatic gain (the modes have their own)
    return navigator.mediaDevices.getUserMedia({ audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } })
      .then(function (s) {
        var ctx = Module.grvAudioCtx;
        if (ctx.state !== 'running' && ctx.resume) ctx.resume();
        try { src = ctx.createMediaStreamSource(s); src.connect(Module.grvAudioNode); }
        catch (err) { s.getTracks().forEach(function (t) { t.stop(); }); say('Micro refusé par le navigateur (' + err.name + ').'); return false; }
        stream = s;
        Module._grvMicSet(1);
        say('Micro branché sur l\'entrée. SAMPL : F2 (REC) puis une touche. Un casque évite le larsen.', 6000);
        return true;
      })
      .catch(function (err) {
        say(err && err.name === 'NotAllowedError' ? 'Micro refusé : autorisez-le dans les réglages du navigateur.' : 'Pas de micro (' + (err && err.name) + ').', 6000);
        return false;
      });
  }

  function stop(say) {
    if (!stream) return;
    Module._grvMicSet(0);
    try { src.disconnect(); } catch (err) {}
    stream.getTracks().forEach(function (t) { t.stop(); });
    stream = null; src = null;
    if (say) say('Micro coupé.');
  }

  function toggle(say) { if (stream) { stop(say); return Promise.resolve(false); } return start(say); }

  // The card's recordings: /REC (SAMPL, LOOP, SLICER, ENREGISTRER L'ENTREE, DJ, GRANU) and /PROJETS (REC: audio, tracks, screen, config)
  function walk(dir, rel, out) {
    var names;
    try { names = Module.FS.readdir(dir); } catch (err) { return; }
    names.forEach(function (n) {
      if (n === '.' || n === '..') return;
      var p = dir + '/' + n, st;
      try { st = Module.FS.stat(p); } catch (err) { return; }
      if (Module.FS.isDir(st.mode)) walk(p, rel + n + '/', out);
      else if (/\.(wav|bmp|grv|txt)$/i.test(n) && !/\.part$/i.test(n)) out.push({ path: p, name: rel + n, size: st.size, time: +st.mtime });
    });
  }
  function files() {
    var out = [];
    walk(CARD + '/REC', 'REC/', out);
    walk(CARD + '/PROJETS', 'PROJETS/', out);
    out.sort(function (a, b) { return b.time - a.time || (a.name < b.name ? 1 : -1); });
    return out;
  }
  function download(f) {
    var data = Module.FS.readFile(f.path);
    var type = /\.wav$/i.test(f.name) ? 'audio/wav' : /\.bmp$/i.test(f.name) ? 'image/bmp' : 'application/octet-stream';
    var url = URL.createObjectURL(new Blob([data], { type: type }));
    var a = document.createElement('a');
    a.href = url; a.download = f.name.replace(/\//g, '_');
    document.body.appendChild(a); a.click(); a.remove();
    setTimeout(function () { URL.revokeObjectURL(url); }, 30000);
  }
  function sizeStr(b) { return b > 1048576 ? (b / 1048576).toFixed(1) + ' Mo' : Math.max(1, Math.round(b / 1024)) + ' Ko'; }

  // A panel listing them, each a download button (built again at each opening)
  function panel() {
    var p = document.getElementById('grvrec');
    if (!p) {
      p = document.createElement('div');
      p.id = 'grvrec';
      p.style.cssText = 'position:fixed;inset:0;z-index:20;background:rgba(14,15,20,0.96);color:#ddd;font:14px sans-serif;' +
                        'overflow:auto;padding:calc(env(safe-area-inset-top) + 14px) 14px 24px;box-sizing:border-box;';
      document.body.appendChild(p);
    }
    var list = files();
    p.innerHTML = '';
    var h = document.createElement('div');
    h.style.cssText = 'display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;font-size:17px';
    h.innerHTML = '<span>Enregistrements</span>';
    var close = document.createElement('button');
    close.textContent = 'Fermer';
    close.style.cssText = 'font:14px sans-serif;color:#ddd;background:#262a35;border:1px solid #444;border-radius:8px;padding:7px 12px';
    close.onclick = function () { p.remove(); };
    h.appendChild(close); p.appendChild(h);
    var info = document.createElement('div');
    info.style.cssText = 'color:#999;font-size:12px;margin-bottom:12px;line-height:1.4';
    info.textContent = 'Ils sont dans la mémoire du navigateur : téléchargez ceux à garder, ils disparaissent quand la page est rechargée.';
    p.appendChild(info);
    if (!list.length) { var e = document.createElement('div'); e.textContent = 'Aucun enregistrement pour l\'instant.'; p.appendChild(e); return; }
    list.forEach(function (f) {
      var b = document.createElement('button');
      b.style.cssText = 'display:flex;justify-content:space-between;width:100%;font:14px sans-serif;color:#ddd;background:#262a35;' +
                        'border:1px solid #444;border-radius:8px;padding:10px 12px;margin-bottom:6px;text-align:left';
      b.innerHTML = '<span></span><span style="color:#999;margin-left:12px;white-space:nowrap"></span>';
      b.firstChild.textContent = f.name; b.lastChild.textContent = sizeStr(f.size) + '  \u2193';
      b.onclick = function () { download(f); };
      p.appendChild(b);
    });
  }

  return { start: start, stop: stop, toggle: toggle, on: on, files: files, panel: panel };
})();
