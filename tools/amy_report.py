#!/usr/bin/env python3
"""What still ties GrvEP-fusion to AMY — the checklist for removing it (structure/MIGRATION_PLAN.md).

    python3 tools/amy_report.py            # markdown report on stdout

Three sections:
  1. audio_engine.cpp functions whose body does nothing (only `(void)x;` / a constant
     return) — the facade's remaining stubs — with how many call sites main.cpp has.
  2. Direct AMY uses in the app code (src/), comments excluded.
  3. Build/platform files that still compile or include AMY.
"""
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parent.parent
SRC = ROOT / "src"


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def function_bodies(code):
    """Yield (name, body, line) for top-level `type name(args) { body }` definitions."""
    for m in re.finditer(r"^[A-Za-z_][\w\s\*&:<>,]*?\b(\w+)\s*\(([^;{}]*)\)\s*(?:const\s*)?\{", code, re.M):
        name, start = m.group(1), m.end()
        if name in ("if", "for", "while", "switch", "return"):
            continue
        depth, i = 1, start
        while i < len(code) and depth:
            depth += {"{": 1, "}": -1}.get(code[i], 0)
            i += 1
        yield name, code[start:i - 1], code.count("\n", 0, m.start()) + 1


def is_stub(body):
    stmts = [s.strip() for s in body.split(";") if s.strip()]
    literal = r"-?\d+(\.\d*)?f?|0x[0-9a-fA-F]+|true|false|nullptr|NULL|\"[^\"]*\"|\w+::\w+"
    return all(re.fullmatch(r"\(void\)\s*\w+|return(\s*\(?\s*(%s)\s*\)?)?" % literal, s) for s in stmts)


def main():
    engine = strip_comments((SRC / "audio_engine.cpp").read_text(errors="replace"))
    app = {p: strip_comments(p.read_text(errors="replace"))
           for p in SRC.glob("*.cpp") if p.name != "audio_engine.cpp"}
    main_cpp = app.get(SRC / "main.cpp", "")

    print("# AMY removal report\n")
    print("## 1. Facade stubs (audio_engine.cpp functions that do nothing)\n")
    print("| Function | Line | Call sites in main.cpp |\n|---|---|---|")
    stubs = []
    for name, body, line in function_bodies(engine):
        if is_stub(body):
            calls = len(re.findall(r"\b%s\s*\(" % re.escape(name), main_cpp))
            stubs.append((calls, name, line))
    for calls, name, line in sorted(stubs, key=lambda s: (-s[0], s[1])):
        print(f"| `{name}` | {line} | {calls} |")
    print(f"\n{len(stubs)} stubs, {sum(1 for s in stubs if s[0])} of them still called.\n")

    print("## 2. Direct AMY uses in src/ (comments excluded)\n")
    print("| File:line | Code |\n|---|---|")
    n = 0
    for path, code in sorted(list(app.items()) + [(SRC / "audio_engine.cpp", engine)]):
        for i, l in enumerate(code.splitlines(), 1):
            if re.search(r"\bamy_\w+|\bAMY_\w+|AMY-Arduino", l):
                print(f"| `{path.name}:{i}` | `{l.strip()[:90]}` |")
                n += 1
    print(f"\n{n} lines.\n")

    print("## 3. Build/platform files still referencing AMY\n")
    for rel in ["platformio.ini", "simulator/CMakeLists.txt", "web/CMakeLists.txt",
                "android-native/app/src/main/cpp/CMakeLists.txt", "simulator/hal/AMY-Arduino.h",
                "web/hal/AMY-Arduino.h", "web/web_amy_stubs.c"]:
        p = ROOT / rel
        if p.exists():
            hits = sum(1 for l in p.read_text(errors="replace").splitlines() if re.search(r"AMY|amy", l))
            print(f"- `{rel}`: {hits} line(s)")
    print("- `lib/AMY Synthesizer/` (vendored library, incl. the I2S + miniaudio audio outputs)")


if __name__ == "__main__":
    main()
