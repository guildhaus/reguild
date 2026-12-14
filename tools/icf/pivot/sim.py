"""VC6 qsort simulator with tracing over tlfit arrays."""
import sys
def load(arr):
    T=[]
    for l in open(arr):
        f=l.rstrip('\n').split(' ',7)
        T.append(dict(key=(int(f[0])<<16)|int(f[1]), grp=int(f[3]), want=int(f[4]), name=f[6], obj=f[7], o=int(f[2])))
    ngame=max(i for i,t in enumerate(T) if '(' not in t['obj'])+1
    return T, ngame
def build(T, ngame, state, mid=True):
    pos=list(range(1,ngame+1)) if mid else [i for i in range(1,ngame+1) if i==ngame or T[i]['o']!=T[i-1]['o']]
    S=sorted([(pos[pi],j,a,r) for j,(pi,a,r) in enumerate(state)])
    K=[];I=[];j=0
    for i in range(len(T)+1):
        while j<len(S) and S[j][0]==i:
            K.append((16*S[j][2]<<16)|S[j][3]); I.append(-1-S[j][1]); j+=1
        if i<len(T): K.append(T[i]['key']); I.append(i)
    return K,I
def vc6(K,I,log=None):
    n=len(K); stk=[]; lo=0; hi=n-1
    if n<2: return
    while True:
        size=hi-lo+1
        if size<=8:
            if log is not None: log.append(('short',lo,hi))
            h=hi
            while h>lo:
                mx=lo
                for p in range(lo+1,h+1):
                    if K[p]>K[mx]: mx=p
                K[mx],K[h]=K[h],K[mx]; I[mx],I[h]=I[h],I[mx]; h-=1
        else:
            mid=lo+size//2
            K[mid],K[lo]=K[lo],K[mid]; I[mid],I[lo]=I[lo],I[mid]
            pv=K[lo]; lg=lo; hg=hi+1
            while True:
                lg+=1
                while lg<=hi and K[lg]<=pv: lg+=1
                hg-=1
                while hg>lo and K[hg]>=pv: hg-=1
                if hg<lg: break
                K[lg],K[hg]=K[hg],K[lg]; I[lg],I[hg]=I[hg],I[lg]
            K[lo],K[hg]=K[hg],K[lo]; I[lo],I[hg]=I[hg],I[lo]
            if log is not None: log.append(('part',lo,hi,mid,pv,I[hg],hg,lg))
            if hg-1-lo>=hi-lg:
                if lo+1<hg: stk.append((lo,hg-1))
                if lg<hi: lo=lg; continue
            else:
                if lg<hi: stk.append((lg,hi))
                if lo+1<hg: hi=hg-1; continue
        if not stk: break
        lo,hi=stk.pop()
def score(T,I):
    surv={};
    for e in I:
        if e<0: continue
        g=T[e]['grp']
        if g and g not in surv: surv[g]=e
    ok={g:T[e]['want'] for g,e in surv.items()}
    return ok,surv
def kstr(k): return '(%d,%d)'%(k>>16,k&0xffff)
def vc6snap(K,I,TLO,THI):
    """sort in place, return (Kseg,Iseg) snapshot of node [TLO,THI] when visited"""
    n=len(K); stk=[]; lo=0; hi=n-1; snap=None
    while True:
        size=hi-lo+1
        if lo==TLO and hi==THI and snap is None: snap=(K[lo:hi+1],I[lo:hi+1])
        if size<=8:
            h=hi
            while h>lo:
                mx=lo
                for p in range(lo+1,h+1):
                    if K[p]>K[mx]: mx=p
                K[mx],K[h]=K[h],K[mx]; I[mx],I[h]=I[h],I[mx]; h-=1
        else:
            mid=lo+size//2
            K[mid],K[lo]=K[lo],K[mid]; I[mid],I[lo]=I[lo],I[mid]
            pv=K[lo]; lg=lo; hg=hi+1
            while True:
                lg+=1
                while lg<=hi and K[lg]<=pv: lg+=1
                hg-=1
                while hg>lo and K[hg]>=pv: hg-=1
                if hg<lg: break
                K[lg],K[hg]=K[hg],K[lg]; I[lg],I[hg]=I[hg],I[lg]
            K[lo],K[hg]=K[hg],K[lo]; I[lo],I[hg]=I[hg],I[lo]
            if hg-1-lo>=hi-lg:
                if lo+1<hg: stk.append((lo,hg-1))
                if lg<hi: lo=lg; continue
            else:
                if lg<hi: stk.append((lg,hi))
                if lo+1<hg: hi=hg-1; continue
        if not stk: break
        lo,hi=stk.pop()
    return snap
