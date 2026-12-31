"""find the functions of the application segments: work/rip/funcs.pkl"""
import pickle,collections,image as I
from capstone.x86 import *
CS=I.CSD
def walk(d,s,hi):
    ins={};todo=[s];tabs=[]
    while todo:
        a=todo.pop()
        while a not in ins:
            if a>=hi or a<s: raise ValueError('run off %x'%a)
            i=next(CS.disasm(d[a:a+15],a,1),None)
            if i is None: raise ValueError('bad %x'%a)
            ins[a]=i;a+=i.size;m=i.mnemonic
            if m in('ret','retf','iret'):break
            if i.id==X86_INS_JMP:
                o=i.operands[0]
                if o.type==X86_OP_IMM: todo.append(o.imm)
                else: tabs.append(i)
                break
            if m[0]=='j' or m in('loop','jcxz','loope','loopne'): todo.append(i.operands[0].imm)
            if m=='ljmp':break
    return ins,tabs
def scan(name,d,lo,hi,known):
    s=lo;F=[];bad=[]
    while s<hi:
        if hi-s<16 and not any(d[s:hi]): break
        try: ins,tabs=walk(d,s,hi)
        except ValueError as e:
            n=d.find(b'\x55\x8b\xec',s+1);n=hi if n<0 or n>hi else n;bad.append((name,s,n));F.append((name,s,n,n,-1));s=n;continue
        e=max(a+i.size for a,i in ins.items());code=e
        if tabs:                                           # the tables run up to the next function
            c=[x for x in (d.find(b'\x55\x8b\xec',e),min([k for k in known if k>=e] or [hi])) if x>=0];e=min(c+[hi])
        F.append((name,s,e,code,len(tabs)));s=e
    return F,bad
if __name__=='__main__':
    F=[];B=[];calls=collections.defaultdict(set)
    for (s,o),(k,of) in I.STUB.items(): calls['ov%02d'%k].add(of)
    img=I.img
    for a,b in I.rel:
        p=a*16+b;sg=int.from_bytes(img[p:p+2],'little');of=int.from_bytes(img[p-2:p],'little');calls['root'].add(sg*16+of)
    for r in I.R.values():
        for p in r.rel:
            if r.sec: sg=int.from_bytes(r.data[p:p+2],'little');of=int.from_bytes(r.data[p-2:p],'little');calls['root'].add(sg*16+of)
    lib=sorted((p[0],p[1]) for p in I.LIBPL)
    for t in I.T:
        if t[2]!=1 or t[0] in(0,0x1c77,0x1d0c): continue
        f,b=scan('root',img,t[0]*16+t[3],t[0]*16+t[1],calls['root']);F+=f;B+=b
    for n,r in I.R.items():
        if r.sec: f,b=scan(n,r.data,0,r.hi,calls[n]);F+=f;B+=b
    pickle.dump(F,open(I.WORK+'/funcs.pkl','wb'))
    print(len(F),sum(f[2]-f[1] for f in F),'bad',len(B),sum(b[2]-b[1] for b in B),[(b[0],hex(b[1]),b[2]-b[1]) for b in B][:40])
    pro=[f for f in F if I.R[f[0]].data[f[1]:f[1]+3]==b'\x55\x8b\xec'];print('prologue',len(pro),sum(f[2]-f[1] for f in pro))
    print([(f[0],hex(f[1]),f[2]-f[1]) for f in F if f not in pro][:70])
    # targets of relocated calls that are not function starts
    st={(f[0],f[1]) for f in F};print('unmatched targets',[(n,hex(x)) for n,v in calls.items() for x in sorted(v) if (n,x) not in st and any(f[0]==n and f[1]<x<f[2] for f in F)][:60])
