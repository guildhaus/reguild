"""Base tree of VC6 qsort over a materialized array: nodes with lo,hi,mid,c,lgf,pv, children."""
import sys; from sim import *
def run_tree(K,I):
    K=list(K); I=list(I); n=len(K); nodes=[]; stk=[]; 
    if n<2: return nodes,K,I
    cur=dict(lo=0,hi=n-1,parent=-1,side=None)
    while True:
        lo,hi=cur['lo'],cur['hi']; size=hi-lo+1
        nd=dict(id=len(nodes),lo=lo,hi=hi,size=size,parent=cur['parent'],side=cur['side'],kids=[])
        if nd['parent']>=0: nodes[nd['parent']]['kids'].append(nd['id'])
        nodes.append(nd)
        if size<=8:
            nd['leaf']=True; nd['before']=I[lo:hi+1]
            h=hi
            while h>lo:
                mx=lo
                for p in range(lo+1,h+1):
                    if K[p]>K[mx]: mx=p
                K[mx],K[h]=K[h],K[mx]; I[mx],I[h]=I[h],I[mx]; h-=1
        else:
            nd['leaf']=False
            mid=lo+size//2; nd['mid']=mid; nd['pid']=I[mid]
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
            nd.update(pv=pv,c=hg,lgf=lg)
            L=(lo,hg-1) if lo+1<hg else None; R=(lg,hi) if lg<hi else None
            nd['L']=(lo,hg-1); nd['R']=(lg,hi)
            if hg-1-lo>=hi-lg:
                if L: stk.append(dict(lo=L[0],hi=L[1],parent=nd['id'],side='L'))
                if R: cur=dict(lo=R[0],hi=R[1],parent=nd['id'],side='R'); continue
            else:
                if R: stk.append(dict(lo=R[0],hi=R[1],parent=nd['id'],side='R'))
                if L: cur=dict(lo=L[0],hi=L[1],parent=nd['id'],side='L'); continue
        if not stk: break
        cur=stk.pop()
    return nodes,K,I
