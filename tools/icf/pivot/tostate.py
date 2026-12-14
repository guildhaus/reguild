import sys
K=[];I=[]
for l in open(sys.argv[1]):
    k,i,g,w=map(int,l.split()); K.append(k); I.append(i)
out=[]; pend=[]
for k,i in zip(K,I):
    if i<0: pend.append(k)
    else:
        for kk in pend: out.append('%d %d %d'%(i-1,(kk>>16)//16,kk&0xffff))
        pend=[]
assert not pend
open(sys.argv[2],'w').write('\n'.join(out)+'\n')
print(len(out),'inserts')
