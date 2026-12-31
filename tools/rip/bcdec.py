"""bcdec - decompiler for Borland C++ 3.1 large-model -O1 -Oc output.

Reads one function's machine code (plus relocation knowledge) and writes C which, compiled by the
same compiler, is meant to give the same bytes back.  Nothing here is trusted: every function is
recompiled and compared (match.py)."""
import capstone,struct
from capstone.x86 import *
CS=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_16);CS.detail=True
class Unsup(Exception): pass
R16={X86_REG_AX:'ax',X86_REG_BX:'bx',X86_REG_CX:'cx',X86_REG_DX:'dx',X86_REG_SI:'si',X86_REG_DI:'di',X86_REG_BP:'bp',X86_REG_SP:'sp',X86_REG_ES:'es',X86_REG_DS:'ds',X86_REG_SS:'ss',X86_REG_CS:'cs'}
R8={X86_REG_AL:('ax',0),X86_REG_AH:('ax',1),X86_REG_BL:('bx',0),X86_REG_BH:('bx',1),X86_REG_CL:('cx',0),X86_REG_CH:('cx',1),X86_REG_DL:('dx',0),X86_REG_DH:('dx',1)}
JCC={'je':'==','jne':'!=','jl':'<','jge':'>=','jg':'>','jle':'<=','jb':'u<','jae':'u>=','ja':'u>','jbe':'u<=','js':'s<','jns':'s>='}
NEG={'==':'!=','!=':'==','<':'>=','>=':'<','>':'<=','<=':'>','u<':'u>=','u>=':'u<','u>':'u<=','u<=':'u>','s<':'s>=','s>=':'s<'}
HELP={}   # name -> kind of the compiler's own long helpers (args in registers)
def c16(v): return ('c',v&0xffff)
# ---------------------------------------------------------------- expression helpers
def terms(e):
    if e[0]=='b' and e[1]=='+': return terms(e[2])+terms(e[3])
    return [e]
def add16(a,b):
    if a[0]=='c' and b[0]=='c': return c16(a[1]+b[1])
    if b==('c',0): return a
    if a==('c',0): return b
    if b[0]=='c' and a[0]=='b' and a[1]=='+' and a[3][0]=='c':
        s=c16(a[3][1]+b[1]); return a[2] if s[1]==0 else ('b','+',a[2],s)
    return ('b','+',a,b)
def split_const(e):
    c=0;t=[]
    for x in terms(e):
        if x[0]=='c': c+=x[1]
        else: t.append(x)
    r=None
    for x in t: r=x if r is None else ('b','+',r,x)
    return r,c&0xffff
def addr_plus(a,n):
    k=a[0]
    if k in('g','l'): return (k,(a[1]+n)&0xffff)
    if k in('gx','lx'): return (k,(a[1]+n)&0xffff,a[2])
    if k=='f': return ('f',a[1],(a[2]+n)&0xffff)
    return None
def strip(e):
    if not isinstance(e,tuple) or not e: return e
    if e[0]=='m': return ('m',strip(e[1]),e[2],0)
    if e[0]=='v': return ('v',e[1],0)
    if e[0]=='padd': return ('padd',strip(e[1]),strip(e[2]))
    return tuple(strip(x) if isinstance(x,tuple) else x for x in e)
def same(a,b): return strip(a)==strip(b)
def off32(p,c):
    return p if c==0 else ('padd',p,c16(c))
def merge(hi,lo):
    """the 32-bit value whose halves are hi and lo, or None"""
    if hi[0]=='c' and lo[0]=='c': return ('c32',hi[1]<<16|lo[1])
    if hi==('ds',):
        if lo[0]=='tern' and lo[2][0]==lo[3][0]=='c': return ('tern',lo[1],('ag',lo[2][1]),('ag',lo[3][1]))
        r,c=split_const(lo)
        return ('ag',c) if r is None else ('agx',c,r)
    if hi==('ss',):
        if lo[0]=='la': return ('al',lo[1])
        ts=terms(lo);la=[t for t in ts if t[0]=='la']
        if len(la)==1:
            r=None;c=0
            for t in ts:
                if t is la[0]: continue
                if t[0]=='c': c+=t[1];continue
                r=t if r is None else ('b','+',r,t)
            o=(la[0][1]+c)&0xffff
            return ('al',o) if r is None else ('alx',o,r)
        return None
    if hi[0]=='seg' and lo[0]=='c': return ('af',hi[1],lo[1])
    if hi[0]=='hi':
        if hi[1][0]=='c32v':
            ts=terms(lo)
            for i,t in enumerate(ts):
                if t==hi[1][1]: return padd(hi[1],ts[:i]+ts[i+1:],i>0)
            if lo[0]=='b' and lo[1]=='-' and lo[2]==hi[1][1]: return ('psub',hi[1],lo[3])
        if lo[0]=='lo' and same(hi[1],lo[1]): return hi[1]
        ts=terms(lo)
        if hi[1][0]=='m':
            for i,t in enumerate(ts):
                if t[0]=='m' and t[2]==2 and same(t[1],hi[1][1]): return padd(hi[1],ts[:i]+ts[i+1:],i>0)
        for i,t in enumerate(ts):
            if t[0]=='lo' and same(t[1],hi[1]): return padd(hi[1],ts[:i]+ts[i+1:],i>0)
        if lo[0]=='b' and lo[1]=='-' and lo[2][0]=='lo' and same(lo[2][1],hi[1]): return ('psub',hi[1],lo[3])
    if hi[0]=='m' and hi[2]==2:
        ts=terms(lo)
        for i,t in enumerate(ts):
            if t[0]=='lo' and t[1][0]=='m' and t[1][2]==4 and same(addr_plus(t[1][1],2) or (),hi[1]): return padd(t[1],ts[:i]+ts[i+1:],i>0)
            if t[0]=='m' and t[2]==2:
                a=addr_plus(t[1],2)
                if a is not None and not same(a,hi[1]) and same(a,noasg(hi[1])):
                    b=addr_plus(hi[1],-2)
                    if b is not None: return padd(('m',b,4,t[3]),ts[:i]+ts[i+1:],i>0)
                if a is not None and same(a,hi[1]):
                    b=('m',t[1],4,t[3])
                    return padd(b,ts[:i]+ts[i+1:],i>0)
        if lo[0]=='b' and lo[1]=='-':
            m=merge(hi,lo[2])
            if m: return ('psub',m,lo[3])
    if hi[0]=='sgn' and same(hi[1],lo): return ('sx32',lo)
    if hi[0]==lo[0]=='b' and hi[1]==lo[1] and hi[1] in('&','|','^'):
        for y in(lo,(lo[0],lo[1],lo[3],lo[2])):
            A=merge(hi[2],y[2])
            if A is None or A[0]=='zx32' : continue
            Bv=('c32',hi[3][1]<<16|y[3][1]) if hi[3][0]==y[3][0]=='c' else merge(hi[3],y[3])
            if Bv is not None: return ('b32',hi[1],A,Bv)
    if hi==('c',0): return ('zx32',lo)
    if hi[0]=='v32hi': pass
    return None
def noasg(e):
    if e and e[0]=='asg': return noasg(e[2])
    return tuple(noasg(x) if isinstance(x,tuple) else x for x in e)
def padd(p,ts,rev=False):
    r=p
    c=0;xs=[]
    for t in ts:
        if t[0]=='c': c+=t[1]
        else: xs.append(t)
    if rev and len(xs)>1:
        q=xs[0]
        for t in xs[1:]: q=('b','+',q,t)
        xs=[q]
    for t in xs: r=('padd',r,t) if not rev else ('padd',r,t,1)
    if c&0xffff: r=('padd',r,c16(c))
    return r
def bfread(e):
    """(byte >> pos) & mask with the high half never set: a bit-field read"""
    if e[0]=='b' and e[1]=='&' and e[3][0]=='c':
        m=e[3][1];w=m.bit_length();x=e[2];pos=0
        if m!=(1<<w)-1: return None
        if x[0]=='b' and x[1]=='u>>' and x[3][0]=='c': pos=x[3][1];x=x[2]
        if x[0]=='bf' and x[4]=='u' and pos==0 and w<=x[3]: return ('bf',x[1],x[2],w,'u')
        if x[0]=='ab' and x[2] is None and x[1] and x[1][0]=='m' and pos+w<=8: return ('bf',x[1],pos,w,'u')
        if x[0]=='m' and x[2]==2 and pos<8 and pos+w>8 and pos+w<16: return ('bf',x,pos,w,'u')
    if e[0]=='b' and e[1]=='>>' and e[3][0]=='c' and e[2][0]=='b' and e[2][1]=='<<' and e[2][3][0]=='c':
        x=e[2][2];w=16-e[3][1];pos=e[3][1]-e[2][3][1]
        if x[0]=='ab' and x[2] is None and x[1] and x[1][0]=='m' and pos>=0 and pos+w<=8: return ('bf',x[1],pos,w,'s')
    if e[0]=='b' and e[1]=='u>>' and e[3][0]=='c':
        x=e[2];pos=e[3][1]
        if x[0]=='ab' and x[2] is None and x[1] and x[1][0]=='m' and pos<8: return ('bf',x[1],pos,8-pos,'u')
    return None
def lo8(e):
    if e[0]=='c': return ('c8',e[1]&255)
    if e[0] in('zx','sx'): return e[1]
    if e[0]=='ab': return e[1]
    if e[0]=='m' and e[2]==2: return ('m',e[1],1,e[3])
    if e[0]=='pr': return ('pr',e[1][0]+'l')
    return ('lo8',e)
def hi8(e):
    if e[0]=='c': return ('c8',e[1]>>8)
    if e[0]=='zx': return ('c8',0)
    if e[0]=='ab': return e[2]
    if e[0]=='pr': return ('pr',e[1][0]+'h')
    return ('hi8',e)
def walk(e):
    if e: yield e
    for x in e:
        if isinstance(x,tuple): yield from walk(x)
def subst(e,a,b):
    if e==a: return b
    r=tuple(subst(x,a,b) if isinstance(x,tuple) else x for x in e)
    return e if all(x is y for x,y in zip(r,e)) else r
def cnot(c):
    if c[0]=='cmp': return ('cmp',NEG[c[1]])+tuple(c[2:])
    if c[0]=='and': return ('or',cnot(c[1]),cnot(c[2]))
    if c[0]=='or': return ('and',cnot(c[1]),cnot(c[2]))
    if c[0]=='not': return c[1]
    return ('not',c)
def bits(e):
    if e[0] in('c8','lo8','hi8','b8','u8','m8'): return 1
    if e[0]=='m': return e[2]
    if e[0]=='pr': return 1 if e[1][1] in 'hl' else 2
    if e[0]=='v': return 1 if e[1][1][1]=='l' else 2
    if e[0]=='asg': return bits(e[1])
    if e[0]=='comma': return bits(e[2])
    if e[0]=='tern': return bits(e[2])
    if e[0] in('post','postop'): return bits(e[2])
    if e[0] in('c32','ag','agx','al','alx','af','sx32','zx32','padd','psub','pdiff','b32','u32','c32v','v32'): return 4
    return 2
# ---------------------------------------------------------------- function model
class Block:
    def __init__(s,a): s.a=a;s.ins=[];s.succ=[];s.pred=[];s.term=None;s.st=[];s.dead=False;s.inst=None;s.out=None
class Alias:
    """an instruction at a second address"""
    def __init__(s,i,a): s.i=i;s.address=a;s.real=getattr(i,'real',None) if a is None else i.real if isinstance(i,Alias) else i.address
    def __getattr__(s,n): return getattr(s.i,n)
class Nop:
    mnemonic='nop';op_str='';operands=[];size=0
    def __init__(s,a): s.address=s.real=a
class IoDelay(Nop):
    """jmp $+2 between two port accesses"""
    mnemonic='iodelay';size=2
class StkChk(Nop):
    """cmp [__brklvl],sp / ja $+7 / call N_OVERFLOW@ written by the compiler under -N"""
    mnemonic='stkchk';size=11
