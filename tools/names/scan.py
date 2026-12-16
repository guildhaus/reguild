"""Survey / find integer literals flowing into chosen sinks, by libclang types.
usage: scan.py ROOT survey|find OUT.json"""
import sys, os, re, json, subprocess, shlex, collections
import clang.cindex as ci
from concurrent.futures import ProcessPoolExecutor
ROOT=sys.argv[1] if len(sys.argv)>1 else '.'; MODE=sys.argv[2] if len(sys.argv)>2 else ''; OUT=sys.argv[3] if len(sys.argv)>3 else ''
NINJA=r"C:/Users/andre/AppData/Local/Microsoft/WinGet/Packages/BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe/mingw64/bin/ninja.exe"
CK=ci.CursorKind
# the query functions: (index of the first criterion, the criteria followed by a value) from their switches
QUERIES={'gm_Query':(2,{0,1,3,4}),'gm_BuildQuery':(1,{0,1,2,3,4,5}),'he_FindEvent':(1,{0,1,2,3})}
def units():
    out=subprocess.run([NINJA,'-C',os.path.join(ROOT,'build-cmake'),'-t','commands'],capture_output=True,text=True).stdout
    res=[]
    for l in out.splitlines():
        if 'vc6cl.py' not in l or not l.rstrip().endswith('.c'): continue
        toks=l.split()
        src=toks[-1].replace('\\','/')
        if '/src/' not in src: continue
        sysinc=[toks[i+1] for i,t in enumerate(toks) if t=='--sysinclude']
        defs=[t[2:] for t in toks if t.startswith('/D')]
        incs=[t[2:] for t in toks if t.startswith('/I')]
        res.append((src,sysinc,defs,incs))
    return res
def strip(c):
    while c.kind in (CK.UNEXPOSED_EXPR,CK.PAREN_EXPR,CK.CSTYLE_CAST_EXPR):
        ch=list(c.get_children())
        if not ch: break
        c=ch[-1]
    return c
def owner(field):
    p=field.semantic_parent
    while p is not None and p.kind in (CK.STRUCT_DECL,CK.UNION_DECL) and (not p.spelling or 'unnamed' in p.spelling or 'anonymous' in p.spelling):
        p=p.semantic_parent
    if p is None: return '?'
    n=p.spelling
    if p.kind==CK.TYPEDEF_DECL: return n
    return n or '?'
def sinkname(e):
    """name of the sink an expression denotes"""
    e=strip(e)
    if e.kind==CK.MEMBER_REF_EXPR and e.referenced is not None and e.referenced.kind==CK.FIELD_DECL:
        return 'F:%s.%s'%(owner(e.referenced),e.spelling)
    if e.kind==CK.ARRAY_SUBSCRIPT_EXPR:
        ch=list(e.get_children())
        if ch: 
            s=sinkname(ch[0])
            return s+'[]' if s else None
    if e.kind==CK.CALL_EXPR and e.referenced is not None:
        return 'R:%s'%e.referenced.spelling
    if e.kind==CK.DECL_REF_EXPR and e.referenced is not None:
        r=e.referenced
        if r.kind==CK.VAR_DECL: return 'V:%s:%s'%(r.semantic_parent.spelling if r.semantic_parent else '',r.spelling)
        if r.kind==CK.PARM_DECL: return 'P:%s:%s'%(r.semantic_parent.spelling if r.semantic_parent else '',r.spelling)
    return None
def literal(c, text):
    c=strip(c)
    neg=False
    if c.kind==CK.UNARY_OPERATOR:
        return None
    # character literals too: the decompiler printed some ids as characters (bt->kind != '!', bl->type == 'G')
    if c.kind not in (CK.INTEGER_LITERAL, CK.CHARACTER_LITERAL): return None
    ex=c.extent
    if ex.start.file is None: return None
    f=ex.start.file.name.replace('\\','/')
    s=text.get(f)
    if s is None:
        try: s=open(f,'rb').read().decode('latin-1')  # byte offsets (libclang's) index it
        except Exception: return None
        text[f]=s
    sp=s[ex.start.offset:ex.end.offset]
    if c.kind==CK.CHARACTER_LITERAL:
        if not re.fullmatch(r"'[^\\']'",sp): return None
        return (f,ex.start.line,ex.start.column,ex.start.offset,ex.end.offset,sp,ord(sp[1]))
    if not re.fullmatch(r'(0[xX][0-9a-fA-F]+|[0-9]+)[uUlL]*',sp): return None
    return (f,ex.start.line,ex.start.column,ex.start.offset,ex.end.offset,sp,int(re.match(r'0[xX][0-9a-fA-F]+|[0-9]+',sp).group(0),0))
