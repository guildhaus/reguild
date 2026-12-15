"""mention.py: the ids of locals, local pieces and globals as a lever, and the image's strength-reduction lists.

C2 numbers a function's symbols by FIRST MENTION, dead code included (a store in an `if (0)` block counts): the
named locals, the pieces of local aggregates (`S[0][5]`, `r.x`: one symbol per constant offset) and the data
globals each take the next id of their class's 32-id block. Those ids enter every commutative sort key linearly
(notes/vc6-matching.md, "Symbol ids are a first-mention order"): a product `arr[i * 3 + c] * S` sorts by
(id(arr) + id(S)) mod 0x400, descending, ties in written order, and the order of the terms is the order of the
strength reducer's candidate list. So an operand order, a candidate list (which array a loop's base register
walks) or a SIB order that hangs on a local's / piece's / global's id is set by ONE dead block that mentions the
symbols in the needed order, without touching the live text. This tool reads the orders and searches the block.

    python tools/c1ids/mention.py ids   NAME [--target tl] [--text FILE]
        the function's symbols whose hash enters a sort key, in id order = first-mention order (named ones by
        name, pieces as `#` with the first file line that uses them)
    python tools/c1ids/mention.py subs  NAME [--target tl] [--text FILE] [--from 0xADDR --to 0xADDR]
        the image's and ours' pointer differences `sub r, r` in code order with their operands as frame slots
        (`s70 - s7c`): in a loop preheader this is the creation order of the strength reducer's difference
        temporaries = its candidate lists (per subtrahend: the first minuend is the list's head, the subtrahend
        the second entry, the rest in list order). Compare the two columns BEFORE any id work.
    python tools/c1ids/mention.py try   NAME --block FILE --anchor TEXT [--text FILE] [--show]
        the function with `if (0) { <the block's statements in file order> }` in front of the first line that
        contains TEXT: full / masked instruction diff, bytes, size
    python tools/c1ids/mention.py climb NAME --block FILE --anchor TEXT [--text FILE] [--passes N] [--pad STMT]
        hill climb over the block's statement order (one statement moved to another place per step, every move
        of a pass compiled; --pad STMT: also 0..--pad-max copies of a filler statement at the block's end, which
        moves the optimizer temporaries by C1 blocks). Measure: instructions that differ with frame offsets
        masked, then all, then bytes. The best block is written to build/c1ids/NAME.mention.txt.

FILE: one C statement per line (`S[0][5] = 0.0f;`, `pk[1][0] = 0;`, `ai_Chars[0].x = 0;`), `#` lines are comments.
The block is dead code: it must compile, nothing else. Mark it in the source as a fit (which image order each
group of mentions decides, with addresses).
"""
import argparse, difflib, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import c1ids  # noqa: E402

ESP = re.compile(r"\[esp( \+ 0x[0-9a-f]+)?\]")


def mkeys(code, rel):
    """instruction keys with [esp + X] masked"""
    ks = c1ids.keys_of(code, rel)
    out = []
    for k, i in zip(ks, c1ids._md.disasm(bytes(code), 0)):
        out.append((i.mnemonic, ESP.sub("[esp+X]", i.op_str)) if "esp" in i.op_str else k)
    return out


def strip(fn, code):
    code = bytes(code)
    while code and code[-1] in (0xcc, 0x90) and len(code) > len(fn.orig):
        code = code[:-1]
    return code


def masked(fn, code, rel):
    k = mkeys(strip(fn, code), rel)
    if not hasattr(fn, "omkeys"):
        fn.omkeys = mkeys(fn.orig, None)
    sm = difflib.SequenceMatcher(None, k, fn.omkeys, autojunk=False)
    return sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in sm.get_opcodes() if op != "equal")


def judge(fn, body):
    code, rel, out = c1ids.compile_text(fn, body, "m")
    if code is None:
        return None
    d, b, n = c1ids.score(fn, code, rel)
    return masked(fn, code, rel), d, b, n


def read_block(path):
    return [l.strip() for l in open(path, encoding="latin-1") if l.strip() and not l.lstrip().startswith("#")]


