import json,collections,sys,re
import os, zipfile
# usage: closure.py SPACE cand|vars|final ALL.json [GAME_DIR]; SPACE is ob / gb / gt / he (a directory beside this file)
SPACE=sys.argv[1]; del sys.argv[1]
D=json.load(open(sys.argv[2] if len(sys.argv)>2 else 'all.json'))
H=D['hits']; R=D['rels']
GAME=sys.argv[3] if len(sys.argv)>3 else "C:/Program Files/GOG Galaxy/Games/The Guild Gold"
def names(space):
    if space=='ob':
        d=open(GAME+'/Data/A_Obj.dat','rb').read()
        return ['ob_'+re.match(r'[A-Za-z0-9_]*',d[i*65+1:d.index(b'\0',i*65+1)].decode('latin1')).group(0).upper() for i in range(0x2dc)]
    if space=='gb':
        d=open(GAME+'/Data/A_Geb.dat','rb').read()
        return ['gb_'+d[i*0x24d+1:d.index(b'\0',i*0x24d+1)].decode('latin1').upper() for i in range(0x58)]
    if space=='gt':
        t=[m.decode() for m in re.findall(rb'gt_[A-Z_]+',zipfile.ZipFile(GAME+'/Resources/textbin_german.bin').read('Text_D_Gebaeude.res'))]
        return t[:28]+['gt_KONTOR']+t[28:]+['gt_STATUE']
    if space=='he':
        # the event types: the exe's own name table cm_EventNames (0x625820, 115 x 0x20 bytes, "HE_NULL" first),
        # indexed by the type (cm.c sends cm_EventNames[ev->kind]); the types 0x73 .. 0xa6 have no name
        d=open(GAME+'/GildeGold.exe','rb').read()
        o=d.index(b'HE_NULL\0')
        n=[d[o+i*0x20:d.index(b'\0',o+i*0x20)].decode('latin1') for i in range(115)]
        # the add-on's types 0x73 .. 0xa6: our names (he/ours.txt)
        for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'he','ours.txt')):
            if l.strip(): v,nm=l.split()[:2]; assert int(v,16)==len(n); n.append(nm)
        return n
N=names(SPACE)
here=os.path.join(os.path.dirname(os.path.abspath(__file__)),SPACE)
def rd(n):
    p=os.path.join(here,n)
    return set(l.split()[0] for l in open(p) for _ in [0] if l.strip()) if os.path.exists(p) else set()
seeds=set(open(os.path.join(here,'seeds.txt')).read().split())
fields_ok=rd('fields.txt'); deny=rd('deny.txt')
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
    if sk in S and 0<h['value']<len(N) and h['how']!='init' or (sk in S and h['how']=='init' and not sk.startswith('V:') and 0<h['value']<len(N)) or (sk in S and h['how']=='init' and sk.startswith('V:') and 0<h['value']<len(N)):
        if h['how'] in ('LT','GT','LE','GE'): continue
        seen.add(k); final.append(h)
json.dump(final,open('final_%s.json'%SPACE,'w'))
mode=sys.argv[1] if len(sys.argv)>1 else 'cand'
if mode=='cand':
    for t,n in cand.most_common(400):
        vals=collections.Counter(h['value'] for h in H if h['sink']==t and 0<h['value']<len(N))
        print(n,t,' '.join('%s=%s'%(hex(v),N[v]) for v,_ in vals.most_common(5)))
elif mode=='vars':
    for s in sorted(S-seeds-fields_ok): print(s)
else:
    print(len(final),'sites')
    for h in final: print('%s:%d %s %s %s %s'%(h['file'],h['line'],h['text'],N[h['value']],h['sink'],h['how']))
