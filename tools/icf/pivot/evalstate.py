import sys
import os
from sim import load, build, vc6
from repair import score_order, ROOT
T,ng=load(os.environ.get('TLARR',ROOT+'/build/icf/tl.txt'))
def ev(st):
    K,I=build(T,ng,st); vc6(K,I); return score_order(I)
if __name__=='__main__':
    st=[tuple(map(int,l.split())) for l in open(sys.argv[1]) if l.strip()]
    line=int(sys.argv[2]); base=ev(st); print('base',base[:2],flush=True)
    a,r=st[line][1],st[line][2]
    for p in range(int(sys.argv[3]),int(sys.argv[4])):
        s2=list(st); s2[line]=(p,a,r); x=ev(s2)
        if x[0]==base[0]: print(p,'before',T[p+1]['name'], 'same',flush=True)
