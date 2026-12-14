import sys
from repair import *
K=[];I=[]
for l in open(sys.argv[1]):
    k,i,g,w=map(int,l.split()); K.append(k); I.append(i)
for p in range(len(I)):
    if I[p]<0: I[p]=-2
ms=int(sys.argv[3]); m2=int(sys.argv[4])
for it in range(int(sys.argv[5])):
    K,I,ok=step(K,I,M2MAX=m2,maxsize=ms)
    write_base(K,I,sys.argv[2]); sys.stdout.flush()
    if not ok: print('no improving step'); break
print('final',score_state(K,I))
