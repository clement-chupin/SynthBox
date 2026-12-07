#!/usr/bin/env python3
"""Builds codemap/: a Graphify-style map of the code as plain Markdown (any agent reads it, no plugin needed).

    python3 tools/codemap.py          (from the repo root; a few seconds)

What it does: every function / method definition of the C / C++ sources is a node (its file, line, the comment above it); a call from one
function's body to another known function is an edge; the "communities" are the code's own sections (a file, or a section of the big files
between their "// ==== NAME ====" banners). It writes:
    codemap/GRAPH_REPORT.md      the summary: god nodes (the most called), the communities and how they call each other, the entry points
    codemap/communities/*.md     one page a community: its line range, its functions (line, one-line description), what it calls / who calls it
    codemap/SYMBOLS.md           every function, alphabetical, with its file:line (grep it)
    codemap/graph.json           the graph itself (nodes, edges), for tools
codemap/README.md is written by hand (the architecture and how to use the map); this script never touches it.
The parse is a regex one, not a compiler's: a node is a top-level definition (a line starting a function at column 0 or a method
"Class::name(" ), a call is a name followed by "(" inside a body. Good enough to navigate; check a line before trusting a detail.
"""
import json
import os
import re
import sys
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "codemap")
# (directory or file, label prefix, vendored?)
SOURCES = [
    ("src", "src", False), ("include", "include", False), ("simulator", "simulator", False),
    ("engine", "engine", True), ("ritual", "ritual", True), ("felucca", "felucca", True),
]
SKIP_DIRS = {"third_party", "build", "build_hwv2", "build-release", "build-windows", ".winbuild-toolchain", "lib", "sprites", "themes"}
# third-party single headers (not GrvEP's code: left out of the map) and the simulator's Arduino / ESP-IDF stand-ins (mapped, as "vendored")
SKIP_FILES = ("stb_image.h", "miniaudio.h", "jpegdec.h", "pngle", "lodepng", "minimp3")
STUB_DIRS = ("simulator/hal/",)
EXTS = (".cpp", ".c", ".h", ".inc", ".hpp")
KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof", "catch", "else", "do", "case", "defined", "static_assert", "decltype",
            "alignof", "new", "delete", "operator", "throw", "typeof", "__attribute__", "IRAM_ATTR", "DMA_ATTR", "template"}
DEF_RE = re.compile(r"^(?:[A-Za-z_][\w:<>,\*&\s]*?[\s\*&])?((?:[A-Za-z_]\w*::)*~?[A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*(?:const\s*)?(?:noexcept\s*)?(?:override\s*)?(?:->\s*[\w:<>\*&\s]+)?\s*(?:\{.*)?(?://.*)?$")
BANNER_RE = re.compile(r"^//\s*=+\s*([A-Za-z0-9].*?)\s*=+\s*$")
CALL_RE = re.compile(r"(\.|->|::)?\b([A-Za-z_]\w*)\s*\(")   # (a member call: obj.f( / p->f( / X::f()


def list_files():
    files = []
    for d, label, vendored in SOURCES:
        base = os.path.join(ROOT, d)
        for dp, dns, fns in os.walk(base):
            dns[:] = sorted(x for x in dns if x not in SKIP_DIRS and not x.startswith("."))
            for fn in sorted(fns):
                rel = os.path.relpath(os.path.join(dp, fn), ROOT)
                if fn.endswith(EXTS) and not any(k in fn for k in SKIP_FILES):
                    files.append((rel, vendored or rel.startswith(STUB_DIRS)))
    return files


def doc_above(lines, i):
    """The comment block right above line i (its first sentence, 140 chars at most)."""
    j, block = i - 1, []
    skipped = 0   # declarations / #defines between the comment and the function (a few lines at most)
    while j >= 0 and skipped < 6 and lines[j].strip() and not lines[j].strip().startswith(("//", "}")) and \
            (lines[j].strip().startswith("#define") or lines[j].rstrip().endswith(";")):
        j -= 1
        skipped += 1
    while j >= 0 and lines[j].strip().startswith("//") and not BANNER_RE.match(lines[j].strip()):
        block.insert(0, lines[j].strip().lstrip("/").strip())
        j -= 1
    if not block:   # a trailing comment on the definition line
        m = re.search(r"//\s*(.+)$", lines[i])
        return m.group(1).strip()[:140] if m else ""
    text = " ".join(block)
    m = re.match(r"(.{25,}?[.;])(\s|$)", text)
    t = m.group(1) if m else text
    return t if len(t) <= 160 else t[:157] + "..."


