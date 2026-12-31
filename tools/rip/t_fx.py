import dos,struct,sys,omf
D=sys.argv[1]
def go(src,o='-Yo'):
    open(D+'/A.C','w').write(src);dos.run(D,['del A.OBJ','T:\\BIN\\BCC -c -ml -d -O1 -k -w- '+o+' A.C > O.TXT'],60);b=open(D+'/A.OBJ','rb').read();p=0;r=[]
    while p<len(b):
        t=b[p];l=struct.unpack_from('<H',b,p+1)[0]
        if t==0xa0 and b[p+3]==1: r.append(['L',struct.unpack_from('<H',b,p+4)[0],l-4])
        if t==0x9c: r.append(['F',l-1,b[p+3:p+13].hex()])
        p+=3+l
    m=omf.parse(b)[0];return r,m
s='extern int '+','.join('g%d'%i for i in range(100))+';\nvoid f(void){\n'+''.join('g%d=0;\n'%(i%100) for i in range(300))+'}\n'
r,m=go(s);print(r);F=sorted(m.segs[1]['fix']);q=[x[1] for x in r if x[0]=='L']+[9e9]
print([sum(a<=f[0]<b for f in F) for a,b in zip(q,q[1:])])
s='extern void '+','.join('h%d(void)'%i for i in range(200))+';\nvoid f(void){\n'+''.join('h%d();\n'%(i%200) for i in range(400))+'}\n'
r,m=go(s);print(r);F=sorted(m.segs[1]['fix']);q=[x[1] for x in r if x[0]=='L']+[9e9]
print([sum(a<=f[0]<b for f in F) for a,b in zip(q,q[1:])])
s='extern int '+','.join('g%d'%i for i in range(200))+';\nvoid f(void){\n'+''.join('g%d++;\n'%(i%200) for i in range(600))+'}\n'
r,m=go(s);print(r);F=sorted(m.segs[1]['fix']);q=[x[1] for x in r if x[0]=='L']+[9e9]
print([sum(a<=f[0]<b for f in F) for a,b in zip(q,q[1:])])