class Func:
    """img: bytes; ctx: gives relocation/seg/call resolution
       ctx.reloc(addr)->True if a segment word at addr is relocated; ctx.target(kind,insn)->name"""
    def __init__(s,data,start,end,ctx,opts=None):
        s.d=data;s.start=start;s.end=end;s.ctx=ctx;s.o=dict(embedmem=True);s.o.update(opts or {})
        s.vars={};s.calls={};s.warn=[];s.points={}
        s.noopt=ctx.r.sec==0 and 0x24160<=start<0x25e10       # compiled without -O: jumps to jumps stay
        s.load()
        if s.noopt:
            b=bytearray(s.d);ch=False
            for a,i in s.ins.items():
                m=i.mnemonic
                if m[0]!='j' or a in s.sw or i.operands[0].type!=X86_OP_IMM: continue
                t=i.operands[0].imm;t0=t;n=0
                while t in s.ins and s.ins[t].mnemonic=='jmp' and t not in s.sw and n<9: t=s.ins[t].operands[0].imm;n+=1
                if t==t0: continue
                z=t-a-i.size
                if i.size==2 and -128<=z<128: b[a+1]=z&255;ch=True
                elif i.size==3: struct.pack_into('<H',b,a+1,z&0xffff);ch=True
            if ch: s.d=bytes(b);s.load()
        s.webs()
        if s.unjoin(): s.points=dict(s.keep);s.webs()
    def pt(s,key,default=False):
        """a place where two source forms are possible; the search in climb.py toggles them"""
        s.points[key]=1;return default^(key in s.o.get('x',()))
    # -- decode & blocks
    def load(s):
        d=s.d;ins={};todo=[s.start];lead={s.start};s.sw={};s.sp={}
        while todo:
            a=todo.pop()
            while a not in ins:
                if not s.start<=a<s.end: raise Unsup('leaves function %x'%a)
                i=next(CS.disasm(d[a:a+15],a,1),None)
                if i is None: raise Unsup('undecodable %x'%a)
                if d[a:a+2]==b'\xeb\0' and not s.noopt: ins[a]=IoDelay(a);a+=2;continue
                if d[a:a+2]==b'\x39\x26' and d[a+4:a+7]==b'\x77\x05\x9a': ins[a]=StkChk(a);a+=11;continue
                ins[a]=i;n=a+i.size;m=i.mnemonic
                if m in('ret','retf','iret','iretd'): break
                if m=='jmp':
                    o=i.operands[0]
                    if o.type==X86_OP_IMM: todo.append(o.imm);lead.add(o.imm);break
                    T=o.mem.disp&0xffff if o.type==X86_OP_MEM else None
                    if T is None or o.mem.base!=X86_REG_BX: raise Unsup('indirect jmp')
                    s.table(i,T,ins,todo,lead);break
                if m in('ljmp',): raise Unsup('ljmp')
                if m in JCC or m in('jcxz','loop','jo','jno','jp','jnp','loope','loopne'):
                    t=i.operands[0].imm;todo.append(t);lead.add(t);lead.add(n)
                a=n
        for a,(tb,ci,df,lo) in s.sp.items():
            for x in [x for x in ins if a<x<=lo]: del ins[x]
            lead-={x for x in lead if a<x<=lo};s.sw[a]=tb
        s.deadj={};E={a+i.size for a,i in ins.items()}
        for e in sorted(E):
            if e in ins or e>=s.end: continue
            L=[];a=e
            while a<s.end and a not in ins and d[a] in(0xeb,0xe9):
                i=next(CS.disasm(d[a:a+15],a,1),None)
                if i is None or i.mnemonic!='jmp': break
                L.append(i.operands[0].imm);a+=i.size
            if L and a in ins: s.deadj[a]=L
        s.ins=ins;B={};cur=None
        for a in sorted(ins):
            if a in lead or cur is None or cur.ins and cur.ins[-1].address+cur.ins[-1].size!=a:
                cur=Block(a);B[a]=cur
            i=ins[a];cur.ins.append(i);n=a+i.size;m=i.mnemonic
            if a in s.sp: cur.succ=list(dict.fromkeys(s.sp[a][0][1]+[s.sp[a][2]]));cur=None
            elif m[0]=='j' or m in('ret','retf','iret','loop','loope','loopne'):
                if a in s.sw: cur.succ=list(dict.fromkeys(s.sw[a][1]))
                elif m=='jmp': cur.succ=[i.operands[0].imm]
                elif m[0]=='r' or m[0]=='i': cur.succ=[]
                else: cur.succ=[i.operands[0].imm,n]
                cur=None
            elif n in lead: cur.succ=[n];cur=None
        for b in B.values():
            for t in b.succ: B[t].pred.append(b.a)
        s.B=B;s.order=sorted(B);s.cloned=set()
    def deadtest(s,b,k):
        """a comparison nobody looks at: what is left of an if with an empty body"""
        i=b.ins[k];r=None
        if i.mnemonic=='or':
            o=i.operands
            if o[0].type!=X86_OP_REG or o[0].reg not in R16 or o[1].type==X86_OP_IMM: return False
            r=R16[o[0].reg]
        for j in b.ins[k+1:]:
            m=j.mnemonic
            if r is not None:
                u,d=s.sites[j.address]
                if r in u: return False
                if r in d: r=None
            if m in JCC or m[0]=='j' and m not in('jmp',) or m in('adc','sbb','rcl','rcr','pushf','loope','loopne') or m[:3]=='set': return False
            if m in('call','lcall','int','ret','retf','add','sub','and','or','xor','cmp','test','neg','shl','shr','sar','mul','imul'):
                return r is None or m in('ret','retf') and not s.retlive()
        for t in b.succ:
            if r in s.livein.get(t,()): return False
            for j in s.B[t].ins[:1]:
                if j.mnemonic in JCC: return False
        return True
    def retlive(s): return False
    def isback(s,p,a):
        if 'fin' not in s.__dict__:
            s.fin={};seen={s.start};st=[(s.start,iter(s.B[s.start].succ[::-1]))];n=0
            while st:
                x,it=st[-1]
                for t in it:
                    if t not in seen: seen.add(t);st.append((t,iter(s.B[t].succ[::-1])));break
                else: st.pop();s.fin[x]=n;n+=1
        return s.fin.get(p,0)<=s.fin.get(a,0)
    def reach(s,a):
        c=s.__dict__.setdefault('rc',{})
        if a not in c:
            o=set();t=list(s.B[a].succ)
            while t:
                x=t.pop()
                if x not in o: o.add(x);t+=s.B[x].succ
            c[a]=o
        return c[a]
    def unjoin(s):
        """cross-jumping merged the ends of blocks into a tail that is also reached backwards: give every predecessor its copy"""
        n=0x200000;did=False
        dep={s.start:0};td=[s.start]
        while td:
            a=td.pop();d=dep[a];I=s.B[a].ins
            for q,i in enumerate(I):
                m=i.mnemonic;o=i.operands
                if m in('push','pop') and i.op_str in('bp','si','di') and (a==s.start and q<6 or m=='pop'): continue
                if m=='push': d+=1
                elif m=='pop': d-=1
                elif m=='add' and o[0].type==X86_OP_REG and o[0].reg==X86_REG_SP: d-=o[1].imm//2
                elif m in('call','lcall') and q and I[q-1].op_str=='cs': d-=1
            for t in s.B[a].succ:
                if t not in dep: dep[t]=max(d,0);td.append(t)
        for a in list(s.order):
            b=s.B[a]
            if len(b.pred)<2 or not any(s.isback(p,a) for p in b.pred) or a in b.pred or a==s.start or any(len(s.B[p].succ)!=1 or s.B[p].ins[-1].address in s.sw or s.B[p].ins[-1].address in s.sp for p in b.pred): continue
            L=[];live=set().union(*[s.livein[t] for t in b.succ]) if b.succ else set()
            for i in b.ins[::-1]:
                L.append(set(live));u,df=s.sites[i.address];live=(live-set(df))|set(u)
            L=L[::-1]
            bad={r for r,ds in s.reachin[a].items() if r in live and len(ds)>1 and not s.isvar.get(s.web[next(iter(ds))])}
            pend=dep.get(a,0)>0
            if 'ax' not in bad and 'es' not in bad and not pend:
                i=b.ins[0]
                if not('dx' in s.reachin[a] and 'dx' in live and len(s.reachin[a]['dx'])>1 and i.mnemonic=='mov' and i.op_str.endswith(', dx')): continue
                bad.add('dx')
            if 'ax' in bad: bad|={r for r in('dx','bx','cx') if r in live and len(s.reachin[a].get(r,()))>1 and all(any(r in s.sites[i.address][1] for i in s.B[p].ins[-6:]) for p in b.pred)}
            if not all(any(r in s.sites[i.address][1] for i in s.B[p].ins) for p in b.pred for r in bad): continue
            d=low=0;c=set();k=None;lk=0;ds=[]
            for q,i in enumerate(b.ins[:-1] if b.ins[-1].mnemonic[0]=='j' else b.ins):
                m=i.mnemonic;o=i.operands
                if i.address in s.sp or m in('ret','retf') or m=='pop' and i.op_str in('si','di','bp'): break
                if m=='push': d+=1
                elif m=='pop': d-=1
                elif m=='add' and o[0].type==X86_OP_REG and o[0].reg==X86_REG_SP: d-=o[1].imm//2
                elif m in('call','lcall') and q and b.ins[q-1].op_str=='cs': d-=1
                low=min(low,d);c|=set(s.sites[i.address][1]);ds.append((d,low,m=='mov' and o[0].type==X86_OP_MEM))
                if pend and low<0 and d==low and not(q+1<len(b.ins) and (b.ins[q+1].op_str=='cx' and b.ins[q+1].mnemonic=='pop' or b.ins[q+1].op_str.startswith('sp, '))): break
            fl=ds[-1][1] if ds else 0;c=set()
            for q,(d,l,st) in enumerate(ds):
                c|=set(s.sites[b.ins[q].address][1])
                nx=b.ins[q+1] if q+1<len(b.ins) else None
                if nx is not None and nx.mnemonic in JCC: continue
                if (l==fl and d==l or not pend and fl==0) and (not pend or l<0 or fl==0) and (st and not(nx is not None and nx.mnemonic=='mov' and nx.operands[0].type==X86_OP_MEM and nx.operands[1].type==X86_OP_REG and R16.get(nx.operands[1].reg) in bad) and all(any(b.ins[z].op_str.endswith(', '+r) for z in range(q+1)) for r in bad&L[q]) or not(bad-c)&L[q]): k=q+1;break
            if k is None and pend and ds and len(ds)>=len(b.ins)-1: k=len(ds)
            if k==len(b.ins): q=Nop(n);n+=16;b.ins=b.ins+[q];s.ins[q.address]=q;s.sites[q.address]=([],[])
            if not k or not s.pt0('uj%x'%a,True): continue
            mv=b.ins[:k];b.ins=b.ins[k:];did=True
            for p in b.pred:
                P=s.B[p];at=len(P.ins)-(P.ins[-1].mnemonic=='jmp');z=[]
                for i in mv: q=Alias(i,n);n+=i.size;s.ins[q.address]=q;z.append(q)
                n+=16;P.ins[at:at]=z;s.cloned|={(p,r) for r in bad}
        return did
    def after(s,a):
        for _ in range(5):
            b=s.B.get(a)
            if b is None: return
            for i in b.ins:
                if i.mnemonic!='nop' and i.mnemonic!='jmp': yield i
            if len(b.succ)!=1: return
            a=b.succ[0]
    def pt0(s,key,default):
        s.keep=getattr(s,'keep',{});s.keep[key]=1;return s.pt(key,default)
    def table(s,i,T,ins,todo,lead):
        lo=i.address;d=s.d;prev=[ins[x] for x in sorted(ins) if x<lo][-16:]
        K=cx=None
        for p in prev[::-1]:
            if p.mnemonic=='mov' and p.op_str.startswith('bx, ') and p.operands[1].type==X86_OP_IMM and K is None: K=p.operands[1].imm
            if p.mnemonic=='mov' and p.op_str.startswith('cx, ') and p.operands[1].type==X86_OP_IMM and cx is None and K is not None: cx=p
        sparse=prev[-1].mnemonic!='shl'
        wide=sparse and cx is not None and cx.operands[1].imm*4==T and prev[-2].mnemonic=='loop'
        if sparse and not wide and (cx is None or cx.operands[1].imm*2!=T): raise Unsup('switch form')
        for base in s.ctx.codebases(s.start):
            if lo<base+(K if sparse else T)<=s.end: break
        else: raise Unsup('table base')
        s.base=base
        w=lambda a:int.from_bytes(d[a:a+2],'little')
        if not sparse:
            t=base+T
            c=[p for p in prev[-5:] if p.mnemonic=='cmp']
            if not c: raise Unsup('switch form')
            n=c[-1].operands[1].imm+1
            tg=[base+w(t+2*k) for k in range(n)]
            s.sw[lo]=('dense',tg,list(range(n)),t,t+2*n)
        else:
            n=cx.operands[1].imm;K0=base+K
            vals=[w(K0+2*k) for k in range(n)];q=1+wide;tg=[base+w(K0+2*q*n+2*k) for k in range(n)]
            if wide: vals=[('L',v|w(K0+2*n+2*k)<<16) for k,v in enumerate(vals)]
            cmpi=[p for p in prev if p.mnemonic=='cmp' and p.address>cx.address][0]
            j=[p for p in prev if p.mnemonic=='jmp' and p.address>cx.address][-1]
            s.sp[cx.address]=(('sparse',tg,vals,K0,K0+(2+2*q)*n),cmpi,j.operands[0].imm,lo)
        for x in tg: todo.append(x);lead.add(x)
    # -- register webs
    def drv(s,i):
        """far call through a global that a register protocol goes with"""
        return i.mnemonic=='lcall' and len(i.operands)==1 and i.operands[0].type==X86_OP_MEM and i.operands[0].mem.base==0 and i.operands[0].mem.disp&0xffff in DRIVER
    def rw(s,i):
        """(uses,defs) of 16-bit registers, idioms understood"""
        m=i.mnemonic;U=[];D=[]
        def use(o):
            if o.type==X86_OP_REG:
                r=R16.get(o.reg) or R8.get(o.reg,(None,))[0]
                if r: U.append(r)
            elif o.type==X86_OP_MEM: mem(o)
        def mem(o):
            for r in(o.mem.base,o.mem.index):
                if r in R16: U.append(R16[r])
            if o.mem.segment==X86_REG_ES: U.append('es')
        def dfn(o,rmw):
            if o.type==X86_OP_REG:
                if o.reg in R8:
                    r=R8[o.reg][0]
                    if rmw or not(m=='mov' and R8[o.reg][1]==0): U.append(r)
                    D.append(r)
                else:
                    r=R16.get(o.reg)
                    if r is None: raise Unsup('reg '+i.op_str)
                    if rmw: U.append(r)
                    D.append(r)
            else: mem(o)
        op=i.operands
        if m in('mov','lea'):
            use(op[1]) if m=='mov' else mem(op[1]);dfn(op[0],False)
        elif m in('les','lds'): mem(op[1]);dfn(op[0],False);D.append('es' if m=='les' else 'ds')
        elif m=='push': use(op[0])
        elif m=='pop': dfn(op[0],False)
        elif m in('call','lcall'):
            nm=s.ctx.callname(i);h=HELP.get(nm)
            if h: U+=h[1];D+=h[2]
            elif nm in FAST: U+=['ax','dx'][:len(FAST[nm])];D+=['ax','dx','bx','cx','es']
            elif s.drv(i):
                U+=['ax','bx','cx','dx'];D+=['ax','dx','bx','cx','es']
                if any(z.address<i.address and i.address-z.address<24 and z.mnemonic=='mov' and z.op_str.startswith('si, ') for z in s.ins.values()): U.append('si')
            else: D+=['ax','dx','bx','cx','es']
        elif m in('xor','sub') and op[0].type==X86_OP_REG and op[1].type==X86_OP_REG and op[0].reg==op[1].reg: dfn(op[0],False)
        elif m in('add','sub','adc','sbb','and','or','xor','shl','sal','shr','sar','rcl','rcr','rol','ror'):
            if m=='or' and op[0].type==X86_OP_REG and op[1].type==X86_OP_REG and op[0].reg==op[1].reg: use(op[0])
            else: use(op[1]);dfn(op[0],True)
        elif m in('inc','dec','neg','not'): dfn(op[0],True)
        elif m in('cmp','test'): use(op[0]);use(op[1])
        elif m in('cbw','cwde'): U.append('ax');D.append('ax')
        elif m in('cwd','cdq'): U.append('ax');D.append('dx')
        elif m in('mul','imul','div','idiv'):
            if len(op)!=1: raise Unsup(m)
            use(op[0]);U.append('ax')
            if op[0].size==2:
                D+=['ax','dx']
                if 'div' in m: U.append('dx')
            else: D.append('ax')
        elif m in JCC or m in('jmp','ret','retf','nop','cli','sti','iret'):
            for o in op:
                if o.type!=X86_OP_IMM: use(o)
        elif m in('loop',): U.append('cx');D.append('cx')
        elif m=='int':
            U+=['ax','bx','cx','dx'];D+=['ax','bx','cx','dx','es']
            q=s.ins.get(i.address-1);a=i.address;n=0
            for r in('si','di'):
                if any(z.address<i.address and i.address-z.address<24 and z.mnemonic in('mov','lea') and z.op_str.startswith(r+', ') for z in s.ins.values()): U.append(r)
        elif m=='in': U.append('dx') if op[1].type==X86_OP_REG else 0;D.append('ax')
        elif m=='out': U+=['ax']+(['dx'] if op[0].type==X86_OP_REG else [])
        elif m in('pushf','popf','iodelay','stkchk'): pass
        else: raise Unsup(m)
        return U,[x for x in D if x not in('sp','bp')]
    def webs(s):
        par={}
        def find(x):
            while par[x]!=x: par[x]=par[par[x]];x=par[x]
            return x
        s.sites={};defs={}
        for a in s.order:
            for i in s.B[a].ins:
                u,df=s.rw(i);s.sites[i.address]=(u,df)
                for r in df: par[(i.address,r)]=(i.address,r)
        inn={a:{} for a in s.order};ch=True
        def flow(a,st,cb=None):
            st=dict(st)
            for i in s.B[a].ins:
                u,df=s.sites[i.address]
                if cb: cb(i,u,df,st)
                for r in df: st[r]=frozenset([(i.address,r)])
            return st
        while ch:
            ch=False
            for a in s.order:
                o=flow(a,inn[a])
                for t in s.B[a].succ:
                    I=inn[t]
                    for r,v in o.items():
                        n=I.get(r,frozenset())|v
                        if n!=I.get(r): I[r]=n;ch=True
        blk={i.address:a for a in s.order for i in s.B[a].ins}
        uses={}
        def cb(i,u,df,st):
            for r in u:
                v=st.get(r)
                if not v: continue
                v=list(v)
                for x in v[1:]: par[find(x)]=find(v[0])
                uses.setdefault(v[0],[]).append((i.address,len(v)))
                if r in df and i.mnemonic not in('call','lcall','loop','int') and not(i.mnemonic in('mul','imul','div','idiv')): par[find((i.address,r))]=find(v[0])
        for a in s.order: flow(a,inn[a],cb)
        W={}
        for x in par: W.setdefault(find(x),dict(defs=[],uses=[],reg=x[1]))['defs'].append(x[0])
        for x,us in uses.items(): W[find(x)]['uses']+=us
        s.livein={a:set() for a in s.order};ch=True
        while ch:
            ch=False
            for a in s.order[::-1]:
                L=set().union(*[s.livein[t] for t in s.B[a].succ]) if s.B[a].succ else set()
                for i in s.B[a].ins[::-1]:
                    u,df=s.sites[i.address];L=(L-set(df))|set(u)
                if L!=s.livein[a]: s.livein[a]=L;ch=True
        s.web={x:find(x) for x in par};s.W=W;s.blk=blk;s.reachin=inn
        s.isvar={};s.bweb={}
        for k,w in W.items():
            r=w['reg'];bl={blk[x] for x in w['defs']};ub={blk[x] for x,_ in w['uses']}
            cross=bool(ub-bl) or len(bl)>1
            di=[s.ins[x] for x in w['defs']]
            v=False
            if r in('si','di'):
                v=cross or len(w['uses'])>=2
                if any(q.mnemonic=='les' for q in di): v=False
                if not cross and v and all(s.addruse(x,r) for x,_ in w['uses'] if x not in w['defs']): v=False
                if v and any(q.mnemonic=='mov' and q.operands[1].type==X86_OP_REG and q.operands[1].reg==X86_REG_BX for q in di) and not cross: v=False
            elif r in('cx','dx'):
                if cross:
                    v=True
                    if all(q.mnemonic=='mov' and q.op_str.startswith('cl, ') for q in di): v=False
                    if any(q.mnemonic in('call','lcall','les','cwd','cdq','imul','mul','idiv','div','int') for q in di): v=False
                    if r=='dx' and s.pairuse(w): v=False
                    if any(q.mnemonic=='pop' or (z:=s.ins.get(q.address+q.size)) is not None and z.mnemonic in('cdq','cwd') and q.op_str==r+', ax' for q in di): v=False
            elif r=='bx':
                v=cross and any(n>1 for _,n in w['uses']) and not any(q.mnemonic in('les','call','lcall') for q in di)
                if cross and len(di)==1 and di[0].mnemonic=='mov' and di[0].op_str in('bx, ax','bx, dx') and not all(s.addruse(x,r) for x,_ in w['uses']): v=True
            if not v and r in('si','di') and any(q.op_str in('si, ax','di, ax') and q.mnemonic=='mov' for q in di) and not all(s.addruse(x,r) for x,_ in w['uses']): v=True
            if not v and r in('si','di') and w['uses'] and not any(q.mnemonic=='les' for q in di) and any(not s.addruse(x,r) and x not in w['defs'] and s.callbetween(w['defs'],x) for x,_ in w['uses']): v=True
            if r in('si','di') and not w['uses'] and all(q.mnemonic=='mov' for q in di): v=True
            if not v and r in('cx','dx','si','di') and w['uses'] and di[0].mnemonic=='mov' and di[0].op_str==r+', ax' and all(q.mnemonic in('or','and','add','sub','xor','inc','dec','neg','not') for q in di[1:]):
                a=w['defs'][0];z=s.callret(a)
                if z: v=True
            if v and r in('si','di') and not cross and len(di)==1 and di[0].mnemonic=='mov' and di[0].operands[1].type==X86_OP_MEM and len(w['uses'])==1 and s.addruse(w['uses'][0][0],r):
                if any(q.mnemonic=='inc' and q.op_str.split(' ptr ')[-1]==di[0].op_str.split(' ptr ')[-1] and di[0].address<q.address<w['uses'][0][0] for q in s.B[blk[w['defs'][0]]].ins): v=False
            if r!='ax' and all((blk[x],r) in s.cloned for x in w['defs']): v=False
            if r in('cx','dx','bx') and di and all(q.mnemonic=='mov' and q.op_str==r+', ds' for q in di): v=False
            if r!='ax' and r!='es' and s.pt('w%s_%x'%(r,min(w['defs']))): v=not v
            s.isvar[k]=v
            q=[s.ins[x] for x in w['defs']]
            by=[p.operands and p.operands[0].type==X86_OP_REG and p.operands[0].size==1 for p in q]
            s.bweb[k]=all(by)
            if v and any(by) and not all(by): s.mixed=True
        s.cands=['%s_%x'%(W[k]['reg'],min(W[k]['defs'])) for k in W if W[k]['reg'] in('si','di','cx','dx','bx') and W[k]['uses']]
    def callbetween(s,ds,x):
        for d in ds:
            if s.blk.get(d)==s.blk.get(x) and d<x and any(d<i.address<x and i.mnemonic in('call','lcall') for i in s.B[s.blk[d]].ins): return True
        return False
    def dxlive(s,i):
        w=s.web.get((i.address,'dx'));return bool(w is not None and s.W[w]['uses'])
    def callret(s,a):
        """is ax at instruction a the result of a call?"""
        b=s.B[s.blk[a]];last=None
        for i in b.ins:
            if i.address==a: break
            if 'ax' in s.sites[i.address][1]: last=i
        return last is not None and last.mnemonic in('call','lcall') and s.ctx.callname(last) not in HELP
    def addruse(s,x,r):
        i=s.ins[x]
        for o in i.operands:
            if o.type==X86_OP_MEM and r in(R16.get(o.mem.base),R16.get(o.mem.index)): return True
        return i.mnemonic=='mov' and i.op_str in('bx, '+r,)
    def pairuse(s,w):
        # dx as the high or low half of a long: neighbours touch ax in the same way
        for x in w['defs']:
            i=s.ins[x]
            if i.mnemonic=='mov' and i.operands[1].type==X86_OP_MEM:
                for y in(i.address+i.size,):
                    j=s.ins.get(y)
                    if j is not None and j.mnemonic=='mov' and j.op_str.startswith('ax, ') and j.operands[1].type==X86_OP_MEM and abs(j.operands[1].mem.disp-i.operands[1].mem.disp)==2: return True
                    for z in s.ins:
                        q=s.ins[z]
                        if z+q.size==x and q.mnemonic=='mov' and q.op_str.startswith('ax, ') and q.operands[1].type==X86_OP_MEM and abs(q.operands[1].mem.disp-i.operands[1].mem.disp)==2: return True
        return False
