"""gendata.py: C source (assembler for the two assembler modules) for the variables of every module.
The values are what the program holds at its start; far pointers become initialisers that name their target."""
import os,sys,struct,json,re,io,contextlib,own,join
from image import *
OUT=WORK+'/data'
ASMMOD={'m093','m098'};CTX=Ctx(R,R['root']);dg=bytes(img[DG*16:])
FAR={s*16+o-DG*16-2 for s,o in rel if s*16+o-DG*16>=2}      # where far pointers lie
def labels():
    W,X=own.refs();return set(X)|{a for lo,hi in ((0x94,0xb396),(0xba0a,0xc9b0)) for a in own.EXTRA(lo,hi)}|{0x78a,0xc7b4,0xc7cc,0xc7d8,0xc7e4}
def target(a):
    o,s=struct.unpack_from('<HH',dg,a)
    if s==DG: return 'g_%04x'%o,'d'
    n=CTX.name(s,o);return 'EGAVGA_driver_far' if n=='f_1b1c0' else n,'f'
def cstr(b):
    o='';hexed=False
    for i,x in enumerate(b):
        c={9:'\\t',10:'\\n',13:'\\r',34:'\\"',92:'\\\\'}.get(x)
        if c is None: c=chr(x) if 32<=x<127 else '\\%03o'%x
        o+=c
    return '"%s"'%o.replace('??','?\\?')
def text(b): return len(b)>1 and b[-1]==0 and all(x in(7,8,9,10,12,13,27) or 32<=x<255 for x in b[:-1].rstrip(b'\0')) and b[0]
def wrap(L,n=100):
    o=[];c=''
    for x in L:
        if len(c)+len(x)+1>n: o.append(c);c=''
        c+=x+','
    return o+[c.rstrip(',')]
def split(lo,hi,lab):
    """objects between labels; runs of far pointers with a constant stride are tables"""
    L=sorted(a for a in lab if lo<=a<hi)
    if not L or L[0]!=lo: L=[lo]+L
    o=[]
    for a,b in zip(L,L[1:]+[hi]):
        p=[x for x in sorted(FAR) if a<=x<b]
        while a<b:
            if not p: o.append((a,b-a,None,0));break
            if p[0]>a: o.append((a,p[0]-a,None,0));a=p[0]
            d=(p[1] if len(p)>1 else b)-a;n=1
            if len(p)>1:
                while n<len(p) and p[n]==a+n*d and a+(n+1)*d<=b: n+=1
            if n==1: d=4
            o.append((a,n*d,d,n));a+=n*d;p=p[n:]
    return o
