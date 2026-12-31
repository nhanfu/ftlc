// run.mjs WASM WANT_EXIT [MEM_OFFSET HEX]
import fs from 'node:fs';
const [file, wantExitS, memOff, memHex] = process.argv.slice(2);
const bytes = fs.readFileSync(file);
let got = null;
const mod = new WebAssembly.Module(bytes);
const inst = new WebAssembly.Instance(mod, {
  wasi_snapshot_preview1: {
    proc_exit(c) { got = c; throw { wasiExit: c }; }
  }
});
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
if ((got | 0) !== (wantExit | 0)) {
  console.error('exit', got, 'wanted', wantExit);
  process.exit(1);
}
if (memOff !== undefined && memOff !== '') {
  const mem = new Uint8Array(inst.exports.memory.buffer);
  const off = Number(memOff);
  const want = memHex.match(/../g).map(h => parseInt(h, 16));
  for (let i = 0; i < want.length; i++) {
    if (mem[off + i] !== want[i]) {
      console.error('memory differs at', off + i, 'got', mem[off + i], 'wanted', want[i]);
      process.exit(1);
    }
  }
}