# ---------------------------------------------------------------- symbolic execution
FAST={}
DRIVER={0x4646}                         # XMS driver entry
class Exec:
    inargs=False;sw=None
    def __init__(s,f): s.f=f;s.uid=0;s.o=f.o;s.ptypes={};s.stacklen=0;s.dep=[]
    def ver(s,k): return s.V.get(k,0)
    def load(s,a,n):
        return ('m',a,n,s.ver(strip(a)))
    def deref(s,p,c):
        k=p[0]
        while p[0]=='padd' and p[2][0]=='c' and p[1][0] in('ag','al','agx','alx'): c+=p[2][1];p=p[1];k=p[0]
        if k=='ag': return ('g',(p[1]+c)&0xffff)
        if k=='al': return ('l',(p[1]+c)&0xffff)
        if k=='agx': return ('gx',(p[1]+c)&0xffff,p[2])
        if k=='alx': return ('lx',(p[1]+c)&0xffff,p[2])
        return ('f',p,c&0xffff)
    def addr(s,o):
        m=o.mem;disp=m.disp&0xffff;seg=m.segment
        b=[R16[r] for r in(m.base,m.index) if r in R16]
        if 'bp' in b:
            b.remove('bp')
            if seg not in(0,X86_REG_SS): raise Unsup('bp seg')
            if not b: return ('l',disp)
            e=s.reg(b[0]);t,c=split_const(e)
            return ('l',(disp+c)&0xffff) if t is None else ('lx',(disp+c)&0xffff,t)
        if seg==X86_REG_CS: raise Unsup('cs: operand')
        e=c16(0)
        for r in b: e=add16(e,s.reg(r))
        if seg==X86_REG_ES:
            es=s.reg('es')
            p=s.mrg(es,e)
            if p is None:
                p=('mk',es,e)
            if len(b)==2 and p[0]=='padd' and len(p)==3 and disp: p=p+(2,)
            return s.deref(p,disp)
        if seg==X86_REG_SS:
            p=merge(('ss',),e)
            if p is None: raise Unsup('ss: operand')
            return s.deref(p,disp)
        t,c=split_const(e)
        if t is None: return ('g',(disp+c)&0xffff)
        if t[0]=='la': raise Unsup('ds:[lea]')
        return ('gx',(disp+c)&0xffff,t)
    def uidx(s,o,e):
        if o.type==X86_OP_REG and o.reg==X86_REG_AX and e[0]=='b' and e[1]=='+' and e[3][0]=='c' and e[2][0] in('v','m') and s.f.pt('ui%x'%s.cur,True): return ('uc',e)
        return e
    def fresh(s,a):
        """p[i++] : the address was formed before the increment"""
        if s.st and s.st[-1][0] in('inc','dec','op=') and len(a)>2 and isinstance(a[2],tuple) or a[0]=='f':
            for n in walk(a):
                if n and n[0] in('v','m') and n[-1]!=s.ver(strip(n) if n[0]=='v' else strip(n[1])): return s.cons(a)
        return a
    def reg(s,r):
        v=s.R.get(r)
        if v is None: raise Unsup('undefined '+r)
        if v[0]=='phi': raise Unsup('phi '+r)
        s.used.add(r)
        return v
    def rd(s,o):
        if o.type==X86_OP_IMM:
            if o.size==1: return ('c8',o.imm&255)
            if s.f.ctx.reloc(s.f.ins[s.cur].real if s.cur>=0x200000 else s.cur): return ('seg',o.imm&0xffff) if o.imm&0xffff!=s.f.ctx.dgroup else ('ds',)
            return c16(o.imm)
        if o.type==X86_OP_REG:
            if o.reg in R8:
                r,h=R8[o.reg];return hi8(s.reg(r)) if h else lo8(s.reg(r))
            r=R16[o.reg]
            if r in('ds','ss','cs'): return (r,)
            return s.reg(r)
        a=s.fresh(s.addr(o));return s.load(a,o.size)
    def setr(s,r,e,i):
        q=bfread(e)
        if q: e=q
        """define a register; a web that is a C variable makes a statement"""
        w=s.f.web.get((i.address,r))
        s.used.discard(r)
        if w is not None and s.f.isvar.get(w):
            lv=('v',w,0)
            s.assign(lv,e,r)
            s.R[r]=('v',w,s.ver(('v',w,0)));s.used.add(r)
        else: s.R[r]=e
    def via(s,o,a,zero=False):
        if o.type!=X86_OP_REG or a[0]!='v' or not s.st or o.reg not in R16 or R16[o.reg]==a[1][1]: return a
        q=s.st[-1]
        if q[0] in('=','op=','inc','dec') and q[1][0]=='v' and q[1][1]==a[1]:
            s.st.pop()
            if q[0]=='=': return ('asg',q[1],q[2])
            if q[0]=='op=': return ('asgop',q[1],q[2],q[3]) if not zero or q[2] not in('+','-') else ('asg',q[1],('b',q[2],a,q[3]))
            if a[2]!=s.ver(strip(a)): s.st.append(q);return a
            return ('asg',a,add16(a,c16(1 if q[0]=='inc' else -1)))
        return a
    def bump(s,lv):
        k=strip(lv) if lv[0]=='v' else strip(lv[1]);s.V[k]=s.V.get(k,0)+1
    def emit(s,*st):
        if s.st and s.st[-1][0] in('inc','dec') and len(s.st[-1])>2 and st[0] in('=','op=','expr'):
            # ++x inside an expression that was already half evaluated
            lv=s.st[-1][1];k=strip(lv[1]);n=next((n for x in st[1:] if isinstance(x,tuple) for n in walk(x) if n and n[0]=='m' and len(n)==4 and n[2]==lv[2] and same(n[1],lv[1]) and n[-1]==s.ver(k)),None)
            if n is not None and s.f.pt('pq%x'%s.cur,True):
                q=s.st.pop();v=('pre','++' if q[0]=='inc' else '--',n);st=tuple(subst(x,n,v) if isinstance(x,tuple) else x for x in st)
        s.st.append(list(st));s.dep.append((s.st[-1],len(s.stk)));return s.st[-1]
    def depth(s,st):
        """was this assignment made between the pushes of a call"""
        return any(x is st and n>0 for x,n in s.dep)
    def cons(s,e,final=True):
        """an expression is about to be used: resolve calls already emitted, copies, post-increments"""
        for n in list(walk(e)):
            if n[0] in('v','m'):
                k=strip(n) if n[0]=='v' else strip(n[1])
                if n[-1]!=s.ver(k):
                    if s.st and s.st[-1][0] in('inc','dec'):
                        lv=s.st[-1][1]
                        if (strip(lv) if lv[0]=='v' else strip(lv[1]))==k and n[-1]==s.ver(k)-1:
                            op='++' if s.st[-1][0]=='inc' else '--';s.st.pop();s.V[k]-=1
                            cur=n[:-1]+(s.ver(k),);e=subst(e,n,('post',op,cur));s.V[k]+=1
                            continue
                    if s.st and s.st[-1][0]=='op=' and s.st[-1][2] in '+-' and s.st[-1][3][0] in('c','c32') and n[-1]==s.ver(k)-1:
                        lv=s.st[-1][1]
                        if (strip(lv) if lv[0]=='v' else strip(lv[1]))==k:
                            st=s.st.pop();e=subst(e,n,('post',st[2]*2,n) if st[3][1]==1 else ('postop',st[2],n,st[3]));continue
                    s.f.warn.append('stale %r'%(n,))
        # call results
        for n in list(walk(e)):
            if n[0]=='call':
                hit=None
                for q in range(len(s.st)-1,-1,-1):
                    if any(x is n or x==n for z in s.st[q][1:] if isinstance(z,tuple) for x in walk(z)): hit=q;break
                if hit is None:
                    # emitted in an earlier block
                    if n[3] in s.done: 
                        lv=s.done[n[3]]
                        if lv: e=replcall(e,n,lv)
                        else: s.f.warn.append('call reused')
                    continue
                st=s.st[hit]
                if st[0]=='expr' and st[1]==n:
                    if hit==len(s.st)-1: s.st.pop()
                    else: s.f.warn.append('call order');s.st.pop(hit)
                elif st[0]=='=' and (same(st[2],n) or same(st[2],('c32v',n))):
                    if st[2][0]=='c32v': n=st[2]
                    if n[0]=='c32v' and not any(x==n for x in walk(e)): e=subst(e,n[1],('lo',s.cur_lv(st[1])));continue
                    if hit==len(s.st)-1 and s.f.pt('e%x'%s.cur,st[1][0]=='v' or not s.inargs or s.depth(st)): s.st.pop();e=subst(e,n,('asg',st[1],st[2]))
                    else: e=replcall(e,n[1] if n[0]=='c32v' else n,s.cur_lv(st[1]))
                else: s.f.warn.append('call reused')
        # copies of the last assignments
        for rep in range(4):
            if not(s.st and s.st[-1][0]=='=') or s.st[-1][1][0]=='pr': break
            lv,v=s.st[-1][1:3];vf=v;key='e%x'%s.cur+('_%d'%rep if rep else '')
            while v[0]=='asg': v=v[2]
            if v is not vf and v[0] in('c','c8') and any(x is v for x in walk(e)):
                s.st.pop();e=s.subis(e,v,('asg',lv,vf));continue
            v=vf
            if any(x[0]=='asg' and x[2] is v for x in walk(e)): break
            if v[0] not in('call','c','c8','c32','ag','v','al'):
                hit=[x for x in walk(e) if x is v or (x==v and not rep)]
                if hit and s.f.pt(key,lv[0]=='v' or not s.inargs or s.depth(s.st[-1])):
                    s.st.pop();e=subst(e,v,('asg',lv,v));continue
            elif v[0] in('c','c8') and (len(s.st[-1])>3 or s.depth(s.st[-1])) and any(x is v for x in walk(e)):
                s.st.pop();e=s.subis(e,v,('asg',lv,v));continue
            break
        return s.useeq(e)
    def useeq4(s,e):
        for l4,v,n in s.eq4:
            if s.ver(strip(l4[1]))!=n: continue
            hv,lw=highof(v),lowof(v)
            if e is None or not isinstance(e,tuple): return e
            if e==('hi',v) or hv is not None and e==hv: return ('m',addr_plus(l4[1],2),2,0)
            if e==('lo',v) or lw is not None and e==lw and lw[0] not in('c','v','m'): return ('m',l4[1],2,0)
        return e
    def useeq(s,e):
        """a register that was just stored in a variable stands for the variable"""
        for lv,v in s.eq:
            if e is lv or not any(x is v for x in walk(e)) or any(x[0]=='asg' and x[2] is v for x in walk(e)): continue
            c=s.cur_lv(lv)
            if s.ver(strip(lv) if lv[0]=='v' else strip(lv[1]))==s.eqv.get(id(v),-1): e=s.subis(e,v,c)
        return e
    def subis(s,e,a,b):
        if e is a: return b
        r=tuple(s.subis(x,a,b) if isinstance(x,tuple) else x for x in e)
        return e if all(x is y for x,y in zip(r,e)) else r
    def cur_lv(s,lv):
        k=strip(lv) if lv[0]=='v' else strip(lv[1]);return lv[:-1]+(s.ver(k),)
    def assign(s,lv,e,fromreg=None):
        # second half of a 32-bit store?
        if lv[0]=='m' and lv[2]==2 and s.st and s.st[-1][0]=='=' and s.st[-1][1][0]=='m' and s.st[-1][1][2]==2:
            p=s.st[-1];a=addr_plus(lv[1],2)
            if a is not None and strip(a)==strip(p[1][1]) and next((n for x,n in s.dep if x is p),len(s.stk))==len(s.stk):
                m=merge(p[2],e)
                if m is not None and m[0]=='c32' and fromreg and p[2] is e: m=None
                if m is not None and fromreg and s.rcopy and s.prevreg==s.rcopy and p[2][0]=='m' and e[0]=='m': m=None
                if m is not None:
                    if s.f.pt('eh%x'%s.cur,True): s.eq=[q for q in s.eq if not same(q[0],p[1])]
                    s.st.pop();s.m32.append((strip(lv[1]),strip2(m)));m0=m;m=s.cons(m);l4=('m',lv[1],4,0);s.bump(l4)
                    st=s.emit('=',l4,m)
                    if lv[1][0]=='l' and m0[0] in('b32','sx32','zx32','u32','padd','psub','pdiff') and s.f.pt('eq%x'%s.cur,True): s.eq4.append((l4,m0,s.ver(strip(l4[1]))))
                    if fromreg: st.append(1)
                    return
        if lv[0]=='m' and lv[2]==2 and e[0] in('hi','sgn') and e[0]=='hi' and any(x[0]=='call' for x in walk(e)): 
            s.bump(lv);s.emit('=',lv,e);return     # wait for the low half
        if lv[0]=='v' and e[0]=='v' and e[1]==lv[1]: return
        # i = i + n
        e0=e
        if fromreg and s.eq and s.eq[-1][1] is e and s.st and s.st[-1][0]=='=' and same(s.st[-1][1],s.eq[-1][0]) and s.f.pt('ch%x'%s.cur,True):
            q=s.st.pop();e=('asg',q[1],q[2])
        else: e=s.cons(e)
        if e[0]=='b' and same(e[2],lv) and lv[0]=='v' and not(e[1].lstrip('u') in '/%' and s.opdiv is None): s.bump(lv);s.emit('op=',lv,e[1],e[3]);return
        s.bump(lv);st=s.emit('=',lv,e)
        if fromreg: st.append(1)
        if fromreg and bits(lv)==2 and (lv[0]=='v' or lv[1][0]=='l') and e0[0] not in('c','c8','ag','la','call','v','ds','seg','ss','lo','hi','sgn') and s.f.pt('eq%x'%s.cur,True): s.eq.append((lv,e0));s.eqv[id(e0)]=s.ver(strip(lv) if lv[0]=='v' else strip(lv[1]))
    def store(s,o,e,i,fromreg=None):
        if o.type==X86_OP_REG:
            if o.reg in R8:
                r,h=R8[o.reg];old=s.R.get(r);s.half[r[0]+'lh'[h]]=e
                if old is None or old[0]=='phi': old=('ab',None,None)
                if h: 
                    l=lo8(old) if old!=('ab',None,None) else None
                    v=('zx',l) if e==('c8',0) and l is not None else ('ab',l,e)
                    if l is not None and l[0]=='c8' and e[0]=='c8': v=c16(e[1]<<8|l[1])
                else: v=('ab',e,old[2] if old[0]=='ab' and old[1] is None else None)
                s.used.discard(r)
                w=s.f.web.get((i.address,r))
                if w is not None and s.f.isvar.get(w):
                    if h or not s.f.bweb[w]: raise Unsup('byte var')
                    lv=('v',(w[0],r[0]+'l'),0);s.assign(lv,e,r);s.R[r]=('ab',('v',lv[1],s.ver(lv)),None);s.used.add(r);return
                s.R[r]=v
                return
            s.setr(R16[o.reg],e,i)
        else:
            a=s.fresh(s.addr(o));s.assign(('m',a,o.size,0),e,fromreg)
            if s.rcopy and o.size==2 and a[0] in 'lg': s.copy[s.rcopy]=(('m',a,2,0),s.R.get(s.rcopy),s.ver(strip(a)))
    def opassign(s,o,op,e,i):
        """lv op= e for memory or a register variable; True if handled"""
        if o.type==X86_OP_MEM:
            lv=('m',s.addr(o),o.size,0)
            if op in('adc','sbb'):
                p=s.st[-1] if s.st else None
                if p and p[0] in('op=',) and p[1][0]=='m' and same(addr_plus(p[1][1],2) or (),lv[1]):
                    m=merge(e,p[3])
                    if m is None: raise Unsup('adc pair')
                    s.st.pop();l4=('m',p[1][1],4,0);s.emit('op=',l4,p[2],s.cons(m));s.bump(l4);return True
                raise Unsup('adc mem')
            lv=s.cur_lv(lv);e=s.cons(e);s.bump(lv);s.emit('op=',lv,op,e);return True
        if o.reg in R8:
            r,h=R8[o.reg];w=s.f.web.get((i.address,r))
            if w is None or not s.f.isvar.get(w): return False
            if h or not s.f.bweb[w]: raise Unsup('byte var')
            lv=('v',(w[0],r[0]+'l'),0);e=s.cons(e);s.bump(lv);s.emit('op=',lv,op,e);s.R[r]=('ab',('v',lv[1],s.ver(lv)),None);return True
        w=s.f.web.get((i.address,R16[o.reg]))
        if w is not None and s.f.isvar.get(w):
            lv=('v',w,0);e=s.cons(e);r=R16[o.reg]
            old=s.reg(r)
            if old[0]!='v' or old[1]!=w: s.setr(r,('b',op,old,e),i);return True
            s.bump(lv);s.emit('op=',lv,op,e);s.R[r]=('v',w,s.ver(lv));return True
        return False
    def pseudo(s,ins,k,i):
        """registers set for an interrupt or a driver entry and not used by anything else become _AX = ..."""
        f=s.f
        P={}
        for n_,q in enumerate(ins[:k-1]):
            if q.mnemonic in('call','lcall','int'): P={};continue
            u,d=f.sites[q.address];o0=q.operands[0] if q.operands else None
            for r in u:
                if r not in d: P.pop(r,None)
            for r in d:
                if o0 is not None and o0.type==X86_OP_REG and o0.reg in R8 and R8[o0.reg][0]==r:
                    pt='h' if R8[o0.reg][1] else 'l';P[r]=[z for z in P.get(r,[]) if z[0]!=pt]+[(pt,n_)]
                else: P[r]=[('x',n_)]
        L=[]
        for r,z in P.items():
            if r=='es' or f.isvar.get(f.web.get((i.address,r))) and r not in('si','di'): continue
            if len(z)==2 and z[0][0]=='l' and z[1][0]=='h' and z[1][1]==z[0][1]+1 and s.R[r][0]=='zx': z=[('x',z[1][1])]
            if r in('si','di') and s.R[r][0]=='v': continue
            for pt,n_ in z: L.append((n_,r,pt))
        for n_,r,pt in sorted(L):
            v=s.R[r];nm=r if pt=='x' else r[0]+pt
            if v[0]=='phi': raise Unsup('phi '+r)
            v=v if pt=='x' else s.half.get(nm) or (lo8(v) if pt=='l' else hi8(v))
            if v is None: raise Unsup('half '+nm)
            if v!=('pr',nm): s.emit('=',('pr',nm),s.cons(v))
    def run(s,b,inst):
        s.half={};s.how=dict(inst.get('how',{}));s.st=inst.get('st') or [];s.m32=[];s.copy={};s.rcopy=None;s.opdiv=None;s.prevreg=None;s.eq=[];s.eq4=[];s.eqv={};s.V={};s.R=dict(inst['R']);s.stk=list(inst['stk']);s.used=set(inst.get('used',()));s.fl=inst.get('fl')
        s.done=inst['done'];s.cleaned=inst.get('cleaned',0)
        ins=b.ins;k=0;term=None;f=s.f
        dead=None
        while k<len(ins):
            if dead is not None and s.fl: s.sw=None;s.emit('expr',('dt',s.cond('!=')))
            i=ins[k];s.cur=i.address;m=i.mnemonic;op=i.operands;k+=1
            dead=i if m in('cmp','or') and f.deadtest(b,k-1) else None
            if s.cleaned:
                if m=='pop' and op[0].reg==X86_REG_CX: s.cleaned-=1;continue
                if m=='add' and op[0].type==X86_OP_REG and op[0].reg==X86_REG_SP and op[1].imm==2*s.cleaned: s.cleaned=0;continue
                if m=='nop': continue
                if m!='jmp': raise Unsup('cleanup split')
            if i.address in f.sp:
                tb,ci,df,_=f.sp[i.address];o1=ci.operands[1];s.cur=ci.address
                v=s.rd(o1);wd=isinstance(tb[2][0],tuple)
                if wd: v=s.load(v[1],4)
                if v[0]=='m' and v[1][0]=='l' and s.st and s.st[-1][0]=='=' and same(s.st[-1][1],v): 
                    tv=v;v=s.st.pop()[2];s.eq=[q for q in s.eq if not same(q[0],tv)];f.swtmp=getattr(f,'swtmp',set())|{s.rd(o1)[1][1]}|({s.rd(o1)[1][1]+2} if wd else set())
                term=('switch',s.cons(v),tb,df);continue
            if m=='nop': continue
            if m in('cwde','cbw'): s.setr('ax',('sx',lo8(s.reg('ax'))),i)
            elif m in('cdq','cwd') and s.R['ax'][0]=='m' and s.R['ax'][1][0] in 'lgf' and not f.dxlive(i):
                q=s.R['ax'];s.R['ax']=('lo',('b32','>>',('m',addr_plus(q[1],-2),4,q[3]),c16(16)))
            elif m in('cdq','cwd'): u='ax' in s.used and s.R['ax'][0]!='call';s.setr('dx',('sgn',s.reg('ax')),i);s.used-=set() if u else {'ax'}
            elif m=='push':
                if op[0].type==X86_OP_REG and op[0].reg==X86_REG_BP: continue
                if op[0].type==X86_OP_REG and op[0].reg in(X86_REG_SI,X86_REG_DI) and s.R.get(R16[op[0].reg],('phi',))[0]=='phi' and b.a==f.start: continue
                if op[0].type==X86_OP_REG and op[0].reg==X86_REG_CS: s.stk.append(('cs',));continue
                e=s.rd(op[0]);s.stk.append(e)
                s.how[len(s.stk)-1]=R16.get(op[0].reg) if op[0].type==X86_OP_REG else 'mem'
                s.how['a%d'%(len(s.stk)-1)]=k-1+1000*(b.a&0xffff)
            elif m=='pop':
                if op[0].reg==X86_REG_BP: continue
                if op[0].type==X86_OP_REG and op[0].reg in(X86_REG_SI,X86_REG_DI) and not s.stk: continue
                if not s.stk: raise Unsup('pop')
                v=s.stk.pop()
                if op[0].reg==X86_REG_DS: continue
                s.setr(R16[op[0].reg],v,i)
            elif m=='mov':
                if op[0].type==X86_OP_REG and op[0].reg in(X86_REG_SP,X86_REG_BP): continue
                if op[0].type==X86_OP_REG and op[0].reg in(X86_REG_DS,X86_REG_SS): raise Unsup('mov ds')
                e=s.rd(op[1])
                if op[1].type==X86_OP_REG and e[0]=='v' and s.st and s.st[-1][0]=='=' and s.st[-1][1][0]=='v' and s.st[-1][1][1]==e[1] and (R16.get(op[1].reg) or R8.get(op[1].reg,('',))[0])!=e[1][1].replace('l','x') and (op[0].type==X86_OP_MEM or f.isvar.get(f.web.get((i.address,R16.get(op[0].reg))))):
                    q=s.st.pop();e=('asg',q[1],q[2])
                elif op[1].type==X86_OP_REG and op[1].reg==X86_REG_AX and op[0].type==X86_OP_MEM and e[0]=='v' and s.st and s.st[-1][0] in('inc','dec','op=') and s.st[-1][1][0]=='v' and s.st[-1][1][1]==e[1] and e[1][1]!='ax' and s.f.pt('as%x'%i.address,True):
                    q=s.st.pop();e=('pre','++' if q[0]=='inc' else '--',e) if q[0]!='op=' else ('asgop',q[1],q[2],q[3])
                s.rcopy=R16.get(op[1].reg) if op[1].type==X86_OP_REG else None
                s.store(op[0],e,i,op[1].type==X86_OP_REG);s.prevreg=s.rcopy if op[0].type==X86_OP_MEM else s.prevreg;s.rcopy=None
            elif m=='lea':
                a=s.addr(op[1])
                if a[0]=='l': v=('la',a[1])
                elif a[0]=='lx': v=('b','+',a[2],('la',a[1]))
                else: raise Unsup('lea')
                s.store(op[0],v,i)
            elif m=='les':
                a=s.addr(op[1]);e=s.load(a,4)
                s.setr('es',('hi',e),i);s.setr(R16[op[0].reg],('lo',e),i)
            elif m in('add','sub','and','or','xor'):
                if m=='add' and op[0].type==X86_OP_REG and op[0].reg==X86_REG_SP:
                    raise Unsup('add sp')
                if m=='sub' and op[0].type==X86_OP_REG and op[0].reg==X86_REG_SP: s.frame=op[1].imm;continue
                rr=op[0].type==op[1].type==X86_OP_REG and op[0].reg==op[1].reg
                if m in('xor','sub') and rr:
                    s.store(op[0],c16(0) if op[0].size==2 else ('c8',0),i);s.fl=('res',c16(0));continue
                if rr and m in('or','and'): s.fl=('res',s.via(op[0],s.rd(op[0]),True));s.sw='sw0' if op[0].reg==X86_REG_AX and m=='or' and any('ax' in f.sites[z.address][1] and z.mnemonic=='mov' for z in ins[:k-1]) else None;continue
                o={'add':'+','sub':'-','and':'&','or':'|','xor':'^'}[m]
                if op[1].type==X86_OP_IMM and op[0].size==2 and not f.ctx.reloc(f.ins[s.cur].real if s.cur>=0x200000 else s.cur): e=c16(op[1].imm)
                else: e=s.rd(op[1])
                a=None
                if op[0].type==X86_OP_REG:
                    a=s.rd(op[0])
                    s.carry=(o,a,e)
                if s.opassign(op[0],o,e,i): s.fl=('res',('lastlv',));continue
                if op[0].size==1: v=('b8',o,a,e)
                elif o=='+': v=add16(a,s.uidx(op[1],e) if op[0].type==X86_OP_REG and op[0].reg==X86_REG_BX and a[0] in('lo','m') else e)
                elif o=='-' and e[0]=='c': v=('b','u-',a,e) if op[1].type==X86_OP_IMM else add16(a,c16(-e[1]))
                elif o=='-' and e[0]=='sgn' and a[0]=='b' and a[1]=='^' and a[3]==e and same(a[2],e[1]): v=('abs',a[2])
                else: v=('b',o,a,e)
                s.carrylo=(R16.get(op[0].reg),v)
                s.store(op[0],v,i);s.fl=('res',v)
            elif m in('adc','sbb'):
                if op[0].type==X86_OP_MEM:
                    e=c16(op[1].imm) if op[1].type==X86_OP_IMM else s.rd(op[1]);s.opassign(op[0],m,e,i);continue
                if m=='sbb' and op[1].type==X86_OP_REG and op[0].reg==op[1].reg and s.fl and s.fl[0]=='neg':
                    # neg r; sbb r,r; (inc r | neg r)
                    nx=ins[k] if k<len(ins) else None
                    e=s.fl[1]
                    if nx is not None and nx.mnemonic=='inc': k+=1;s.store(op[0],('cmp','==',e,c16(0),2),nx);continue
                    if nx is not None and nx.mnemonic=='neg': k+=1;s.store(op[0],('cmp','!=',e,c16(0),2),nx);continue
                    raise Unsup('neg/sbb')
                e=c16(op[1].imm) if op[1].type==X86_OP_IMM else s.rd(op[1])
                hr=R16[op[0].reg];h=s.reg(hr);o,a0,e0=s.carry;lr=s.carrylo[0]
                if m=='sbb' and s.fl and s.fl[0]=='neg32': 
                    s.R[hr]=('hi',s.fl[1]);s.R[s.fl[2]]=('lo',s.fl[1]);continue
                A=merge(h,a0);Bv=merge(e,e0)
                if A is None or Bv is None: raise Unsup('adc/sbb pair')
                if o=='-' and A[0]==Bv[0]=='zx32' and A[1][0]==Bv[1][0]=='m': v=('pdiff',('m',A[1][1],4,A[1][3]),('m',Bv[1][1],4,Bv[1][3]))
                else: v=('b32',o,A,Bv)
                s.setr(hr,('hi',v),i);s.R[lr]=('lo',v)
            elif m in('inc','dec'):
                o=op[0]
                if o.type==X86_OP_MEM: lv=s.cur_lv(('m',s.addr(o),o.size,0))
                elif o.reg in R8:
                    r,h=R8[o.reg];w=f.web.get((i.address,r))
                    if h: raise Unsup('inc r8h')
                    if not f.isvar.get(w): s.store(o,('b8','+' if m=='inc' else '-',s.rd(o),('c8',1)),i);s.fl=('res',lo8(s.R[r]));continue
                    lv=('v',(w[0],r[0]+'l'),0);lv=s.cur_lv(lv)
                else:
                    r=R16[o.reg];w=f.web.get((i.address,r));old=s.reg(r)
                    if not f.isvar.get(w):
                        s.store(o,add16(old,c16(1 if m=='inc' else -1)),i);s.fl=('res',s.R[r]);continue
                    if old[0]!='v' or old[1]!=w: s.setr(r,add16(old,c16(1 if m=='inc' else -1)),i);continue
                    lv=('v',w,s.ver(('v',w,0)))
                s.flush_half();s.bump(lv);z=s.emit(m,lv);s.fl=('res',('lastlv',))
                if o.type==X86_OP_MEM and k<len(ins):
                    use={R16.get(o.mem.base),R16.get(o.mem.index)};d0=set()
                    for j in ins[k:]:
                        u,df=f.sites[j.address]
                        if any(r in ('ax','bx','cx','dx') and r not in d0 and r not in use and s.R.get(r,('phi',))[0]!='phi' for r in u): z.append(1);break
                        d0|=set(df)
                        if len(d0)>3 or j.mnemonic=='mov' and j.operands[0].type==X86_OP_MEM: break
                if lv[0]=='v': s.R[r]=('v',w,s.ver(lv)) if bits(lv)==2 else ('ab',('v',lv[1],s.ver(lv)),None)
            elif m in('neg','not'):
                o=op[0]
                if o.type==X86_OP_MEM: raise Unsup('neg mem')
                a=s.rd(o)
                if m=='neg' and k+1<len(ins) and ins[k].mnemonic=='neg' and ins[k+1].mnemonic=='sbb':
                    r2=R16[ins[k].operands[0].reg];p=merge(a,s.reg(r2));h=R16[o.reg]
                    if p is None: raise Unsup('neg32')
                    v=('u32','-',p);k+=2;s.R[h]=('hi',v);s.R[r2]=('lo',v);s.used-={h,r2};continue
                v=('u8' if o.size==1 else 'u','-' if m=='neg' else '~',a)
                s.store(o,v,i);s.fl=('neg',a)
            elif m in('shl','sal','shr','sar'):
                o={'shl':'<<','sal':'<<','shr':'u>>','sar':'>>'}[m]
                n=op[1]
                if n.type==X86_OP_IMM: cnt=c16(n.imm)
                else:
                    cnt=s.reg('cx');cnt=c16(cnt[1][1]) if cnt[0]=='ab' and cnt[1][0]=='c8' else cnt
                nx=ins[k] if k<len(ins) else None
                if nx is not None and nx.mnemonic in('rcl','rcr') and op[0].type==X86_OP_REG:
                    a=s.rd(op[0]);r1=R16[op[0].reg];r2=R16[nx.operands[0].reg];k+=1
                    p=merge(s.reg(r2),a) if o=='<<' else merge(a,s.reg(r2))
                    if p is None: raise Unsup('rcl')
                    if p[0]=='b32' and p[1]==o and p[3][0]=='c': v=('b32',o,p[2],c16(p[3][1]+1))
                    else: v=('b32',o,p,c16(1))
                    lo,hi=(r1,r2) if o=='<<' else (r2,r1);s.R[lo]=('lo',v);s.R[hi]=('hi',v);s.used-={lo,hi};continue
                if o=='>>' and cnt==('c',1) and s.st and s.st[-1][0]=='=' and op[0].type==X86_OP_REG and s.st[-1][1][0]=='v' and s.R.get(R16.get(op[0].reg),('',))[:2]==('v',s.st[-1][1][1]):
                    a=s.st[-1][2]
                    if a[0]=='b' and a[1]=='-' and a[3][0]=='sgn' and same(a[3][1],a[2]): s.st[-1][2]=('b','/',a[2],c16(2));continue
                if s.opassign(op[0],o,cnt,i): continue
                a=s.rd(op[0])
                if o=='>>' and cnt==('c',1) and a[0]=='b' and a[1]=='-' and a[3][0]=='sgn' and same(a[3][1],a[2]): s.store(op[0],('b','/',a[2],c16(2)),i);continue
                if a[0]=='b' and a[1]==o and a[3][0]=='c' and cnt[0]=='c': v=('b',o,a[2],c16(a[3][1]+cnt[1]))
                else: v=('b8' if op[0].size==1 else 'b',o,a,cnt)
                s.store(op[0],v,i);s.fl=('res',v)
            elif m in('mul','imul','div','idiv'):
                u='u' if m in('mul','div') else ''
                if op[0].size==1:
                    a=lo8(s.reg('ax')) if 'mul' in m else s.reg('ax');b2=s.rd(op[0])
                    if 'mul' in m: s.setr('ax',('b',u+'*',('zx',a) if u else ('sx',a),('zx',b2) if u else ('sx',b2)),i);continue
                    raise Unsup('div8')
                b2=s.rd(op[0]);a=s.reg('ax')
                if 'mul' in m: v=('b','*',a,b2);s.R['ax']=v;s.R['dx']=('hi',('b32',u+'*',a,b2))
                else:
                    d=s.reg('dx')
                    p3=ins[k-3] if k>2 else None;p4=ins[k-4] if k>3 else None
                    if p3 is not None and p4 is not None and p3.mnemonic=='mov' and p3.op_str.startswith('ax, ') and p4.mnemonic=='mov' and p4.op_str.startswith(('bx, ','cx, ')) and p4.operands[1].type==X86_OP_IMM: s.opdiv=(a,b2)
                    oq=('op',) if s.opdiv==(a,b2) else ()
                    if d==('sgn',a) or (u and d==('c',0)): s.R['ax']=('b',u+'/',a,b2)+oq;s.R['dx']=('b',u+'%',a,b2)+oq
                    else: raise Unsup('div32')
                s.used-={'ax','dx'}
            elif m=='cmp':
                a=s.via(op[0],s.rd(op[0]));e=c16(op[1].imm) if op[1].type==X86_OP_IMM and op[0].size==2 and not f.ctx.reloc(f.ins[s.cur].real if s.cur>=0x200000 else s.cur) else s.rd(op[1])
                if op[0].type==X86_OP_REG and a[0]=='m' and s.st and s.st[-1][0] in('inc','dec') and same(s.st[-1][1],a) and a[-1]==s.ver(strip(a[1])):
                    q=s.st.pop();a=('pre','++' if q[0]=='inc' else '--',a)
                s.sw=None
                if op[0].type==X86_OP_REG and op[0].reg==X86_REG_AX and e[0]=='c':
                    first=[z for z in ins[:k-1] if 'ax' in f.sites[z.address][1]]
                    s.sw='sw0' if first else 'sw1' if len(ins)<=2 else None
                s.fl=('cmp',a,e,op[0].size)
            elif m=='test':
                a=s.rd(op[0]);e=c16(op[1].imm) if op[1].type==X86_OP_IMM and op[0].size==2 else s.rd(op[1])
                s.fl=('res',('b8' if op[0].size==1 else 'b','&',a,e))
            elif m in('call','lcall'):
                nm=f.ctx.callname(i)
                if s.stk and s.stk[-1]==('cs',): s.stk.pop()
                h=HELP.get(nm)
                if h: h[0](s,i);continue
                if nm in FAST:
                    a=[s.reg('ax')]+([lo8(s.reg('dx')) if FAST[nm][1]=='c' else s.reg('dx')] if len(FAST[nm])>1 else []);a=tuple(s.cons(x) for x in a[::-1])[::-1]
                    s.uid+=1;c=('call',nm,a,s.uid+i.address*1000);s.emit('expr',c);s.done=dict(s.done);s.done[c[3]]=None
                    for r in('bx','cx','es','dx'): s.R[r]=('phi',r)
                    s.R['ax']=('ab',('cb',c),None);f.fast=True;continue
                if f.drv(i):
                    s.pseudo(ins,k,i);s.uid+=1;s.emit('expr',('call',('ptr',s.load(s.addr(op[0]),4)),(),s.uid+i.address*1000))
                    for r in('ax','bx','cx','dx','es'): s.R[r]=('pr',r)
                    s.fl=None;continue
                if nm is None: raise Unsup('indirect call '+i.op_str)
                n=0
                if isinstance(nm,tuple): nm,n=nm   # callee cleans n words
                else:
                    while k<len(ins) and ins[k].mnemonic=='pop' and ins[k].operands[0].reg==X86_REG_CX: n+=1;k+=1
                    if n==0 and k<len(ins) and ins[k].mnemonic=='add' and ins[k].operands[0].type==X86_OP_REG and ins[k].operands[0].reg==X86_REG_SP: n=ins[k].operands[1].imm//2;k+=1
                if n==0 and k<len(ins) and ins[k].mnemonic=='jmp' and s.stk and ins[k].operands[0].type==X86_OP_IMM:
                    a=ins[k].operands[0].imm;Q=f.after(a);q=next(Q,None)
                    while q is not None and q.mnemonic=='pop' and q.op_str=='cx': n+=1;q=next(Q,None)
                    if n==0 and q is not None and q.mnemonic=='add' and q.op_str.startswith('sp, '): n=q.operands[1].imm//2
                    s.cleaned=n
                elif n==0 and k==len(ins) and s.stk and b.succ:
                    a=b.succ[0];Q=f.after(a);q=next(Q,None)
                    while q is not None and q.mnemonic=='pop' and q.op_str=='cx': n+=1;q=next(Q,None)
                    if n==0 and q is not None and q.mnemonic=='add' and q.op_str.startswith('sp, '): n=q.operands[1].imm//2
                    s.cleaned=n
                if n>len(s.stk): raise Unsup('stack underflow')
                top=len(s.stk);w=[s.stk.pop() for _ in range(n)];s.wh=[s.how.get(top-1-z) for z in range(n)];s.wa=[s.how.get('a%d'%(top-1-z)) for z in range(n)]
                fn=nm
                if nm.startswith('*'):       # indirect through a far pointer
                    fn=('ptr',s.load(s.addr(op[0]),4))
                args=s.embed(s.args(nm,w));s.inargs=s.o.get('noargembed',True);args=tuple(s.cons(a) for a in args[::-1])[::-1];s.inargs=False
                s.uid+=1;c=('call',fn,args,s.uid+i.address*1000)
                s.flush_half();s.emit('expr',c);f.calls.setdefault(nm,[]).append((i.address,args))
                lp=c;s.done=dict(s.done);s.done[c[3]]=None
                ret=f.ctx.rettype(nm)
                for r in('bx','cx','es'): s.R[r]=('phi',r)
                if ret==4: s.R['ax']=('lo',('c32v',c));s.R['dx']=('hi',('c32v',c))
                elif ret==1: s.R['ax']=('ab',('cb',c),None);s.R['dx']=('phi','dx')
                else: s.R['ax']=c;s.R['dx']=('hi',('c32v',c))
                s.used|={'ax','dx'}
            elif m in('cli','sti','pushf','popf'):
                s.uid+=1;s.emit('expr',('call','__emit__',(c16({'cli':0xfa,'sti':0xfb,'pushf':0x9c,'popf':0x9d}[m]),),s.uid+i.address*1000))
            elif m=='stkchk': pass
            elif m=='iodelay': s.uid+=1;s.emit('expr',('call','__emit__',(c16(0xeb),c16(0)),s.uid+i.address*1000))
            elif m in('in','out'):
                p=op[1] if m=='in' else op[0];v=op[0] if m=='in' else op[1];p=s.cons(s.rd(p) if p.type==X86_OP_REG else c16(p.imm));w='b' if v.size==1 else 'w';s.uid+=1
                if m=='in':
                    c=('call','__inport%s__'%w,(p,),s.uid+i.address*1000);s.emit('expr',c);s.done=dict(s.done);s.done[c[3]]=None
                    s.store(v,('cb',c) if w=='b' else c,i)
                else:
                    e=s.cons(s.rd(v));s.emit('expr',('call','__outport%s__'%w,(p,e),s.uid+i.address*1000))
            elif m=='int':
                s.pseudo(ins,k,i)
                s.uid+=1;s.emit('expr',('call','__int__',(c16(op[0].imm),),s.uid+i.address*1000))
                for r in('ax','bx','cx','dx','es'): s.R[r]=('pr',r)
                s.fl=None
            elif m in JCC:
                if not(len(ins)>1 and ins[k-2].mnemonic in('cmp','or')): s.sw=None
                if s.fl and s.fl[0]=='res':
                    for r in('ax','dx'):
                        if s.R.get(r) is s.fl[1]: s.used.add(r)
                term=('cond',s.cond(JCC[m]),op[0].imm,i.address+i.size)
            elif m=='jmp':
                if i.address in f.sw: term=('switch',None,f.sw[i.address])
                else: term=('jmp',op[0].imm)
            elif m in('ret','retf'):
                term=('ret',None);f.retn=op[0].imm if op else 0;f.far=m=='retf'
            else: raise Unsup(m)
        if dead is not None and s.fl: s.sw=None;s.emit('expr',('dt',s.cond('!=')))
        s.flush_half()
        if term is None: term=('jmp',b.succ[0])
        if s.st and s.st[-1][0] in('inc','dec') and b.succ and term[0]=='jmp':
            lv=s.st[-1][1];k_=strip(lv) if lv[0]=='v' else strip(lv[1]);lo_=f.livein[b.succ[0]]
            for r in('ax','dx','bx','cx','si','di'):
                v=s.R.get(r)
                if v is not None and r in lo_ and any(n[0] in('v','m') and (strip(n) if n[0]=='v' else strip(n[1]))==k_ and n[-1]==s.ver(k_)-1 for n in walk(v)): s.R[r]=s.cons(v);break
        b.st=s.st;b.term=term
        R={r:(strip2(s.useeq4(s.useeq(v)))) for r,v in s.R.items()}
        for st in s.st:
            if st[0]=='=':
                for x in walk(st[2]):
                    if x[0]=='call': s.done[x[3]]=s_strip(st[1]) if same(x,st[2]) or same(('c32v',x),st[2]) else None
        if term[0]=='cond':
            for x in walk(term[1]):
                if x[0]=='asg':
                    v=x[2][1] if x[2][0]=='c32v' else x[2]
                    if v[0]=='call': s.done[v[3]]=s_strip(x[1])
        if s.fl and s.fl[0] in('res','cmp'): s.fl=tuple(strip2(s.useeq4(s.useeq(x))) if isinstance(x,tuple) else x for x in s.fl)
        alt={r:lv for r,(lv,v,n) in s.copy.items() if s.R.get(r) is v and s.ver(strip(lv[1]))==n}
        b.out=dict(alt=alt,R=R,stk=[strip2(x) for x in s.stk],used=set(s.used),done=s.done,fl=s.fl,cleaned=s.cleaned,how=dict(s.how))
    def flush_half(s): pass
    def swexpr(s,sw):
        e=s.swv
        return s.cons(e)
    def mrg(s,h,l):
        m=merge(h,l)
        if m is not None: return m
        if h[0]=='hi' and h[1][0]=='c32v' and l[0]=='m' and l[2]==2:
            lv=s.done.get(h[1][1][3])
            if lv and lv[0]=='m' and lv[2]==4 and strip(l[1])==strip(lv[1]): return s.load(l[1],4)
        if h[0]=='hi' and h[1][0]=='c32v':
            lv=s.done.get(h[1][1][3])
            if lv and lv[0]=='m' and lv[2]==4:
                m=merge(('m',addr_plus(lv[1],2),2,0),l)
                if m is not None: return m
        for a,v in s.m32[::-1]:
            if h[0]=='m' and h[2]==2 and strip(h[1])==addr_plus(a,2) and same(lowof(v) or (),l): return s.load(a,4)
            if l[0]=='m' and l[2]==2 and strip(l[1])==a and same(highof(v) or (),h): return s.load(a,4)
        return None
    def embed(s,args):
        """f(a = x, b = y): assignments made between the pushes"""
        args=list(args)
        dn=lambda st:next((n for x,n in s.dep if x is st),0)
        for k,a in enumerate(args):
            d=dn(s.st[-1]) if s.st else 0
            while s.st and s.st[-1][0]=='=' and s.st[-1][1][0]=='m' and dn(s.st[-1])==d>0:
                lv,v=s.st[-1][1:3];b=args[k];z=b
                while z[0]=='asg': z=z[2]
                if not(z is v or z==v and bits(z)==bits(lv)) or not s.f.pt('ea%x_%d'%(s.cur,k),True): break
                s.st.pop();args[k]=('asg',lv,b)
        return tuple(args)
    def args(s,nm,w):
        out=[];k=0;pt=s.f.ctx.params(nm)
        while k<len(w):
            t=pt[len(out)] if pt and len(out)<len(pt) else None
            if k+1<len(w) and t!=2:
                m=s.mrg(w[k+1],w[k])
                h,l=s.wh[k+1],s.wh[k]
                if m is not None and m[0]=='c32' and h=='dx' and l=='ax' and m[1]==0 or m is not None and m[0]=='c32' and h!=l and l=='dx':
                    t=4
                    if h=='dx' and l=='ax' and k+2<len(w) and w[k+2][0]=='c' and s.wh[k+2]=='ax' and w[k+2]==w[k]: t=2
                pa,pb=s.wa[k+1],s.wa[k]
                if m is not None and m[0]=='tern' and h=='ds' and m[2][0]==m[3][0]=='ag': m=m+('n',)
                if m is not None and m[0]=='ag' and (h,l)==('ax','dx') and s.st and s.st[-1][0]=='=' and s.st[-1][2]==m and s.f.pt('pa%x'%s.cur,True): q=s.st.pop();out.append(('asg',q[1],q[2]));k+=2;continue
                if m is not None and m[0]=='ag' and pa is not None and pb is not None and pb-pa==1 and h=='ds' and l=='ax' and not pt: m=m+('n',)
                if m is not None and pa is not None and pb is not None and pb-pa!=1 and pa//1000==pb//1000:
                    if m[0] in('padd','psub'): m=None
                    elif m[0]=='agx': m=m+('n',)
                if m is not None and m[0]=='zx32' and h=='dx' and l=='ax': t=4
                if m is not None and l=='mem' and h not in('mem','dx') and m[0]=='m': m=None
                if m is not None and h=='mem' and l in('ax','bx','cx','dx') and m[0]=='m': m=None
                if m is not None and (t==4 or m[0] not in('c32','zx32')): out.append(m);k+=2;continue
            e=w[k]
            if e[0]=='m' and e[2]==2 and s.wh[k]=='ax' and s.st and s.st[-1][0] in('inc','dec') and same(s.st[-1][1],e) and e[-1]==s.ver(strip(e[1])) and s.f.pt('pi%x'%s.cur,True):
                q=s.st.pop();e=('pre','++' if q[0]=='inc' else '--',e)
            if e[0]=='ab' and e[2] is None: e=('ch',e[1])
            out.append(e);k+=1
        return out
    def cond(s,op):
        fl=s.fl
        if fl is None: raise Unsup('no flags')
        if fl[0]=='cmp':
            a,b=fl[1],fl[2]
            s.swv=a
            b=s.cons(b) if b[0] not in('c','c8') else b
            r=('cmp',op,s.cons(a),b,fl[3])
            return r+(s.sw,) if s.sw and b[0]=='c' else r
        if fl[0]=='neg': fl=('res',('u','-',fl[1]))
        e=fl[1]
        if e==('lastlv',):
            st=s.st.pop()
            if st[0] in('inc','dec'): e=('pre','++' if st[0]=='inc' else '--',st[1])
            else: e=('asgop',st[1],st[2],st[3])
        elif e[0]=='b' and e[1]=='|':
            m=s.mrg(e[2],e[3]) or s.mrg(e[3],e[2])
            if m is not None: return ('cmp',op,s.cons(m),('c32',0),4)
        n=bits(e)
        if s.sw and n==2: return ('cmp',op,s.cons(e),c16(0),2,s.sw)
        return ('cmp',op,s.cons(e),c16(0) if n==2 else ('c8',0) if n==1 else ('c32',0),n)