OPS={'==':'EQ','!=':'NE','=':'Assign','<':'LT','>':'GT','<=':'LE','>=':'GE'}
def binop(c):
    ch=list(c.get_children())
    if len(ch)!=2: return None,None,None
    end=ch[0].extent.end.offset
    op=None
    for t in c.get_tokens():
        if t.extent.start.offset>=end:
            op=OPS.get(t.spelling); break
    return ch[0],ch[1],op
def analyze(u):
    src,sysinc,defs,incs=u
    args=['-target','i686-pc-windows-msvc','-fms-extensions','-fms-compatibility','-fms-compatibility-version=12.0','-w',
          '-Wno-error=incompatible-function-pointer-types','-Wno-error=int-conversion','-Wno-error=incompatible-pointer-types','-ferror-limit=0','-D_MSC_VER=1200','-D_M_IX86=500','-D_WIN32','-DWIN32']
    for d in defs: args.append('-D'+d)
    for i in incs: args.append('-I'+i)
    for s in sysinc: args+=['-isystem',s]
    tu=ci.Index.create().parse(src,args=args)
    nerr=sum(1 for d in tu.diagnostics if d.severity>=3)
    text={}; hits=[]; rels=[]
    rootdir=ROOT.replace('\\','/')
    def rec(lit,sink,how,ctx):
        if lit and sink and lit[0].startswith(rootdir):
            hits.append(dict(file=os.path.relpath(lit[0],rootdir).replace('\\','/'),line=lit[1],col=lit[2],start=lit[3],end=lit[4],text=lit[5],value=lit[6],sink=sink,how=how,fn=ctx))
    def walk(c,fn,sw):
        k=c.kind
        if k==CK.FUNCTION_DECL: fn=c.spelling
        if k==CK.BINARY_OPERATOR or k==CK.COMPOUND_ASSIGNMENT_OPERATOR:
            a,b,op=binop(c)
            if a is not None and op is not None:
                for x,y in ((a,b),(b,a)):
                    rec(literal(y,text),sinkname(x),op,fn)
                sa,sb=sinkname(a),sinkname(b)
                if sa and sb: rels.append((sa,sb,fn))
        if k==CK.VAR_DECL:
            ch=list(c.get_children())
            if ch:
                rec(literal(ch[-1],text),'V:%s:%s'%(fn,c.spelling),'init',fn)
                sb=sinkname(ch[-1])
                if sb: rels.append(('V:%s:%s'%(fn,c.spelling),sb,fn))
        if k==CK.SWITCH_STMT:
            ch=list(c.get_children())
            sw=sinkname(ch[0]) if ch else None
        if k==CK.CASE_STMT:
            ch=list(c.get_children())
            if ch: rec(literal(ch[0],text),sw,'case',fn)
        if k==CK.CALL_EXPR and c.referenced is not None:
            name=c.referenced.spelling
            al=list(c.get_arguments())
            for i,a in enumerate(al):
                rec(literal(a,text),'A:%s#%d'%(name,i),'arg',fn)
                sa=sinkname(a)
                if sa: rels.append(('A:%s#%d'%(name,i),sa,fn))
            if name in QUERIES:
                i,valued=QUERIES[name]
                while i<len(al):
                    l=literal(al[i],text)
                    if not l: break
                    if l[6] in valued:
                        if i+1<len(al): rec(literal(al[i+1],text),'Q:%s.kind%d'%(name,l[6]),'arg',fn)
                        i+=2
                    else: i+=1
        if k==CK.ARRAY_SUBSCRIPT_EXPR:
            ch=list(c.get_children())
            if len(ch)==2:
                b=sinkname(ch[0])
                if b: rec(literal(ch[1],text),'IDX:'+b,'idx',fn)
        if k==CK.INIT_LIST_EXPR:
            t=c.type.get_canonical()
            decl=t.get_declaration()
            if decl.kind==CK.STRUCT_DECL:
                fields=[f for f in decl.get_children() if f.kind==CK.FIELD_DECL]
                for f,e in zip(fields,c.get_children()):
                    rec(literal(e,text),'F:%s.%s'%(owner(f),f.spelling),'init',fn)
        for ch in c.get_children():
            walk(ch,fn,sw if k!=CK.SWITCH_STMT else sw)
    walk(tu.cursor,None,None)
    return src,nerr,hits,rels
if __name__=='__main__':
    us=units()
    with ProcessPoolExecutor(12) as ex:
        res=list(ex.map(analyze,us))
    allh=[];allr=set()
    for src,nerr,h,r in res:
        if nerr: print('errors',nerr,src,file=sys.stderr)
        allh+=h; allr|=set(map(tuple,r))
    json.dump({'hits':allh,'rels':sorted(allr)},open(OUT,'w'))
    print(len(us),'units',len(allh),'hits')
