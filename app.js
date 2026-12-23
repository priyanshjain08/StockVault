(() => {
  const GITHUB = "https://github.com/priyanshjain08/StockVault"; 
  document.querySelectorAll("a[id^=gh]").forEach(a => a.href = GITHUB);
  const $ = id => document.getElementById(id);
  const screen = $("screen"), out = $("out"), inp = $("in"), cur = $("cur"), led = $("led"), status = $("status");
  let mode = null, resolver = null, carry = "", wasm = null, sv = null, runId = 0;

  const scroll = () => { screen.scrollTop = screen.scrollHeight; };
  const setMode = m => {
    mode = m; inp.style.display = m === "line" ? "inline-block" : "none";
    cur.style.display = m === "key" ? "inline-block" : "none";
    status.textContent = m === "line" ? "Type your answer and press Enter" : m === "key" ? "Press a key (or tap the screen) to continue" : status.textContent;
    if (m) focusTerm(); scroll();
  };
  const focusTerm = () => { if (mode === "line") inp.focus({ preventScroll: true }); else screen.focus({ preventScroll: true }); };
  const write = s => {
    s = (carry + s).replace(/\r/g, ""); carry = "";
    const m = s.match(/\x1b(\[[0-9;]*)?$/); if (m) { carry = m[0]; s = s.slice(0, m.index); }
    const parts = s.split(/\x1b\[2J/);
    parts.forEach((p, i) => { if (i > 0) out.textContent = ""; out.append(p.replace(/\x1b\[[0-9;]*[A-Za-z]/g, "")); });
    if (out.textContent.length > 200000) out.textContent = out.textContent.slice(-100000);
    scroll();
  };
  const io = {
    write,
    readLine() { return new Promise(r => { resolver = v => { resolver = null; r(v); }; setMode("line"); }); },
    getKey() { return new Promise(r => { resolver = v => { resolver = null; r(v); }; setMode("key"); }); },
  };
  inp.addEventListener("input", () => { inp.style.width = Math.max(1, inp.value.length + 1) + "ch"; });
  inp.addEventListener("keydown", e => {
    if (e.key !== "Enter" || mode !== "line") return;
    e.preventDefault(); e.stopPropagation(); if (e.repeat) return; const v = inp.value; inp.value = ""; inp.style.width = "1ch";
    write(v + "\n"); setMode(null); resolver && resolver(v);
  });
  const keyCode = k => k === "Enter" ? 13 : k === "Backspace" ? 8 : k === "Escape" ? 27 : k === "Tab" ? 9 : k.length === 1 ? k.charCodeAt(0) : 0;
  screen.addEventListener("keydown", e => {
    if (mode !== "key" || e.repeat || e.ctrlKey || e.metaKey) return;
    const c = keyCode(e.key); if (!c) return;
    e.preventDefault(); setMode(null); resolver && resolver(c);
  });
  screen.addEventListener("click", () => {
    if (getSelection().toString()) return;
    // touch devices have no physical key to press, so a tap continues
    if (mode === "key" && matchMedia("(pointer: coarse)").matches) { setMode(null); resolver && resolver(13); }
    else focusTerm();
  });

  async function start() {
    const id = ++runId; out.textContent = ""; carry = ""; setMode(null); led.className = "led";
    status.textContent = "Loading stockvault.wasm…";
    try {
      if (!wasm) wasm = await (await fetch("stockvault.wasm")).arrayBuffer();
      if (id !== runId) return;
      sv = new StockVault(io, window.localStorage); led.className = "led on"; status.textContent = "Running";
      const code = await sv.run(wasm);
      if (id !== runId) return;
      led.className = "led end"; setMode(null);
      write("\n[program exited with code " + code + "] — press Restart to run again.\n"); status.textContent = "Program ended";
    } catch (e) { if (id === runId) { led.className = "led end"; status.textContent = "Error: " + e.message; } }
  }
  const restart = () => { resolver = null; start(); };
  $("b-restart").onclick = restart;
  $("b-reset").onclick = () => { if (confirm("Erase all saved StockVault data in this browser?")) { new StockVault(io, localStorage).reset(); restart(); } };
  $("b-export").onclick = () => {
    const data = (sv || new StockVault(io, localStorage)).exportData();
    const a = document.createElement("a"); a.href = URL.createObjectURL(new Blob([JSON.stringify(data, null, 2)], { type: "application/json" }));
    a.download = "stockvault-data.json"; a.click(); URL.revokeObjectURL(a.href);
  };
  start();
})();
