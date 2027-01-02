// run.mjs WASM WANT_EXIT [MEM_OFFSET HEX]
//
// Runs a ccwasm module under node.  WASI fd_write/fd_read/args/environ are
// implemented directly, and a small host "env" library supplies the libc
// functions that wasmrt.c leaves to the host.
import fs from 'node:fs';

const [file, wantExitS, memOff, memHex] = process.argv.slice(2);
const bytes = fs.readFileSync(file);
let got = null;
const state = { inst: null, heap: null, sizes: new Map(), errno: 0n, strerr: null, stdinFp: 1, files: new Map(), fileData: new Map(), nextFile: 5 };
function fileOf(fp) {
  const f = P(fp);
  if (f >= 5 && state.files.has(f)) return state.files.get(f);
  return null;
}
function fileBytes(fp) {
  const e = fileOf(fp);
  if (e) return e.buf;
  if (P(fp) === 1) {
    if (state.stdinFp >= 5 && state.files.has(state.stdinFp)) return state.files.get(state.stdinFp).buf;
    return Buffer.from(globalThis.__cw_stdin ?? '');
  }
  return Buffer.alloc(0);
}
function fileWrite(fp, bytes) {
  const f = P(fp);
  if (f === 4) return;
  if (f === 2) { stdoutWrite(bytes); return; }
  if (f === 3) { stderrWrite(bytes); return; }
  const e = fileOf(fp);
  if (!e) return;
  if (e.append) e.pos = e.buf.length;
  const before = e.buf.subarray(0, e.pos);
  const after = e.buf.subarray(Math.min(e.buf.length, e.pos + bytes.length));
  e.buf = Buffer.concat([before, Buffer.from(bytes), after]);
  e.pos += bytes.length;
  if (e.path !== null) state.fileData.set(e.path, e.buf);
}

const P = (x) => (typeof x === 'bigint' ? Number(x) : x);
const I64 = (x) => BigInt(x);
const mem = () => new Uint8Array(state.inst.exports.memory.buffer);
const dv = () => new DataView(state.inst.exports.memory.buffer);
const mem64 = () => {
  const v = new DataView(state.inst.exports.memory.buffer);
  return v;
};
function rdstr(ptr) {
  const m = mem();
  let a = P(ptr);
  const out = [];
  while (a < m.length && m[a] !== 0) out.push(m[a++]);
  return Buffer.from(out).toString('latin1');
}
function wrstr(ptr, s) {
  const m = mem();
  let a = P(ptr);
  for (let i = 0; i < s.length; i++) m[a + i] = s.charCodeAt(i) & 255;
  m[a + s.length] = 0;
}
function jsMalloc(n) {
  n = Number(n);
  if (n <= 0) n = 16;
  const memObj = state.inst.exports.memory;
  if (state.heap === null) state.heap = memObj.buffer.byteLength;
  let at = (state.heap + 15) & ~15;
  const need = at + n;
  const cur = memObj.buffer.byteLength;
  if (need > cur) {
    const pages = Math.ceil((need - cur) / 65536);
    memObj.grow(pages);
  }
  state.heap = at + n;
  state.sizes.set(at, n);
  return at;
}
function jsFree(p) { state.sizes.delete(P(p)); }

