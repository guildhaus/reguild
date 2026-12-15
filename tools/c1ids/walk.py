"""walk.py: the optimizer's expression walk as distances between marked entries (round 89, TL d2_OpenForm).

An id-decided operand order is a relation between optimizer ids modulo 0x400 (notes/vc6-matching.md, "The hash in
a commutative operand's sort key"). The ids are `base + rank`: base = 32 * blocks (C1's temporaries; an `if (0)`
block moves it), rank = the entry's place in the walk. So a set of orders is a set of bounds on the DISTANCES
between a few entries plus one residue the base can meet. This tool measures those distances for the tree and for
variants, so a lever is judged by the vector it adds to them, not by bytes.

    python tools/c1ids/walk.py marks NAME --target tl --mark 'B=mul\\(view,#af\\)$' --mark 'Qp=mul\\(pic,#2f4\\)$' \\
        [--variants FILE] [--text FILE]
        per text: the masked instruction diff and size against the image, the optimizer's first id (base), per mark
        its id, rank and id & 0x3ff, and the distance between consecutive marks (in the order given). With
        --variants each variant's line also shows the change of every distance against the tree: the lever's vector.
    python tools/c1ids/walk.py segments NAME --target tl
        the walk cut into its passes: first walk (one entry per distinct expression, IL order), assignments,
        inverted conditions, copy propagation, then per loop the strength reducer's rounds and merges. Rows per
        segment and the first row of each.
    python tools/c1ids/walk.py diff NAME --target tl --variants FILE --a L1 [--b L2]
        the rows only one of two texts has (alias class numbers `#NN` of adr() ignored), with their ranks.
    python tools/c1ids/walk.py selfscan NAME --target tl --mark .. [--vars a,b] [--stmt 'p->f = p->f;']
        `v = v;` (or the given statement) in front of every statement line: the code-neutral ones with their
        vectors. Which self-assignments reach the walk: of an induction variable or a value copied into its uses
        (new alias class: entries in every later pass too), and of MEMORY through a pointer (`p->f = p->f;`: the
        address, the load and the store are entries of the first walk only; VC6 drops the store, no instruction).

A mark is NAME=REGEX, searched in the entries' expression texts (c1ids.Walk.sig: `ld(*adr(add(w,#10),#63))`); the
first match counts, `NAME=REGEX@2` the second. Address-constant symbols print as sNN and move with every symbol
count: write them as `s\\w+`. FILE holds `//-- label` sections, each the function's whole definition (dcp try's
format). Rules: notes/vc6-matching.md, "Id windows as walk distances" (round 89).
"""
import argparse
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path[:0] = [os.path.join(ROOT, "tools", "c2dag"), HERE, os.path.join(ROOT, "tools")]
os.chdir(ROOT)
import c1ids  # noqa: E402
import c2prio  # noqa: E402
import target  # noqa: E402


def variants(path):
    out, lab, cur = [], None, []
    for l in open(path, encoding="latin-1").read().replace("\r\n", "\n").split("\n"):
        if l.startswith("//--"):
            if lab is not None:
                out.append((lab, "\n".join(cur).strip("\n")))
            lab, cur = l[4:].strip(), []
        elif lab is not None:
            cur.append(l)
    if lab is not None:
        out.append((lab, "\n".join(cur).strip("\n")))
    return out


def parse_marks(ms):
    out = []
    for m in ms or ():
        name, _, rx = m.partition("=")
        nth = 1
        k = re.search(r"@(\d+)$", rx)
        if k:
            rx, nth = rx[:k.start()], int(k.group(1))
        out.append((name, re.compile(rx), nth))
    return out


class Meas:
    def __init__(self, fn, body, marks):
        code, rel, out = c1ids.compile_text(fn, body, "w", keys=True, vn=True)
        self.ok = code is not None
        if not self.ok:
            self.err = out
            return
        self.diff, self.size, _ = c2prio.fmasked(fn, code, rel)
        self.walk = w = c1ids.Walk(out, c1ids.names_of(out))
        self.sigs = [w.sig(i) for i, _, _ in w.rows]
        self.base = w.base
        self.rank = {}
        for name, rx, nth in marks:
            hits = [k for k, s in enumerate(self.sigs) if rx.search(s)]
            self.rank[name] = hits[nth - 1] if len(hits) >= nth else None

    def dists(self, marks):
        names = [m[0] for m in marks]
        return [None if self.rank[a] is None or self.rank[b] is None else self.rank[b] - self.rank[a]
                for a, b in zip(names, names[1:])]

    def line(self, lab, marks, ref=None):
        if not self.ok:
            return "%-26s FAIL %s" % (lab, self.err[:200])
        names = [m[0] for m in marks]
        s = "%-26s diff %3d size %4d base %x n %d |" % (lab, self.diff, self.size, self.base, len(self.sigs))
        for n in names:
            r = self.rank[n]
            s += " %s=%s" % (n, "-" if r is None else "%x(r%d,&3ff=%x)" % (self.base + r, r, (self.base + r) & 0x3ff))
        d = self.dists(marks)
        s += " | " + " ".join("%s-%s=%s" % (b, a, x) for (a, b), x in zip(zip(names, names[1:]), d))
        if ref is not None and ref.ok:
            v = [None if x is None or y is None else x - y for x, y in zip(d, ref.dists(marks))]
            r0 = [self.rank[names[0]], ref.rank[names[0]]] if names else [None, None]
            s += " | vector first%+d %s" % ((r0[0] - r0[1]) if None not in r0 else 0,
                                           " ".join("?" if x is None else "%+d" % x for x in v))
        return s