def cdecl(a,z,d,n):
    """(declaration without initialiser, initialiser)"""
    b=dg[a:a+z];g='g_%04x'%a
    if d is None:
        if text(b): return 'char %s[%d]'%(g,z),cstr(b.rstrip(b'\0'))
        if z==8 and (b[7]&0x7f) in(0x3f,0x40):
            v=struct.unpack('<d',b)[0]
            if len(repr(v))<9: return 'double '+g,repr(v)
        if z==1: return 'unsigned char '+g,str(b[0])
        if z==2: return 'int '+g,str(struct.unpack('<h',b)[0])
        if not any(b): return 'char %s[%d]'%(g,z),'{0}'
        if z%2==0 and sum(b[1::2])*4<sum(b[0::2]) or z%2==0 and z<=8: return 'int %s[%d]'%(g,z//2),'{\n    '+'\n    '.join(wrap([str(x) for x in struct.unpack('<%dh'%(z//2),b)]) if 1 else [])+'}'
        return 'unsigned char %s[%d]'%(g,z),'{\n    '+',\n    '.join(x for x in wrap(['0x%02x'%x for x in b]))+'}'
    P=[];
    for k in range(n):
        t,kind=target(a+k*d);t=CTX.cname(t);x='(char far *)%s%s'%('&' if kind=='d' else '',t)
        w=struct.unpack_from('<%dh'%((d-4)//2),dg,a+k*d+4);y=dg[a+k*d+4+2*len(w):a+k*d+d]
        P.append((x,w,y))
    if d==4: return ('char far *%s[%d]'%(g,n),'{\n    '+',\n    '.join(x for x,_,_ in P)+'}') if n>1 else ('char far *'+g,P[0][0])
    nw=(d-4)//2;f='char far *p;'+(' int v%s;'%('[%d]'%nw if nw>1 else '') if nw else '')+(' char c;' if d&1 else '')
    row=lambda x,w,y:'{%s%s%s}'%(x,(', {%s}'%', '.join(map(str,w)) if nw>1 else ', %d'%w[0]) if nw else '',', %d'%y[0] if y else '')
    return 'struct {%s} %s[%d]'%(f,g,n),'{\n    '+',\n    '.join(row(*x) for x in P)+'}'
def fix(s): return re.sub(r',\n    (?=\})','',s)
def module(nm,parts,lab):
    I=[];B=[];ext={}
    for seg,lo,hi in parts:
        if seg=='_BSS':
            L=sorted(a for a in lab if lo<=a<hi)
            if not L or L[0]!=lo: L=[lo]+L
            for a,b in zip(L,L[1:]+[hi]): B.append((a,'int g_%04x'%a if b-a==2 else 'char g_%04x'%a if b-a==1 else 'char far *g_%04x'%a if b-a==4 else 'char g_%04x[%d]'%(a,b-a)))
        else:
            for o in split(lo,hi,lab):
                I.append(cdecl(*o)+(o[0],))
                if o[2]:
                    for k in range(o[3]): t,kind=target(o[0]+k*o[2]);ext[CTX.cname(t)]=kind
    here={x[2]:x[0] for x in I};here.update(B);o=['/* %s: variables */'%nm.upper()]
    o+=[x+';' for _,x in reversed(B)]          # BC++ lays uninitialised variables out from the last one back
    un={a for a,_ in B}
    for t,k in sorted(ext.items()):
        if k!='f' and int(t[2:],16) in un: continue
        if k=='f': o.append('extern void far %s();'%t)
        elif int(t[2:],16) in here: o.append('extern %s;'%here[int(t[2:],16)])
        else: o.append('extern char %s[];'%t)
    for d,i,a in I: o.append('%s = %s;'%(d,i.replace(',,',',')))
    return '\n'.join(o)+'\n'
def sym(t): return t if t[0]=='_' else '_'+t
def amodule(nm,parts,lab):
    o=['; %s: variables'%nm.upper(),"DGROUP\tgroup\t_DATA"];ext=set();S=[]
    for seg,lo,hi in parts:
        S.append("%s\tsegment word public '%s'"%(seg,{'_DATA':'DATA','_CONST':'CONST'}[seg]))
        for a,z,d,n in split(lo,hi,lab):
            S+=['\tpublic\t_g_%04x'%a,'_g_%04x\tlabel\tbyte'%a]
            for k in range(n if d else 0):
                t,kind=target(a+k*d);ext.add((t,kind))
                S.append('\tdd\t'+sym(t))
                if d>4: S.append('\tdb\t'+', '.join(map(str,dg[a+k*d+4:a+k*d+d])))
            if not d:
                b=dg[a:a+z]
                for q in range(0,z,16): S.append('\tdw\t'+', '.join(map(str,struct.unpack_from('<%dH'%(min(z-q,16)//2),b,q))) if z%2==0 else '\tdb\t'+', '.join(map(str,b[q:q+16])))
        S.append('%s\tends'%seg)
    d=[t for t,k in ext if k=='d' and ('_g_'+t[2:]+'\tlabel') not in '\n'.join(S)]
    o+=["_DATA\tsegment word public 'DATA'"]+['\textrn\t_%s:byte'%t for t in sorted(d)]+['_DATA\tends']+['\textrn\t%s:far'%sym(t) for t,k in sorted(ext) if k=='f']
    return '\n'.join(o+S)+'\n\tend\n'
def main():
    lab=labels();M={};ins=sorted(a for a in lab if any(a-k in FAR for k in(1,2,3)));print('labels inside pointers',['%x'%a for a in ins]);lab-=set(ins)
    for n,s,a,b,*_ in own.layout(): M.setdefault(n,[]).append((s,a,b))
    import shutil;shutil.rmtree(OUT,ignore_errors=True);os.makedirs(OUT)
    for n,p in M.items():
        p.sort(key=lambda q:q[0]=='_BSS')
        open(OUT+'/%sD.%s'%(n.upper(),'ASM' if n in ASMMOD else 'C'),'w').write(amodule(n,p,lab) if n in ASMMOD else module(n,p,lab))
    print(len(M),'data modules')
if __name__=='__main__': main()