def community_of(path, banners, line):
    """The file, or for the big files its section (the last banner above the line)."""
    name = path
    for (bl, title) in banners:
        if bl <= line:
            name = f"{path} § {title}"
        else:
            break
    return name


def parse(path, vendored):
    try:
        lines = open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read().split("\n")
    except OSError:
        return [], []
    banners = []
    if len(lines) > 1500:   # only the big files are cut into sections
        for i, l in enumerate(lines):
            m = BANNER_RE.match(l.strip())
            if m and len(m.group(1)) < 70:
                banners.append((i + 1, m.group(1).strip()))
    defs = []
    depth = 0
    in_block_comment = False
    for i, raw in enumerate(lines):
        l = raw
        if in_block_comment:
            if "*/" in l:
                in_block_comment = False
                l = l.split("*/", 1)[1]
            else:
                continue
        code = re.sub(r'"(?:[^"\\]|\\.)*"', '""', l.split("//")[0])
        if "/*" in code and "*/" not in code:
            in_block_comment = True
        if depth <= 1 and l and not l[0].isspace() and not l.startswith(("#", "//", "}", "{")):
            l = re.sub(r'^extern\s+"C"\s+', "", l)   # extern "C" void f(...) {
            m = DEF_RE.match(l)
            if m:
                name = m.group(1)
                short = name.split("::")[-1]
                head = l[:m.start(1)]
                if short not in KEYWORDS and not re.search(r"\b(return|else|typedef|using|define)\b", head) and not short.isupper() \
                        and "=" not in head and not (depth == 1 and "::" not in name and "{" not in l and not l.rstrip().endswith(")")):
                    # a definition has its body: "{" on this line or the next non-empty one
                    nxt = l if "{" in code else next((x for x in lines[i + 1:i + 4] if x.strip()), "")
                    if "{" in code or nxt.strip().startswith("{") or (nxt.strip() and nxt.startswith(("    :", "  :"))):
                        sig = re.sub(r"\s+", " ", m.group(2).strip())
                        defs.append({"name": name, "short": short, "file": path, "line": i + 1, "doc": doc_above(lines, i),
                                     "sig": sig if len(sig) <= 60 else sig[:57] + "...",
                                     "vendored": vendored, "community": community_of(path, banners, i + 1)})
        depth += code.count("{") - code.count("}")
        if depth < 0:
            depth = 0
    # each definition's body: to the next definition
    for k, d in enumerate(defs):
        end = defs[k + 1]["line"] - 1 if k + 1 < len(defs) else len(lines)
        first = lines[d["line"] - 1]
        first = first[first.find("(") + 1:] if "(" in first else ""   # (a one-line function: its body is on this line)
        body = "\n".join(re.sub(r'"(?:[^"\\]|\\.)*"', '""', x.split("//")[0]) for x in [first] + lines[d["line"]:end])
        d["end"] = end
        cnt = Counter()
        for pre, c in CALL_RE.findall(body):
            if c in KEYWORDS:
                continue
            cnt[("." if pre in (".", "->") else "") + c] += 1   # ".name": a member call, linked only to a method of that name
        d["calls"] = cnt
    return defs, banners


def slug(s):
    return re.sub(r"[^A-Za-z0-9]+", "_", s).strip("_")[:80]