def with_block(body, anchor, stmts, pad=None, npad=0):
    i = body.find(anchor)
    if i < 0:
        raise SystemExit("anchor not found in the function: " + anchor)
    i = body.rfind("\n", 0, i) + 1
    ind = re.match(r"[ \t]*", body[i:]).group(0)
    blk = ind + "if (0) {\n" + "".join(ind + "  " + s + "\n" for s in list(stmts) + [pad] * npad) + ind + "}\n"
    return body[:i] + blk + body[i:]


# --- ids: the first-mention order ----------------------------------------------------------------------------

def cmd_ids(fn, a):
    body = c1ids.body_of(fn, a)
    code, rel, out = c1ids.compile_text(fn, body, "ids_" + fn.name, keys=True, keep=True)
    if code is None:
        raise SystemExit(out)
    first = out.split("== before ")[1] if "== before " in out else out
    syms, line = {}, None
    for l in first.split("\n"):
        m = re.match(r"\s+op (\w+)@(-?\d+) ", l)
        if m:
            line = int(m.group(2))
        for nm, i, t in re.findall(r"\[k2 (\S+) id=(\w+) t=(\w+)\]", l):
            i = int(i, 16)
            s = syms.setdefault(i, [nm.lstrip("_") if nm != "#" else "#", line, 0])
            s[2] += 1
    print("%s: %d symbols in sort keys, in id order (= first mention; `#` a piece of a local aggregate; line = "
          "the C2 line of its first tuple, relative to the function)" % (fn.name, len(syms)))
    for i in sorted(syms):
        nm, line, n = syms[i]
        print("  id %4x  %-24s first line %-5s uses %d   key part: (id << 5) & 0xffff = %04x" %
              (i, nm, line, n, (((i & 0x7ff) << 5) ^ (i >> 11)) & 0xffff))


# --- subs: the preheaders' difference temporaries ---------------------------------------------------------------

def sub_list(code, lo, hi):
    """[(address, minuend, subtrahend)] of every `sub reg, reg` whose operands trace back to frame slots"""
    reg, out = {}, []
    for x in c1ids._md.disasm(bytes(code), 0):
        if x.address < lo or x.address >= hi:
            continue
        if x.mnemonic.startswith("j") or x.mnemonic in ("call", "ret"):
            reg = {}
            out.append((x.address, None, None))
            continue
        m = re.match(r"(e\w\w), dword ptr \[esp \+ (0x\w+)\]$", x.op_str)
        if x.mnemonic == "mov" and m:
            reg[m.group(1)] = "s%x" % int(m.group(2), 16)
            continue
        m = re.match(r"(e\w\w), (e\w\w)$", x.op_str)
        if x.mnemonic == "mov" and m:
            reg[m.group(1)] = reg.get(m.group(2), m.group(2))
            continue
        m2 = re.match(r"(e\w\w), \[(e\w\w) ([+-]) (\w+)\]$", x.op_str)
        if x.mnemonic == "lea" and m2:
            reg[m2.group(1)] = "%s%s%s" % (reg.get(m2.group(2), m2.group(2)), m2.group(3), m2.group(4))
            continue
        if x.mnemonic == "sub" and m:
            out.append((x.address, reg.get(m.group(1), m.group(1)), reg.get(m.group(2), m.group(2))))
            reg[m.group(1)] = "(%s-%s)" % (reg.get(m.group(1), m.group(1)), reg.get(m.group(2), m.group(2)))
            continue
        d = x.op_str.split(",")[0].strip()
        if d in reg and x.mnemonic not in ("cmp", "test", "push"):
            del reg[d]
    return out


def show_subs(title, subs, base):
    print(title)
    by, run = {}, []
    for adr, a, b in subs + [(0, None, None)]:
        if a is None:
            if run:
                print("  run at 0x%x:" % (base + run[0][0]))
                for k, v in by.items():
                    print("    against %-10s %s" % (k, " ".join(v)))
            by, run = {}, []
            continue
        run.append((adr, a, b))
        by.setdefault(b, []).append(a)