def lowof(v):
    k=v[0]
    if k=='al': return ('la',v[1])
    if k=='ag': return ('c',v[1])
    if k=='c32': return c16(v[1])
    if k=='c32v': return v[1]
    if k=='padd':
        l=lowof(v[1]);return l and add16(l,v[2])
    if k=='m': return ('m',v[1],2,v[3])
    return ('lo',v)
def highof(v):
    k=v[0]
    if k=='al': return ('ss',)
    if k=='ag': return ('ds',)
    if k=='c32': return c16(v[1]>>16)
    if k=='padd': return highof(v[1])
    if k=='m': return ('m',addr_plus(v[1],2),2,v[3])
    return ('hi',v)
def replcall(e,n,lv):
    if bits(lv)==4:
        e=subst(e,('c32v',n),lv);return subst(e,n,lowof(lv))
    return subst(subst(e,('c32v',n),lv),n,lv)
def s_strip(l): return l[:-1]+(0,)
def strip2(e):
    """forget versions but keep call identities"""
    if not isinstance(e,tuple) or not e: return e
    if e[0] in('m','v'): return tuple(strip2(x) for x in e[:-1])+(0,)
    return tuple(strip2(x) if isinstance(x,tuple) else x for x in e)
_walk_id=id
# long helpers: (action, uses, defs)
def _h2(op):
    def act(s,i):
        A=merge(s.reg('dx'),s.reg('ax'));B=merge(s.reg('cx'),s.reg('bx'))
        if op=='*' and (A is None or B is None): raise Unsup('lxmul args')
        v=('b32',op,A,B);s.R['ax']=('lo',v);s.R['dx']=('hi',v);s.used-={'ax','dx'}
        for r in('bx','cx','es'): s.R[r]=('phi',r)
    return act
def _hs(op):
    def act(s,i):
        A=merge(s.reg('dx'),s.reg('ax'));c=s.reg('cx')
        c=c16(c[1][1]) if c[0]=='ab' and c[1][0]=='c8' else lo8(c) if c[0]=='ab' else c
        if A is None: raise Unsup('lsh args')
        v=('b32',op,A,c);s.R['ax']=('lo',v);s.R['dx']=('hi',v);s.used-={'ax','dx'}
    return act
def _hd(op):
    def act(s,i):
        w=[s.stk.pop() for _ in range(4)];A=merge(w[1],w[0]);B=merge(w[3],w[2])
        if A is None or B is None: raise Unsup('ldiv args')
        v=('b32',op,A,B);s.R['ax']=('lo',v);s.R['dx']=('hi',v);s.used-={'ax','dx'}
        for r in('bx','cx','es'): s.R[r]=('phi',r)
    return act
def _hc(s,i):
    w=[s.stk.pop() for _ in range(4)];src=merge(w[1],w[0]);dst=merge(w[3],w[2]);n=s.reg('cx')
    if src is None or dst is None or n[0]!='c': raise Unsup('scopy')
    s.emit('copy',s.cons(dst),s.cons(src),n[1])
    for r in('ax','bx','cx','dx','es'): s.R[r]=('phi',r)
def _hp(op):
    def act(s,i):
        A=merge(s.reg('dx'),s.reg('ax'));B=merge(s.reg('cx'),s.reg('bx'))
        raise Unsup('huge ptr op')
    return act
A4=['ax','dx','bx','cx'];D5=['ax','dx','bx','cx','es']
HELP.update({'F_LXMUL@':(_h2('*'),A4,D5),'N_LXMUL@':(_h2('*'),A4,D5),
 'N_LDIV@':(_hd('/'),[],D5),'F_LDIV@':(_hd('/'),[],D5),'N_LMOD@':(_hd('%'),[],D5),'F_LMOD@':(_hd('%'),[],D5),
 'N_LUDIV@':(_hd('u/'),[],D5),'F_LUDIV@':(_hd('u/'),[],D5),'N_LUMOD@':(_hd('u%'),[],D5),'F_LUMOD@':(_hd('u%'),[],D5),
 'N_LXLSH@':(_hs('<<'),['ax','dx','cx'],['ax','dx','cx']),'F_LXLSH@':(_hs('<<'),['ax','dx','cx'],['ax','dx','cx']),
 'N_LXRSH@':(_hs('>>'),['ax','dx','cx'],['ax','dx','cx']),'F_LXRSH@':(_hs('>>'),['ax','dx','cx'],['ax','dx','cx']),
 'N_LXURSH@':(_hs('u>>'),['ax','dx','cx'],['ax','dx','cx']),'F_LXURSH@':(_hs('u>>'),['ax','dx','cx'],['ax','dx','cx']),
 'N_SCOPY@':(_hc,['cx'],D5),'F_SCOPY@':(_hc,['cx'],D5)})
