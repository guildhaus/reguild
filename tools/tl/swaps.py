"""Move-one-statement variants of one function, for tools/tl/trybuild.py.

    python tools/tl/swaps.py [--target tl] [--file src/x.c] [--nth N] NAME OUT [--far K]

Writes OUT (trybuild's / dcp try's `//-- label` format) with the function as it is (control), then one variant
per pair of adjacent one-line statements of the same indentation swapped (`swap L`: the statement of body line L
with the next one; with --far K also pairs up to K lines apart, `swap L+k`), and one per for-init or for-step
with two comma-separated parts reversed (`init L` / `step L`: `for (i = 0, p = q; ..)` -> `for (p = q, i = 0;
..)`). Statements are lines ending in `;` that are not declarations, returns, breaks, gotos or labels.
Only the order changes, so a variant keeps the meaning where the two statements are independent: check the
kept one by hand (d2_FlushQuads: `p = q` before `i = first` let q die where i is born).
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import trybuild  # noqa: E402

SKIP = re.compile(r"^\s*(return\b|break\b|continue\b|goto\b|case\b|default\b|else\b|if\b|for\b|while\b|do\b|switch\b|"
                  r"\}|\{|/\*|\*|//|#|[A-Za-z_][\w ]*\*?\s+\**[A-Za-z_]\w*\s*(\[|=|;|,))")


def simple(line):
    s = line.strip()
    return s.endswith(";") and not SKIP.match(line) and s.count("(") == s.count(")") and ":" not in s.split("(")[0]


def split_top(s):
    """the comma-separated parts of s at parenthesis depth 0"""
    parts, depth, cur = [], 0, ""
    for c in s:
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        if c == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += c
    parts.append(cur)
    return parts


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("name")
    ap.add_argument("out")
    ap.add_argument("--target", default="tl")
    ap.add_argument("--file")
    ap.add_argument("--nth", type=int, default=1)
    ap.add_argument("--far", type=int, default=1)
    a = ap.parse_args()
    src = a.file or trybuild.find_source(a.name, a.target)
    text = open(src, encoding="utf-8").read()
    s, e = trybuild.definition_span(text, a.name, a.nth)
    body = text[s:e]
    lines = body.split("\n")
    out = ["//-- control\n" + body + "\n"]
    for i, l in enumerate(lines):
        if not simple(l):
            continue
        ind = len(l) - len(l.lstrip())
        for k in range(1, a.far + 1):
            j = i + k
            if j >= len(lines):
                break
            m = lines[j]
            if not simple(m) or len(m) - len(m.lstrip()) != ind:
                break
            if any(not simple(x) or len(x) - len(x.lstrip()) != ind for x in lines[i + 1:j]):
                break
            v = lines[:]
            v[i], v[j] = m, l
            out.append("//-- swap %d%s\n%s\n" % (i + 1, "" if k == 1 else "+%d" % k, "\n".join(v)))
    for i, l in enumerate(lines):
        m = re.match(r"^(\s*for \()(.*)$", l)
        if not m:
            continue
        rest = m.group(2)
        parts = split_top(rest.split(";")[0]) if ";" in rest else []
        fields = rest.split(";")
        if len(fields) < 3:
            continue
        for idx, label in ((0, "init"), (2, "step")):
            f = fields[idx]
            if idx == 2:
                # the step runs up to the closing parenthesis of the for
                depth, cut = 0, None
                for p, c in enumerate(f):
                    if c == "(":
                        depth += 1
                    elif c == ")":
                        if depth == 0:
                            cut = p
                            break
                        depth -= 1
                if cut is None:
                    continue
                head, tail = f[:cut], f[cut:]
            else:
                head, tail = f, ""
            parts = split_top(head)
            if len(parts) != 2:
                continue
            lead = head[:len(head) - len(head.lstrip())]
            new = lead + parts[1].strip() + ", " + parts[0].strip() + tail
            nf = fields[:]
            nf[idx] = new
            v = lines[:]
            v[i] = m.group(1) + ";".join(nf)
            out.append("//-- %s %d\n%s\n" % (label, i + 1, "\n".join(v)))
    open(a.out, "w", newline="\n").write("".join(out))
    print("%s: %d variants from %s" % (a.name, len(out) - 1, src))


if __name__ == "__main__":
    main()
