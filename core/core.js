/* DSA Lab core: classic script (works from file://). Exposes the global DSA.
 *
 * DSA.shell(slug)                 sidebar, glossary tooltips, visit mark
 * DSA.codeview(el, code, title)   C++ panel; .set(code) .line(n) .dim([lines])
 * DSA.stepper(opts)               step engine over a generator; history makes ◀ Step work
 * DSA.svg(tag, attrs, parent)     SVG element helper;  DSA.h(tag, attrs, html) HTML helper
 * DSA.quiz(el, slug)              quick check from DSA_QUIZZES[slug]; score saved per lesson
 * DSA.store                       localStorage that never throws
 */
const DSA = (() => {
  const chapters = [
    { slug: "01-intro", n: "01", title: "Intro to DSA", goal: "Pick the right structure." },
    { slug: "02-adt", n: "02", title: "ADT & classes", goal: "Hide the data. Show the operations." },
    { slug: "03-files", n: "03", title: "File operations", goal: "Move the cursor. Read the bytes." },
    { slug: "04-recursion", n: "04", title: "Recursion", goal: "Call down. Return up." },
    { slug: "05-big-o", n: "05", title: "Big O", goal: "Count steps. Keep the largest term." },
    { slug: "06-simple-sort", n: "06", title: "Simple sorting", goal: "Compare, swap, and count." },
    { slug: "07-adv-sort", n: "07", title: "Advanced sorting", goal: "Divide, sort, and merge." },
    { slug: "08-linked-list", n: "08", title: "Linked lists", goal: "Change pointers, not positions." },
  ];
  const reduced = matchMedia("(prefers-reduced-motion: reduce)").matches;

  const store = {
    get(k, d = null) { try { const v = localStorage.getItem(k); return v === null ? d : JSON.parse(v); } catch { return d; } },
    set(k, v) { try { localStorage.setItem(k, JSON.stringify(v)); } catch { /* storage blocked */ } },
  };
  const progress = () => store.get("dsa:progress", {});
  function mark(slug, patch) { const p = progress(); p[slug] = Object.assign(p[slug] || {}, patch); store.set("dsa:progress", p); }

  function h(tag, attrs = {}, html) {
    const e = document.createElement(tag);
    for (const [k, v] of Object.entries(attrs)) if (v !== undefined && v !== null) e.setAttribute(k, v);
    if (html !== undefined) e.innerHTML = html;
    return e;
  }
  const NS = "http://www.w3.org/2000/svg";
  function svg(tag, attrs = {}, parent) {
    const e = document.createElementNS(NS, tag);
    for (const [k, v] of Object.entries(attrs)) {
      if (k === "text") e.textContent = v; else if (v !== undefined && v !== null) e.setAttribute(k, v);
    }
    if (parent) parent.appendChild(e);
    return e;
  }
  const esc = (s) => String(s).replace(/[&<>"]/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;" })[c]);

  /* ---------- Sidebar ---------- */
  function shell(slug, base = "../../") {
    document.documentElement.setAttribute("data-theme", "dark");
    document.body.classList.add("dsa");
    const p = progress();
    const nav = h("nav", { id: "dsa-nav", "aria-label": "Chapters" });
    nav.innerHTML = `<a class="brand" href="${base}index.html">DSA <span>Lab</span></a><ol>${chapters
      .map((c) => {
        const q = p[c.slug] && p[c.slug].quiz;
        const done = q ? `<span class="done" title="Quick check score">${q.score}/${q.total}</span>` : "";
        return `<li><a class="ch" href="${base}explainers/${c.slug}/index.html"${c.slug === slug ? ' aria-current="page"' : ""}><span class="n">${c.n}</span><span class="t">${c.title}</span>${done}</a></li>`;
      })
      .join("")}</ol><a class="ch mock" href="${base}mock-test/index.html"${slug === "mock-test" ? ' aria-current="page"' : ""}><span class="n">✎</span><span class="t">Mock test</span>${p["mock-test"] && p["mock-test"].quiz ? `<span class="done" title="Part A score">${p["mock-test"].quiz.score}/${p["mock-test"].quiz.total}</span>` : ""}</a><p class="hint">Lessons follow the course chapters, 01 to 08.<br><br>Keys: <kbd>←</kbd> <kbd>→</kbd> step, <kbd>Space</kbd> play.</p>`;
    document.body.prepend(nav);
    if (slug) mark(slug, { visited: true });
    glossary(document);
  }

  /* ---------- Glossary tooltips ---------- */
  function glossary(root) {
    const g = window.DSA_GLOSSARY || {};
    root.querySelectorAll("[data-term]").forEach((e) => {
      const def = g[e.dataset.term.toLowerCase()];
      if (def) { e.setAttribute("data-def", def); e.setAttribute("tabindex", "0"); }
    });
  }

  /* ---------- C++ highlighter ---------- */
  const KW = "if|else|for|while|do|return|break|continue|new|delete|const|class|struct|public|private|protected|void|true|false|NULL|nullptr|this|using|namespace|enum|sizeof|reinterpret_cast|static|switch|case|default";
  const TY = "int|double|float|char|bool|long|short|string|ifstream|ofstream|fstream|ios|Node|List|Sphere|Person|Rec|Stack|Queue|std|cout|cin|cerr|endl";
  const TOKEN = new RegExp(`(\\/\\/[^\\n]*)|("(?:[^"\\\\]|\\\\.)*"|'(?:[^'\\\\]|\\\\.)*')|(#\\w+)|\\b(${KW})\\b|\\b(${TY})\\b|\\b(\\d+(?:\\.\\d+)?L?)\\b`, "g");
  function highlightLine(line) {
    let out = "", last = 0;
    line.replace(TOKEN, (m, com, str, pp, kw, ty, num, i) => {
      out += esc(line.slice(last, i));
      const cls = com ? "com" : str ? "str" : pp ? "pp" : kw ? "kw" : ty ? "ty" : "num";
      out += `<span class="tk-${cls}">${esc(m)}</span>`;
      last = i + m.length;
      return m;
    });
    return out + esc(line.slice(last));
  }

  /* ---------- Code panel ---------- */
  function codeview(el, code, title = "C++") {
    el.classList.add("cv");
    el.innerHTML = `<div class="cv-head"><span>${esc(title)}</span><span class="cv-line"></span></div><pre tabindex="0"></pre>`;
    const pre = el.querySelector("pre"), tag = el.querySelector(".cv-line");
    let lines = [];
    const api = {
      set(src, t) {
        if (t) el.querySelector(".cv-head span").textContent = t;
        pre.innerHTML = src.replace(/\n$/, "").split("\n").map((l) => `<span class="l">${highlightLine(l) || " "}</span>`).join("");
        lines = [...pre.querySelectorAll(".l")];
        tag.textContent = "";
        return api;
      },
      line(n) {
        lines.forEach((l) => l.classList.remove("on"));
        const l = lines[n - 1];
        tag.textContent = n ? `line ${n}` : "";
        if (!l) return api;
        l.classList.add("on");
        const top = l.offsetTop - pre.clientHeight / 2 + l.offsetHeight / 2;
        if (l.offsetTop < pre.scrollTop || l.offsetTop + l.offsetHeight > pre.scrollTop + pre.clientHeight) pre.scrollTop = Math.max(0, top);
        return api;
      },
      dim(nums = []) { lines.forEach((l, i) => l.classList.toggle("dim", nums.includes(i + 1))); return api; },
      get count() { return lines.length; },
    };
    return api.set(code, title);
  }

  /* ---------- Step engine ----------
   * opts: { controls, caption, vars, code (codeview), make: () => generator, render(state), maxSteps }
   * Each yielded state: { line, say, vars: {}, count: {}, ...visual data }. The engine deep-copies it,
   * so later mutation of the algorithm's arrays never changes a saved step. */
  let active = null;
  const steppers = [];
  function stepper(o) {
    const speeds = { slow: 1100, normal: 600, fast: 220 };
    let gen, hist, idx, done, timer = null, speed = "normal";
    const ctl = o.controls;
    ctl.classList.add("controls");
    ctl.innerHTML = `<button type="button" data-a="back" aria-label="Step back">◀ Step</button>
      <button type="button" data-a="fwd" class="primary" aria-label="Step forward">Step ▶</button>
      <button type="button" data-a="play" aria-label="Play or pause">Play</button>
      <button type="button" data-a="reset" aria-label="Reset">⟲ Reset</button>
      <label>speed <select data-a="speed"><option value="slow">slow</option><option value="normal" selected>normal</option><option value="fast">fast</option></select></label>
      <span class="ex-muted num" data-a="pos"></span>`;
    const btn = (a) => ctl.querySelector(`[data-a="${a}"]`);
    const panel = o.panel || ctl.closest(".widget") || ctl.parentElement;

    function show() {
      const s = hist[idx];
      if (!s) return;
      if (o.code && s.line !== undefined) o.code.line(s.line);
      if (o.caption) o.caption.innerHTML = s.say || "";
      if (o.vars) {
        const prev = hist[idx - 1] || {};
        const items = [];
        for (const [k, v] of Object.entries(s.vars || {})) {
          const ch = prev.vars && JSON.stringify(prev.vars[k]) !== JSON.stringify(v);
          items.push(`<span class="var${ch ? " changed" : ""}"><b>${esc(k)}</b>${esc(fmt(v))}</span>`);
        }
        for (const [k, v] of Object.entries(s.count || {})) items.push(`<span class="var counter"><b>${esc(k)}</b>${esc(fmt(v))}</span>`);
        o.vars.innerHTML = items.join("");
      }
      o.render(s, idx);
      btn("back").disabled = idx <= 0;
      btn("fwd").disabled = done && idx >= hist.length - 1;
      btn("pos").textContent = `step ${idx + 1}${done ? ` / ${hist.length}` : ""}`;
      if (done && idx >= hist.length - 1) stop();
    }
    const fmt = (v) => (v === null || v === undefined ? "—" : Array.isArray(v) ? `[${v.join(" ")}]` : String(v));
    function pull() {
      if (done) return false;
      if (hist.length >= (o.maxSteps || 5000)) { done = true; return false; }
      const r = gen.next();
      if (r.done) { done = true; return false; }
      hist.push(structuredClone(r.value));
      return true;
    }
    function fwd() { if (idx < hist.length - 1 || pull()) { idx++; show(); } else show(); }
    function back() { if (idx > 0) { idx--; show(); } }
    function stop() { clearInterval(timer); timer = null; btn("play").textContent = "Play"; btn("play").setAttribute("aria-pressed", "false"); }
    function play() {
      if (timer) return stop();
      if (done && idx >= hist.length - 1) reset();
      btn("play").textContent = "Pause"; btn("play").setAttribute("aria-pressed", "true");
      timer = setInterval(fwd, speeds[speed]);
    }
    function reset(make) {
      stop();
      if (make) o.make = make;
      gen = o.make(); hist = []; idx = -1; done = false;
      fwd();
    }
    function toEnd() { stop(); while (pull()); idx = hist.length - 1; show(); }
    ctl.addEventListener("click", (e) => {
      const a = e.target.closest("[data-a]")?.dataset.a;
      if (a === "fwd") fwd(); else if (a === "back") back(); else if (a === "play") play(); else if (a === "reset") reset();
    });
    btn("speed").addEventListener("change", (e) => { speed = e.target.value; if (timer) { stop(); play(); } });
    const api = { reset, fwd, back, play, stop, toEnd, get state() { return hist[idx]; }, get steps() { return hist; }, panel };
    panel.addEventListener("pointerdown", () => (active = api));
    panel.addEventListener("focusin", () => (active = api));
    steppers.push(api);
    if (!active) active = api;
    reset();
    return api;
  }
  document.addEventListener("keydown", (e) => {
    if (!active || e.altKey || e.ctrlKey || e.metaKey) return;
    const t = e.target;
    if (t.matches && t.matches("input, select, textarea, button, [contenteditable]") && e.key !== "ArrowLeft" && e.key !== "ArrowRight") return;
    if (t.matches && t.matches("input[type=text], input[type=number], textarea")) return;
    if (e.key === "ArrowRight") { e.preventDefault(); active.stop(); active.fwd(); }
    else if (e.key === "ArrowLeft") { e.preventDefault(); active.stop(); active.back(); }
    else if (e.key === " ") { e.preventDefault(); active.play(); }
  });

  /* ---------- Bars (sorting) ---------- */
  function barsView(el, { height = 220 } = {}) {
    const root = svg("svg", { viewBox: `0 0 600 ${height + 40}`, class: "svg-anim", role: "img" }, el);
    const items = new Map();
    function update(values, ids, style = {}) {
      const n = values.length, w = 600 / n, max = Math.max(...values.map(Math.abs), 1);
      root.setAttribute("aria-label", `bars: ${values.join(", ")}`);
      ids.forEach((id, i) => {
        let g = items.get(id);
        if (!g) {
          g = { r: svg("rect", { rx: 3 }, root), t: svg("text", { "text-anchor": "middle", "font-size": 14 }, root), x: svg("text", { "text-anchor": "middle", "font-size": 11, fill: "#6b7591" }, root) };
          items.set(id, g);
        }
        const v = values[i], bh = Math.max(4, (Math.abs(v) / max) * height), x = i * w + w * 0.12, bw = w * 0.76;
        g.r.setAttribute("x", x); g.r.setAttribute("width", bw); g.r.setAttribute("y", height - bh + 10); g.r.setAttribute("height", bh);
        g.r.setAttribute("fill", style[i] || "#58c4dd");
        g.t.setAttribute("x", x + bw / 2); g.t.setAttribute("y", height - bh + 2); g.t.textContent = n <= 40 ? v : "";
        g.x.setAttribute("x", x + bw / 2); g.x.setAttribute("y", height + 30); g.x.textContent = n <= 24 ? i : "";
      });
      for (const [id, g] of items) if (!ids.includes(id)) { g.r.remove(); g.t.remove(); g.x.remove(); items.delete(id); }
    }
    return { update, root };
  }


  /* ---------- Real-life cards: analogy, daily life, software, example ---------- */
  function reallife(el, slug) {
    const cards = (window.DSA_REALLIFE || {})[slug] || [];
    const list = (xs) => `<ul>${xs.map((x) => `<li>${esc(x)}</li>`).join("")}</ul>`;
    el.classList.add("rl-grid");
    el.innerHTML = cards.map((c) => `<article class="rl-card">
      <header><h3>${esc(c.topic)}</h3>${c.go ? `<a class="rl-go" href="#${c.go}">Try it ↓</a>` : ""}</header>
      <p class="rl-analogy"><span class="rl-k">Analogy</span>${esc(c.analogy)}</p>
      <div class="rl-cols"><div><span class="rl-k">In daily life</span>${list(c.life)}</div><div><span class="rl-k">In software</span>${list(c.soft)}</div></div>
      <p class="rl-inst"><span class="rl-k">Example with numbers</span>${esc(c.instance)}</p>
    </article>`).join("");
  }

  /* ---------- Quick check ---------- */
  function quiz(el, slug) {
    const qs = (window.DSA_QUIZZES || {})[slug] || [];
    const key = `dsa:quiz:${slug}`;
    const saved = store.get(key, {});
    el.classList.add("quiz");
    el.innerHTML = qs.map((q, i) => `<div class="q" data-i="${i}"><p>${i + 1}. ${q.q}</p>${q.code ? `<pre>${esc(q.code)}</pre>` : ""}
      ${q.choices.map((c, j) => `<label><input type="radio" name="${slug}-q${i}" value="${j}"> <span>${c}</span></label>`).join("")}
      <p class="why" hidden></p></div>`).join("") +
      `<div class="controls"><button type="button" class="primary" data-check>Check answers</button><span class="score" aria-live="polite"></span></div>`;
    for (const [i, j] of Object.entries(saved)) {
      const r = el.querySelector(`input[name="${slug}-q${i}"][value="${j}"]`);
      if (r) r.checked = true;
    }
    function check() {
      let score = 0;
      const answers = {};
      qs.forEach((q, i) => {
        const box = el.querySelector(`.q[data-i="${i}"]`);
        const pick = box.querySelector("input:checked");
        const ok = pick && Number(pick.value) === q.answer;
        if (pick) answers[i] = Number(pick.value);
        if (ok) score++;
        box.classList.toggle("right", !!ok); box.classList.toggle("wrong", !ok);
        const why = box.querySelector(".why");
        why.hidden = false;
        why.innerHTML = `${ok ? "Correct." : `Answer: <strong>${q.choices[q.answer]}</strong>.`} ${q.why}`;
      });
      store.set(key, answers);
      mark(slug, { quiz: { score, total: qs.length } });
      el.querySelector(".score").textContent = `Score ${score} / ${qs.length} (saved)`;
      const navDone = document.querySelector(`#dsa-nav a[href*="${slug}/"]`);
      if (navDone) { navDone.querySelector(".done")?.remove(); navDone.insertAdjacentHTML("beforeend", `<span class="done">${score}/${qs.length}</span>`); }
    }
    el.querySelector("[data-check]").addEventListener("click", check);
    if (Object.keys(saved).length) check();
  }

  const sleep = (ms) => new Promise((r) => setTimeout(r, reduced ? 0 : ms));
  const parseNums = (s) => String(s).split(/[\s,]+/).filter(Boolean).map(Number).filter((x) => Number.isFinite(x));

  return { highlightLine, reallife, chapters, store, progress, mark, h, svg, esc, shell, glossary, codeview, stepper, barsView, quiz, reduced, sleep, parseNums, get active() { return active; } };
})();