# ---------------------------------------------------------------- nodes: joins, conditions, ternaries
class Node:
    def __init__(s,id,pos): s.id=id;s.pos=pos;s.st=[];s.term=None;s.out=None
def targets(n):
    t=n.term
    if t[0]=='jmp': return [t[1]]
    if t[0]=='cond': return [t[2],t[3]]
    if t[0]=='switch': return list(t[2][1])+([t[3]] if len(t)>3 else [])
    return []
class Dec:
    def __init__(s,f):
        s.f=f;s.N={};s.x=Exec(f);s.build()
    def preds(s,id): return [n for n in s.N.values() if id in targets(n)]
    def rpo(s):
        seen=set();o=[]
        st=[(s.f.start,iter(s.f.B[s.f.start].succ[::-1]))];seen.add(s.f.start)
        while st:
            a,it=st[-1]
            for t in it:
                if t not in seen: seen.add(t);st.append((t,iter(s.f.B[t].succ[::-1])));break
            else: o.append(a);st.pop()
        return o[::-1]
    def meet(s,J,ps):
        f=s.f;R={};vs_={}
        outs=[p.out for p in ps]
        for r in('ax','bx','cx','dx','si','di','es'):
            vs=vs_[r]=[o['R'].get(r,('phi',r)) for o in outs]
            R[r]=vs[0] if all(v==vs[0] for v in vs) else ('phi',r)
        back=[p for p in f.B[J].pred if p not in s.donefn] if J in f.B else []
        for r,ds in f.reachin[J].items():
            w={f.web[d] for d in ds}
            if back and len(ds)>1 and r in f.livein[J] and any(f.blk[d[0]]>=J or f.blk[d[0]] not in s.donefn for d in ds): R[r]=('phi',r)
            if R[r][0]=='phi' and len(ds)>1 and all(v==vs_[r][0] and v[0]!='phi' for v in vs_[r]):
                q=[f.ins[d[0]] for d in ds]
                if len({(i.mnemonic,i.op_str) for i in q})==1 and q[0].mnemonic in('mov','les','xor') and (q[0].operands[1].type==X86_OP_IMM or q[0].mnemonic=='xor' and q[0].operands[0].reg==q[0].operands[1].reg or q[0].operands[1].type==X86_OP_MEM and q[0].operands[1].mem.base in(0,X86_REG_BP) and q[0].operands[1].mem.index==0): R[r]=vs_[r][0]
            if R[r][0]=='phi' and r in f.livein[J] and all((f.blk[d[0]],r) in f.cloned for d in ds):
                al=[o.get('alt',{}).get(r) for o in outs]
                if al[0] is not None and all(x==al[0] for x in al): R[r]=al[0]
            for q in w:
                if f.isvar.get(q): R[r]=('v',q,0) if not f.bweb[q] else ('ab',('v',(q[0],q[1][0]+'l'),0),None)
        stk=outs[0]['stk'];ok=all(o['stk']==stk for o in outs)
        used=set().union(*[o['used'] for o in outs]);done={}
        for o in outs: done.update(o['done'])
        ok=ok and len({o.get('cleaned',0) for o in outs})==1
        return dict(R=R,stk=stk,used=used,done=done,how=outs[0].get('how',{}),fl=outs[0]['fl'] if len(outs)==1 else None,cleaned=outs[0].get('cleaned',0)),ok
    def execnode(s,a,inst,id=None,pos=None):
        b=s.f.B[a];s.x.run(b,inst)
        n=Node(a if id is None else id,a if pos is None else pos);n.st=b.st;n.term=b.term;n.out=b.out
        if n.term[0]=='ret' and not s.isepi(a):
            v=s.retval(n)
            if v is not None: n.st=v[1];n.term=('ret',v[0])
        return n
    def build(s):
        f=s.f;order=s.order=s.rpo();done=s.donefn=set();s.ndup=0
        for a in order:
            if a==f.start:
                R={r:('phi',r) for r in('ax','bx','cx','dx','si','di','es')}
                s.N[a]=s.execnode(a,dict(R=R,stk=[],used={'ax','dx'},done={}));done.add(a);continue
            ps=s.preds(a)
            if not ps: continue
            inst,ok=s.meet(a,ps)
            if len(ps)>1 and inst['R']['ax'][0]=='phi' and 'ax' in f.livein[a] and not s.isepi(a):
                s.simplify();s.nest(a)
                if s.ternary(a): done.add(a);continue
                if len(s.preds(a))>2:
                    for X in s.preds(a):
                        for Y in s.preds(a):
                            if X.id in s.N and Y.id in s.N and s.N[X.id] is X and s.N[Y.id] is Y and X.pos<Y.pos and s.ternish(a,X,Y): s.ternary(a,(X,Y))
                ps=s.preds(a)
                if not ps: done.add(a);continue
                inst,ok=s.meet(a,ps)
                if len(ps)>1 and not [p for p in f.B[a].pred if p not in done]: s.dup(a,ps);done.add(a);continue
            back=[p for p in f.B[a].pred if p not in done]
            err=None
            if ok:
                try:
                    if len(ps)>1 and s.isepi(a) and f.pt('rt') and s.rettern(a): done.add(a);continue
                    if not s.isret(a,ps):
                        n=s.execnode(a,inst)
                        if n.term[0]=='switch' and n.term[1] is None: s.dense(n,ps)
                        else: s.N[a]=n
                    done.add(a);continue
                except Unsup as e:
                    err=e
                    if len(ps)<2 or 'phi' not in str(e): raise
            if back and not ok: raise Unsup('loop with stack')
            s.simplify()
            if s.ternary(a): done.add(a);continue
            # tail duplication: this join was made by the optimizer's cross-jumping
            s.dup(a,s.preds(a));done.add(a)
        s.unjump();s.simplify();s.unjump();s.simplify();s.retmerge();s.simplify()
        s.chains()
        # drop unreachable
    def o(s,k): return s.f.o.get(k)
    def rettern(s,a):
        """two arms that only load the return value: written as return c ? x : y"""
        s.simplify();ps=s.preds(a);did=False
        for X in ps:
            for Y in ps:
                if X.pos<Y.pos and X.id in s.N and Y.id in s.N and s.ternary(a,(X,Y)): did=True
        if s.preds(a): s.isret(a,s.preds(a))
        return did
    def split(s,a,ps):
        """cut block a where the registers and stack slots its predecessors disagree on are dead"""
        f=s.f;b=f.B[a];outs=[p.out for p in ps]
        inst,_=s.meet(a,ps);bad={r for r,v in inst['R'].items() if v[0]=='phi' and any(o['R'].get(r,('phi',))[0]!='phi' for o in outs)}
        stks=[o['stk'] for o in outs]
        if len({len(x) for x in stks})!=1: return False
        com=0
        while com<len(stks[0]) and all(x[com]==stks[0][com] for x in stks): com+=1
        live=set().union(*[f.livein[t] for t in b.succ]) if b.succ else set();L=[]
        for i in b.ins[::-1]:
            L.append(set(live));u,df=f.sites[i.address];live=(live-set(df))|set(u)
        L=L[::-1];d=len(stks[0]);low=d;defd=set()
        if b.ins[0].address in f.sp: return False
        for k,i in enumerate(b.ins[:-1]):
            m=i.mnemonic;o=i.operands
            if i.address in f.sp: return False
            if m=='push': d+=1
            elif m=='pop': d-=1
            elif m=='add' and o[0].type==X86_OP_REG and o[0].reg==X86_REG_SP: d-=o[1].imm//2
            elif m in('call','lcall'):
                if d and b.ins[k-1].op_str=='cs' and b.ins[k-1].mnemonic=='push': d-=1
                nm=f.ctx.callname(i)
                if HELP.get(nm) and ('DIV' in nm or 'MOD' in nm or 'SCOPY' in nm): d-=4
                if isinstance(nm,tuple): d-=nm[1]
            low=min(low,d);defd|=set(f.sites[i.address][1])
            nx=b.ins[k+1]
            if low>com or d!=com and not(d==low and d<=com): continue
            if (nx.mnemonic=='pop' and nx.op_str=='cx') or nx.mnemonic=='add' and nx.op_str.startswith('sp'): continue
            if bad&L[k]-defd : continue
            if any(r in L[k] for r in('ax','bx','cx','dx','es') if r in defd): continue
            if not(m in('call','lcall','pop','add','inc','dec') or m=='mov' and o[0].type==X86_OP_MEM): continue
            if nx.mnemonic in JCC or b.ins[-1].mnemonic in JCC and k==len(b.ins)-2: continue
            if all(z.mnemonic in('pop','ret','retf','jmp') or z.op_str=='sp, bp' for z in b.ins[k+1:]) : return False
            n=nx.address;q=Block(n);q.ins=b.ins[k+1:];q.succ=b.succ;q.pred=[a];b.ins=b.ins[:k+1];b.succ=[n]
            for t in q.succ: f.B[t].pred=[n if x==a else x for x in f.B[t].pred]
            f.B[n]=q;f.order=sorted(f.B);f.livein[n]=L[k];st=dict(f.reachin[a])
            for z in b.ins:
                for r in f.sites[z.address][1]: st[r]=frozenset([(z.address,r)])
            f.reachin[n]=st
            for z in q.ins: f.blk[z.address]=n
            s.order.insert(s.order.index(a)+1,n);return True
        return False
    def dup(s,a,ps):
        if len(ps)>1 and s.f.o.get('split',1): s.split(a,ps)
        s.ndup+=len(ps)
        if s.ndup>80: raise Unsup('too much duplication')
        for k,p in enumerate(ps):
            inst,_=s.meet(a,[p]);id=(a,p.id)
            if p.term[0]=='jmp' and p.id!=s.f.start and p.id not in s.f.B[a].succ:
                inst['st']=[[q[0]]+[strip2(x) for x in q[1:]] for q in p.st]
                n=s.execnode(a,inst,p.id,p.pos);p.st=n.st;p.term=n.term;p.out=n.out;continue
            n=s.execnode(a,inst,id,p.pos+0.001*(k+1));s.N[id]=n
            s.retarget(p,a,id)
    def dense(s,n,ps):
        if len(ps)!=1 or ps[0].term[0]!='cond' or n.st: raise Unsup('dense switch')
        C=ps[0];_,c,t,fl=C.term;tb=n.term[2]
        if c[0]!='cmp' or c[1] not in('u>','u<=') or c[3][0]!='c': raise Unsup('dense range')
        d=t if c[1]=='u>' else fl;e=c[2];k=0
        if e[0]=='b' and e[1]=='+' and e[3][0]=='c': k=-(e[3][1]-65536 if e[3][1]>0x7fff else e[3][1]);e=e[2]
        if e[0]=='b' and e[1]=='u-' and e[3][0]=='c': k=e[3][1];e=e[2]
        if e[0]=='pre': k=1 if e[1]=='--' else -1;e=e[2]
        C.term=('switch',e,(tb[0],tb[1],[(v+k)&0xffff for v in tb[2]])+tuple(tb[3:]),d);C.out=n.out
        s.gone=getattr(s,'gone',set())|{n.id}
    def retarget(s,p,a,b):
        t=p.term
        if t[0]=='jmp': p.term=('jmp',b)
        elif t[0]=='cond': p.term=('cond',t[1],b if t[2]==a else t[2],b if t[3]==a else t[3])
        elif t[0]=='switch': p.term=('switch',t[1],(t[2][0],[b if x==a else x for x in t[2][1]])+tuple(t[2][2:]))+tuple(b if x==a else x for x in t[3:])
    def isret(s,a,ps):
        """epilogue block: give each predecessor its own return value"""
        f=s.f;b=f.B[a]
        ms=[i.mnemonic for i in b.ins]
        if ms[-1] not in('ret','retf') or any(m not in('pop','mov','ret','retf') for m in ms): return False
        for i in b.ins:
            if i.mnemonic=='mov' and i.op_str!='sp, bp': return False
            if i.mnemonic=='pop' and i.op_str not in('si','di','bp'): return False
        inst,_=s.meet(a,ps[:1]);inst['stk']=[]
        n=s.execnode(a,inst);n.st=[];s.N[a]=n
        for k,p in enumerate(ps):
            v=s.retval(p)
            if v is not None:
                if p.term[0]=='jmp': p.st=v[1];p.term=('ret',v[0])
                else:
                    id=(a,p.id);q=Node(id,p.pos+0.0005);q.term=('ret',v[0]);q.out=p.out;s.N[id]=q;s.retarget(p,a,id)
        return True
    def retval(s,p):
        o=p.out;ax=o['R'].get('ax',('phi','ax'));dx=o['R'].get('dx',('phi','dx'))
        if ax[0]=='call' and dx[0]!='phi' and 'dx' not in o['used'] and (dx==('c',0) or dx[0]=='sgn'): pass
        elif ax[0]!='phi' and 'ax' in o['used'] and p.st and p.st[-1][0]=='=' and p.st[-1][1][0]=='v' and strip2(p.st[-1][2])==ax and not s.f.W[p.st[-1][1][1]]['uses']:
            s.f.ret=max(getattr(s.f,'ret',0),2);return p.st[-1][1],p.st
        elif ax[0]=='c' and 'ax' in o['used'] and p.st and p.st[-1][0]=='=' and p.st[-1][1][0]=='m' and bits(p.st[-1][1])==2 and strip2(p.st[-1][2])==ax and s.f.pt('ra',True):
            # return p->status = -24;
            lg=dx[0]!='phi' and 'dx' not in o['used'] and (dx[0]=='sgn' or dx[0]=='c')
            s.f.ret=max(getattr(s.f,'ret',0),4 if lg else 2);return ('asg',p.st[-1][1],p.st[-1][2]),p.st[:-1]
        elif ax[0]!='phi' and 'ax' in o['used'] and p.term[0]=='cond' and s.f.pt('rl',True) and any(x and x[0]=='asg' and x[1][0]=='m' and x[1][1][0]=='l' and x[1][2]==2 and strip2(x[2])==ax for x in walk(p.term[1])):
            # if ((r = f()) != 1) return r;
            lv=next(x[1] for x in walk(p.term[1]) if x and x[0]=='asg' and x[1][0]=='m' and x[1][1][0]=='l' and strip2(x[2])==ax)
            s.f.ret=max(getattr(s.f,'ret',0),2);return lv,p.st
        elif ax[0]!='phi' and 'ax' in o['used'] and p.term[0]=='jmp' and p.st and p.st[-1][0]=='=' and p.st[-1][1][0]=='m' and p.st[-1][1][1][0]=='l' and p.st[-1][1][1][1]>0x8000 and p.st[-1][1][2]==2 and strip2(p.st[-1][2])==ax and s.f.pt('rk',True):
            s.f.ret=max(getattr(s.f,'ret',0),2);return p.st[-1][1],p.st
        elif ax[0]=='phi' or 'ax' in o['used']: return None
        x=s.x;x.st=list(p.st);x.done=o['done']
        x.V={}
        for st in p.st:
            if st[0] in('=','op=','inc','dec'):
                k=strip(st[1]) if st[1][0]=='v' else strip(st[1][1]);x.V[k]=x.V.get(k,0)
        e=ax
        if dx[0]!='phi' and 'dx' not in o['used']:
            m=merge(dx,ax)
            if m is not None: e=m
        if e[0]=='ab': e=('ch',e[1]);s.f.retc=1
        if any(y[0]=='phi' for y in walk(e)): return None
        if bits(e)<4 and e[0]!='call': s.f.ret16=1
        s.f.ret=max(getattr(s.f,'ret',0),4 if bits(e)==4 else 1 if e[0]=='ch' else 2)
        return x.cons(e),x.st
    def simplify(s):
        s.simplify1(True);s.simplify1(False)
    def simplify1(s,only):
        ch=True
        while ch:
            ch=False
            for B in list(s.N.values()):
                if B.id not in s.N or B.term[0]!='cond' or B.st or B.id==s.f.start: continue
                ps=s.preds(B.id)
                if len(ps)!=1: continue
                a0=B.id if not isinstance(B.id,tuple) else B.id[0]
                if not isinstance(B.id,tuple) and any(q not in s.N and q not in getattr(s,'gone',()) for q in s.f.B[a0].pred): continue
                A=ps[0]
                if A is B or A.term[0]!='cond' or A.term[3]!=B.id or A.term[2]==B.id: continue
                _,ca,ta,fa=A.term;_,cb,tb,fb=B.term
                r=s.long(A,B)
                if r: 
                    if r=='wait': continue
                    A.term=r
                elif only: continue
                elif ta==tb: A.term=('cond',('or',ca,cb),ta,fb)
                elif ta==fb: A.term=('cond',('and',cnot(ca),cb),tb,fb)
                else: continue
                A.out=B.out;s.gone=getattr(s,'gone',set())|{B.id};del s.N[B.id];ch=True
    def chains(s):
        for A in sorted(s.N.values(),key=lambda n:n.pos):
            if A.id not in s.N or A.term[0]!='cond': continue
            c=A.term[1]
            if c[0]!='cmp' or c[1]!='==' or len(c)<6 or c[5]!='sw0': continue
            L=[A];cs=[(c[3][1],A.term[2])];last=A
            while True:
                B=s.N.get(last.term[3])
                if B is None or B.st or B.term[0]!='cond' or len(s.preds(B.id))!=1: break
                q=B.term[1]
                if q[0]!='cmp' or len(q)<6 or q[5]!='sw1' or q[1] not in('==','!='): break
                L.append(B);last=B
                if q[1]=='!=': cs.append((q[3][1],B.term[3]));break
                cs.append((q[3][1],B.term[2]))
            if len(L)<2: continue
            d=last.term[3] if last.term[1][1]=='==' else last.term[2]
            A.term=('switch',c[2],('cmp',[t for _,t in cs],[v for v,_ in cs],0,0),d,1)
            for B in L[1:]: s.gone=getattr(s,'gone',set())|{B.id};del s.N[B.id]
    def unjump(s):
        for B in list(s.N.values()):
            if B.id not in s.N or B.st or B.term[0]!='jmp': continue
            ps=s.preds(B.id)
            if len(ps)!=1: continue
            A=ps[0]
            if A is B or A.term[0]!='cond' or A.term[3]!=B.id or A.term[2]==B.id: continue
            T=s.N.get(A.term[2])
            if T is None: continue
            between=[n for n in s.N.values() if A.pos<n.pos<T.pos]
            if between!=[B]: continue
            if isinstance(B.id,int) and any(q not in s.N and q not in getattr(s,'gone',()) for q in s.f.B[B.id].pred): continue
            A.term=('cond',cnot(A.term[1]),B.term[1],T.id)
            s.gone=getattr(s,'gone',set())|{B.id};del s.N[B.id]
    def retmerge(s):
        def org(x):
            n=s.N.get(x)
            if n is None or n.st or n.term[0]!='ret' or len(s.preds(x))!=1: return None
            if isinstance(x,tuple): return x[0],n.term[1]
            b=s.f.B[x]
            return (b.ins[0].operands[0].imm,n.term[1]) if len(b.ins)==1 and b.ins[0].mnemonic=='jmp' else None
        ch=True
        while ch:
            ch=False
            for A in list(s.N.values()):
                if A.id not in s.N or A.term[0]!='cond': continue
                B=s.N.get(A.term[2])
                if B is None or B is A or B.st or B.term[0]!='cond' or len(s.preds(B.id))!=1: continue
                a,b=org(A.term[3]),org(B.term[3])
                if a is None or a!=b or not s.f.pt('rm%s'%(B.id if isinstance(B.id,int) else B.id[0]),True): continue
                g=A.term[3];A.term=('cond',('and',A.term[1],B.term[1]),B.term[2],B.term[3]);A.out=B.out
                s.gone=getattr(s,'gone',set())|{g,B.id};del s.N[g];del s.N[B.id];ch=True;break
    def long(s,A,B):
        ca,ta=A.term[1:3];cb,tb,fb=B.term[1:]
        if ca[0]!='cmp' or cb[0]!='cmp' or ca[4]!=2 or cb[4]!=2: return None
        nh=s.nh
        ps=s.preds(A.id)
        if len(ps)==1 and ps[0].term[0]=='cond' and not A.st and ps[0].term[3]==A.id:
            cp=ps[0].term[1]
            if cp[0]=='cmp' and cp[4]==2 and same(nh(cp[2]),nh(ca[2])) and same(cp[3],ca[3]) and not(same(nh(ca[2]),nh(cb[2])) and same(ca[3],cb[3])): return 'wait'
        if same(nh(ca[2]),nh(cb[2])) and same(ca[3],cb[3]):
            # two tests of the high words: look at what follows
            C=s.N.get(fb)
            if C is not None and C.term[0]=='cond' and not C.st and C.term[1][0]=='cmp' and len(s.preds(C.id))==1:
                cc=C.term[1];m1=s.mg(ca[2],cc[2]);m2=s.mg(ca[3],cc[3])
                if m1 and m2:
                    ev=lambda op,rel:{'<':rel<0,'<=':rel<=0,'>':rel>0,'>=':rel>=0,'==':rel==0,'!=':rel!=0}[op.lstrip('us')]
                    out={}
                    for h in(-1,0,1):
                        for l in(-1,0,1):
                            out[h,l]=ta if ev(ca[1],h) else tb if ev(cb[1],h) else C.term[2] if ev(cc[1],l) else C.term[3]
                    sg='u' if ca[1][0]=='u' or cb[1][0]=='u' else ''
                    for op in('<','<=','>','>=','==','!='):
                        if all(out[h,l]==(C.term[2] if ev(op,h or l) else C.term[3]) for h,l in out):
                            B.term=('cond',('cmp',(sg if op not in('==','!=') else '')+op,m1,m2,4),C.term[2],C.term[3])
                            B.st=[];s.gone=getattr(s,'gone',set())|{C.id};del s.N[C.id];B.out=C.out
                            return B.term
            return None
        if ca[3]==cb[3]==('c',0) and ca[1] in('==','!='): return None
        bb=s.f.B.get(B.id) if isinstance(B.id,int) else None
        if ca[1]=='!=' and bb is not None and len(bb.ins)>1 and bb.ins[0].mnemonic=='mov' and bb.ins[1].mnemonic=='cmp' and ca[2][0]=='m': return None
        m1=s.mg(ca[2],cb[2]);m2=s.mg(ca[3],cb[3])
        if m1 is None or m2 is None: return None
        if ca[1]=='!=' and cb[1]=='==' and ta==fb: return ('cond',('cmp','==',m1,m2,4),tb,fb)
        if ca[1]=='!=' and cb[1]=='!=' and ta==tb: return ('cond',('cmp','!=',m1,m2,4),tb,fb)
        if ca[1] in('>','<','u>','u<') and cb[1][0]=='u':
            sg='u' if ca[1][0]=='u' else ''
            return ('cond',('cmp',sg+cb[1][1:],m1,m2,4),tb,fb)
        return None
    def nh(s,x):
        """the value without the assignments made on the way"""
        def f(e):
            if e and e[0]=='asg': return strip2(e[1])
            r=tuple(f(y) if isinstance(y,tuple) else y for y in e);return r
        if x[0]=='hi' and x[1][0]=='asg' and x[1][1][0]=='m': return ('m',addr_plus(x[1][1][1],2),2,0)
        return f(x)
    def mg(s,h,l):
        if h[0]=='hi' and l[0]=='lo' and same(s.nh(h[1]),s.nh(l[1])): return h[1]
        if h[0]=='sgn' and same(s.nh(h[1]),s.nh(l)): return ('sx32',h[1])
        if h[0]=='sgn' and h[1][0]=='asg' and same(h[1][1],l): return ('sx32',h[1])
        if h[0]=='hi' and h[1][0]=='c32v' and same(h[1][1],l): return h[1]
        if h[0]=='asg' or l[0]=='asg': return None
        if h[0]=='hi' and h[1][0]=='asg' and l[0]=='m' and same(h[1][1][1],l[1]): return h[1]
        return merge(h,l)
    def ternish(s,J,X,Y):
        """do the two arms load their value the way ?: does (dx before ax, or constants)?"""
        def t(n):
            b=s.f.B.get(n.id)
            if b is None: return False
            L=[i for i in b.ins if i.mnemonic!='jmp']
            if len(L)==2 and L[0].op_str.startswith('dx, ') and L[1].op_str.startswith('ax, ') and all(i.mnemonic=='mov' for i in L): return True
            if len(L)==1 and L[0].mnemonic=='mov' and L[0].op_str.startswith('ax, ') and J in s.f.B and s.f.B[J].ins[0].mnemonic=='push' and s.f.B[J].ins[0].op_str=='ax': return True
            return len(L)==1 and (L[0].op_str=='ax, ax' or L[0].op_str.startswith('ax, ') and L[0].operands[1].type==X86_OP_IMM)
        return s.f.pt('tp%x_%s'%(J,X.id if isinstance(X.id,int) else X.id[0]),t(X) and t(Y))
    def arm(s,n):
        if getattr(n,'tv',False): return True
        b=s.f.B.get(n.id)
        if b is None or n.term[0]!='jmp' or n.st: return False
        L=[i for i in b.ins if i.mnemonic not in('jmp','les')]
        if len(L)==2 and L[0].op_str.startswith('dx, ') and L[1].op_str.startswith('ax, ') and all(i.mnemonic=='mov' for i in L): return True
        return len(L)==1 and (L[0].op_str=='ax, ax' or L[0].op_str.startswith('ax, ') and L[0].operands[1].type==X86_OP_IMM)
    def nest(s,J):
        ps=s.preds(J)
        if len(ps)<3 or not all(s.arm(p) for p in ps) or not s.f.pt('nt%x'%J,True): return
        did=True
        while did and len(s.preds(J))>2:
            did=False;ps=s.preds(J)
            for X in ps:
                for Y in ps:
                    if X.pos<Y.pos and s.ternary(J,(X,Y),True): did=True;break
                if did: break
            if did: s.simplify()
    def ternary(s,J,ps=None,nest=False):
        ps=ps or s.preds(J)
        if len(ps)!=2: return False
        X,Y=ps
        if X.term[0]!='jmp' or Y.term[0]!='jmp': return False
        if X.out.get('cleaned') or s.f.pt('tn%x'%J): return False
        cx,cy=s.preds(X.id),s.preds(Y.id)
        if len(cx)!=1 or len(cy)!=1 or cx[0] is not cy[0]: return False
        C=cx[0]
        if C.term[0]!='cond' or {C.term[2],C.term[3]}!={X.id,Y.id}: return False
        if X.out['stk']!=Y.out['stk'] or X.out['stk']!=C.out['stk']: return False
        def val(n,regs):
            x=s.x;x.st=[list(q) for q in n.st];x.done=n.out['done'];x.V={}
            R=n.out['R']
            if regs==2:
                e=merge(R['dx'],R['ax'])
                if e is None: raise Unsup('tern32')
            else: e=R['ax']
            if any(y[0]=='phi' for y in walk(e)): raise Unsup('tern phi')
            e=x.cons(e)
            if x.st: return None
            return e
        # does the join want dx too?
        for regs in(1,2):
            if regs==2 and (X.out['R']['dx'][0]=='phi' or Y.out['R']['dx'][0]=='phi'): continue
            try: ex,ey=val(X,regs),val(Y,regs)
            except Unsup: continue
            if ex is None or ey is None: return False
            t,fl=(ex,ey) if C.term[2]==X.id else (ey,ex)
            c=C.term[1]
            # the fall-through arm was the first one written
            if ex[0]=='ab' and ey[0]=='ab':
                e=('ab',('tern',cnot(c),fl[1],t[1]),None)
            else: e=('tern',cnot(c),fl,t)
            if nest:
                if C.st or ex[0]=='ab': return False
                if regs==1 and 'dx' in s.f.livein[J] and X.out['R']['dx']!=Y.out['R']['dx']: continue
                o=dict(X.out);R=o['R']=dict(X.out['R'])
                for r in R:
                    if X.out['R'].get(r)!=Y.out['R'].get(r) and R[r][0]!='v': R[r]=('phi',r)
                if regs==1: R['ax']=e
                else: R['ax']=('lo',e);R['dx']=('hi',e)
                C.term=('jmp',J);C.out=o;C.tv=True;s.gone=getattr(s,'gone',set())|{X.id,Y.id};del s.N[X.id];del s.N[Y.id];return True
            inst,_=s.meet(J,[X]);R=inst['R'];inst['stk']=X.out['stk']
            for r in R:
                if X.out['R'].get(r)!=Y.out['R'].get(r) and R[r][0]!='v': R[r]=('phi',r)
            if regs==1: R['ax']=e
            else: R['ax']=('lo',e);R['dx']=('hi',e)
            inst['used']-={'ax','dx'}
            inst['done'].update(Y.out['done'])
            saved=(C.st,C.term,C.out)
            try:
                if s.isepi(J):
                    s.f.ret=max(getattr(s.f,'ret',0),4 if regs==2 else 2)
                    C.term=('ret',e if e[0]!='ab' else ('ch',e[1]))
                    n=None
                else: n=s.execnode(J,inst)
            except Unsup as er:
                if 'phi dx' in str(er) and regs==1: continue
                if regs==1: continue
                raise
            if n is not None:
                # calls inside the arms are now part of the expression
                C.st=C.st+n.st;C.term=n.term;C.out=n.out
            s.gone=getattr(s,'gone',set())|{X.id,Y.id,J}
            del s.N[X.id];del s.N[Y.id]
            return True
        return False
    def isepi(s,a):
        return all(i.mnemonic in('pop','ret','retf') or i.op_str=='sp, bp' for i in s.f.B[a].ins)
