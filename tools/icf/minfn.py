"""minfn.py: writes the server's minimal removed functions of the .reloc gap (one `*GoodBldSum` per trimmed file),
so that their keys and places are reproducible.

LINK's .reloc estimate counts 12 bytes per DIR32 relocation of every loaded COMDAT, the ones /OPT:REF removes
included; the server image's 0xef34 leaves 474 DIR32 relocations that no surviving or reinstated code holds
(commit dc4e04a5). Each file's share is one function whose body is ours: N reads of f3gm's gm_GoodBld, one DIR32
relocation each, in distinct ranges (so no two fold). Its /OPT:ICF key is (16 * ceil(8 N / 16), N); its place in
the file is its place in LINK's ICF array. Both move the fold survivors (tools/icf/README.md): the counts and
places come from an `icfs anneal` search whose sum of reads stays 474.

    uv run python tools/icf/minfn.py ai=147 cmfight=101@cm_CharWeaponAny f3gmt=51 f3gm=32 ahm=25 gs=24 ls=25 cm=22 amt=19 hmt=18 gv=2 grave=8
    uv run python tools/icf/minfn.py --show          the counts and places in the sources now

UNIT=N puts the unit's function, with N reads, at the end of src/srv/UNIT.c; UNIT=N@NAME before the function NAME
(before its comment paragraph). Every unit of UNITS is required; the sum is printed (the .reloc estimate needs 474).
An `extern int gm_GoodBld[732];` goes with the function when no declaration precedes it.
"""
import argparse, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
# unit -> function, in the order the read ranges are given out
UNITS = {'ai': 'ai_GoodBldSum', 'cmfight': 'cm_FightGoodBldSum', 'f3gmt': 'gm_GoodBldSum', 'f3gm': 'gm_KindGoodBldSum',
         'ahm': 'ahm_GoodBldSum', 'gs': 'gv_CrimeGoodBldSum', 'ls': 'ls_GoodBldSum', 'cm': 'cm_GoodBldSum',
         'amt': 'amt_GoodBldSum', 'hmt': 'hmt_GoodBldSum', 'gv': 'gv_GoodBldSum', 'grave': 'gv_GraveGoodBldSum'}
SHARE = {'ai': 147, 'cmfight': 101, 'f3gmt': 48, 'f3gm': 25, 'ahm': 25, 'gs': 24, 'ls': 23, 'cm': 21, 'amt': 19,
         'hmt': 18, 'gv': 16, 'grave': 7}   # the shares in proportion to the exe functions' DIR32 (dc4e04a5)
GAP = 474
BEGIN = "/* removed by /OPT:REF: this file's share of the .reloc gap."
EXTERN = 'extern int gm_GoodBld[732]; /* f3gm\'s */\n\n'
DECL = re.compile(r'^(extern )?int gm_GoodBld\[732\];', re.M)


def path(unit):
    return os.path.join(ROOT, 'src', 'srv', unit + '.c')


def block(unit, n, start):
    """the function's text: its comment and body"""
    terms = ['gm_GoodBld[%d]' % (start + i) for i in range(n)]
    lines, cur = [], '  return '
    for i, t in enumerate(terms):
        piece = t + (' +' if i < n - 1 else ';')
        if len(cur) + len(piece) + 1 > 116:
            lines.append(cur.rstrip())
            cur = '         '
        cur += piece + ' '
    lines.append(cur.rstrip())
    return (BEGIN + " LINK's .reloc estimate counts 12 bytes per DIR32 relocation of\n"
            "   every loaded function, the removed included; the image's 0xef34 leaves %d of them that no surviving or reinstated\n"
            "   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the\n"
            "   server's copies lack (this file: %d). The count and the place are the /OPT:ICF fit's: keys and places that keep\n"
            "   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and\n"
            "   place are ours, the minimum the evidence asks for (%d reads of f3gm's gm_GoodBld, one DIR32 relocation each) */\n"
            % (GAP, SHARE[unit], n) + 'int %s(void) {\n' % UNITS[unit] + '\n'.join(lines) + '\n}\n')


def cut(s, unit):
    """the source without the unit's function (and the extern that came with it); the place it had"""
    if BEGIN not in s:
        return s, None
    a = s.index(BEGIN)
    b = s.index('\n}\n', s.index('int %s(void)' % UNITS[unit], a)) + 3
    for e in (EXTERN, EXTERN.replace("f3gm's", 'defined below')):
        if s[:a].endswith(e):
            a -= len(e)
    while s[b:b + 1] == '\n' and s[a - 2:a] == '\n\n':
        b += 1
    return s[:a] + s[b:], a


def place(s, before):
    """the offset of the paragraph (comment and definition) of the function `before`, None for the end"""
    if not before:
        return None
    m = re.search(r'^[A-Za-z_][^;\n]*?\b%s\(' % re.escape(before), s, re.M)
    if not m:
        sys.exit('no function %s' % before)
    a = m.start()
    above = s[:a].rstrip('\n')
    if above.endswith('*/') and s[len(above):a].count('\n') <= 2:     # the function's comment goes with it
        c = above.rfind('/*')
        if c >= 0 and (c == 0 or s[c - 1] == '\n') and above.find('*/', c) == len(above) - 2:
            a = c
    return a


def apply(alloc, before):
    start = 0
    for unit in UNITS:
        n = alloc[unit]
        p = path(unit)
        s, _ = cut(open(p, encoding='utf-8').read(), unit)
        at = place(s, before.get(unit))
        text = block(unit, n, start)
        start += n
        head = s if at is None else s[:at]
        if not DECL.search(head):
            text = (EXTERN if unit != 'f3gm' else EXTERN.replace("f3gm's", 'defined below')) + text
        if at is None:
            s = s.rstrip('\n') + '\n\n' + text
        else:
            s = s[:at] + ('' if s[:at].endswith('\n\n') else '\n') + text + '\n' + s[at:]
        open(p, 'w', encoding='utf-8', newline='').write(s)


def show():
    for unit, fn in UNITS.items():
        s = open(path(unit), encoding='utf-8').read()
        m = re.search(r'int %s\(void\) \{\n(.*?)\n\}\n' % fn, s, re.S)
        n = m.group(1).count('gm_GoodBld[') if m else 0
        nxt = re.search(r'^[A-Za-z_][^;\n(]*?\b(\w+)\(', s[m.end():], re.M) if m else None
        print('%s=%d%s' % (unit, n, '@' + nxt.group(1) if nxt else ''))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--show', action='store_true', help='print the counts and places in the sources')
    ap.add_argument('alloc', nargs='*', metavar='UNIT=N[@NAME]')
    a = ap.parse_args()
    if a.show:
        return show()
    alloc, before = {}, {}
    for x in a.alloc:
        unit, v = x.strip().split('=')
        if unit not in UNITS:
            sys.exit('unknown unit %s (units: %s)' % (unit, ' '.join(UNITS)))
        n, _, b = v.partition('@')
        alloc[unit] = int(n)
        if b:
            before[unit] = b
    missing = [u for u in UNITS if u not in alloc]
    if missing:
        sys.exit('missing units: ' + ' '.join(missing))
    apply(alloc, before)
    print('reads=%d (the gap: %d)' % (sum(alloc.values()), GAP))


if __name__ == '__main__':
    main()
