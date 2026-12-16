import json,collections,sys,re
D=json.load(open(sys.argv[2] if len(sys.argv)>2 else 'all.json'))
H=D['hits']; R=D['rels']
d=open("C:/Program Files/GOG Galaxy/Games/The Guild Gold/Data/A_Obj.dat",'rb').read()
N=[re.match(r'[A-Za-z0-9_]*',d[i*65+1:d.index(b'\0',i*65+1)].decode('latin1')).group(0) for i in range(0x2dc)]
seeds=set(open('seeds.txt').read().split())
fields_ok=set(l.split()[0] for l in open('fields.txt') if l.strip()) if __import__('os').path.exists('fields.txt') else set()
deny=set(l.split()[0] for l in open('deny.txt') if l.strip()) if __import__('os').path.exists('deny.txt') else set()
S=set(seeds)|fields_ok
adj=collections.defaultdict(set)
for a,b,fn in R:
    adj[a].add(b); adj[b].add(a)
changed=True
while changed:
    changed=False
    for s in list(S):
        for t in adj[s]:
            if t in S or t in deny: continue
            if t.startswith(('V:','P:')) and not t.startswith('V:None:'):
                S.add(t); changed=True
cand=collections.Counter()
for s in S:
    for t in adj[s]:
        if t not in S and t not in deny: cand[t]+=1
seen=set(); final=[]
for h in H:
    k=(h['file'],h['start'])
    if k in seen: continue
    sk=h['sink']
    if sk in S and 0<h['value']<0x2dc and h['how']!='init' or (sk in S and h['how']=='init' and not sk.startswith('V:') and 0<h['value']<0x2dc) or (sk in S and h['how']=='init' and sk.startswith('V:') and 0<h['value']<0x2dc):
        if h['how'] in ('LT','GT','LE','GE'): continue
        seen.add(k); final.append(h)
json.dump(final,open('final.json','w'))
mode=sys.argv[1] if len(sys.argv)>1 else 'cand'
if mode=='cand':
    for t,n in cand.most_common(400):
        vals=collections.Counter(h['value'] for h in H if h['sink']==t and 0<h['value']<0x2dc)
        print(n,t,' '.join('%s=%s'%(hex(v),N[v][:12]) for v,_ in vals.most_common(5)))
elif mode=='vars':
    for s in sorted(S-seeds-fields_ok): print(s)
else:
    print(len(final),'sites')
    for h in final: print('%s:%d %s %s %s %s'%(h['file'],h['line'],h['text'],N[h['value']],h['sink'],h['how']))
