// ourobol reads ouro-in.cob and writes ouro-out.c in its working directory. Its WORKING-STORAGE
// is only set up once, so every compilation gets a fresh instance (of a module compiled once).
import ouro from "./ouro.mjs";

const module = WebAssembly.compileStreaming(fetch("ouro.wasm"));

onmessage = async ({ data: { id, source } }) => {
  const wasm = await module;
  let said = "";
  const print = (line) => { said += line + "\n"; };
  const m = await ouro({
    print, printErr: print,
    instantiateWasm: (imports, done) => { WebAssembly.instantiate(wasm, imports).then(done); return {}; },
  });
  m.FS.writeFile("ouro-in.cob", source);
  const start = performance.now();
  let status = 0;
  try { status = m.callMain([]) || 0; } catch (e) { status = e.status ?? 1; if (e.status === undefined) said += String(e); }
  const ms = performance.now() - start;
  const c = status === 0 ? m.FS.readFile("ouro-out.c", { encoding: "utf8" }) : null;
  postMessage({ id, c, said: said.trim(), ms });
};
