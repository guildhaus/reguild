"""balancer solver: given base.txt (materialized) and T-inserts (absolute gaps, keys) inside free nodes T,
find balancer inserts at free gaps so every non-free node keeps its pivot (balanced around its mid)."""
import sys, os, random, json, bisect
ROOT=os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
from tree import run_tree
def loadbase(fn):
    K=[];I=[];G={};W={}
    for l in open(fn):
        k,i,g,w=map(int,l.split()); K.append(k); I.append(i)
        if i>=0: G[i]=g; W[i]=w
    return K,I,G,W
KT=json.load(open(os.path.join(ROOT,'build','icf','keytable.json')))
KEYS=sorted(((int(a)<<16)|int(b)) for a,b in (k.split(',') for k in KT))
def haskey(lo,hi):
    j=bisect.bisect_left(KEYS,lo); return j<len(KEYS) and KEYS[j]<=hi
def pickkey(lo,hi,pref=None):
    j=bisect.bisect_left(KEYS,lo); return KEYS[j] if j<len(KEYS) and KEYS[j]<=hi else None
class Tree:
    def __init__(s,K,I,G,W,NG,Tfree=()):
        s.K,s.I=K,I; s.nodes,s.Kf,s.If=run_tree(K,I); s.NG=NG
        n=len(K); s.n=n
        # members per group in final positions
        s.memb=[ (G.get(e,0) if e>=0 else 0) for e in s.If]
        s.byrange={(nd['lo'],nd['hi']):nd for nd in s.nodes}
        for nd in s.nodes:
            cnt={}
            for p in range(nd['lo'],nd['hi']+1):
                g=s.memb[p]
                if g: cnt[g]=cnt.get(g,0)+1
            nd['ngm']=sum(cnt.values()); nd['dup']=any(v>=2 for v in cnt.values())
            nd['free']= nd['ngm']==0 or (nd['leaf'] and not nd['dup']) or (nd['lo'],nd['hi']) in Tfree
        s.root=s.nodes[0]
        s.kid={}
        for nd in s.nodes:
            for k in nd['kids']: s.kid[(nd['id'],s.nodes[k]['side'])]=s.nodes[k]
    def route(s,g):
        """path of (node id, sigma) for an insert at gap g; returns (path, keylo, keyhi, terminal) or None"""
        nd=s.root; klo=0; khi=0xffffffff; path=[]
        while True:
            if nd['free']: return path,klo,khi,('node',nd['id'])
            if nd['leaf']: return None
            lo,hi=nd['lo'],nd['hi']
            if not (lo+1<=g<=hi+1): return None
            path.append((nd['id'], 1 if g<=nd['mid'] else -1))
            pv=nd['pv']; c=nd['c']; lgf=nd['lgf']
            if g<=c:
                khi=min(khi,pv); side='L'; clo,chi=lo,c-1
            elif g<=lgf:
                if klo<=pv<=khi:
                    # zone: key == pv; or (g==lgf and key>pv -> right child at its lo, ok only if right child free)
                    return path,pv,pv,('zone',nd['id'])
                return None
            else:
                klo=max(klo,pv); side='R'; clo,chi=lgf,hi
            if klo>khi: return None
            ch=s.kid.get((nd['id'],side))
            if ch is None:
                # child of size 0/1: final single element; inserting makes size 2 (shortsort) -> free if that element is not a member
                if chi-clo+1<=1:
                    if chi>=clo and s.memb[clo]: return None
                    return path,klo,khi,('single',nd['id'])
                return None
            nd=ch
