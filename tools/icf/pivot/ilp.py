"""ILP balancer: fixed inserts (gaps in free T nodes) + balancers at free gaps; every non-free node on a path balanced."""
import sys, numpy as np
from scipy.optimize import milp, LinearConstraint, Bounds
from bal import *
def cands(t, exclude=()):
    C={}
    for g in range(1,t.NG+1):
        r=t.route(g)
        if not r: continue
        if r[3][0]=='node' and (t.nodes[r[3][1]]['lo'],t.nodes[r[3][1]]['hi']) in exclude: continue
        k=pickkey(r[1],r[2])
        if k is not None: C[g]=(r[0],k)
    return C
def balance(t, fixed, C=None, exclude=(), cap=3, timelimit=60, extra=None):
    """fixed: list of gaps (already-decided inserts, routes must exist). returns list of (gap,key) or None"""
    if C is None: C=cands(t, exclude)
    gl=sorted(C)
    par={nd['id']:nd['size']%2 for nd in t.nodes}
    fx={}
    for g in fixed:
        r=t.route(g)
        if not r: return None
        for nid,sg in r[0]: fx[nid]=fx.get(nid,0)+sg
    rows={}
    for j,g in enumerate(gl):
        for nid,sg in C[g][0]: rows.setdefault(nid,[]).append((j,sg))
    nodes=sorted(set(rows)|set(fx))
    A=np.zeros((len(nodes),len(gl))); lo=np.zeros(len(nodes)); hi=np.zeros(len(nodes))
    for i,nid in enumerate(nodes):
        for j,sg in rows.get(nid,[]): A[i,j]=sg
        f=fx.get(nid,0)
        if par[nid]: lo[i],hi[i]=0-f,1-f
        else: lo[i],hi[i]=-1-f,0-f
    cons=[LinearConstraint(A,lo,hi)]
    res=milp(c=np.ones(len(gl)), constraints=cons, integrality=np.ones(len(gl)), bounds=Bounds(0,cap), options={'time_limit':timelimit})
    if res.status!=0 or res.x is None: return None
    out=[]
    for j,v in enumerate(res.x):
        for _ in range(int(round(v))): out.append((gl[j],C[gl[j]][1]))
    return out
if __name__=='__main__':
    K,I,G,W=loadbase('base.txt')
    TLO,THI=int(sys.argv[1]),int(sys.argv[2]); gh=int(sys.argv[3])
    t=Tree(K,I,G,W,4744,Tfree={(TLO,THI)})
    C=cands(t,exclude={(TLO,THI)})
    import random
    for x in map(int,sys.argv[4:]):
        rnd=random.Random(x); tins=[rnd.randint(TLO+1,gh) for _ in range(x)]
        r=balance(t,tins,C)
        print('x',x,'->',None if r is None else len(r), r)