# ---------------------------------------------------------------- structure and C text
class Render:
    def __init__(s,f,dec,ctx,name):
        s.f=f;s.d=dec;s.ctx=ctx;s.name=name;s.lab=set();s.G={};s.L={};s.P={};s.X={};s.need=set()
        s.webs={};s.wn=0
        s.pbase=6 if getattr(f,'far',True) else 4
    # -- region walker
    def go(s):
        N=sorted(s.d.N.values(),key=lambda n:n.pos)
        if getattr(s.f,'ret',0) in(1,2):
            for n in N:
                if n.term[0] in('jmp','ret') and n.st and n.st[-1][0]=='expr' and n.out and n.out['R'].get('ax')==strip2(n.st[-1][1]):
                    if n.term==('ret',None) or n.term[0]=='jmp' and n.term[1] in s.d.N and s.d.N[n.term[1]].term==('ret',None) and not s.d.N[n.term[1]].st: n.term=('ret',n.st.pop()[1])
        def thr(t):
            k=0
            while k<9 and t in s.d.N and not s.d.N[t].st and s.d.N[t].term[0]=='jmp': t=s.d.N[t].term[1];k+=1
            return t
        for n in N:
            if n.term[0]=='switch': n.term=('switch',n.term[1],(n.term[2][0],[thr(x) for x in n.term[2][1]])+tuple(n.term[2][2:]),thr(n.term[3]))
        # reachable only
        seen=set();st=[s.f.start]
        while st:
            a=st.pop()
            if a in seen: continue
            seen.add(a);st+=targets(s.d.N[a]) if a in s.d.N else []
        N=[n for n in N if n.id in seen]
        # loops entered at their test from several places: put the test first, as while() does
        for _ in range(20):
            ix={n.id:k for k,n in enumerate(N)};mv=None
            for k,T_ in enumerate(N):
                if T_.st or T_.term[0]!='cond' or not isinstance(T_.term[2],(int,tuple)) or T_.term[2] not in ix: continue
                h=ix[T_.term[2]]
                if not 0<h<k or k+1>=len(N) or T_.term[3]!=N[k+1].id: continue
                p=N[h-1]
                if N[h].id in targets(p) or p.term==('jmp',T_.id): continue
                if any(h!=ix.get(x) and False for x in ()): continue
                if any(ix[q.id]<h or ix[q.id]>k for q in N if N[h].id in targets(q)): continue
                if s.f.pt('ro%s'%(T_.id if isinstance(T_.id,int) else T_.id[0]),False): mv=(h,k);break
            if not mv: break
            h,k=mv;T_=N[k];x=N[k-1]
            T_.term=('cond',cnot(T_.term[1]),T_.term[3],T_.term[2]);N[h:k+1]=[T_]+N[h:k]
        s.N=N;s.ix={n.id:k for k,n in enumerate(N)}
        s.pr={n.id:[] for n in N}
        for n in N:
            for t in targets(n):
                if t not in s.pr: raise Unsup('missing node')
                s.pr[t].append(s.ix[n.id])
        s.indup=[];s.xj=set()
        for a in s.f.deadj:
            for x in s.dead(a) or ():
                n=s.d.N.get(x)
                if n is not None and x in s.ix and s.dupable(n): s.xj.add(x)
                if 0 and (n.term[0]=='ret' and (n.st or n.term[1] is not None) or n.term[0]=='jmp' and n.st) and len(n.st)<=4: s.xj.add(x)
        for n in N:
            if not n.st and n.term[0]=='jmp' and isinstance(n.id,int):
                t=n.term[1];p=[q for q in s.d.N.values() if n.id in targets(q) and q.id in s.ix]
                if t in s.ix and len(p)==1 and p[0].term[0]=='cond' and s.dupable(s.d.N[t]) and s.ix[t]>s.ix[n.id]+1 and s.f.pt('xl%s'%s.lname(t),s.f.pt('XL',False)): s.xj.add(t)
        s.types()
        for _ in range(3):
            old=set(s.lab);s.emitted=set();body=s.seq(0,len(N),None,None,None,set())
            if s.lab==old: break
        return s.wrap(body)
    def jump(s,t,j,fol,brk,cont):
        """text for a jump to node t from the end of a statement list"""
        if t==fol or fol is None and s.ix[t]==j: return []
        if t==brk: return ['break;']
        if t==cont: return ['continue;']
        n=s.d.N[t]
        if n.term[0]=='ret' and not n.st: return [s.ret(n)]
        if t in s.xj and s.f.pt('xg%s'%s.lname(t),True): return s.dupl(t,brk,cont)
        s.lab.add(t);return ['goto L%s;'%s.lname(t)]
    def dupable(s,n): return (n.term[0]=='ret' and (n.st or n.term[1] is not None) or n.term[0]=='jmp' and bool(n.st)) and len(n.st)<=4
    def dupl(s,t,brk,cont,j=-1,fol=None):
        """the statements at t written again: cross-jumping had merged the copies and left a dead jump behind"""
        n=s.d.N[t]
        if t in s.indup: s.lab.add(t);return ['goto L%s;'%s.lname(t)]
        s.indup.append(t)
        try:
            if n.term[0]=='ret': return s.stm(n.st)+[s.ret(n)]
            return s.stm(n.st)+s.jump(n.term[1],j,fol,brk,cont)
        finally: s.indup.pop()
    def dead(s,t):
        """targets of unreachable jumps in front of t (a then-part or case that ended with its own jump)"""
        def thr(t):
            k=0
            while k<9 and t in s.d.N and not s.d.N[t].st and s.d.N[t].term[0]=='jmp': t=s.d.N[t].term[1];k+=1
            return t
        L=s.f.deadj.get(t) if isinstance(t,int) else None
        if not L: return None
        o=[]
        for x in L:
            x=thr(x)
            if x not in s.ix:
                p=t if x<t else x
                y=[n for n in s.N if (n.pos if isinstance(n.pos,int) else n.pos[0])>=x] if x>t else []
                x=y[0].id if y else x
            o.append(x)
        return o
    def lname(s,t): return ('%x'%t) if not isinstance(t,tuple) else 'd%d'%s.ix[t]
    def ret(s,n):
        return 'return;' if n.term[1] is None else 'return %s;'%s.ex(n.term[1])
    def seq(s,i,j,fol,brk,cont,loops):
        o=[];N=s.N
        while i<j:
            b=N[i]
            back=[k for k in s.pr[b.id] if k>=i and k<j]
            if b.id in s.lab and b.id not in s.emitted: o.append('L%s:;'%s.lname(b.id));s.emitted.add(b.id)
            if back and b.id not in loops:
                k=max(back);L=N[k];ex=N[k+1].id if k+1<len(N) else None;lp=loops|{b.id}
                if L.term[0]=='cond' and L.term[2]==b.id:
                    c=L.term[1]
                    if k==i:
                        o+=['do {']+s.stm(b.st)+['} while (%s);'%s.cnd(c)]
                    else:
                        body=s.seq(i,k,L.id,ex,None if L.st else L.id,lp);
                        if L.id in s.lab: body.append('L%s:;'%s.lname(L.id))
                        o+=['do {']+body+s.stm(L.st)+['} while (%s);'%s.cnd(c)]
                    o+=s.after(L.term[3],k,j,fol,brk,cont)
                    i=k+1;continue
                if L.term[0]=='jmp':
                    if b.term[0]=='cond' and not b.st and b.term[2] in(ex,) and ex is not None and k>i:
                        body=s.seq(i+1,k+1,b.id,ex,b.id,lp)
                        o+=['while (%s) {'%s.cnd(cnot(b.term[1]))]+body+['}']
                    else:
                        body=s.seq(i,k+1,b.id,ex,b.id,lp)
                        o+=['for (;;) {']+body+['}']
                    i=k+1;continue
            o+=s.stm(b.st);t=b.term
            if t[0]=='ret':
                if not(i==len(N)-1 and t[1] is None): o.append(s.ret(b))
                i+=1;continue
            if t[0]=='jmp':
                m=s.ix[t[1]]
                if m==i+1: i+=1;continue
                # while loop entered at its test
                if i+1<m<j:
                    h=N[i+1];bk=[k for k in s.pr[h.id] if k>=m and k<j]
                    if bk and N[max(bk)].term[0]=='cond' and max(bk)==m and N[m].term[2]==h.id:
                        T=N[m];ex=N[m+1].id if m+1<len(N) else None
                        c=T.term[1];lp=loops|{h.id,T.id}
                        inc=None
                        q=m-1
                        if q>i+1 and N[q].term==('jmp',T.id) and len(s.pr[N[q].id])>=2 and N[q].st and len(N[q].st)<=2: inc=N[q]
                        if inc:
                            body=s.seq(i+1,q,inc.id,ex,inc.id,lp)
                            head='for (; %s; %s) {'%(s.cnd(c),', '.join(x.rstrip(';') for x in s.stm(inc.st)))
                            if T.st or T.id in s.lab: head=None
                        else: head=None
                        if head is None:
                            body=s.seq(i+1,m,T.id,ex,T.id,lp);head='while (%s) {'%s.cnd(c)
                        if T.st:
                            tx=[x.rstrip(';') for x in s.stm(T.st)];head='while (%s) {'%s.pre(tx,c)
                        if T.id in s.lab: body.append('L%s:;'%s.lname(T.id))
                        o+=[head]+body+['}'];o+=s.after(T.term[3],m,j,fol,brk,cont);i=m+1;continue
                o+=s.jump(t[1],j,fol,brk,cont) if i+1==j else s.jump(t[1],-1,None,brk,cont)
                i+=1;continue
            if t[0]=='cond':
                c=t[1];T=s.ix[t[2]];F=s.ix[t[3]]
                if F==i+1<j and T!=i+2 and not N[F].st and N[F].term[0]=='jmp' and len(s.pr[t[3]])==1 and N[F].id not in s.lab and s.f.pt('fj%s'%s.lname(b.id),False):
                    y=s.jump(N[F].term[1],-1,None,brk,cont)
                    o+=['if (%s) {'%s.cnd(cnot(c))]+y+['}']+(s.jump(t[2],j,fol,brk,cont) if i+2==j else s.jump(t[2],-1,None,brk,cont));i+=2;continue
                if F==i+1<j<len(N) and not(i<T<j) and N[j].id!=t[2]:
                    dj=s.dead(N[j].id)
                    if dj and dj[-1]==t[2] and s.f.pt('dk%s'%s.lname(b.id),True):
                        a=s.seq(i+1,j,t[2],brk,cont,loops)
                        o+=['if (%s) {'%s.cnd(cnot(c))]+a+['}']+(s.dupl(t[2],brk,cont,j,fol) if t[2] in s.xj else s.jump(t[2],-1,None,brk,cont));i=j;continue
                if F!=i+1:
                    # fall-through moved: explicit
                    o+=['if (%s) {'%s.cnd(c)]+(s.jump(t[2],-1,None,brk,cont) or [';'])+['}']+(s.jump(t[3],j,fol,brk,cont) if i+1==j else s.jump(t[3],-1,None,brk,cont));i+=1;continue
                if t[2]==fol and T!=j: T=j
                # test repeated at the bottom of the loop
                if i+1<j and T>i+1:
                    h=N[i+1];bk=[k for k in s.pr[h.id] if k>=i+1 and k<min(T,j)]
                    if bk:
                        k=max(bk);L=N[k]
                        if L.term[0]=='cond' and L.term[2]==h.id and same(L.term[1],cnot(c)) and (T==k+1):
                            ex=t[2];lp=loops|{h.id}
                            q=k
                            isf=k>i+1 and len(s.pr[L.id])>=2 and L.st and len(s.stm(L.st))<=2;body=s.seq(i+1,k,L.id,ex,L.id if isf or not L.st else None,lp) if k>i+1 else []
                            hd='while (%s) {'%s.cnd(cnot(c))
                            if L.id in s.lab: body.append('L%s:;'%s.lname(L.id))
                            tail=s.stm(L.st)
                            if k>i+1 and len(s.pr[L.id])>=2 and tail and len(tail)<=2: hd='for (; %s; %s) {'%(s.cnd(cnot(c)),', '.join(x.rstrip(';') for x in tail));tail=[]
                            o+=[hd]+body+tail+['}'];i=k+1;continue
                if i<T<j and N[T].term[0]=='cond':
                    h=s.ix[N[T].term[2]]
                    if i+1<h<T and N[h-1].term==('jmp',N[T].id) and N[h].id not in loops:
                        a=s.seq(i+1,h,N[T].id,brk,cont,loops);o+=['if (%s) {'%s.cnd(cnot(c))]+a+['}']
                        ex=N[T+1].id if T+1<len(N) else None;lp=loops|{N[h].id,N[T].id}
                        body=s.seq(h,T,N[T].id,ex,N[T].id,lp);tx=[x.rstrip(';') for x in s.stm(N[T].st)]
                        if N[T].id in s.lab: body.append('L%s:;'%s.lname(N[T].id))
                        o+=['while (%s) {'%s.pre(tx,N[T].term[1])]+body+['}'];o+=s.after(N[T].term[3],T,j,fol,brk,cont);i=T+1;continue
                if i<T<=j and not(T==j and fol is not None and t[2]!=fol):
                    if T==i+1: o.append('if (%s) ;'%s.cnd(c));i+=1;continue
                    P=N[T-1];M=None
                    if T<j and P.term[0]=='jmp' and T-1>=i+1:
                        mt=P.term[1];M=s.ix[mt]
                        if mt==fol: M=j
                        elif M<=T or M>j or M==j and fol is not None: M=None
                        elif mt in(brk,cont) and M!=j: M=None
                        if M is not None and any(N[T].id in targets(N[k]) for k in range(i+1,T)): M=None
                    if T<j and M is None:
                        dj=s.dead(N[T].id)
                        if dj and dj[-1] in s.xj and any(dj[-1] in targets(N[k]) and N[k].term[0]=='cond' for k in range(i+1,T)): dj=None
                        if dj and s.f.pt('dj%s'%s.lname(N[T].id),True):
                            if dj[-1]==fol: M=j
                            elif s.f.noopt and j==len(N) and dj[-1] not in s.ix and isinstance(dj[-1],int) and dj[-1]>=max(i_.address for i_ in s.f.B[s.f.order[-1]].ins[:1]): M=j
                            elif dj[-1] in s.ix and T<s.ix[dj[-1]]<=j and (s.ix[dj[-1]]<j or fol is None): M=s.ix[dj[-1]]
                    if M is not None:
                        dj=s.dead(N[T].id);xj=dj and P.term[0]=='jmp' and dj[-1]==P.term[1] and s.f.pt('dx%s'%s.lname(N[T].id),True)
                        a=s.seq(i+1,T,N[M].id if M<len(N) and M!=j else (N[j].id if j<len(N) and fol is None else fol),brk,cont,loops)
                        if xj:
                            y=s.jump(P.term[1],-1,None,brk,cont)
                            if not(a and a[-1]==y[0]): a=a+y
                        e=s.seq(T,M,(fol if M==j else N[M].id),brk,cont,loops)
                        o+=['if (%s) {'%s.cnd(cnot(c))]+a+(['} else {']+e if e else [])+['}'];i=M;continue
                    if T-i>1:
                        ol=set(s.lab);jm=s.jump(t[2],-1,None,brk,cont)
                        if jm and not jm[0].startswith('goto'):
                            if s.f.pt('u%s'%s.lname(b.id)): o+=['if (%s) {'%s.cnd(c)]+jm+['}'];i+=1;continue
                        else: s.lab=ol
                    a=s.seq(i+1,T,(fol if T==j else N[T].id),brk,cont,loops)
                    o+=['if (%s) {'%s.cnd(cnot(c))]+a+['}'];i=T;continue
                jm=s.jump(t[2],-1,None,brk,cont)
                if i+1<j and s.f.pt('n%s'%s.lname(b.id)):
                    a=s.seq(i+1,j,fol,brk,cont,loops);o+=['if (%s) {'%s.cnd(cnot(c))]+a+['}'];i=j
                    if t[2]!=fol: o+=jm
                    continue
                o+=['if (%s) {'%s.cnd(c)]+(jm or [';'])+['}'];i+=1;continue
            if t[0]=='switch':
                kind,tg,vals=t[2][:3];dflt=t[3];sw=['switch (%s) {'%s.ex(t[1])]
                if bits(t[1])==4: sw=['switch (%s) {'%s.e32(t[1],'l')]
                T=sorted({s.ix[x] for x in tg if s.ix[x]>i});D=s.ix[dflt]
                E=s.swexit(i,T or [i+1],D,j)
                if E<j and E<len(N) and N[E].id in s.xj and N[E].term==('jmp',N[E+1].id if E+1<len(N) else None) and s.f.pt('sx%s'%s.lname(b.id),True): E+=1
                if E<=i: raise Unsup('switch layout')
                ets=N[E].id if E<len(N) else None
                heads=sorted({q for q in T+[D] if i<q<E})
                if heads and heads[0]!=i+1:
                    if E>i+1: raise Unsup('switch layout')
                for n_,h in enumerate(heads):
                    for x,v in zip(tg,vals):
                        if s.ix[x]==h and not(kind=='dense' and x==dflt): sw.append('case %s:'%s.cv(v))
                    if h==D: sw.append('default:')
                    nx=heads[n_+1] if n_+1<len(heads) else E
                    bod=s.seq(h,nx,N[nx].id if nx<E else ets,ets,cont,loops)
                    sw+=bod
                    lt=N[nx-1].term;dj=s.dead(N[nx].id) if nx<len(N) else None
                    if dj and bod and dj[-1]==ets and bod[-1]!='break;': bod=bod+['break;'];sw.append('break;')
                    if lt==('jmp',ets) and (not bod or bod[-1]!='break;'): sw.append('break;')
                out=[x for x in dict.fromkeys(tg) if not i<s.ix[x]<E and not(kind=='dense' and x==dflt)]
                if out or not i<D<E and D!=E:
                    if heads and not(sw[-1].startswith(('break;','continue;','return','goto'))): sw.append('break;')
                    for x in out:
                        sw+=['case %s:'%s.cv(v) for y,v in zip(tg,vals) if y==x]
                        if x==dflt: sw.append('default:')
                        sw+=s.jump(x,-1,None,ets,cont) or ['break;']
                    if D!=E and not i<D<E and dflt not in out: sw+=['default:']+(s.jump(dflt,-1,None,ets,cont) or ['break;'])
                if sw[-1].endswith(':'): sw.append('break;')
                o+=sw+['}'];i=E
                if E==j and fol is not None and ets!=fol and ets is not None: o+=s.jump(ets,-1,None,brk,cont)
                continue
            raise Unsup('term')
        return o
    def cv(s,v): return ('%dL'%(v[1]-(1<<32) if v[1]>>31 else v[1])) if isinstance(v,tuple) else v if v<0x8000 else v-65536
    def swexit(s,i,T,D,j):
        # the join: farthest common jump target of the case bodies
        N=s.N;hi=max(T);c={}
        for k in range(i+1,hi+1):
            for t in targets(N[k]):
                if s.ix[t]>hi: c[s.ix[t]]=c.get(s.ix[t],0)+1
        if D>hi: c[D]=c.get(D,0)+1
        m=max(c,key=lambda q:(c[q],-q)) if c else None
        # case labels may lie outside the switch body; then the join is where most bodies jump to
        a={}
        for e in range(i+2,min(j,len(N)-1)+1):
            a[e]=sum(1 for k in range(i+1,e) for t in targets(N[k]) if s.ix[t]==e and k<e-1)
        if a:
            b=max(a,key=lambda q:(a[q],-q))
            if m is None and a[b]>1 or m is not None and a[b]>=max(3,2*c[m]) or m is not None and m>j and a[b]>0: return b
        if m is None: return min(len(N),hi+1,j) if hi+1<=j else j
        return min(m,j) if m<=j else j
    def after(s,t,k,j,fol,brk,cont):
        if s.ix[t]==k+1 and k+1<j: return []
        return s.jump(t,j,fol,brk,cont) if k+1==j else s.jump(t,-1,None,brk,cont)
    # -- statements
    def stm(s,st):
        o=[]
        st=list(st);k=0
        while k+1<len(st):
            a,b=st[k],st[k+1]
            if a[0]=='op=' and b[0]=='op=' and a[2]=='&' and b[2]=='|' and bits(a[1]) in(1,2) and same(a[1],b[1]) and a[3][0] in('c8','c'):
                m=a[3][1]^(255 if bits(a[1])==1 else 65535);m=0 if m==65535 else m;pos=(m&-m).bit_length()-1;w=m.bit_length()-pos;v=b[3];sh=0
                if m==((1<<w)-1)<<pos and m:
                    if v[0] in('c8','c'): r=c16(v[1]>>pos)
                    else:
                        if v[0] in('b8','b') and v[1]=='<<' and v[3][0]=='c' and v[3][1]==pos: v=v[2]
                        elif pos: v=None
                        r=None
                        if v is not None:
                            if v[0]=='lo8': v=v[1]
                            if v[0] in('b8','b') and v[1]=='&' and v[3][0] in('c','c8') and v[3][1]==(1<<w)-1: r=v[2]
                            elif v[0]=='bf' and v[3]==w: r=v
                    if r is not None:
                        if r[0]=='lo8': r=r[1]
                        st[k:k+2]=[['bf=',('bf',a[1],pos,w,'u'),r]]
            k+=1
        for q in st:
            if q[0]=='bf=': o.append('%s = %s;'%(s.bf(q[1]),s.ex(q[2])));continue
            if q[0]=='=': o.append(s.asg(q[1],q[2])+';')
            elif q[0]=='op=':
                lv=q[1];op={'u>>':'>>'}.get(q[2],q[2]);sz=bits(lv)
                if q[2] in('u%','u/'): o.append('%s %s= (unsigned)%s;'%(s.lv(lv),q[2][1],s.par(s.ex(q[3]))));continue
                if q[2]=='u>>' and lv[0]=='v' and sz==2 and lv[1] not in getattr(s,'uch',()): o.append('%s = ((unsigned)%s) >> %s;'%(s.lv(lv),s.lv(lv),s.ex(q[3])));continue
                o.append('%s %s= %s;'%(s.lv(lv,'u' if q[2]=='u>>' else 'p' if s.isptr(lv) else None),op,s.ex(q[3]) if sz<4 or bits(q[3])<4 else s.e32(q[3],'l')))
            elif q[0] in('inc','dec'): o.append(s.lv(q[1])+('++' if q[0]=='inc' else '--')+';')
            elif q[0]=='expr' and q[1][0]=='dt': o.append('if (%s) ;'%s.cnd(q[1][1]))
            elif q[0]=='expr': o.append(s.ex(q[1])+';')
            elif q[0]=='copy': 
                t='struct S%d'%q[3];s.X[t]=q[3];o.append('*(%s far *)%s = *(%s far *)%s;'%(t,s.par(s.e32(q[1],'p')),t,s.par(s.e32(q[2],'p'))))
            else: raise Unsup('stmt '+q[0])
        return o
    def isptr(s,lv): return lv[0]=='m' and lv[2]==4 and s.t32(lv)=='p'
    def asg(s,lv,e):
        n=bits(lv)
        if lv[0]=='v' and e[0]=='b' and n==2 and (len(e)>4 and e[1] in('/','%','u/','u%') or e[1]=='*' and e[3][0]=='c' and e[3][1] in(2,4,8,16,32,64,128,256)) and s.lv(lv)==s.ex(e[2]):
            return '%s %s= %s%s'%(s.lv(lv),e[1][-1],'(unsigned)' if e[1][0]=='u' else '',s.par(s.ex(e[3])))
        if n==4: return '%s = %s'%(s.lv(lv),s.e32(e,'p' if s.t32(lv)=='p' else 'l'))
        if lv[0]=='v' and e[0]=='b' and n==2 and (len(e)>4 and e[1] in('/','%','u/','u%') or e[1]=='*' and e[3][0]=='c' and e[3][1] in(2,4,8,16,32,64,128,256)) and s.lv(lv)==s.ex(e[2]):
            return '%s %s= %s%s'%(s.lv(lv),e[1][-1],'(unsigned)' if e[1][0]=='u' else '',s.par(s.ex(e[3])))
        if n==1:
            u=any(x[0]=='b8' and x[1] in '+&' and x[3]==('c8',255) for x in walk(e) if x);ch=0
            if e[0]=='lo8' and e[1][0]=='tern' and e[1][2:]==(('c',1),('c',0)): return '%s = (%s)'%(s.lv(lv),s.cnd(e[1][1],1))
            return '%s = %s'%(s.lv(lv,'u' if u else None),s.ex(e))
        return '%s = %s'%(s.lv(lv),s.ex(e))
    # -- types of 32-bit things
    def types(s):
        s.ptr=set();sizes={}
        def key(m):
            return strip(m[1])
        def vis(e,ctx=None):
            if not isinstance(e,(tuple,list)) or not e: return
            if e[0]=='f' and e[1][0] in('m','asg','post'): s.mark(e[1])
            if e[0]=='padd': s.mark(e[1])
            if e[0]=='psub': s.mark(e[1])
            if e[0]=='pdiff': s.mark(e[1]);s.mark(e[2])
            for x in e:
                if isinstance(x,(tuple,list)): vis(x)
        def al(e):
            if e[0]=='m':
                a=e[1]
                if a[0]=='l': s.L.setdefault(a[1],set()).add(e[2])
                elif a[0]=='g': s.G.setdefault(a[1],set()).add(e[2])
                elif a[0]=='gx': s.G.setdefault(a[1],set()).add(0)
                elif a[0]=='lx': s.L.setdefault(a[1],set()).add(0)
            elif e[0]=='al' or e[0]=='la': s.L.setdefault(e[1],set()).add(-1)
            elif e[0]=='alx': s.L.setdefault(e[1],set()).add(0)
            elif e[0]=='ag': s.G.setdefault(e[1],set()).add(-1)
            elif e[0]=='agx': s.G.setdefault(e[1],set()).add(0)
            elif e[0]=='v' and e[1] not in s.webs: s.webs[e[1]]=None
        s.uch=set();s.shape={}
        s.shapes={}
        for n in s.N:
            for q in n.st+[list(n.term)]:
                for x in q[1:]:
                    if isinstance(x,tuple):
                        for y in walk(x):
                            if y and y[0]=='call' and isinstance(y[1],str):
                                sh=tuple('c' if a[0]=='ch' else 'l' if bits(a)==4 else 'i' for a in y[2]);L=s.shapes.setdefault(y[1],[])
                                if sh not in L: L.append(sh)
        for L in s.shapes.values(): L.sort(key=lambda z:'c' not in z)
        def us(e):
            if e[0]=='zx' and e[1][0]=='m' and e[1][1][0]=='l': s.uch.add(e[1][1][1])
            if e[0]=='zx' and e[1][0]=='v': s.uch.add(e[1][1])
            if e[0]=='b8' and e[1]=='+' and e[3]==('c8',255):
                for x in walk(e[2]):
                    if x[0]=='m' and x[1][0]=='l': s.uch.add(x[1][1])
                    if x[0]=='v': s.uch.add(x[1])
            if e[0]=='cmp' and e[1][0]=='u' and e[4]==1:
                for x in(e[2],e[3]):
                    if x[0]=='m' and x[1][0]=='l': s.uch.add(x[1][1])
                    if x[0]=='v': s.uch.add(x[1])
        for n in s.N:
            for q in n.st+[list(n.term)]:
                for x in q[1:]:
                    if isinstance(x,tuple) :
                        for y in walk(x):
                            if y and isinstance(y[0],str): us(y)
        for n in s.N:
            for q in n.st+[list(n.term)]:
                if q[0]=='=' and q[2][0] in('ag','al','agx','alx') : s.mark(q[1])
                for x in q[1:]:
                    if isinstance(x,tuple):
                        for y in walk(x):
                            if y and isinstance(y[0],str): al(y);vis(y)
    def mark(s,e):
        while e[0] in('asg','post','pre','postop'): e=e[1] if e[0]=='asg' else e[2] if e[0] in('post','pre') else e[2]
        if e[0]=='m' and e[1][0] in('l','g'): s.ptr.add(e[1])
    def t32(s,e):
        if e[0]=='m':
            if e[1][0] in('l','g'): return 'p' if e[1] in s.ptr else 'l'
            return 'p' if getattr(s,'fp',False) else 'l'
        if e[0] in('ag','al','agx','alx','af','padd','psub'): return 'p'
        if e[0]=='comma': return s.t32(e[2])
        if e[0]=='asg': return s.t32(e[1])
        if e[0] in('post','postop'): return s.t32(e[2])
        return 'l'
    # -- lvalues
    CT={1:'char',2:'int',4:'long'}
    def cty(s,n,w):
        if n==4: return 'char far *' if w=='p' else 'unsigned long' if w=='u' else 'long'
        return ('unsigned ' if w=='u' else 'signed ' if w=='s' and n==1 else '')+s.CT[n]
    def lv(s,e,w=None):
        if e[0]=='v': return s.vn(e[1])
        if e[0]=='pr': return '_'+e[1].upper()
        if e[0]!='m': raise Unsup('lvalue '+e[0])
        a,n=e[1],e[2];k=a[0]
        if k=='g':
            nm='g_%04x'%a[1];z=s.G[a[1]]
            if len(z)==1 and n in z and not s.gconf(a[1]):
                if n==4: 
                    d='p' if a in s.ptr else 'l'
                    if w in('p','l') and w!=d: return '(*(%s *)&%s)'%(s.cty(4,w),nm)
                    return nm
                if w=='s' and n==1 and s.gsign(a[1],n)=='u': return '(*(char *)&%s)'%nm
                if w=='u' and s.gsign(a[1],n)!='u': return '(*(%s *)&%s)'%(s.cty(n,'u'),nm)
                return nm
            return '(*(%s *)%s)'%(s.cty(n,w or('p' if n==4 and a in s.ptr else None)),nm)
        if k=='l':
            b,nm,sz,ar=s.slot(a[1])
            if not ar and b==a[1] and sz==n:
                if n==4:
                    d='p' if a in s.ptr else 'l'
                    if w in('p','l') and w!=d: return '(*(%s *)&%s)'%(s.cty(4,w),nm)
                if w=='s' and n==1 and s.lsign(b,n)=='u': return '(*(char *)&%s)'%nm
                if w=='u' and n<4: return '(*(%s *)&%s)'%(s.cty(n,'u'),nm) if s.lsign(b,n)!='u' else nm
                return nm
            return '(*(%s *)%s)'%(s.cty(n,w),s.plus(('' if ar else '(char *)&')+nm,a[1]-b))
        if k=='gx' and a[2][0]=='b' and a[2][1]=='<<' and a[2][2][0]=='b' and a[2][2][1]=='+' and a[2][2][3][0]=='c' and n==1<<a[2][3][1]: return '((%s *)g_%04x)[(unsigned)(%s)]'%(s.cty(n,w),a[1],s.ex(a[2][2]))
        if k=='gx': return '(*(%s *)&g_%04x[%s])'%(s.cty(n,w),a[1],s.ex(a[2])) if not(n==1 and w is None) else 'g_%04x[%s]'%(a[1],s.ex(a[2]))
        if k=='lx':
            b,nm,sz,ar=s.slot(a[1]);ix=s.ex(a[2]);d=a[1]-b
            return '(*(%s *)&%s[%s])'%(s.cty(n,w),nm,ix if d==0 else ix+' + %d'%d)
        if k=='f':
            c=a[2]-65536 if a[2]>0x7fff else a[2]
            q=a[1]
            if q[0]=='padd' and len(q)>3:
                b=s.par(s.e32(q[1],'p'))
                if n==1: 
                    b=b if w!='u' else '((unsigned char far *)%s)'%b
                    return '%s[%s]'%(b,s.ex(add16(q[2],c16(c))))
                if q[2][0]=='b' and q[2][1]=='<<' and q[2][3]==c16(n//2) and c%n==0: return '((%s far *)%s)[%s]'%(s.cty(n,w),b,s.ex(add16(q[2][2],c16(c//n))))
            p=s.e32(a[1],'p')
            return '(*(%s far *)%s)'%(s.cty(n,w),s.par(p) if c==0 else '(%s %s %d)'%(p,'+' if c>0 else '-',abs(c)))
        raise Unsup('addr '+k)
    def bf(s,e):
        _,m,pos,w,sg=e
        if m[0]!='m': return '((%s >> %d) & %d)'%(s.ex(m),pos,(1<<w)-1)
        t='struct BF%s%d_%d'%('S' if sg=='s' else '',pos,w);s.X[t]=(pos,w,sg)
        a=m[1];k=a[0]
        if k=='f':
            c=a[2]-65536 if a[2]>0x7fff else a[2];p=s.e32(a[1],'p')
            return '((%s far *)%s)->b'%(t,s.par(p) if c==0 else '(%s %s %d)'%(p,'+' if c>0 else '-',abs(c)))
        x=s.lv(m)
        if x.startswith('(*(char *)'): return '((%s *)%s)->b'%(t,s.par(x[10:-1]))
        return '((%s *)&%s)->b'%(t,x)
    def plus(s,b,n): return b if n==0 else '(%s + %d)'%(b,n)
    def gconf(s,off): return False
    def gsign(s,off,n): return s.ctx.gsign(off,n)
    def lsign(s,off,n): return 'u' if n==1 and off in getattr(s,'uch',()) else None
    def par(s,t):
        import re
        return t if re.fullmatch(r'\w+|\(.*\)',t) and (t[0]!='(' or s.bal(t)) else '('+t+')'
    def bal(s,t):
        d=0
        for k,c in enumerate(t):
            d+=(c=='(')-(c==')')
            if d==0 and k<len(t)-1: return False
        return True
    def vn(s,w):
        if s.webs.get(w) is None: s.wn+=1;s.webs[w]=getattr(s,'preset',{}).get(w) or 'r%d'%s.wn
        return s.webs[w]
    def slot(s,o):
        so=o-65536 if o>0x7fff else o
        for b,nm,sz,ar in s.slots:
            if b<=o<b+sz: return b,nm,sz,ar
        raise Unsup('slot %x'%o)
    # -- expressions
    def sc(s,v): return str(v-65536 if v>0x7fff else v)
    def ex(s,e,w=None):
        k=e[0]
        if k=='c': return s.sc(e[1])
        if k=='c8': return str(e[1]-256 if e[1]>127 and w!='u' else e[1])
        if k=='pr': return '_'+e[1].upper()
        if k=='v': return ('(unsigned)' if w=='u' else '')+s.vn(e[1])
        if k=='m':
            if e[2]==4: return s.lv(e)
            return s.lv(e,'u' if w=='u' else None)
        if k in('zx',):
            b=e[1]
            if b[0]=='m': return s.lv(b,'u')
            if b[0]=='v' and b[1] in s.uch: return s.vn(b[1])
            if b[0]=='pr' or b[0]=='cb' and b[1][1] in('__inportb__','f_2c3b0'): return s.ex(b)
            return '(unsigned char)'+s.par(s.ex(b))
        if k=='sx':
            b=e[1]
            if b[0]=='m': return s.lv(b,'s')
            return '(char)'+s.par(s.ex(b))
        if k=='ch':
            return s.ex(e[1]) if e[1][0]=='m' else '(char)'+s.par(s.ex(e[1]))
        if k=='bf': return s.bf(e)
        if k in('b','b8'):
            op=e[1];u=op[0]=='u' and len(op)>1;o=op[1:] if u else op
            a=s.ex(e[2],'u' if u else None);b=s.ex(e[3],'u' if u and o not in('>>',) else None)
            if u and e[2][0] not in('v','m'): a='(unsigned)'+s.par(a)
            if op=='u-' and e[3][0]=='c': b+='u'
            if k=='b8' and o in '+&' and e[3]==('c8',255): return '%s %s 255'%(s.par(a),o)
            if k=='b8' and o=='+' and e[3][0]=='c8' and e[3][1]>127: return '%s - %d'%(s.par(a),256-e[3][1])
            if o=='+' and e[3][0]=='c' and e[3][1]>0x7fff: return '%s - %d'%(s.par(a),65536-e[3][1])
            return '%s %s %s'%(s.par(a),o,s.par(b))
        if k=='u' or k=='u8': return e[1]+s.par(s.ex(e[2]))
        if k=='lo8': return '(char)'+s.par(s.ex(e[1]))
        if k=='hi8': return '(char)(%s >> 8)'%s.par(s.ex(e[1]))
        if k=='call': return s.call(e)
        if k=='cb': return s.call(e[1])
        if k=='lo': return '(int)'+s.par(s.e32(e[1],'l'))
        if k=='hi': return '(int)(%s >> 16)'%s.par(s.e32(e[1],'l'))
        if k=='comma': return '(%s, %s)'%(e[1],s.ex(e[2]) if bits(e[2])<4 else s.e32(e[2],'l'))
        if k=='uc': return '((unsigned)%s)'%s.par(s.ex(e[1]))
        if k=='asg': return '(%s)'%s.asg(e[1],e[2])
        if k=='post': return s.lv(e[2])+e[1]
        if k=='postop':
            raise Unsup('postop')
        if k=='pre': return e[1]+s.lv(e[2])
        if k=='asgop': return '(%s %s= %s)'%(s.lv(e[1]),e[2].lstrip('u') if e[2]!='u>>' else '>>',s.ex(e[3]))
        if k=='tern' and e[2:]==(('c',1),('c',0)) and not s.f.pt('tb',False): return '(%s)'%s.cnd(e[1],1)
        if k=='tern': return '(%s ? %s : %s)'%(s.cnd(e[1]),s.ex(e[2]) if bits(e[2])<4 else s.e32(e[2],'l'),s.ex(e[3]) if bits(e[3])<4 else s.e32(e[3],'l'))
        if k=='cmp':
            if e[1]=='==' and e[3]==('c',0): return '!'+s.par(s.ex(e[2]))
            return '(%s)'%s.cnd(e)
        if k=='ds': return '_DS'
        if k=='ss': return '_SS'
        if k=='ab' and e[2] is not None and e[1] is not None: return '(%s << 8) | %s'%(s.par(s.ex(('zx',e[2]))),s.par(s.ex(('zx',e[1]))))
        if k=='ab': return s.ex(('ch',e[1]))
        if k=='abs': return '__abs__(%s)'%s.ex(e[1])
        if k=='la': raise Unsup('near &local')
        if bits(e)==4: return s.e32(e,'l' if s.t32(e)=='l' else 'p')
        raise Unsup('expr '+k)
    def e32(s,e,w):
        k=e[0]
        if k=='postop' and bits(e[2])==4 and e[3] in(('c',2),('c',4)): return '((char far *)(*(%s far * *)&%s)%s)'%('int' if e[3][1]==2 else 'long',s.lv(e[2]),e[1]*2)
        if k=='m': 
            if e[1][0] in('l','g'): return s.lv(e,w)
            return s.lv(e,w)
        if k=='c32': return ('(char far *)' if w=='p' else '')+('%dL'%(e[1]-(1<<32) if e[1]>>31 else e[1]))
        if k=='ag' and len(e)>2: return '(long)(char far *)'+s.gaddr(e[1])
        if k=='ag': return s.gaddr(e[1])
        if k=='al':
            b,nm,sz,ar=s.slot(e[1]);return s.plus(('(char far *)' if (w=='p' or e[1]!=b) and not ar else '')+('' if ar else '&')+nm,e[1]-b)
        if k=='agx' and len(e)>3: return '(char far *)((char near *)g_%04x + %s)'%(e[1],s.par(s.ex(e[2])))
        if k=='agx': return '&%s[%s]'%('g_%04x'%e[1],s.ex(e[2]))
        if k=='alx':
            b,nm,sz,ar=s.slot(e[1]);return '&%s[%s%s]'%(nm,s.ex(e[2]),' + %d'%(e[1]-b) if e[1]!=b else '')
        if k=='af': return s.ctx.funcref(e[1],e[2],s)
        if k=='mk': return '(char far *)MK_FP(%s, %s)'%(s.ex(e[1]),s.ex(e[2]))
        c=('(char far *)' if w=='p' else '')
        if k=='sx32': return c+'(long)'+s.par(s.ex(e[1]))
        if k=='zx32': return c+'(long)(unsigned)'+s.par(s.ex(e[1]))
        if k=='padd':
            b=s.e32(e[1],'p');x=e[2]
            if x[0]=='c' and x[1]>0x7fff: t='%s - %d'%(b,65536-x[1])
            elif len(e)>3: t='&%s[%s]'%(s.par(b),s.ex(x))
            else: t='%s + %s'%(b,s.par(s.ex(x)))
            return t if w=='p' else '(long)(%s)'%t
        if k=='psub': return ('' if w=='p' else '(long)')+'(%s - %s)'%(s.e32(e[1],'p'),s.par(s.ex(e[2])))
        if k=='b32':
            op=e[1];u=op[0]=='u' and len(op)>1;o=op[1:] if u else op
            a=s.par(s.e32(e[2],'l') if bits(e[2])==4 else s.ex(e[2]));b=s.par(s.e32(e[3],'l') if bits(e[3])==4 else s.ex(e[3]))
            if u: a='(unsigned long)'+a
            return c+'(%s %s %s)'%(a,o,b)
        if k=='pdiff': return c+'(%s - %s)'%(s.e32(e[1],'p'),s.e32(e[2],'p'))
        if k=='u32': return c+'(%s%s)'%(e[1],s.par(s.e32(e[2],'l')))
        if k=='tern' and len(e)>4: return '(char far *)(%s ? (char near *)g_%04x : (char near *)g_%04x)'%(s.cnd(e[1]),e[2][1],e[3][1])
        if k=='c32v': return s.call(e[1],4,w)
        if k=='comma': return '(%s, %s)'%(e[1],s.ex(e[2]) if bits(e[2])<4 else s.e32(e[2],'l'))
        if k=='uc': return '((unsigned)%s)'%s.par(s.ex(e[1]))
        if k=='asg': return '(%s)'%s.asg(e[1],e[2])
        if k=='post': return s.lv(e[2],w)+e[1]
        if k=='tern': return '(%s ? %s : %s)'%(s.cnd(e[1]),s.e32(e[2],w),s.e32(e[3],w))
        if bits(e)<=2: return c+'(long)'+s.par(s.ex(e))
        raise Unsup('e32 '+k)
    def gaddr(s,o):
        z=s.G.setdefault(o,set())
        if z<={0,-1}: return 'g_%04x'%o
        if len([q for q in z if q>0])==1 and not z&{0}: 
            return 'g_%04x'%o
        return 'g_%04x'%o
    def call(s,c,n=2,w='l'):
        fn=c[1]
        if isinstance(fn,tuple):
            sh=['c' if a[0]=='ch' else 'l' if bits(a)==4 else 'i' for a in c[2]];pr=', '.join({'c':'char','l':'char far *','i':'int'}[x] for x in sh) if 'c' in sh else ''
            t='((%s (far *)(%s))%s)(%s)'%('long' if n==4 else 'int',pr,s.e32(fn[1],'l'),s.al(c[2],bool(pr)));return t if n==2 or w=='l' else '(char far *)'+t
        nm=fn;sh=tuple('c' if a[0]=='ch' else 'l' if bits(a)==4 else 'i' for a in c[2]);first=s.shape.setdefault(nm,sh) if 'c' in sh or nm in s.shape else None
        if any('c' in q for q in s.shapes.get(nm,())) and sh!=s.shapes[nm][0]:
            t='((%s (far *)(%s))%s)(%s)'%('long' if n==4 else 'int',', '.join({'c':'char','l':'char far *','i':'int'}[x] for x in sh),s.ctx.cname(nm),s.al(c[2],1));s.need.add((nm,2,s.shapes[nm][0]));return t if n==2 or w=='l' else '(char far *)'+t
        s.need.add((nm,n if n==4 else 2,tuple('c' if a[0]=='ch' else 'l' if bits(a)==4 else 'i' for a in c[2])))
        t='%s(%s)'%(s.ctx.cname(nm),s.al(c[2],any('c' in q for q in s.shapes.get(nm,()))))
        return t if n==2 or w=='l' else '(char far *)'+t
    def al(s,a,pro=0):
        if pro: return ', '.join(s.ex(x) if bits(x)<4 else s.e32(x,'p') if s.t32(x)=='p' or x[0]=='m' and x[1][0] in 'gl' else '(char far *)'+s.par(s.e32(x,s.t32(x))) for x in a)
        return ', '.join(s.ex(x) if bits(x)<4 else s.e32(x,s.t32(x)) for x in a)
    def pre(s,tx,c):
        """the condition with statements evaluated in front of it: (a, b) == c, not a, b == c"""
        if not tx: return s.cnd(c)
        def f(c):
            if c[0] in('and','or','not'): return (c[0],f(c[1]))+tuple(c[2:])
            return c[:2]+(('comma',', '.join(tx),c[2]),)+tuple(c[3:])
        return s.cnd(f(c))
    def cnd(s,c,z=0):
        k=c[0]
        if k=='and' or k=='or':
            o=' && ' if k=='and' else ' || '
            return o.join('(%s)'%s.cnd(x) if x[0] in('and','or') and x[0]!=k else s.cnd(x) for x in c[1:3])
        if k=='not': return '!(%s)'%s.cnd(c[1])
        op,a,b,n=c[1:5];u=op[0]=='u';o=op.lstrip('us')
        if n==4:
            t='p' if s.t32(a)=='p' and b==('c32',0) else 'l'
            A=s.e32(a,t) if bits(a)==4 else s.ex(a);
            if b==('c32',0) and op=='!=' : return s.par(A)+' != 0' if z else A
            if b==('c32',0) and op=='==' : return '!'+s.par(A)
            B=s.e32(b,'l') if bits(b)==4 else s.ex(b)
            if u: A='(unsigned long)'+s.par(A)
            return '%s %s %s'%(s.par(A) if not u else A,o,s.par(B))
        if n==1 and not u and op in('==','!=') and b[0]=='c8' and b[1]>127: A=s.ex(a,'u');B=str(b[1])
        elif u:
            A=s.ex(a,'u');B=s.ex(b,'u')
            if n==2 and a[0] not in('v','m'): A='(unsigned)'+s.par(A)
            if n==2 and b[0]=='c': B=str(b[1])+('u' if b[1]>0x7fff else '')
        else: A=s.ex(a);B=s.ex(b)
        if b in(('c',0),('c8',0)):
            if op=='!=' and n==2 and not z: return '!!'+s.par(A) if a[0] in('zx','sx') and a[1][0]=='m' else A
            if op=='==' and n==2 and not z: return '!'+s.par(A)
        return '%s %s %s'%(s.par(A),o,s.par(B))
    # -- whole function
    def layout(s):
        """declare the frame so that every slot lands where the original has it"""
        fr=getattr(s.d.x,'frame',0);tmp={o-65536 for o in getattr(s.f,'swtmp',()) if not any(st and y==('l',o) for n in s.N for st in n.st for x in st[1:] if isinstance(x,tuple) for y in walk(x))}
        while -fr in tmp: fr-=2
        loc=sorted((o-65536,z) for o,z in s.L.items() if o>0x7fff and o-65536>=-fr);pr=sorted((o,z) for o,z in s.L.items() if o<=0x7fff)
        s.slots=[];dec=[];top=None;out=[]
        cur=-fr
        # ascending addresses; each entry extends to its size or, if address-taken, to the next entry
        ents=[]
        for k,(o,z) in enumerate(loc):
            nx=loc[k+1][0] if k+1<len(loc) else 0
            if ents and o<ents[-1][0]+ents[-1][1]: continue
            pos=[q for q in z if q>0];n=max(pos) if pos else 0
            if -1 in z and not pos and nx-o==1: ents.append((o,1,False));continue
            if 0 in z or (-1 in z and (not pos)):   # array or unknown object
                ents.append((o,nx-o,True));continue
            # swallowed narrower accesses inside it are casts
            ents.append((o,n,False))
        # library calls tell the size of the object whose address they get
        H={}
        def hint(e,n):
            if e and e[0]=='al' and n>2: o=(e[1]^0x8000)-0x8000;H[o]=max(H.get(o,0),n)
        for n_ in s.N:
            for st in n_.st+[list(n_.term)]:
                for x in st[1:]:
                    for y in walk(x) if isinstance(x,tuple) else ():
                        if y and y[0]=='call' and isinstance(y[1],str):
                            A=y[2];nm=y[1].lstrip('_');cv=lambda e:e[1] if e[0]=='c' and e[1]<0x4000 else 0
                            try:
                                if nm=='memset': hint(A[0],cv(A[2]))
                                elif nm=='setmem': hint(A[0],cv(A[1]))
                                elif nm in('memcpy','fmemcpy','memcmp','movmem'): hint(A[0],cv(A[2]));hint(A[1],cv(A[2]))
                                elif nm=='int86': hint(A[1],16);hint(A[2],16)
                                elif nm=='int86x': hint(A[1],16);hint(A[2],16);hint(A[3],8)
                                elif nm=='intdos': hint(A[0],16);hint(A[1],16)
                                elif nm=='intdosx': hint(A[0],16);hint(A[1],16);hint(A[2],8)
                                elif nm=='segread': hint(A[0],8)
                                elif nm in('fread','fwrite'): hint(A[0],cv(A[1])*cv(A[2]))
                            except IndexError: pass
        for o,n in H.items():
            if o+n<=0 and o<0 and s.f.pt('hs%x'%-o,True): ents=sorted([e for e in ents if not o<=e[0]<o+n]+[(o,n,True)])
        k=0
        while k<len(ents):
            o,n,ar=ents[k]
            if ar or -1 in s.L.get(o&0xffff,()):
                q=k;best=None
                while q<len(ents):
                    if q>k and (ents[q][2] or -1 in s.L.get(ents[q][0]&0xffff,())): break
                    nx=ents[q+1][0] if q+1<len(ents) else 0
                    if nx>ents[q][0]+ents[q][1]: best=(q,nx)
                    q+=1
                if best: ents[k:best[0]+1]=[(o,best[1]-o,True)]
            k+=1
        p=-fr
        L=[]
        for o,n,ar in ents:
            if o>p: L.append((p,o-p,None))
            L.append((o,n,ar));p=o+n
        if p<0: L.append((p,-p,None))
        for o,n,ar in L[::-1]:
            nm='v_%x'%-o
            if ar is None:
                if n==1: continue
                dec.append('char pad_%x[%d];'%(-o,n));continue
            s.slots.append((o&0xffff,nm,n,bool(ar)))
            if ar: dec.append('char %s[%d];'%(nm,n))
            else:
                t='char far *' if n==4 and ('l',o&0xffff) in s.ptr else ('unsigned ' if s.lsign(o&0xffff,n)=='u' else '')+s.CT[n]+' '
                dec.append('%s%s;'%(t,nm))
        s.params=[];at=s.pbase;hi=max([o for o,_ in pr]+[s.pbase-2])
        P=dict(pr);extra=s.ctx.nparams(s.name)
        while at<=hi or (extra and (at-s.pbase)//2<extra):
            z=P.get(at,set());n=4 if 4 in z or (at+2 in P and False) else 2;ar=False
            sz=n
            if z and max(z)==1: sz=1
            nm='a%d'%((at-s.pbase)//2+1)
            s.slots.append((at,nm,sz if n==2 else 4,False))
            t='char far *' if n==4 and ('l',at) in s.ptr else (('unsigned ' if s.lsign(at,1)=='u' else '')+'char ' if sz==1 else s.CT[n]+' ')
            s.params.append((at,nm,t));at+=n
        return dec
    def wrap(s,body): return body
import os,re
def macros(b,r):
    """putc() from <stdio.h>, which the walker shows as if/else"""
    o=[];k=0
    while k<len(b):
        m=re.match(r'if \(\(\+\+\(\*\(int far \*\)(.+)\)\) < 0\) \{$',b[k])
        if m:
            X=m[1];q=k+1;v=None
            z=re.match(r'(r\d+) = \(\*\(int far \*\)\(%s \+ 12\)\);$'%re.escape(X),b[q])
            if z: v=z[1];q+=1
            a='(*(char far *)((*(char far * far *)(%s + 12))++)) = '%X
            f=re.match(r'_fputc\((.*), %s\);$'%re.escape(X),b[q+2]) if q+3<len(b) else None
            if not v and b[q].startswith(a) and b[q+1]=='} else {' and f and b[q+3]=='}':
                o.append('((++(*(int far *)%s)) < 0 ? (unsigned char)((*(*(char far * far *)(%s + 12))++) = %s) : _fputc(%s, %s));'%(X,X,b[q][len(a):-1],f[1],X));k=q+4;continue
            if b[q]=='(*(int far *)(%s + 12))++;'%X:
                a='(*(char far *)'+('(*(char far * far *)(%s + 12))'%X if not v else '((char far *)MK_FP((*(int far *)(%s + 14)), %s))'%(X,v))+') = '
                f=re.match(r'_fputc\((.*), %s\);$'%re.escape(X),b[q+3]) if q+4<len(b) else None
                if b[q+1].startswith(a) and b[q+2]=='} else {' and f and b[q+4]=='}':
                    o.append('((++(*(int far *)%s)) < 0 ? (unsigned char)((*(*(char far * far *)(%s + 12))++) = %s) : _fputc(%s, %s));'%(X,X,b[q+1][len(a):-1],f[1],X));k=q+5
                    if v:
                        for w in r.webs:
                            if r.webs[w]==v and not any(re.search(r'\b%s\b'%v,l) for l in b[:k-5]+b[k:]): r.webs[w]=None
                    continue
        o.append(b[k]);k+=1
    return o
MERGE=os.environ.get('MERGE','1')=='1'
def decompile(data,start,end,ctx,name,opts=None):
    f=Func(data,start,end,ctx,opts);d=Dec(f);r=Render(f,d,ctx,name)
    if not hasattr(f,'far'): f.far=True
    # parameters that live in registers: "mov si,[bp+n]" at entry
    ent=d.N[f.start];pre={}
    while ent.st and ent.st[0][0]=='=' and ent.st[0][1][0]=='v' and ent.st[0][2][0]=='m' and ent.st[0][2][1][0]=='l' and ent.st[0][2][1][1]<0x8000 and ent.st[0][2][2]==bits(ent.st[0][1]) and not (opts or {}).get('noregparm'):
        q=ent.st.pop(0);pre[q[1][1]]=q[2][1][1]
    r.regparm=pre
    r.pbase=6 if f.far else 4
    r.preset={w:'a%d'%((o-r.pbase)//2+1) for w,o in pre.items()}
    N0=r.types
    def types():
        N0()
        for w,o in pre.items():
            if w in r.uch: r.uch.add(o)
        for w,o in pre.items(): r.L.setdefault(o,set()).add(bits(('v',w,0)))
        for k_,z in list(r.L.items())+list(r.G.items()):
            pass
        for K,D in(('l',r.L),('g',r.G)):
            for k_,z in D.items():
                if 4 in z and f.pt('ty%s%x'%(K,k_)): r.ptr^={(K,k_)}
        r.dec=r.layout()
    r.types=types
    body=r.go()
    body=macros(body,r)
    # casts through the address of a variable keep it out of a register
    un=set();names={nm:('p',k) for k,(_,nm,t) in enumerate(r.params)}
    for k,x in enumerate(r.dec):
        m=re.fullmatch(r'(unsigned |)(char far \*|int |char |long )(\w+);',x)
        if m: names[m[3]]=('d',k)
    txt='\n'.join(body)
    for nm,(kd,k) in names.items():
        t=r.params[k][2] if kd=='p' else r.dec[k][:-len(nm)-1]
        if t=='char far *': txt=txt.replace('(*(int *)(char *)&%s)++'%nm,'%s++'%nm).replace('(*(int *)(char *)&%s)--'%nm,'%s--'%nm)
        if t=='int ':
            u='(*(unsigned int *)&%s)'%nm
            if u in txt:
                sg=re.search(r'(?<![&\w])%s (<|>|<=|>=|/|%%|>>) '%nm,txt) or re.search(r' (<|>|<=|>=|/|%%) %s\b'%nm,txt)
                if f.pt('un_'+nm,not sg):
                    txt=txt.replace(u,nm)
                    if kd=='p': r.params[k]=(r.params[k][0],nm,'unsigned ')
                    else: r.dec[k]='unsigned %s;'%nm
                else: txt=txt.replace(u,'((unsigned)%s)'%nm)
            c='(*(char *)(char *)&%s)'%nm
            if c in txt: txt=re.sub(re.escape(c)+r'(?! (=|[-+*/&|^]=) |\+\+|--)','((char)%s)'%nm,txt)
    body=txt.split('\n') if txt else body
    # a jump around an unreachable return
    k=0
    while k+2<len(body):
        m=re.fullmatch(r'goto (L\w+);',body[k])
        if m and body[k+1].startswith('return') and body[k+2]==m[1]+':;':
            n=sum(('goto '+m[1]+';') in l for l in body);del body[k:k+(3 if n==1 else 2)];continue
        k+=1
    # x = e - 1; while (..) { ..; x--; }: the first step is written as a subtraction, or the optimizer would join both
    k=0
    while k+1<len(body):
        m=re.fullmatch(r'(\w+)(--|\+\+);',body[k])
        if m and body[k+1].startswith(('while (','for (')):
            d=0
            for q in range(k+1,len(body)):
                d+=(body[q][-1:]=='{')-(body[q][:1]=='}')
                if d==0: break
            if (body[q-1]==body[k] or '; '+body[k][:-1]+') {' in body[k+1]) and f.pt('lm%d'%k,True):
                o='-' if m[2]=='--' else '+';x=m[1]
                if k and body[k-1].startswith(x+' = ') and body[k-1].count(';')==1: body[k-1:k+1]=[body[k-1][:-1]+' %s 1;'%o];k-=1
                else: body[k]='%s = %s %s 1;'%(x,x,o)
        k+=1
    # webs that share a register: one source variable or several
    wk=lambda w:min(f.W[(w[0],w[1][0]+'x') if w not in f.W else w]['defs'])
    grp={};ren={}
    for w in sorted((w for w,v in r.webs.items() if v),key=lambda w:-1 if w in pre else wk(w)):
        q=(w[1],w in r.uch or w in pre and pre[w] in r.uch);h=grp.get(q)
        if h is not None and w not in pre:
            if f.pt('mw%x'%wk(w),MERGE): ren[r.webs[w]]=ren.get(r.webs[h],r.webs[h])
        grp[q]=w
    if ren:
        import re as _re
        body=[_re.sub(r'\br\d+\b',lambda m:ren.get(m[0],m[0]),l) for l in body]
        for w in list(r.webs):
            if r.webs[w] in ren: r.webs[w]=None
    regs=[v for w,v in r.webs.items() if v and w not in pre]
    ret=getattr(f,'ret',0);ret=2 if ret==4 and hasattr(f,'ret16') else ret;ret=1 if ret==2 and f.pt('rc',hasattr(f,'retc')) else ret;rt={0:'void',1:'char',2:'int',4:'long'}[ret]
    pas='pascal ' if getattr(f,'retn',0) else ''
    ps=r.params
    head='%s %s %s%s(%s)'%(rt,'far' if f.far else 'near',pas,name,', '.join(('register ' if 'far' not in t and 'long' not in t and f.pt('rg_'+n) else '')+t+n for _,n,t in ps) or 'void')
    ind=1;out=[]
    for w,o in pre.items():
        if w in r.uch: r.uch.add(o)
    ub=[v for w,v in r.webs.items() if v and w not in pre and w[1][1]=='l' and w in r.uch]
    bv=[v for w,v in r.webs.items() if v and w not in pre and w[1][1]=='l' and v not in ub];regs=[v for v in regs if v not in bv and v not in ub]
    for ty,vs in(('unsigned char',ub),('int',regs),('char',bv)):
        PR=any(re.search(r'\b_[ABCD][XLH]\b',l) for l in body);R=[v for v in vs if f.pt('rg_'+v,PR)];vs=[v for v in vs if v not in R]
        if R: out.append('    register %s %s;'%(ty,', '.join(R)))
        if vs: out.append('    %s %s;'%(ty,', '.join(vs)))
    out+=['    '+x for x in r.dec]
    if out: out.append('')
    for l in body:
        if l.startswith('}'): ind-=1
        out.append('    '*(ind if not l.startswith(('case ','default:','L')) or l.startswith('L') and not l.endswith(':;') else max(ind-1,0))+l)
        if l.endswith('{'): ind+=1
    return dict(head=head,body=out,r=r,f=f,dec=d)