def cmd_marks(fn, a):
    marks = parse_marks(a.mark)
    base = Meas(fn, c1ids.body_of(fn, a), marks)
    print(base.line("tree" if not a.text else "text", marks), flush=True)
    if a.variants:
        vs = variants(a.variants)
        for (lab, _), m in zip(vs, c2prio.run_many(vs, lambda v: Meas(fn, v[1], marks))):
            print(m.line(lab, marks, base), flush=True)


SEG = [("copy / rewrite", re.compile(r"^25d\(")), ("strength reduction", re.compile(r"27[ac]\("))]


def cmd_segments(fn, a):
    m = Meas(fn, c1ids.body_of(fn, a), [])
    if not m.ok:
        sys.exit(m.err)
    n = len(m.sigs)
    first = next((k for k, s in enumerate(m.sigs) if s.startswith("25d(")), n)
    sr = next((k for k, s in enumerate(m.sigs) if "27a(" in s or "27c(" in s), n)
    cuts = [(0, "first walk: one entry per distinct expression, IL order"),
            (first, "assignments (25d), inverted conditions, copy propagation's re-expressions")]
    seen = set()
    for k in range(sr, n):
        s = m.sigs[k]
        ivs = set(re.findall(r"27c\((?!#)([^,()]+),#", s)) | set(re.findall(r"^27a\((?!27)([^,()]+),", s))
        new = ivs - seen
        if new:
            seen |= ivs
            cuts.append((k, "strength reducer, a loop on %s (27c = iv * c, 27a = iv + invariant)" % ", ".join(sorted(new))))
        elif re.match(r"add\(27a\(.*\),#[0-9a-f]+\)$", s) and not re.match(r"add\(27a\(", m.sigs[k - 1]) \
                and not any(re.match(r"add\(27a\(", x) for x in m.sigs[max(sr, k - 6):k]):
            cuts.append((k, "  merges: a family member re-expressed as survivor + constant"))
    for (s, what), nxt in zip(cuts, cuts[1:] + [(n, "")]):
        print("%5d..%-5d id %x  %4d rows  %s\n        %s" % (s, nxt[0] - 1, m.base + s, nxt[0] - s, what, m.sigs[s][:110]))


def cmd_diff(fn, a):
    import difflib
    vs = dict(variants(a.variants))
    ta = vs[a.a]
    tb = vs[a.b] if a.b else fn.body
    strip = lambda s: re.sub(r"#[0-9a-f]+\)", "#)", s)
    ma, mb = Meas(fn, ta, []), Meas(fn, tb, [])
    sa, sb = [strip(s) for s in ma.sigs], [strip(s) for s in mb.sigs]
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, sa, sb, autojunk=False).get_opcodes():
        if op == "equal":
            continue
        for i in range(i1, i2):
            print("- %4d %s" % (i, ma.sigs[i][:150]))
        for j in range(j1, j2):
            print("+ %4d %s" % (j, mb.sigs[j][:150]))


def cmd_selfscan(fn, a):
    marks = parse_marks(a.mark)
    body = c1ids.body_of(fn, a)
    base = Meas(fn, body, marks)
    print(base.line("tree", marks), flush=True)
    lines = body.split("\n")
    stmts = [a.stmt] if a.stmt else ["%s = %s;" % (v, v) for v in a.vars.split(",")]
    jobs = []
    for li in range(2, len(lines)):
        l, p = lines[li], lines[li - 1].rstrip()
        s = l.strip()
        if not s or s.startswith(("/*", "*", "else", "}", "case", "default")) or re.match(r"[A-Za-z_][\w ]*\*?\s*\w+(\[\w*\])?( =[^=].*)?[;,]$", s) and "=" not in s.split("(")[0][:-1] and not s.startswith(("return", "break", "continue", "goto")):
            continue
        if not p.endswith((";", "{", "}", "*/")):
            continue
        ind = l[:len(l) - len(l.lstrip())]
        for st in stmts:
            jobs.append((li, st, "\n".join(lines[:li] + [ind + st] + lines[li:])))
    res = c2prio.run_many(jobs, lambda j: Meas(fn, j[2], marks))
    for (li, st, _), m in zip(jobs, res):
        if m.ok and m.diff == base.diff and m.size == base.size and (m.rank != base.rank or len(m.sigs) != len(base.sigs)):
            print(m.line("%d: %s | %s" % (li, st, lines[li].strip()[:30]), marks, base), flush=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["marks", "segments", "diff", "selfscan"])
    ap.add_argument("name")
    ap.add_argument("--target", default=target.default(), choices=target.names())
    ap.add_argument("--nth", type=int, default=1)
    ap.add_argument("--text", help="a file with the function's whole definition instead of the tree's")
    ap.add_argument("--mark", action="append", help="NAME=REGEX[@nth] on the entries' expression texts")
    ap.add_argument("--variants", help="`//-- label` sections, each the whole definition")
    ap.add_argument("--a")
    ap.add_argument("--b")
    ap.add_argument("--vars", default="", help="selfscan: the locals to self-assign")
    ap.add_argument("--stmt", help="selfscan: this statement instead of `v = v;`")
    a = ap.parse_args()
    fn = c1ids.Func(a.name, a.target, a.nth)
    {"marks": cmd_marks, "segments": cmd_segments, "diff": cmd_diff, "selfscan": cmd_selfscan}[a.cmd](fn, a)


if __name__ == "__main__":
    main()
