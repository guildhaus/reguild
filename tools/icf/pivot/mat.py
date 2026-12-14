"""materialize base array: key id grp want, and node table"""
import sys; from sim import *; from tree import run_tree
T,ng=load(sys.argv[1]); st=[tuple(map(int,l.split())) for l in open(sys.argv[2])] if sys.argv[2]!='-' else []
K,I=build(T,ng,st)
with open(sys.argv[3],'w') as f:
    for k,i in zip(K,I): f.write('%d %d %d %d\n'%(k,i,T[i]['grp'] if i>=0 else 0,T[i]['want'] if i>=0 else 0))
print('n',len(K),'ngame_post',ng+len(st))
