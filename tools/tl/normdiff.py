"""Compares one `dcp diff` output's two sides with frame slots and jump targets masked.

    python tools/tl/normdiff.py DIFFFILE [--show N]

Reads the diff (`  ` common, `- ` ours only, `+ ` the original's only), rebuilds both instruction sequences,
masks `[esp + X]` / `[ebp - X]` slots, branch targets and the function-relative call names, and prints the
number of ops that still differ (difflib opcodes) and the first N differing hunks with their offsets. A
measure for drafts whose every byte differs because of the frame or a length change.
"""
import difflib
import re
import sys


def parse(path):
    """Both sides as (offset, instruction); columns: kind (2), ours (7), space, original (7), two spaces."""
    ours, orig = [], []
    for l in open(path, encoding="utf-8"):
        l = l.rstrip("\n")
        if len(l) < 20 or l[:2] not in ("  ", "- ", "+ ") or not l[2:].lstrip().startswith("+0x"):
            continue
        o, g, ins = l[2:9].strip(), l[10:17].strip(), l[19:]
        if o:
            ours.append((o, ins))
        if g:
            orig.append((g, ins))
    return ours, orig


def norm(ins):
    ins = re.sub(r"\[(esp|ebp) [+-] 0x[0-9a-f]+\]", "[slot]", ins)
    ins = re.sub(r"\[(esp|ebp) [+-] (e[a-z]{2}(\*\d)?) [+-] 0x[0-9a-f]+\]", r"[slot+\2]", ins)
    ins = re.sub(r"^(j[a-z]+|loop\w*) .*", r"\1 T", ins)
    ins = re.sub(r"\b0x[0-9a-f]{5,}\b", "ADDR", ins)
    return ins.strip()


def main():
    path = sys.argv[1]
    show = int(sys.argv[sys.argv.index("--show") + 1]) if "--show" in sys.argv else 5
    ours, orig = parse(path)
    a = [norm(i) for _, i in ours]
    b = [norm(i) for _, i in orig]
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    hunks = [op for op in sm.get_opcodes() if op[0] != "equal"]
    nd = sum(max(i2 - i1, j2 - j1) for _, i1, i2, j1, j2 in hunks)
    print("ops ours %d orig %d, differing %d in %d hunks" % (len(a), len(b), nd, len(hunks)))
    for tag, i1, i2, j1, j2 in hunks[:show]:
        print("%s ours %s orig %s" % (tag, ours[i1][0] if i1 < len(ours) else "end",
                                      orig[j1][0] if j1 < len(orig) else "end"))
        for k in range(i1, min(i2, i1 + 4)):
            print("   - " + a[k])
        for k in range(j1, min(j2, j1 + 4)):
            print("   + " + b[k])


if __name__ == "__main__":
    main()