def cmd_subs(fn, a):
    lo = int(a.lo, 16) - fn.addr if a.lo else 0
    hi = int(a.hi, 16) - fn.addr if a.hi else 1 << 30
    show_subs("image (addresses of the image):", sub_list(fn.orig, lo, hi), fn.addr)
    code, rel, out = c1ids.compile_text(fn, c1ids.body_of(fn, a), "m")
    if code is None:
        raise SystemExit(out)
    show_subs("ours (function offsets; --from / --to are not applied):", sub_list(strip(fn, code), 0, 1 << 30), 0)


# --- try / climb ---------------------------------------------------------------------------------------------

def cmd_try(fn, a):
    body = c1ids.body_of(fn, a)
    st = read_block(a.block)
    text = with_block(body, a.anchor, st, a.pad, a.npad)
    r = judge(fn, text)
    print("without the block: masked %d, diff %d, bytes %d, size %d" % judge(fn, body))
    print("with it:           " + ("masked %d, diff %d, bytes %d, size %d (image %d)" % (r + (len(fn.orig),))
                                   if r else "compile failed"))
    if a.show and r:
        code, rel, out = c1ids.compile_text(fn, text, "m")
        c1ids.show(fn, code, rel)


def cmd_climb(fn, a):
    body = c1ids.body_of(fn, a)
    st = read_block(a.block)
    npad = a.npad
    ev = lambda s_n: judge(fn, with_block(body, a.anchor, s_n[0], a.pad, s_n[1]))
    best = ev((st, npad))
    if best is None:
        raise SystemExit("the block does not compile")
    print("start: masked %d, diff %d, bytes %d, size %d (without the block: %s)" % (best + (judge(fn, body),)))
    outp = os.path.join(c1ids.WORK, fn.name + ".mention.txt")
    for p in range(a.passes):
        cands = []
        for i in range(len(st)):
            for j in range(len(st)):
                if j != i and j != i - 1:
                    t = st[:i] + st[i + 1:]
                    k = j if j < i else j - 1
                    cands.append((t[:k + 1] + [st[i]] + t[k + 1:] if j >= 0 else [st[i]] + t, npad))
            cands.append(([st[i]] + st[:i] + st[i + 1:], npad))
        if a.pad:
            cands += [(st, n) for n in range(a.pad_max + 1) if n != npad]
        seen, uniq = set(), []
        for c in cands:
            key = (tuple(c[0]), c[1])
            if key not in seen and key != (tuple(st), npad):
                seen.add(key)
                uniq.append(c)
        res = c1ids.run_many(uniq, ev)
        ranked = sorted((r, n) for n, r in enumerate(res) if r is not None)
        if not ranked or ranked[0][0] >= best:
            print("pass %d: %d moves, none better" % (p + 1, len(uniq)))
            break
        best, (st, npad) = ranked[0][0], uniq[ranked[0][1]]
        print("pass %d: %d moves, best masked %d, diff %d, bytes %d, size %d (pad %d)" % ((p + 1, len(uniq)) + best + (npad,)))
        with open(outp, "w", encoding="latin-1", newline="\n") as h:
            h.write("# %s: masked %d, diff %d, bytes %d, size %d\n" % ((fn.name,) + best))
            h.write("".join(s + "\n" for s in st + [a.pad] * npad))
        sys.stdout.flush()
    print("best block: " + outp)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["ids", "subs", "try", "climb"])
    ap.add_argument("name")
    ap.add_argument("--target", default=c1ids.target.default(), choices=c1ids.target.names())
    ap.add_argument("--nth", type=int, default=1)
    ap.add_argument("--text", help="a file with the function's whole definition instead of the tree's")
    ap.add_argument("--block", help="the mention statements, one per line")
    ap.add_argument("--anchor", help="text of the line the block is put in front of")
    ap.add_argument("--pad", help="a filler statement for the block's end")
    ap.add_argument("--npad", type=int, default=0)
    ap.add_argument("--pad-max", type=int, default=40)
    ap.add_argument("--passes", type=int, default=20)
    ap.add_argument("--from", dest="lo", help="subs: image address range")
    ap.add_argument("--to", dest="hi")
    ap.add_argument("--show", action="store_true")
    a = ap.parse_args()
    fn = c1ids.Func(a.name, a.target, a.nth)
    {"ids": cmd_ids, "subs": cmd_subs, "try": cmd_try, "climb": cmd_climb}[a.cmd](fn, a)


if __name__ == "__main__":
    main()
