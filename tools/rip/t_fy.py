import dos,struct,sys,omf,os
D=sys.argv[1];S={}
def lens(b):
    p=0;r=[]
    while p<len(b):
        ty=b[p];l=struct.unpack_from('<H',b,p+1)[0]
        if ty==0xa0 and b[p+3]==1: r.append((struct.unpack_from('<H',b,p+4)[0],l-4))
        p+=3+l
    return r
H='extern int a,b;extern void h(void);extern void (far*fp)(void);extern void k(int);extern void xx(void far*);extern int ar[];\n'
for v in range(16):
    pad='__emit__(%s);\n'%','.join(['(char)0x90']*(v+1))
    S['C%d'%v]=H+'void f(void){'+pad+'h();\n'*450+'}\n'
    S['I%d'%v]=H+'void f(void){'+pad+'k(0);k(1);fp=h;\n'*150+'}\n'
    S['P%d'%v]=H+'void f(void){'+pad+'a++;b++;\n'*200+'}\n'
    S['X%d'%v]=H+'void f(void){'+pad+'xx((void far*)h);\n'*150+'}\n'
    S['Q%d'%v]=H+'void f(int x){'+pad+'a=5;b+=ar[x];k(a);\n'*100+'}\n'
for n,s in S.items(): open(D+'/%s.C'%n,'w').write(s)
dos.run(D,['T:\\BIN\\BCC -c -ml -d -O1 -k -w- -Yo '+' '.join(n+'.C' for n in list(S)[i:i+8])+' >> O.TXT' for i in range(0,len(S),8)],100)
from collections import defaultdict
br=defaultdict(set);no=defaultdict(set)
for n in S:
    b=open(D+'/%s.OBJ'%n,'rb').read();L=lens(b);m=omf.parse(b)[0];F=sorted(m.segs[1]['fix']);d=m.segs[1]['data']
    for (o,l),(o2,_) in zip(L,L[1:]):
        f=next((x for x in F if x[0]==o2),None);kind=('call' if d[o2-1]==0x9a else 'w') +str(f[1]) if f else 'plain'
        br[kind].add(l)
        for x in F:
            if o<=x[0]<o2 and x[0]-o>1005: no[('call' if d[x[0]-1]==0x9a else 'w')+str(x[1])].add(x[0]-o)
print({k:sorted(v) for k,v in br.items()});print({k:sorted(v) for k,v in no.items()})
