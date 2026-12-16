"""Literal sizes that are sizeof(...) of the thing they size, by libclang types.
usage: sizes.py ROOT OUT.json   (the units and flags as scan.py)"""
import sys, os, re, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scan  # units(), strip(), literal()
import clang.cindex as ci
from concurrent.futures import ProcessPoolExecutor
CK = ci.CursorKind
ROOT = sys.argv[1]
scan.ROOT = ROOT
# function -> (subject argument index, [size argument indices])
SIZED = {'memset': (0, [2]), 'memcpy': (0, [2]), 'memmove': (0, [2]), 'memcmp': (0, [2]), 'strncpy': (0, [2]),
         'GetPrivateProfileStringA': (3, [4]), 'fread': (0, [1]), 'fwrite': (0, [1]), 'vfs_fread': (0, [1]),
         'vfs_fwrite': (0, [1]), 'ls_Read': (0, [1]), 'mem_Alloc': (None, [0])}
def tname(t):
    t = t.get_canonical() if t.kind == ci.TypeKind.TYPEDEF and False else t
    s = t.spelling
    s = re.sub(r'\bconst\b|\bvolatile\b', '', s).strip()
    return s
def subject(e, text):
    """(sizeof text, size, element type name, element size) of the thing a pointer argument addresses"""
    e = scan.strip(e)
    src = lambda c: text[c.extent.start.offset:c.extent.end.offset] if c.extent.start.file else None
    if e.kind == CK.UNARY_OPERATOR:
        ch = list(e.get_children())
        toks = [t.spelling for t in e.get_tokens()]
        if toks and toks[0] == '&' and ch:
            x = ch[0]
            t = x.type
            return (src(x), t.get_size(), None, None)
    t = e.type
    if t.kind in (ci.TypeKind.CONSTANTARRAY,):
        el = t.element_type
        return (src(e), t.get_size(), tname(el), el.get_size())
    if t.kind == ci.TypeKind.POINTER:
        p = t.get_pointee()
        if p.kind == ci.TypeKind.VOID: return None
        return (None, None, tname(p), p.get_size())
    return None
def analyze(u):
    src_file, sysinc, defs, incs = u
    args = ['-target', 'i686-pc-windows-msvc', '-fms-extensions', '-fms-compatibility', '-fms-compatibility-version=12.0',
            '-w', '-Wno-error=incompatible-function-pointer-types', '-Wno-error=int-conversion',
            '-Wno-error=incompatible-pointer-types', '-ferror-limit=0', '-D_MSC_VER=1200', '-D_M_IX86=500', '-D_WIN32', '-DWIN32']
    args += ['-D' + d for d in defs] + ['-I' + i for i in incs]
    for s in sysinc: args += ['-isystem', s]
    tu = ci.Index.create().parse(src_file, args=args)
    text = {}
    out = []
    main = open(src_file, 'rb').read().decode('latin-1')  # byte offsets (libclang's) index it
    root = ROOT.replace('\\', '/')
    def emit(lit, subj, fn, how):
        if not lit or not subj or not lit[0].startswith(root): return
        var, vsize, ename, esize = subj
        v = lit[6]
        if v <= 1: return
        rep = None
        if var and vsize == v: rep = 'sizeof(%s)' % var
        elif ename and esize and esize > 1 and v == esize: rep = 'sizeof(%s)' % ename
        elif ename and esize and esize > 1 and v % esize == 0: rep = '0x%x * sizeof(%s)' % (v // esize, ename)
        out.append(dict(file=os.path.relpath(lit[0], root).replace('\\', '/'), line=lit[1], start=lit[3], end=lit[4],
                        text=lit[5], value=v, rep=rep, fn=fn, how=how, var=var, vsize=vsize, ename=ename, esize=esize))
    def walk(c):
        k = c.kind
        if k == CK.CALL_EXPR and c.referenced is not None and c.referenced.spelling in SIZED:
            name = c.referenced.spelling
            si, sz = SIZED[name]
            al = list(c.get_arguments())
            if si is not None and si < len(al):
                txt = main if al[si].extent.start.file and al[si].extent.start.file.name.replace('\\','/') == src_file.replace('\\','/') else ''
                s = subject(al[si], txt)
                for i in sz:
                    if i < len(al): emit(scan.literal(al[i], text), s, name, 'arg')
        # mem_Alloc's result: the type it is cast or assigned to
        target = None
        if k == CK.CSTYLE_CAST_EXPR:
            ch = list(c.get_children()); call = scan.strip(ch[-1]) if ch else None
            target = (c.type, call)
        elif k in (CK.BINARY_OPERATOR,) :
            ch = list(c.get_children())
            if len(ch) == 2: target = (ch[0].type, scan.strip(ch[1]))
        elif k == CK.VAR_DECL:
            ch = list(c.get_children())
            if ch: target = (c.type, scan.strip(ch[-1]))
        if target and target[1] is not None and target[1].kind == CK.CALL_EXPR and target[1].referenced is not None \
                and target[1].referenced.spelling == 'mem_Alloc' and target[0].kind == ci.TypeKind.POINTER:
            p = target[0].get_pointee()
            al = list(target[1].get_arguments())
            if p.kind != ci.TypeKind.VOID and al:
                emit(scan.literal(al[0], text), (None, None, tname(p), p.get_size()), 'mem_Alloc', 'alloc')
        for ch in c.get_children(): walk(ch)
    walk(tu.cursor)
    return out
if __name__ == '__main__':
    with ProcessPoolExecutor(12) as ex:
        res = list(ex.map(analyze, scan.units()))
    seen = {}
    for r in res:
        for h in r:
            k = (h['file'], h['start'])
            if k in seen and seen[k]['rep'] != h['rep']: seen[k]['conflict'] = True
            else: seen.setdefault(k, h)
    json.dump(list(seen.values()), open(sys.argv[2], 'w'))
    print(len(seen), 'size literals,', sum(1 for h in seen.values() if h['rep']), 'with a sizeof form')