def main():
    files = list_files()
    nodes, banners_of = [], {}
    intro = {}   # community -> its header comment (the file's first comment block, or the lines under its banner)

    def comment_from(lines, i, maxl=8):
        out = []
        while i < len(lines) and len(out) < maxl:
            t = lines[i].strip()
            if t.startswith("//") and not BANNER_RE.match(t):
                out.append(t.lstrip("/").strip())
            elif t.startswith(("/*", "*")) and not t.startswith("*/"):
                out.append(t.lstrip("/*").strip())
            elif out or (t and not t.startswith("#")):
                break
            i += 1
        return " ".join(x for x in out if x)

    for path, vendored in files:
        defs, banners = parse(path, vendored)
        nodes += defs
        banners_of[path] = banners
        try:
            flines = open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read().split("\n")
        except OSError:
            flines = []
        intro[path] = comment_from(flines, 0)
        for (bl, title) in banners:
            intro[f"{path} § {title}"] = comment_from(flines, bl)
    by_short = defaultdict(list)
    for n in nodes:
        by_short[n["short"]].append(n)
    # edges: a call to a known name; ambiguous names (several definitions) go to the same file's first, else to all (weight split)
    edges = Counter()
    callers = defaultdict(set)
    for n in nodes:
        for c0, k in n["calls"].items():
            member = c0.startswith(".")
            c = c0.lstrip(".")
            targets = by_short.get(c)
            if not targets or c == n["short"]:
                continue
            # a free call goes to a free function; a member call to a method (its class unknown: the same file's, else none)
            targets = [t for t in targets if ("::" in t["name"]) == member] if member else [t for t in targets if "::" not in t["name"]] or targets
            if member:
                targets = [t for t in targets if t["file"] == n["file"] or t["file"].rsplit(".", 1)[0] == n["file"].rsplit(".", 1)[0]]
            if not targets:
                continue
            same = [t for t in targets if t["file"] == n["file"]]
            for t in (same[:1] or targets[:3]):
                key = (f'{n["file"]}:{n["line"]}', f'{t["file"]}:{t["line"]}')
                edges[key] += k
                callers[key[1]].add(key[0])
    nid = {f'{n["file"]}:{n["line"]}': n for n in nodes}
    comm = defaultdict(list)
    for n in nodes:
        comm[n["community"]].append(n)
    comm_edges = Counter()
    for (a, b), k in edges.items():
        ca, cb = nid[a]["community"], nid[b]["community"]
        if ca != cb:
            comm_edges[(ca, cb)] += k
    os.makedirs(os.path.join(OUT, "communities"), exist_ok=True)
    for f in os.listdir(os.path.join(OUT, "communities")):
        os.remove(os.path.join(OUT, "communities", f))

    def link(c):
        return f"communities/{slug(c)}.md"

    def ref(n):
        return f'`{n["name"]}` ({n["file"]}:{n["line"]})'

    # ---- GRAPH_REPORT.md
    own = [n for n in nodes if not n["vendored"]]
    indeg = Counter()
    for (a, b) in edges:
        if not nid[b]["vendored"]:
            indeg[b] += 1
    god = [nid[k] for k, _ in indeg.most_common(40)]
    rep = ["# GRAPH_REPORT — the code as a graph (generated)", "",
           f"Generated by `python3 tools/codemap.py` (rerun it after a big change). {len(nodes)} functions ({len(own)} GrvEP's own, the rest "
           f"vendored: engine/, ritual/, felucca/), {len(edges)} call edges, {len(comm)} communities. Read `codemap/README.md` first (the "
           "architecture, by hand); this page is the map's summary, `communities/` the detail, `SYMBOLS.md` the index.", "",
           "## God nodes (GrvEP's most called functions: what the rest depends on)", "",
           "| Function | Where | Called from | What it does |", "|---|---|---|---|"]
    for n in god:
        k = f'{n["file"]}:{n["line"]}'
        rep.append(f'| `{n["name"]}` | {n["file"]}:{n["line"]} | {len(callers[k])} functions | {n["doc"].replace("|", "/")} |')
    rep += ["", "## Community hubs", "",
            "A community = a file, or a section of a big file (main.cpp, audio_engine.cpp: their `// ==== NAME ====` banners). Sorted by size.", "",
            "| Community | Functions | Lines | Calls out to (top 3) |", "|---|---|---|---|"]
    for c, ns in sorted(comm.items(), key=lambda t: (-len(t[1]), t[0])):
        if ns[0]["vendored"] and len(ns) < 8:
            continue
        outs = [f"{b.split('§')[-1].strip()} ({k})" for (a, b), k in comm_edges.most_common() if a == c][:3]
        lo, hi = min(x["line"] for x in ns), max(x["end"] for x in ns)
        rep.append(f"| [{c}]({link(c)}) | {len(ns)} | {lo}-{hi} | {', '.join(outs)} |")
    rep += ["", "## The strongest links between communities (calls, both GrvEP's own)", "", "| From | To | Calls |", "|---|---|---|"]
    for (a, b), k in comm_edges.most_common(60):
        if comm[a][0]["vendored"] or comm[b][0]["vendored"]:
            continue
        rep.append(f"| [{a}]({link(a)}) | [{b}]({link(b)}) | {k} |")
    rep += ["", "## Entry points", "",
            "- The board: `setup()` / `loop()` (src/main.cpp), the audio task `audio_out_start()` (src/audio_out_esp32.cpp) calling "
            "`audioEngineRenderBlock()` (src/audio_engine.cpp) every 64 frames.",
            "- The simulator: `main()` (simulator/sim_main.cpp), the test runner `simTestMain()` and its verbs (simulator/sim_test.cpp).",
            "- The board's test bridge: src/hw_test.cpp (`T> #N VERB` over the serial port, tools/hw_test.py).",
            "- A mode: its line in `kModes[]` (src/modes/mode_table.inc) and its hooks (enter, exit, play, button, key, pots, tick, draw, leds, "
            "labels); main.cpp's central switches call them before their own cases.", ""]
    open(os.path.join(OUT, "GRAPH_REPORT.md"), "w").write("\n".join(rep) + "\n")

    # ---- communities/*.md
    for c, ns in comm.items():
        ns.sort(key=lambda x: x["line"])
        lo, hi = ns[0]["line"], max(x["end"] for x in ns)
        p = [f"# {c}", "", f"{ns[0]['file']}, lines {lo}-{hi}, {len(ns)} functions" + (" (vendored: keep changes minimal and marked)" if ns[0]["vendored"] else "") + ".", ""]
        if intro.get(c):
            t = intro[c]
            p += ["> " + (t if len(t) <= 900 else t[:897] + "..."), ""]
        outs = [(b, k) for (a, b), k in comm_edges.most_common() if a == c][:12]
        ins = [(a, k) for (a, b), k in comm_edges.most_common() if b == c][:12]
        if outs:
            p += ["Calls into: " + ", ".join(f"[{b}](./{slug(b)}.md) ({k})" for b, k in outs), ""]
        if ins:
            p += ["Called from: " + ", ".join(f"[{a}](./{slug(a)}.md) ({k})" for a, k in ins), ""]
        p += ["| Line | Function | Description | Calls (in the repo) |", "|---|---|---|---|"]
        for n in ns:
            cs = []
            for cname in n["calls"]:
                cname = cname.lstrip(".")
                if cname in by_short and cname != n["short"]:
                    cs.append(cname)
            cs = sorted(set(cs))
            more = f" +{len(cs) - 8}" if len(cs) > 8 else ""
            p.append(f'| {n["line"]} | `{n["name"]}({n["sig"]})` | {n["doc"].replace("|", "/")} | {", ".join(cs[:8])}{more} |')
        open(os.path.join(OUT, "communities", f"{slug(c)}.md"), "w").write("\n".join(p) + "\n")

    # ---- SYMBOLS.md
    sym = ["# SYMBOLS — every function, alphabetical (generated)", "", "`grep -i 'name' codemap/SYMBOLS.md`: its file:line, its community.", "",
           "| Function | Where | Community |", "|---|---|---|"]
    for n in sorted(nodes, key=lambda x: (x["short"].lower(), x["file"], x["line"])):
        sym.append(f'| `{n["name"]}({n["sig"]})` | {n["file"]}:{n["line"]} | [{n["community"]}]({link(n["community"])}) |')
    open(os.path.join(OUT, "SYMBOLS.md"), "w").write("\n".join(sym) + "\n")

    # ---- graph.json
    g = {"nodes": [{"id": f'{n["file"]}:{n["line"]}', "name": n["name"], "community": n["community"], "doc": n["doc"],
                    "vendored": n["vendored"]} for n in nodes],
         "edges": [{"from": a, "to": b, "calls": k} for (a, b), k in edges.items()]}
    json.dump(g, open(os.path.join(OUT, "graph.json"), "w"), separators=(",", ":"))
    print(f"codemap/: {len(nodes)} functions, {len(edges)} edges, {len(comm)} communities")


if __name__ == "__main__":
    sys.exit(main())
