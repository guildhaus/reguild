"""greedy localized repair: fix wrong groups by inserts inside a node N + ILP balancers (only N's subtree changes)."""
import sys, os, subprocess, json, random
from bal import *; from sim import vc6, load
from ilp import balance, cands
ROOT=os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
TA,NG0=load(os.environ.get('TLARR',ROOT+'/build/icf/tl.txt'))
G={i:t['grp'] for i,t in enumerate(TA)}; W={i:t['want'] for i,t in enumerate(TA)}
POSA=[int(x) for x in open(os.environ.get('TLPOS',ROOT+'/build/icf/tl_pos.txt'))]
WE={}
for i,t in enumerate(TA):
    if t['grp'] and t['want'] and t['grp'] not in WE: WE[t['grp']]=i
NGR=max(G.values())
def score_order(If):
    first={}
    for e in If:
        if e>=0 and G[e] and G[e] not in first: first[G[e]]=e
    sc=0; right=0; mask=''
    for g in range(1,NGR+1):
        e=first[g]
        if W[e]: sc+=1000; right+=1; mask+='1'
        else: sc-=int(1000*abs(POSA[e]-POSA[WE[g]])/1024); mask+='0'
    return sc,right,mask
def score_state(K,I):
    K2=list(K);I2=list(I); vc6(K2,I2); return score_order(I2)
def ngame_post(I):
    # gaps allowed: 1..index of first library element
    for p,e in enumerate(I):
        if e>=NG0: return p
    return len(I)
def write_base(K,I,fn):
    with open(fn,'w') as f:
        for k,i in zip(K,I): f.write('%d %d %d %d\n'%(k,max(i,-1),G.get(i,0) if i>=0 else 0,W.get(i,0) if i>=0 else 0))
def insert(K,I,ins,tag):
    ins=sorted(enumerate(ins), key=lambda x:(x[1][0],x[0])); K2=[];I2=[];j=0
    for p in range(len(K)+1):
        while j<len(ins) and ins[j][1][0]==p: K2.append(ins[j][1][1]); I2.append(tag); j+=1
        if p<len(K): K2.append(K[p]); I2.append(I[p])
    return K2,I2
def keybounds(t,nid):
    path=[]; n=t.nodes[nid]
    while n['parent']>=0: path.append(n); n=t.nodes[n['parent']]
    klo,khi=0,0xffffffff
    for ch in path:
        p=t.nodes[ch['parent']]
        if ch['side']=='L': khi=min(khi,p['pv'])
        else: klo=max(klo,p['pv'])
    return klo,khi
def keylist(klo,khi): return [k for k in KEYS if klo<=k<=khi]
def run_lfix(fn,lo,hi,keys,M,thr,extra_env=None):
    env=dict(os.environ); env.update(POSF=os.environ.get('TLPOS',ROOT+'/build/icf/tl_pos.txt'),COSTW='1000',THR=str(thr))
    if extra_env: env.update(extra_env)
    out=subprocess.run([os.path.join(ROOT,'build','icf','lfix.exe'),fn,str(lo),str(hi),','.join(map(str,keys)),str(M)],capture_output=True,text=True,env=env).stdout
    res=[]
    for l in out.splitlines():
        if l.startswith('cand') or l.startswith('base'):
            sc=int(l.split('score=')[1].split()[0]); ins=[]
            if 'ins:' in l:
                for x in l.split('ins:')[1].split():
                    g,kk=x.split(':'); a,r=kk.split(','); ins.append((int(g),(int(a)<<16)|int(r)))
            res.append((sc,l.startswith('base'),ins))
    return res
def group_nodes(t, g):
    """non-free, non-leaf nodes containing the wanted member's or the survivor's final position"""
    pos={e:p for p,e in enumerate(t.If)}
    first=None
    for p,e in enumerate(t.If):
        if e>=0 and G[e]==g: first=p; break
    wp=pos[WE[g]]
    out=[]
    for nd in t.nodes:
        if nd['free'] or nd['leaf']: continue
        if nd['lo']<=first<=nd['hi'] or nd['lo']<=wp<=nd['hi']: out.append(nd)
    return out
def step(K,I,M2MAX=300,verbose=True,groups=None,maxsize=100000,tag=-2):
    cur,right,mask=score_state(K,I)
    NGp=ngame_post(I)
    t=Tree(K,I,G,W,NGp)
    wrong=[g for g in range(1,NGR+1) if mask[g-1]=='0']
    if groups: wrong=[g for g in wrong if g in groups]
    fn='cur.txt'; write_base(K,I,fn)
    cand=[]
    for g in wrong:
        for nd in group_nodes(t,g):
            if nd['size']>maxsize or nd['lo']+1>NGp: continue
            klo,khi=keybounds(t,nd['id']); ks=keylist(klo,khi)
            if not ks: continue
            env={'GAPHI':str(min(nd['size'],NGp-nd['lo']))}
            for M in ((1,2) if nd['size']<=M2MAX else (1,)):
                for sc,isb,ins in run_lfix(fn,nd['lo'],nd['hi'],ks[:60],M,1,env):
                    if not isb and sc>cur: cand.append((sc,nd['lo'],nd['hi'],[(nd['lo']+gg,k) for gg,k in ins]))
    cand.sort(key=lambda x:-x[0])
    if verbose: print('state',cur,right,mask,'candidates',len(cand),'best',cand[:1])
    bynode={}
    for c in cand: bynode.setdefault((c[1],c[2]),[]).append(c)
    order=sorted(bynode, key=lambda k:-bynode[k][0][0])
    for nk in order[:80]:
        lo,hi=nk
        tt=Tree(K,I,G,W,NGp,Tfree={(lo,hi)})
        C=cands(tt,exclude={(lo,hi)})
        seen=set()
        for sc,_,_,ins in bynode[nk][:200]:
            sig=tuple(sorted(g for g,k in ins))
            if sig in seen: continue
            seen.add(sig)
            if len(seen)>6: break
            bal=balance(tt,[g for g,k in ins],C,timelimit=20)
            if bal is None: continue
            K2,I2=insert(K,I,ins+bal,tag)
            s2,r2,m2=score_state(K2,I2)
            if verbose: print(' try node [%d,%d] ins %s bal %d predicted %d got %d right %d'%(lo,hi,ins,len(bal),sc,s2,r2),flush=True)
            if s2>cur: return K2,I2,True
    return K,I,False
if __name__=='__main__':
    K=[];I=[]
    for l in open(sys.argv[1]):
        k,i,g,w=map(int,l.split()); K.append(k); I.append(i)
    # mark existing inserts distinctly
    n=0
    for p in range(len(I)):
        if I[p]<0: I[p]=-2
    for it in range(int(sys.argv[3]) if len(sys.argv)>3 else 20):
        K,I,ok=step(K,I)
        write_base(K,I,sys.argv[2])
        if not ok: print('no improving step'); break
