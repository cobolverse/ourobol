import { $, $$, esc, editor, json } from "./kit.js";

const site = await json("data/site.json");
$('[data-n="lines"]').textContent = site.lines.toLocaleString("en");
$("[data-commit]").textContent = site.commit.slice(0, 7);
$("[data-commit]").href = `https://github.com/cobolverse/ourobol/commit/${site.commit}`;

const own = await (await fetch("data/ourobol.cob")).text();
const words = own.replace(/^.{6}\*.*$/gm, "").replace(/\s+/g, " ");
$$(".snake textPath").forEach((ring, i) => {
  const chars = [236, 210, 185][i], at = words.indexOf("PROCEDURE DIVISION") + i * 4000;
  ring.textContent = words.slice(at, at + chars);
});

const worker = new Worker("worker.js", { type: "module" });
const waiting = new Map();
let calls = 0;
worker.onmessage = ({ data }) => { waiting.get(data.id)(data); waiting.delete(data.id); };
const compile = (source) => new Promise((done) => { const id = ++calls; waiting.set(id, done); worker.postMessage({ id, source }); });

const out = $("#out"), said = $("#said"), view = $("#view");
let example, latest = 0, c = "", showing = "c";

function show() {
  const output = showing === "output";
  $("#tab").textContent = output ? "what it prints" : "ouro-out.c";
  view.textContent = output ? "Show the C" : "Show its output";
  out.textContent = output ? example.output : c;
}
view.onclick = () => { showing = showing === "c" ? "output" : "c"; show(); };

const src = editor($("#src"), {
  label: "COBOL source",
  async onChange(text) {
    const mine = ++latest;
    view.hidden = !example || text !== example.source;
    if (view.hidden) showing = "c";
    const r = await compile(text);
    if (mine !== latest) return;
    const line = Number(/line (\d+)/.exec(r.said)?.[1]);
    src.mark((n) => (r.c === null && n === line ? "hit" : ""));
    c = r.c ?? "";
    said.className = r.c === null ? "bad" : "";
    said.textContent = r.c === null ? r.said || "ourobol stopped without a message."
      : `${text.trimEnd().split("\n").length} lines of COBOL to ${c.trimEnd().split("\n").length} lines of C in ${Math.max(1, Math.round(r.ms))} ms.`;
    show();
    $("#self").disabled = false;
  },
});

const pick = $("#pick");
pick.innerHTML = site.examples.map((e, i) => `<option value="${i}">${esc(e.title)}</option>`).join("");
pick.onchange = () => { example = site.examples[pick.value]; showing = "c"; src.set(example.source); };
pick.onchange();

$("#self").onclick = async () => {
  const button = $("#self"), o = $("#selfsaid");
  button.disabled = true;
  o.textContent = "Reading its own source…";
  const expected = await (await fetch("data/stage2.c")).text();
  const r = await compile(own);
  o.innerHTML = r.c === expected
    ? `<b>Identical.</b> ${site.lines.toLocaleString("en")} lines of COBOL became ${r.c.length.toLocaleString("en")} bytes of C in ${(r.ms / 1000).toFixed(1)} seconds, and every byte matches.`
    : `<b>Different.</b> ${esc(r.said) || "The C is not the C this compiler was built from."} Please <a href="https://github.com/cobolverse/ourobol/issues">open an issue</a>.`;
  button.disabled = false;
};