function doScan(input, fmt, ap) {
  let si = 0, fi = 0, assigned = 0, off = 0, any = false;
  const d = dv();
  const argSlot = () => {
    const v = d.getBigUint64(ap + off, true);
    off += 8;
    return Number(v);
  };
  while (fi < fmt.length) {
    const fc = fmt[fi];
    if (/\s/.test(fc)) {
      while (fi < fmt.length && /\s/.test(fmt[fi])) fi++;
      while (si < input.length && /\s/.test(input[si])) si++;
      continue;
    }
    if (fc !== '%') {
      if (si < input.length && input[si] === fc) { si++; fi++; continue; }
      break;
    }
    fi++;
    if (fmt[fi] === '%') {
      if (si < input.length && input[si] === '%') { si++; fi++; continue; }
      break;
    }
    let suppress = false;
    if (fmt[fi] === '*') { suppress = true; fi++; }
    let width = 0;
    while (fi < fmt.length && /[0-9]/.test(fmt[fi])) { width = width * 10 + (fmt.charCodeAt(fi) - 48); fi++; }
    let len = 0;
    if (fmt[fi] === 'h') { if (fmt[fi + 1] === 'h') { len = 2; fi += 2; } else { len = 1; fi++; } }
    else if (fmt[fi] === 'l') { if (fmt[fi + 1] === 'l') { len = 3; fi += 2; } else { len = 3; fi++; } }
    else if (fmt[fi] === 'L' || fmt[fi] === 'z' || fmt[fi] === 'j' || fmt[fi] === 't') { len = 3; fi++; }
    const conv = fmt[fi++];
    let scanset = null, negset = false;
    if (conv === '[') {
      if (fmt[fi] === '^') { negset = true; fi++; }
      const start = fi;
      if (fmt[fi] === ']') fi++;
      while (fi < fmt.length && fmt[fi] !== ']') fi++;
      scanset = fmt.slice(start, fi);
      fi++;
    }
    if (conv !== 'n' && conv !== '[' && conv !== 'c') {
      while (si < input.length && /\s/.test(input[si])) si++;
    }
    if (conv === 'n') {
      if (!suppress) { const p = argSlot(); d.setInt32(p, si, true); }
      continue;
    }
    if (si >= input.length && conv !== 'c') return any ? assigned : -1;
    let tok = '';
    if (conv === 'd' || conv === 'i' || conv === 'u') {
      let p = si, neg = false;
      if (input[p] === '-' || input[p] === '+') { neg = input[p] === '-'; p++; }
      let base = 10;
      if (conv === 'i' && input[p] === '0') {
        if (input[p + 1] === 'x' || input[p + 1] === 'X') { base = 16; p += 2; }
        else base = 8;
      }
      const st = p;
      while (p < input.length && (width === 0 || p - si < width)) {
        const c = input.charCodeAt(p); let dg = -1;
        if (c >= 48 && c <= 57) dg = c - 48;
        else if (base === 16 && c >= 97 && c <= 102) dg = c - 87;
        else if (base === 16 && c >= 65 && c <= 70) dg = c - 55;
        if (dg < 0 || dg >= base) break;
        p++;
      }
      if (p === st) break;
      let v = BigInt(parseInt(input.slice(st, p), base));
      if (neg) v = -v;
      si = p;
      if (!suppress) {
        const ptr = argSlot();
        if (len === 2) d.setInt8(ptr, Number(v & 255n), true);
        else if (len === 1) d.setInt16(ptr, Number(v & 65535n), true);
        else if (len === 3) d.setBigInt64(ptr, BigInt.asIntN(64, v), true);
        else d.setInt32(ptr, Number(BigInt.asIntN(32, v)), true);
        assigned++;
      }
    } else if (conv === 'x' || conv === 'X' || conv === 'o' || conv === 'p') {
      let p = si, neg = false;
      if (input[p] === '-' || input[p] === '+') { neg = input[p] === '-'; p++; }
      if (p + 1 < input.length && input[p] === '0' && (input[p + 1] === 'x' || input[p + 1] === 'X')) p += 2;
      const base = (conv === 'o') ? 8 : 16;
      const st = p;
      while (p < input.length && (width === 0 || p - si < width)) {
        const c = input.charCodeAt(p); let dg = -1;
        if (c >= 48 && c <= 57) dg = c - 48;
        else if (base === 16 && c >= 97 && c <= 102) dg = c - 87;
        else if (base === 16 && c >= 65 && c <= 70) dg = c - 55;
        if (dg < 0 || dg >= base) break;
        p++;
      }
      if (p === st) break;
      let v = BigInt(parseInt(input.slice(st, p), base));
      if (neg) v = -v;
      si = p;
      if (!suppress) {
        const ptr = argSlot();
        if (len === 2) d.setUint8(ptr, Number(v & 255n));
        else if (len === 1) d.setUint16(ptr, Number(v & 65535n), true);
        else if (len === 3) d.setBigUint64(ptr, BigInt.asUintN(64, v), true);
        else d.setUint32(ptr, Number(BigInt.asUintN(32, v)), true);
        assigned++;
      }
    } else if (conv === 'f' || conv === 'e' || conv === 'g' || conv === 'E' || conv === 'G' || conv === 'a') {
      const rest = input.slice(si);
      const m = /^[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?/.exec(rest);
      if (!m) break;
      const s2 = (width > 0 ? m[0].slice(0, width) : m[0]);
      si += s2.length;
      if (!suppress) {
        const ptr = argSlot();
        if (conv === 'f' && len === 0) d.setFloat32(ptr, Number(s2), true);
        else d.setFloat64(ptr, Number(s2), true);
        assigned++;
      }
    } else if (conv === 's') {
      const st = si;
      while (si < input.length && !/\s/.test(input[si]) && (width === 0 || si - st < width)) si++;
      if (si === st) break;
      if (!suppress) {
        const ptr = argSlot();
        const m2 = mem();
        for (let i = st; i < si; i++) m2[ptr + i - st] = input.charCodeAt(i);
        m2[ptr + si - st] = 0;
        assigned++;
      }
    } else if (conv === 'c') {
      if (si >= input.length) break;
      const n = width > 0 ? width : 1;
      if (si + n > input.length) break;
      if (!suppress) {
        const ptr = argSlot();
        const m2 = mem();
        for (let i = 0; i < n; i++) m2[ptr + i] = input.charCodeAt(si + i);
        assigned++;
      }
      si += n;
    } else if (conv === '[') {
      const st = si;
      while (si < input.length && (width === 0 || si - st < width)) {
        const c = input[si];
        const inSet = scanset.indexOf(c) >= 0;
        if ((!negset && !inSet) || (negset && inSet)) break;
        si++;
      }
      if (si === st) break;
      if (!suppress) {
        const ptr = argSlot();
        const m2 = mem();
        for (let i = st; i < si; i++) m2[ptr + i - st] = input.charCodeAt(i);
        m2[ptr + si - st] = 0;
        assigned++;
      }
    } else break;
    any = true;
  }
  return any || assigned > 0 ? assigned : (si >= input.length ? -1 : assigned);
}

const stdoutWrite = (s) => process.stdout.write(s);
const stderrWrite = (s) => process.stderr.write(s);

function errnoAddr() {
  if (state.errno === 0n) state.errno = I64(jsMalloc(16));
  return P(state.errno);
}
function setErrno(v) { dv().setInt32(errnoAddr(), v, true); }

function parseInt64(s0, endPtr, base0, unsigned) {
  const str = rdstr(s0);
  let i = 0;
  while (i < str.length && /\s/.test(str[i])) i++;
  let neg = false;
  if (str[i] === '-') { neg = true; i++; }
  else if (str[i] === '+') i++;
  let base = P(base0);
  let pfx = false;
  if (base === 0) {
    if (str[i] === '0' && (str[i + 1] === 'x' || str[i + 1] === 'X')) { base = 16; pfx = true; }
    else if (str[i] === '0') base = 8;
    else base = 10;
  } else if (base === 16 && str[i] === '0' && (str[i + 1] === 'x' || str[i + 1] === 'X')) {
    pfx = true;
  }
  const pstart = i;
  if (pfx) {
    const c = str.charCodeAt(i + 2);
    if ((c >= 48 && c <= 57) || (c >= 65 && c <= 70) || (c >= 97 && c <= 102)) i += 2;
  }
  const start = i;
  let v = 0n;
  while (i < str.length) {
    const c = str.charCodeAt(i);
    let d = -1;
    if (c >= 48 && c <= 57) d = c - 48;
    else if (c >= 65 && c <= 90) d = c - 55;
    else if (c >= 97 && c <= 122) d = c - 87;
    if (d < 0 || d >= base) break;
    v = v * BigInt(base) + BigInt(d);
    i++;
  }
  if (i === start) {
    if (endPtr) dv().setBigUint64(P(endPtr), I64(P(s0)), true);
    return unsigned ? 0n : 0n;
  }
  if (endPtr) dv().setBigUint64(P(endPtr), I64(P(s0) + i), true);
  if (unsigned) {
    const max = (1n << 64n) - 1n;
    let val = neg ? -v : v;
    if (neg) {
      if (v > (1n << 64n)) { setErrno(34); return BigInt.asIntN(64, max); }
      val = (1n << 64n) - v;
    } else if (v > max) { setErrno(34); return BigInt.asIntN(64, max); }
    return BigInt.asIntN(64, val);
  }
  const min = -(1n << 63n), max = (1n << 63n) - 1n;
  let val = neg ? -v : v;
  if (val > max) { setErrno(34); val = max; }
  else if (val < min) { setErrno(34); val = min; }
  return BigInt.asIntN(64, val);
}

function parseDouble(s0, endPtr) {
  const str = rdstr(s0);
  let i = 0;
  while (i < str.length && /\s/.test(str[i])) i++;
  const rest = str.slice(i);
  const m = /^[+-]?(?:inf(?:inity)?|nan(?:\([^)]*\))?|(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?)/i.exec(rest);
  if (!m) {
    if (endPtr) dv().setBigUint64(P(endPtr), I64(P(s0)), true);
    return 0;
  }
  const tok = m[0];
  let v;
  if (/^[+-]?inf/i.test(tok)) v = tok[0] === '-' ? -Infinity : Infinity;
  else if (/^[+-]?nan/i.test(tok)) v = NaN;
  else v = Number(tok);
  if (endPtr) dv().setBigUint64(P(endPtr), I64(P(s0) + i + tok.length), true);
  return v;
}

const env = {
  // string/memory
  strlen(s) { let a = P(s), n = 0; const m = mem(); while (m[a + n] !== 0) n++; return I64(n); },
  strcmp(a, b) {
    const m = mem(); let x = P(a), y = P(b);
    while (m[x] !== 0 && m[x] === m[y]) { x++; y++; }
    return m[x] - m[y];
  },
  strncmp(a, b, n) {
    const m = mem(); let x = P(a), y = P(b); n = P(n);
    while (n > 0 && m[x] !== 0 && m[x] === m[y]) { x++; y++; n--; }
    return n === 0 ? 0 : m[x] - m[y];
  },
  strcpy(d, s) {
    const m = mem(); let x = P(d), y = P(s);
    while (m[y] !== 0) { m[x++] = m[y++]; }
    m[x] = 0; return I64(d);
  },
  strncpy(d, s, n) {
    const m = mem(); let x = P(d), y = P(s); n = P(n);
    while (n > 0 && m[y] !== 0) { m[x++] = m[y++]; n--; }
    while (n > 0) { m[x++] = 0; n--; }
    return I64(d);
  },
  strcat(d, s) {
    const m = mem(); let x = P(d), y = P(s);
    while (m[x] !== 0) x++;
    while (m[y] !== 0) m[x++] = m[y++];
    m[x] = 0; return I64(d);
  },
  strncat(d, s, n) {
    const m = mem(); let x = P(d), y = P(s); n = P(n);
    while (m[x] !== 0) x++;
    while (n > 0 && m[y] !== 0) { m[x++] = m[y++]; n--; }
    m[x] = 0; return I64(d);
  },
  strchr(s, c) {
    const m = mem(); let a = P(s); c = P(c) & 255;
    for (;;) {
      if (m[a] === c) return I64(a);
      if (m[a] === 0) return 0n;
      a++;
    }
  },
  strrchr(s, c) {
    const m = mem(); let a = P(s); c = P(c) & 255; let last = 0;
    for (;;) {
      if (m[a] === c) last = a;
      if (m[a] === 0) break;
      a++;
    }
    return last === 0 ? 0n : I64(last);
  },
  strspn(s, a) {
    const m = mem(); let x = P(s); let n = 0; const set = rdstr(a);
    while (m[x] !== 0 && set.includes(String.fromCharCode(m[x]))) { x++; n++; }
    return I64(n);
  },
  strcspn(s, a) {
    const m = mem(); let x = P(s); let n = 0; const set = rdstr(a);
    while (m[x] !== 0 && !set.includes(String.fromCharCode(m[x]))) { x++; n++; }
    return I64(n);
  },
  strpbrk(s, a) {
    const m = mem(); let x = P(s); const set = rdstr(a);
    while (m[x] !== 0) {
      if (set.includes(String.fromCharCode(m[x]))) return I64(x);
      x++;
    }
    return 0n;
  },
  strstr(h, n) {
    const m = mem(); const x = P(h), y = P(n);
    const ns = rdstr(n);
    if (ns.length === 0) return I64(x);
    let a = x;
    for (;;) {
      let ok = true;
      for (let k = 0; k < ns.length; k++) {
        if (m[a + k] !== ns.charCodeAt(k)) { ok = false; break; }
      }
      if (ok) return I64(a);
      if (m[a] === 0) return 0n;
      a++;
    }
  },
  strtok(s, d) {
    const m = mem(); const set = rdstr(d);
    let pos = s ? P(s) : (state.strtok ?? 0);
    if (!pos) return 0n;
    while (m[pos] !== 0 && set.includes(String.fromCharCode(m[pos]))) pos++;
    if (m[pos] === 0) { state.strtok = 0; return 0n; }
    const start = pos;
    while (m[pos] !== 0 && !set.includes(String.fromCharCode(m[pos]))) pos++;
    if (m[pos] === 0) state.strtok = 0;
    else { m[pos] = 0; state.strtok = pos + 1; }
    return I64(start);
  },
  memcmp(a, b, n) {
    const m = mem(); let x = P(a), y = P(b); n = P(n);
    for (let i = 0; i < n; i++) if (m[x + i] !== m[y + i]) return m[x + i] - m[y + i];
    return 0;
  },
  memchr(p, c, n) {
    const m = mem(); let a = P(p); n = P(n); c = P(c) & 255;
    for (let i = 0; i < n; i++) if (m[a + i] === c) return I64(a + i);
    return 0n;
  },
  memcpy(d, s, n) {
    const m = mem(); let x = P(d), y = P(s); n = P(n);
    m.copyWithin(x, y, y + n);
    return I64(d);
  },
  memmove(d, s, n) {
    const m = mem(); let x = P(d), y = P(s); n = P(n);
    m.copyWithin(x, y, y + n);
    return I64(d);
  },
  memset(d, c, n) {
    const m = mem(); let x = P(d); n = P(n); c = P(c) & 255;
    m.fill(c, x, x + n);
    return I64(d);
  },
  bzero(d, n) { const m = mem(); const x = P(d); m.fill(0, x, x + P(n)); },
  // ctype (glibc class bits)
  isalpha(c) { c = P(c); return ((c >= 65 && c <= 90) || (c >= 97 && c <= 122)) ? 0x400 : 0; },
  isdigit(c) { c = P(c); return (c >= 48 && c <= 57) ? 0x800 : 0; },
  isalnum(c) { c = P(c); return ((c >= 48 && c <= 57) || (c >= 65 && c <= 90) || (c >= 97 && c <= 122)) ? 0x8 : 0; },
  isspace(c) { c = P(c); return (c === 32 || (c >= 9 && c <= 13)) ? 0x2000 : 0; },
  isblank(c) { c = P(c); return (c === 32 || c === 9) ? 0x1 : 0; },
  islower(c) { c = P(c); return (c >= 97 && c <= 122) ? 0x200 : 0; },
  isupper(c) { c = P(c); return (c >= 65 && c <= 90) ? 0x100 : 0; },
  ispunct(c) {
    c = P(c);
    return (c >= 33 && c <= 126 && !((c >= 48 && c <= 57) || (c >= 65 && c <= 90) || (c >= 97 && c <= 122))) ? 0x4 : 0;
  },
  isxdigit(c) { c = P(c); return ((c >= 48 && c <= 57) || (c >= 65 && c <= 70) || (c >= 97 && c <= 102)) ? 0x1000 : 0; },
  iscntrl(c) { c = P(c); return ((c >= 0 && c < 32) || c === 127) ? 0x2 : 0; },
  isprint(c) { c = P(c); return (c >= 32 && c < 127) ? 0x4000 : 0; },
  isgraph(c) { c = P(c); return (c > 32 && c < 127) ? 0x8000 : 0; },
  tolower(c) { c = P(c); return env.isupper(c) ? c + 32 : c; },
  toupper(c) { c = P(c); return env.islower(c) ? c - 32 : c; },
  // stdlib
  abs(x) { x = P(x) | 0; return x < 0 ? -x : x; },
  labs(x) { x = BigInt(x); return x < 0n ? -x : x; },
  atoi(s) { return Number(parseInt64(s, 0, 10, false)) | 0; },
  atol(s) { return parseInt64(s, 0, 10, false); },
  atof(s) { return parseDouble(s, 0); },
  strtol(s0, endPtr, base0) { return parseInt64(s0, endPtr, base0, false); },
  strtoll(s0, endPtr, base0) { return parseInt64(s0, endPtr, base0, false); },
  strtoul(s0, endPtr, base0) { return parseInt64(s0, endPtr, base0, true); },
  strtoull(s0, endPtr, base0) { return parseInt64(s0, endPtr, base0, true); },
  strtod(s0, endPtr) { return parseDouble(s0, endPtr); },
  malloc(n) { return I64(jsMalloc(P(n))); },
  calloc(n, sz) {
    const total = P(n) * P(sz);
    const at = jsMalloc(total);
    mem().fill(0, at, at + total);
    return I64(at);
  },
  realloc(p, n) {
    const total = P(n);
    const at = jsMalloc(total);
    if (p) {
      const old = state.sizes.get(P(p)) || 0;
      const take = Math.min(old, total);
      mem().copyWithin(at, P(p), P(p) + take);
    }
    return I64(at);
  },
  free(p) { jsFree(p); },
  putchar(c) { stdoutWrite(String.fromCharCode(P(c) & 255)); return P(c) & 255; },
  puts(s) { const t = rdstr(s); stdoutWrite(t + '\n'); return t.length + 1; },
  fflush(f) { return 0; },
  fputs(s, fp) {
    fileWrite(fp, Buffer.from(rdstr(s), 'latin1'));
    return 1;
  },
  fputc(c, fp) { return env.putc(c, fp); },
  putc(c, fp) {
    const ch = Buffer.from([P(c) & 255]);
    fileWrite(fp, ch);
    return P(c) & 255;
  },
  fwrite(p, sz, n, fp) {
    const total = P(sz) * P(n);
    const m = mem(); const a = P(p);
    fileWrite(fp, Buffer.from(m.slice(a, a + total)));
    return I64(P(n));
  },
  fopen(path, mode) {
    const p = rdstr(path), md = rdstr(mode);
    if (p === '/dev/null') return 4n;
    let buf = state.fileData.get(p);
    if (md.charCodeAt(0) === 114 && !buf) {
      setErrno(2);
      return 0n;
    }
    if (md.indexOf('w') >= 0 || !buf) {
      buf = Buffer.alloc(0);
      state.fileData.set(p, buf);
    }
    const fp = state.nextFile++;
    state.files.set(fp, {
      buf, path: p, pos: md.charCodeAt(0) === 97 ? buf.length : 0,
      read: md.indexOf('r') >= 0 || md.indexOf('+') >= 0,
      write: md.indexOf('w') >= 0 || md.indexOf('a') >= 0 || md.indexOf('+') >= 0,
      append: md.charCodeAt(0) === 97, eof: false
    });
    return I64(fp);
  },
  freopen(path, mode, stream) {
    if (P(stream) >= 5) state.files.delete(P(stream));
    const fp = env.fopen(path, mode);
    if (P(stream) === 1) state.stdinFp = P(fp);
    return fp;
  },
  fclose(fp) {
    const e = fileOf(fp);
    if (e && e.path !== null) state.fileData.set(e.path, e.buf);
    if (P(fp) >= 5) state.files.delete(P(fp));
    return 0;
  },
  feof(fp) { const e = fileOf(fp); if (!e) return 0; return e.pos >= e.buf.length ? 1 : 0; },
  ferror(fp) { return 0; },
  rewind(fp) { const e = fileOf(fp); if (e) { e.pos = 0; e.eof = false; e.push = []; } },
  fseek(fp, off, wh) {
    const e = fileOf(fp); if (!e) return -1;
    const w = P(wh), o = P(off);
    e.pos = w === 0 ? o : w === 1 ? e.pos + o : e.buf.length + o;
    if (e.pos < 0) e.pos = 0;
    return 0;
  },
  ftell(fp) { const e = fileOf(fp); return I64(e ? e.pos : 0); },
  fgetc(fp) {
    const e = fileOf(fp);
    if (!e) return -1;
    if (e.push && e.push.length > 0) return e.push.pop();
    if (e.pos >= e.buf.length) return -1;
    return e.buf[e.pos++];
  },
  ungetc(c, fp) {
    const e = fileOf(fp);
    if (e) { if (!e.push) e.push = []; e.push.push(P(c) & 255); }
    return P(c);
  },
  fgets(s, n, fp) {
    const e = fileOf(fp);
    if (!e || P(n) <= 0) return 0n;
    if (e.pos >= e.buf.length) return 0n;
    const m = mem(); let a = P(s); let lim = P(n) - 1; let k = 0;
    while (k < lim && e.pos < e.buf.length) {
      const c = e.buf[e.pos++];
      m[a++] = c; k++;
      if (c === 10) break;
    }
    m[a] = 0;
    return I64(s);
  },
  fread(p, sz, n, fp) {
    const e = fileOf(fp);
    const want = P(sz) * P(n);
    const data = fileBytes(fp);
    let at = e ? e.pos : 0;
    const avail = Math.max(0, Math.min(want, data.length - at));
    const m = mem(); m.set(data.subarray(at, at + avail), P(p));
    if (e) e.pos += avail;
    return I64(P(sz) > 0 ? Math.floor(avail / P(sz)) : 0);
  },
  tmpfile() {
    const fp = state.nextFile++;
    state.files.set(fp, { buf: Buffer.alloc(0), path: null, pos: 0, read: true, write: true, append: false, eof: false });
    return I64(fp);
  },
  remove(p) { state.fileData.delete(rdstr(p)); return 0; },
  rename(a, b) {
    const x = rdstr(a), y = rdstr(b);
    const d = state.fileData.get(x);
    if (d) { state.fileData.set(y, d); state.fileData.delete(x); }
    return 0;
  },
  fnmatch(pat, str, flags) {
    const p = rdstr(pat), t = rdstr(str);
    const m = (a, b) => {
      if (a === p.length) return b === t.length;
      const c = p[a];
      if (c === '*') {
        let k = b;
        for (;;) {
          if (m(a + 1, k)) return true;
          if (k >= t.length) return false;
          k++;
        }
      }
      if (b >= t.length) return false;
      if (c === '?') return m(a + 1, b + 1);
      if (c === '[') {
        let j = a + 1, neg = false;
        if (p[j] === '!') { neg = true; j++; }
        let ok = false;
        while (j < p.length && p[j] !== ']') {
          if (j + 2 < p.length && p[j + 1] === '-') {
            if (t[b] >= p[j] && t[b] <= p[j + 2]) ok = true;
            j += 3;
          } else {
            if (t[b] === p[j]) ok = true;
            j++;
          }
        }
        if (neg) ok = !ok;
        return ok && m(j + 1, b + 1);
      }
      return c === t[b] && m(a + 1, b + 1);
    };
    return m(0, 0) ? 0 : 1;
  },
  strftime(buf, max, fmt, tm) {
    const f = rdstr(fmt);
    const t = P(tm);
    const d = dv();
    const year = d.getInt32(t + 20, true) + 1900;
    const mon = d.getInt32(t + 16, true);
    const mday = d.getInt32(t + 12, true);
    const hour = d.getInt32(t + 8, true);
    const min = d.getInt32(t + 4, true);
    const sec = d.getInt32(t + 0, true);
    const p2 = (x) => String(x).padStart(2, '0');
    const map = {
      Y: String(year), m: p2(mon + 1), d: p2(mday), H: p2(hour), M: p2(min), S: p2(sec)
    };
    let out = '';
    for (let i = 0; i < f.length; i++) {
      if (f[i] === '%' && i + 1 < f.length) {
        const c = f[++i];
        out += (c in map) ? map[c] : '%' + c;
      } else out += f[i];
    }
    const m = mem();
    let cap = P(max);
    if (cap > 0) {
      const n = Math.min(out.length, cap - 1);
      for (let i = 0; i < n; i++) m[P(buf) + i] = out.charCodeAt(i);
      m[P(buf) + n] = 0;
    }
    return I64(out.length);
  },
  sscanf(str, fmt, ap) { return doScan(rdstr(str), rdstr(fmt), P(ap)); },
  scanf(fmt, ap) { return doScan(fileBytes(1).toString('latin1'), rdstr(fmt), P(ap)); },
  fscanf(fp, fmt, ap) { return doScan(fileBytes(fp).toString('latin1'), rdstr(fmt), P(ap)); },
  __errno_location() {
    return state.errno === 0n ? (state.errno = I64(jsMalloc(16))) : state.errno;
  },
  strerror(e) {
    if (!state.strerr) state.strerr = jsMalloc(128);
    const msgs = { 2: 'No such file or directory', 22: 'Invalid argument', 34: 'Numerical result out of range' };
    wrstr(state.strerr, msgs[P(e)] ?? ('Unknown error ' + P(e)));
    return I64(state.strerr);
  },
};
function math1(fn) { return (x) => fn(x); }
function math2(fn) { return (x, y) => fn(x, y); }
const unary = ['sin', 'cos', 'tan', 'asin', 'acos', 'atan', 'sinh', 'cosh', 'tanh',
  'asinh', 'acosh', 'atanh', 'exp', 'expm1', 'log', 'log1p', 'log2', 'log10',
  'sqrt', 'cbrt', 'ceil', 'floor', 'trunc'];
for (const name of unary) {
  env[name] = (x) => Math[name](x);
  env[name + 'f'] = (x) => Math[name](x);
  env[name + 'l'] = (x) => Math[name](x);
}
env.fabs = (x) => Math.abs(x); env.fabsf = env.fabs; env.fabsl = env.fabs;
env.round = (x) => x < 0 ? -Math.floor(-x + 0.5) : Math.floor(x + 0.5); env.roundf = env.round;
env.roundl = env.round;
env.exp2 = (x) => Math.pow(2, x); env.exp2f = env.exp2; env.exp2l = env.exp2;
env.atan2 = math2(Math.atan2); env.atan2f = env.atan2;
env.pow = math2(Math.pow); env.powf = env.pow;
env.hypot = math2(Math.hypot); env.hypotf = env.hypot;
env.fmod = math2((a, b) => a % b); env.fmodf = env.fmod;
env.fmin = math2(Math.min); env.fminf = env.fmin;
env.fmax = math2(Math.max); env.fmaxf = env.fmax;
env.copysign = (x, y) => Math.abs(x) * (y < 0 || Object.is(y, -0) ? -1 : 1);
env.copysignf = env.copysign;
env.fma = (x, y, z) => x * y + z; env.fmaf = env.fma;
env.fdim = (x, y) => x > y ? x - y : 0; env.fdimf = env.fdim;
env.remainder = (x, y) => x - y * Math.round(x / y); env.remainderf = env.remainder;
function roundEven(x) {
  const f = Math.floor(x), d = x - f;
  if (d < 0.5) return f;
  if (d > 0.5) return f + 1;
  return (f & 1) ? f + 1 : f;
}
env.rint = roundEven; env.rintf = env.rint;
env.nearbyint = env.rint; env.nearbyintf = env.rint;
env.ldexp = (x, e) => x * Math.pow(2, P(e)); env.ldexpf = env.ldexp;
env.scalbn = env.ldexp; env.scalbnf = env.ldexp;
env.scalbln = env.ldexp; env.scalblnf = env.ldexp;
env.frexp = (x, eptr) => {
  if (x === 0) { dv().setInt32(P(eptr), 0, true); return 0; }
  const e = Math.floor(Math.log2(Math.abs(x))) + 1;
  dv().setInt32(P(eptr), e, true);
  return x / Math.pow(2, e);
};
env.frexpf = env.frexp;
env.modf = (x, iptr) => {
  const ip = Math.trunc(x);
  dv().setFloat64(P(iptr), ip, true);
  return x - ip;
};
env.modff = env.modf;
env.logb = (x) => x === 0 ? -Infinity : Math.floor(Math.log2(Math.abs(x)));
env.logbf = env.logb;
env.ilogb = (x) => { const v = env.logb(x); return Number.isFinite(v) ? Math.trunc(v) : -2147483648; };
env.ilogbf = env.ilogb;
env.nextafter = (x, y) => {
  if (Number.isNaN(x) || Number.isNaN(y)) return NaN;
  if (x === y) return y;
  const buf = new ArrayBuffer(8), dv2 = new DataView(buf);
  dv2.setFloat64(0, x, true); let u = dv2.getBigUint64(0, true);
  if (Object.is(x, -0)) u = 0x8000000000000000n;
  if ((x < y) === (x >= 0)) u += 1n; else u -= 1n;
  dv2.setBigUint64(0, u, true); return dv2.getFloat64(0, true);
};
env.nextafterf = env.nextafter;
env.erf = (x) => {
  const t = 1 / (1 + 0.3275911 * Math.abs(x));
  const y = 1 - (((((1.061405429 * t - 1.453152027) * t) + 1.421413741) * t - 0.284496736) * t + 0.254829592) * t * Math.exp(-x * x);
  return x >= 0 ? y : -y;
};
env.erff = env.erf;
env.erfc = (x) => 1 - env.erf(x); env.erfcf = env.erfc;
function jsLgamma(x) {
  const cof = [0.99999999999980993, 676.5203681218851, -1259.1392167224028,
    771.32342877765313, -176.61502916214059, 12.507343278686905,
    -0.13857109526572012, 9.9843695780195716e-6, 1.5056327351493116e-7];
  if (x < 0.5) return Math.log(Math.PI / Math.sin(Math.PI * x)) - jsLgamma(1 - x);
  x -= 1;
  let a = cof[0];
  const t = x + 7.5;
  for (let i = 1; i < 9; i++) a += cof[i] / (x + i);
  return 0.5 * Math.log(2 * Math.PI) + (x + 0.5) * Math.log(t) - t + Math.log(a);
}
function jsTgamma(x) {
  if (x < 0.5) return Math.PI / (Math.sin(Math.PI * x) * jsTgamma(1 - x));
  return Math.exp(jsLgamma(x));
}
env.tgamma = (x) => jsTgamma(x);
env.tgammaf = env.tgamma;
env.lgamma = (x) => jsLgamma(x); env.lgammaf = env.lgamma;
env.isnan = (x) => Number.isNaN(x) ? 1 : 0;
env.isinf = (x) => (!Number.isNaN(x) && !Number.isFinite(x)) ? 1 : 0;
env.isfinite = (x) => Number.isFinite(x) ? 1 : 0;
env.signbit = (x) => (x < 0 || Object.is(x, -0)) ? 1 : 0;

env.llabs = env.labs;
env.lround = (x) => I64(env.round(x)); env.lroundf = env.lround; env.llround = env.lround; env.llroundf = env.lround;
env.htonl = (x) => { const v = P(x) >>> 0; return ((v << 24) | ((v & 0xff00) << 8) | ((v >>> 8) & 0xff00) | (v >>> 24)) | 0; };
env.ntohl = env.htonl;
env.htons = (x) => { const v = P(x) & 0xffff; return ((v << 8) | (v >>> 8)) & 0xffff; };
env.ntohs = env.htons;
env.strdup = (s) => { const t = rdstr(s); const at = jsMalloc(t.length + 1); wrstr(at, t); return I64(at); };
// wchar_t is a 4-byte int
env.wcslen = (s) => { let a = P(s), n = 0; const d = dv(); while (d.getInt32(a + 4 * n, true) !== 0) n++; return I64(n); };
env.wcscpy = (d, s) => {
  const n = Number(env.wcslen(s));
  mem().copyWithin(P(d), P(s), P(s) + 4 * (n + 1));
  return I64(P(d));
};

env.__memcpy_chk = (d, s, n) => { mem().copyWithin(P(d), P(s), P(s) + Number(n)); return I64(P(d)); };
env.strnlen = (s, max) => { const m = mem(), a = P(s), k = Number(max); let n = 0; while (n < k && m[a + n] !== 0) n++; return I64(n); };
env.strcasecmp = (a, b) => {
  const x = rdstr(a).toLowerCase(), y = rdstr(b).toLowerCase();
  return x < y ? -1 : x > y ? 1 : 0;
};
env.wcscmp = (a, b) => {
  const d = dv();
  for (let i = P(a), j = P(b); ; i += 4, j += 4) {
    const x = d.getInt32(i, true), y = d.getInt32(j, true);
    if (x !== y) return x < y ? -1 : 1;
    if (x === 0) return 0;
  }
};
// struct in_addr arrives as the address of a copy; the result is one static buffer, as in libc
env.inet_ntoa = (p) => {
  const a = P(p);
  if (state.ntoa === undefined) state.ntoa = jsMalloc(16);
  wrstr(state.ntoa, Array.from(mem().slice(a, a + 4)).join('.'));
  return I64(state.ntoa);
};

const envProxy = new Proxy(env, {
  get(target, prop) {
    if (prop in target) return target[prop];
    return () => { throw new Error('unimplemented host import: env.' + String(prop)); };
  }
});

const wasi = {
  proc_exit(c) { got = c; throw { wasiExit: c }; },
  fd_write(fd, iovs, n, nw) {
    const m = mem(), d = dv();
    let total = 0;
    for (let i = 0; i < n; i++) {
      const ptr = d.getUint32(P(iovs) + i * 8, true);
      const len = d.getUint32(P(iovs) + i * 8 + 4, true);
      const chunk = Buffer.from(m.slice(ptr, ptr + len));
      if (fd === 1) stdoutWrite(chunk);
      else if (fd === 2) stderrWrite(chunk);
      else if (fd === 3) {}
      else fileWrite(fd + 1, chunk);
      total += len;
    }
    if (nw) d.setUint32(P(nw), total, true);
    return 0;
  },
  fd_read(fd, iovs, n, nr) {
    const set = (globalThis.__cw_stdin ?? '');
    const data = Buffer.from(set);
    const m = mem(), d = dv();
    let total = 0;
    let pos = globalThis.__cw_stdin_pos ?? 0;
    for (let i = 0; i < n; i++) {
      const ptr = d.getUint32(P(iovs) + i * 8, true);
      const len = d.getUint32(P(iovs) + i * 8 + 4, true);
      const take = Math.min(len, data.length - pos);
      if (take > 0) { m.set(data.subarray(pos, pos + take), ptr); pos += take; total += take; }
    }
    globalThis.__cw_stdin_pos = pos;
    if (nr) d.setUint32(P(nr), total, true);
    return 0;
  },
  args_sizes_get(argc, size) {
    const args = (process.env.CWASM_ARGV ?? 'prog').split(' ');
    const d = dv();
    let n = 0; for (const a of args) n += a.length + 1;
    d.setUint32(P(argc), args.length, true);
    d.setUint32(P(size), n, true);
    return 0;
  },
  args_get(argv, buf) {
    const args = (process.env.CWASM_ARGV ?? 'prog').split(' ');
    const d = dv(); const m = mem();
    let at = P(buf);
    for (let i = 0; i < args.length; i++) {
      d.setUint32(P(argv) + i * 4, at, true);
      for (let j = 0; j < args[i].length; j++) m[at++] = args[i].charCodeAt(j);
      m[at++] = 0;
    }
    return 0;
  },
  environ_sizes_get(count, size) {
    const d = dv();
    d.setUint32(P(count), 0, true);
    d.setUint32(P(size), 0, true);
    return 0;
  },
  environ_get() { return 0; },
  clock_time_get(id, prec, out) {
    const ns = BigInt(Date.now()) * 1000000n;
    dv().setBigUint64(P(out), ns, true);
    return 0;
  },
  random_get(buf, len) {
    const m = mem(); for (let i = 0; i < P(len); i++) m[P(buf) + i] = (i * 37 + 11) & 255;
    return 0;
  },
  fd_fdstat_get(fd, st) {
    const d = dv();
    d.setUint8(P(st), 2); d.setUint16(P(st) + 2, 0, true);
    d.setBigUint64(P(st) + 8, 1n, true);
    d.setBigUint64(P(st) + 16, 1n, true);
    return 0;
  },
  fd_prestat_get() { return 8; },
  sched_yield() { return 0; },
};
const wasiProxy = new Proxy(wasi, {
  get(target, prop) {
    if (prop in target) return target[prop];
    return () => 0;
  }
});

const mod = new WebAssembly.Module(bytes);
const inst = new WebAssembly.Instance(mod, { wasi_snapshot_preview1: wasiProxy, env: envProxy });
state.inst = inst;
let threw = null;
try { inst.exports._start(); } catch (e) { threw = e; }
if (threw && threw.wasiExit === undefined) {
  console.error('runtime error', threw);
  process.exit(1);
}
const wantExit = Number(wantExitS);
if (got === null) {
  console.error('program did not call proc_exit; wanted', wantExit);
  process.exit(1);
}
if ((got & 255) !== (wantExit & 255)) {
  console.error('exit', got, 'wanted', wantExit);
  process.exit(1);
}
if (memOff !== undefined && memOff !== '') {
  const m = mem();
  const off = Number(memOff);
  const want = memHex.match(/../g).map(h => parseInt(h, 16));
  for (let i = 0; i < want.length; i++) {
    if (m[off + i] !== want[i]) {
      console.error('memory differs at', off + i, 'got', m[off + i], 'wanted', want[i]);
      process.exit(1);
    }
  }
}
