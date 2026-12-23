/* StockVault WASM runtime: minimal WASI + in-memory filesystem + Asyncify glue.
   io = { write(str), readLine() -> Promise<string>, getKey() -> Promise<number> }  */
(function (root) {
  const STORE_KEY = "stockvault:fs:v1";
  const FILES = ["products", "suppliers", "locations", "inward", "outward",
    "deleted_products", "deleted_suppliers", "deleted_locations"].map(n => "data/" + n + ".txt");
  class ExitError extends Error { constructor(code) { super("exit " + code); this.code = code; } }
  const enc = new TextEncoder();

  class StockVault {
    constructor(io, storage) {
      this.io = io; this.storage = storage || null;
      this.files = new Map(); this.fds = new Map(); this.nextFd = 4;
      this.stdin = new Uint8Array(0); this.dec = new TextDecoder();
      this.load();
    }
    /* ---------- persistence ---------- */
    load() {
      let saved = null;
      try { saved = JSON.parse(this.storage.getItem(STORE_KEY)); } catch (e) {}
      if (saved) for (const p in saved) this.files.set(p, Uint8Array.from(atob(saved[p]), c => c.charCodeAt(0)));
      for (const p of FILES) if (!this.files.has(p)) this.files.set(p, new Uint8Array(0));
    }
    save() {
      if (!this.storage) return;
      const out = {};
      for (const [p, d] of this.files) { let s = ""; for (let i = 0; i < d.length; i++) s += String.fromCharCode(d[i]); out[p] = btoa(s); }
      try { this.storage.setItem(STORE_KEY, JSON.stringify(out)); } catch (e) {}
    }
    reset() { try { this.storage.removeItem(STORE_KEY); } catch (e) {} this.files.clear(); this.load(); }
    exportData() { const o = {}; for (const [p, d] of this.files) o[p] = new TextDecoder().decode(d); return o; }

    /* ---------- run ---------- */
    async run(wasmBytes) {
      this.unwinding = false; this.rewinding = false; this.pending = null; this.key = 0;
      const wasi = this.wasi(), self = this;
      const wrap = (wait, sync) => function () {
        if (self.rewinding) { self.rewinding = false; self.ex.asyncify_stop_rewind(); return sync.apply(null, arguments); }
        const p = wait.apply(null, arguments);
        if (!p) return sync.apply(null, arguments);
        self.pending = p; self.unwinding = true; self.ex.asyncify_start_unwind(self.ptr); return 0;
      };
      wasi.fd_read = wrap(fd => (fd === 0 && this.stdin.length === 0) ? this.io.readLine().then(l => { this.stdin = enc.encode(l + "\n"); }) : null, wasi.fd_read);
      const env = { sv_getch: wrap(() => this.io.getKey().then(k => { this.key = k; }), () => this.key) };
      const { instance } = await WebAssembly.instantiate(wasmBytes, { wasi_snapshot_preview1: wasi, env });
      const ex = this.ex = instance.exports;
      this.ptr = ex.sv_async_ptr();
      const dv = new DataView(ex.memory.buffer);
      dv.setUint32(this.ptr, this.ptr + 8, true); dv.setUint32(this.ptr + 4, this.ptr + ex.sv_async_size(), true);
      let code = 0;
      try {
        ex._start();
        while (this.unwinding) {
          this.unwinding = false; ex.asyncify_stop_unwind();
          await this.pending;
          this.rewinding = true; ex.asyncify_start_rewind(this.ptr); ex._start();
        }
      } catch (e) { if (e instanceof ExitError) code = e.code; else throw e; }
      this.save();
      return code;
    }

    /* ---------- WASI ---------- */
    wasi() {
      const self = this, mem = () => new DataView(self.ex.memory.buffer), u8 = () => new Uint8Array(self.ex.memory.buffer);
      const path = (p, l) => new TextDecoder().decode(u8().subarray(p, p + l)).replace(/^\/+/, "").replace(/^(\.\/)+/, "");
      const ENOENT = 44, EBADF = 8;
      return {
        fd_prestat_get(fd, buf) { if (fd !== 3) return EBADF; const d = mem(); d.setUint8(buf, 0); d.setUint32(buf + 4, 1, true); return 0; },
        fd_prestat_dir_name(fd, p) { u8()[p] = 47; return 0; },
        fd_fdstat_get(fd, buf) {
          const d = mem(); d.setUint8(buf, fd < 3 ? 2 : fd === 3 ? 3 : 4); d.setUint16(buf + 2, 0, true);
          d.setBigUint64(buf + 8, 0xFFFFFFFFFFFFFFFFn, true); d.setBigUint64(buf + 16, 0xFFFFFFFFFFFFFFFFn, true); return 0;
        },
        fd_fdstat_set_flags() { return 0; },
        path_open(dirfd, df, p, l, oflags, rb, ri, fdflags, outp) {
          const name = path(p, l); let data = self.files.get(name);
          if (!data) { if (!(oflags & 1)) return ENOENT; data = new Uint8Array(0); self.files.set(name, data); }
          else if (oflags & 8) { data = new Uint8Array(0); self.files.set(name, data); }
          const fd = self.nextFd++; self.fds.set(fd, { name, pos: 0, append: !!(fdflags & 1), dirty: !!(oflags & 9) });
          mem().setUint32(outp, fd, true); return 0;
        },
        fd_close(fd) { const f = self.fds.get(fd); if (!f) return 0; self.fds.delete(fd); if (f.dirty) self.save(); return 0; },
        fd_read(fd, iovs, n, outp) {
          const d = mem(), m = u8(); let total = 0;
          let src, f = null;
          if (fd === 0) src = self.stdin; else { f = self.fds.get(fd); if (!f) return EBADF; src = self.files.get(f.name) || new Uint8Array(0); }
          for (let i = 0; i < n; i++) {
            const buf = d.getUint32(iovs + i * 8, true), len = d.getUint32(iovs + i * 8 + 4, true);
            const pos = f ? f.pos : 0, chunk = src.subarray(pos, pos + len);
            m.set(chunk, buf); total += chunk.length;
            if (f) f.pos += chunk.length; else self.stdin = src = src.subarray(chunk.length);
            if (chunk.length < len) break;
          }
          d.setUint32(outp, total, true); return 0;
        },
        fd_write(fd, iovs, n, outp) {
          const d = mem(), m = u8(); let total = 0;
          for (let i = 0; i < n; i++) {
            const buf = d.getUint32(iovs + i * 8, true), len = d.getUint32(iovs + i * 8 + 4, true);
            const chunk = m.subarray(buf, buf + len); total += len;
            if (fd === 1 || fd === 2) self.io.write(self.dec.decode(chunk, { stream: true }));
            else {
              const f = self.fds.get(fd); if (!f) return EBADF;
              let data = self.files.get(f.name); if (f.append) f.pos = data.length;
              if (f.pos + len > data.length) { const nd = new Uint8Array(f.pos + len); nd.set(data); data = nd; self.files.set(f.name, data); }
              data.set(chunk, f.pos); f.pos += len; f.dirty = true;
            }
          }
          mem().setUint32(outp, total, true); return 0;
        },
        fd_seek(fd, off, whence, outp) {
          const f = self.fds.get(fd); if (!f) return 29;
          const size = self.files.get(f.name).length, o = Number(off);
          f.pos = whence === 0 ? o : whence === 1 ? f.pos + o : size + o; if (f.pos < 0) f.pos = 0;
          mem().setBigUint64(outp, BigInt(f.pos), true); return 0;
        },
        path_unlink_file(fd, p, l) { const n = path(p, l); if (!self.files.has(n)) return ENOENT; self.files.delete(n); self.save(); return 0; },
        path_remove_directory() { return ENOENT; },
        path_rename(f1, p1, l1, f2, p2, l2) {
          const a = path(p1, l1), b = path(p2, l2); if (!self.files.has(a)) return ENOENT;
          self.files.set(b, self.files.get(a)); self.files.delete(a); self.save(); return 0;
        },
        clock_time_get(id, prec, outp) { mem().setBigUint64(outp, BigInt(Date.now()) * 1000000n, true); return 0; },
        proc_exit(code) { throw new ExitError(code); },
      };
    }
  }
  root.StockVault = StockVault;
  if (typeof module !== "undefined") module.exports = { StockVault };
})(typeof window !== "undefined" ? window : globalThis);
