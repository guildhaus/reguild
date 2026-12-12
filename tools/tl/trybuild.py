"""Variants of one function judged by a real build (edit, `dcp build`, `dcp diff`, restore).

For the functions `dcp try` cannot judge: `#if` inside the definition (try silently compiles the control) and K&R
definitions (try does not find them). Usage, from the project root:

    python tools/tl/trybuild.py [--target tl] [--file src/x.c] NAME VARIANTS [--keep N] [--diff N]

VARIANTS holds sections starting with `//-- label`, each the function's whole new definition (dcp try's format).
The definition replaced is the first one (--nth N: the Nth, for a name defined per #if branch) of NAME in --file (default: the one source under src/ that defines it,
src/tl/ preferred for the TL). Each variant is written, built, and judged with `dcp diff TARGET NAME` (its first
line: size, room, differing; and the counts of the diff's ours-only / original-only instruction lines, which
still move when every byte differs); the source is restored afterwards, unless --keep N leaves variant N in place.
--diff N saves variant N's full diff to VARIANTS.N.diff (--diff 0: every variant's). The build's exit code is shown per variant (not 0: a
compile error, or `dcp check` failing; the guard is never updated here).
"""
import argparse
import os
import re
import subprocess
import sys


def find_source(name, target):
    hits = []
    for root in ("src/tl", "src") if target == "tl" else ("src",):
        for f in sorted(os.listdir(root)):
            if not f.endswith(".c"):
                continue
            p = os.path.join(root, f).replace("\\", "/")
            if definition_span(open(p, encoding="utf-8").read(), name):
                hits.append(p)
        if hits:
            return hits[0]
    sys.exit("no definition of %s found" % name)


def definition_span(text, name, nth=1):
    """(start, end) of NAME's nth definition: from its first line to the closing brace at depth 0."""
    pat = re.compile(r"^[A-Za-z_][^;{}()\n]*\b" + re.escape(name) + r"\s*\([^;]*?\)\s*(?:\n[^;{}\n]*;)*\s*\{",
                     re.M)
    ms = list(pat.finditer(text))
    if len(ms) < nth:
        return None
    m = ms[nth - 1]
    i = m.end() - 1
    depth = 0
    in_comment = False
    while i < len(text):
        c = text[i]
        if in_comment:
            if text.startswith("*/", i):
                in_comment = False
                i += 1
        elif text.startswith("/*", i):
            in_comment = True
            i += 1
        elif c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return m.start(), i + 1
        i += 1
    return None


def run(cmd):
    p = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return p.returncode, p.stdout + p.stderr


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("name")
    ap.add_argument("variants")
    ap.add_argument("--target", default="tl")
    ap.add_argument("--file")
    ap.add_argument("--keep", type=int)
    ap.add_argument("--diff", type=int)
    ap.add_argument("--nth", type=int, default=1, help="the nth definition in the file (one per #if branch)")
    a = ap.parse_args()
    path = a.file or find_source(a.name, a.target)
    orig = open(path, encoding="utf-8").read()
    span = definition_span(orig, a.name, a.nth)
    if not span:
        sys.exit("no definition of %s in %s" % (a.name, path))
    parts = re.split(r"^//-- (.*)\n", open(a.variants, encoding="utf-8").read(), flags=re.M)
    variants = [(parts[i].strip(), parts[i + 1].rstrip("\n")) for i in range(1, len(parts), 2)]
    print("trybuild %s %s in %s, %d variants" % (a.target, a.name, path, len(variants)))
    try:
        for n, (label, body) in enumerate(variants, 1):
            text = orig[:span[0]] + body + orig[span[1]:]
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
            rc, out = run(["dcp", "build"])
            failed = [l for l in out.splitlines() if "error" in l.lower() and ".c(" in l]
            _, d = run(["dcp", "diff", a.target, a.name])
            first = d.splitlines()[0] if d else "(no diff output)"
            m = re.search(r"size=(\d+) room=(\d+) differing=(\d+)", first)
            state = first.split()[0] if first else "?"
            lines = d.splitlines()
            ours = sum(1 for l in lines if l.startswith("- "))
            theirs = sum(1 for l in lines if l.startswith("+ "))
            if failed:
                print("%d %s: build exit %d: %s" % (n, label, rc, failed[0]))
            elif m:
                print("%d %s: %s size=%s room=%s differing=%s lines -%d +%d (build exit %d)"
                      % (n, label, state, *m.groups(), ours, theirs, rc))
            else:
                print("%d %s: %s (build exit %d)" % (n, label, first, rc))
            if a.diff == n or a.diff == 0:
                with open("%s.%d.diff" % (a.variants, n), "w", encoding="utf-8", newline="\n") as f:
                    f.write(d)
    finally:
        keep = a.keep and 1 <= a.keep <= len(variants)
        text = orig[:span[0]] + variants[a.keep - 1][1] + orig[span[1]:] if keep else orig
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
        run(["dcp", "build"])
        print("kept variant %d in %s" % (a.keep, path) if keep else "restored %s" % path)


if __name__ == "__main__":
    main()
