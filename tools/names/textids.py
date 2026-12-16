"""Integer literals that may be text ids: every literal inside the arguments of the text functions (from the
format / text argument on) and inside txt_Ptrs[..] subscripts, with the call's format argument and the whole
argument they stand in.
usage: textids.py ROOT OUT.json   (the units and flags as scan.py; review with textids_review.py)"""
import sys, os, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scan  # units(), literal()
import clang.cindex as ci
from concurrent.futures import ProcessPoolExecutor
CK = ci.CursorKind
ROOT = sys.argv[1]
scan.ROOT = ROOT
# function -> index of its first text argument (the format); every argument from there on is looked at
TEXTFN = {'io_PrintText': 0, 'txt_Format': 1, 'sv_MessageBox': 0, 'sv_MessageBoxGreen': 0, 'cm_MessageBox': 0}


def analyze(u):
    src_file, sysinc, defs, incs = u
    args = ['-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=12.0',
            '-w', '-Wno-error=incompatible-function-pointer-types', '-Wno-error=int-conversion',
            '-Wno-error=incompatible-pointer-types', '-ferror-limit=0', '-D_MSC_VER=1200', '-D_M_IX86=500', '-D_WIN32', '-DWIN32']
    args += ['-D' + d for d in defs] + ['-I' + i for i in incs]
    for s in sysinc: args += ['-isystem', s]
    tu = ci.Index.create().parse(src_file, args=args)
    text, out = {}, []
    root = ROOT.replace('\\', '/')

    def src(c):
        f = c.extent.start.file
        if f is None: return ''
        n = f.name.replace('\\', '/')
        if n not in text: text[n] = open(n, 'rb').read().decode('latin-1')  # byte offsets (libclang's) index it
        return text[n][c.extent.start.offset:c.extent.end.offset]

    def lits(c, acc):
        lit = scan.literal(c, text)
        if lit: acc.append(lit)
        for ch in c.get_children(): lits(ch, acc)
        return acc

    def emit(lit, fn, ai, fmt, arg):
        if not lit[0].startswith(root): return
        out.append(dict(file=os.path.relpath(lit[0], root).replace('\\', '/'), line=lit[1], start=lit[3], end=lit[4],
                        text=lit[5], value=lit[6], fn=fn, arg=ai, fmt=fmt, argsrc=arg))

    def walk(c):
        if c.kind == CK.CALL_EXPR and c.referenced is not None and c.referenced.spelling in TEXTFN:
            name = c.referenced.spelling
            al = list(c.get_arguments())
            f0 = TEXTFN[name]
            fmt = src(al[f0]) if f0 < len(al) else ''
            for i in range(f0, len(al)):
                for lit in lits(al[i], []): emit(lit, name, i - f0, fmt, src(al[i]))
        if c.kind == CK.ARRAY_SUBSCRIPT_EXPR:
            ch = list(c.get_children())
            if len(ch) == 2 and src(ch[0]).strip() == 'txt_Ptrs':
                for lit in lits(ch[1], []): emit(lit, 'txt_Ptrs', -1, '', src(ch[1]))
        for ch in c.get_children(): walk(ch)
    walk(tu.cursor)
    return out


if __name__ == '__main__':
    with ProcessPoolExecutor(12) as ex:
        res = list(ex.map(analyze, scan.units()))
    seen = {}
    for r in res:
        for h in r: seen.setdefault((h['file'], h['start'], h['fn'], h['arg']), h)
    json.dump(list(seen.values()), open(sys.argv[2], 'w'))
    print(len(seen), 'literals in text arguments')
