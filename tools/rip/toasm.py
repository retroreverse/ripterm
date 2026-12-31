"""toasm.py fn...: symbolic TASM source of a function (modules that were assembler, and functions not yet expressed in C).
Every operand the reference relocates or that lies in DGROUP becomes a symbol, every branch target a label, every switch table dw's."""
import sys,re,struct,match,image,capstone
from image import R,Ctx
from capstone.x86 import *
FE={match.fname(f[0],f[1]):f for f in match.FUN}
SZ={1:'byte ptr ',2:'word ptr ',4:'dword ptr ',6:'fword ptr ',8:'qword ptr ',10:'tbyte ptr '}
REN={'fnstsw':'fstsw','fnstcw':'fstcw','fnclex':'fclex','fninit':'finit','fnsave':'fsave','cwde':'cbw','cdq':'cwd','iretd':'iret','pushal':'pusha','popal':'popa','pushfd':'pushf','popfd':'popf'}
STR=('movsb','movsw','stosb','stosw','lodsb','lodsw','scasb','scasw','cmpsb','cmpsw','insb','outsb','insw','outsw','xlatb')
def hx(v):
    if v<10: return '%d'%v
    t='%xh'%v;return t if t[0].isdigit() else '0'+t
def db(b):
    if not any(b): return '%d dup (0)'%len(b)
    return ', '.join("'%s'"%x.decode("latin1") if 32<=x[0]<127 else ', '.join('%d'%y for y in x) for x in re.findall(rb'[ -&(-~]+|[^ -&(-~]+',b))
class FP:
    """a coprocessor instruction in its emulator form: INT 34h-3Bh stand for wait + D8h-DFh, INT 3Ch for a segment override, INT 3Dh for FWAIT"""
MEMO={}
def one(d,p):
    k=(id(d),p)
    if k not in MEMO: MEMO[k]=one_(d,p)
    return MEMO[k]
def one_(d,p):
    if d[p]==0xcd and 0x34<=d[p+1]<=0x3d:
        n=d[p+1]
        if n==0x3d: b=b'\x9b';k=0
        elif n<0x3c: b=bytes([n-0x34+0xd8])+bytes(d[p+2:p+10]);k=1
        else: b=bytes([{0:0x26,1:0x2e,2:0x36,3:0x3e}[3-(d[p+2]>>6)],0xd8+(d[p+2]&7)])+bytes(d[p+3:p+10]);k=1
        i=next(image.CSD.disasm(b,p,1),None)
        if i is None: return None
        if i.mnemonic in('wait','fwait') or n==0x3d: k=1
        f=FP();f.i=i;f.size=2 if n==0x3d else i.size+1;f.address=p;f.mnemonic='fwait' if n==0x3d else i.mnemonic;f.op_str=i.op_str;f.operands=[] if n==0x3d else i.operands;f.reg_name=i.reg_name;f.prefix=i.prefix;f.disp_size=getattr(i,'disp_size',0);f.fp=1;return f
    return next(image.CSD.disasm(bytes(d[p:p+15]),p,1),None)
def flow(d,s,e,base,entries=(),rel=()):
    """instructions reached from the entry points, switch tables, and what is left between them"""
    I={};T={};todo=[s]+list(entries);OFF={}
    def table(i,hist):
        if i.operands[0].mem.base!=X86_REG_BX: return
        dp=i.operands[0].mem.disp&0xffff;t=base+dp;n=None;mv=None
        for j in [I[x] for x in sorted(I) if x<=i.address][-14:]:
            if len(j.operands)!=2 or j.operands[1].type!=X86_OP_IMM: continue
            if j.mnemonic=='mov' and j.op_str.startswith('cx, '): n=('s',j.operands[1].imm)
            if j.mnemonic=='cmp' and j.op_str.startswith('bx, '): n=('d',j.operands[1].imm+1)
            if j.mnemonic=='mov' and j.op_str.startswith('bx, '): mv=j
        if n is None or n[0]=='s' and mv is None: return
        if n[0]=='s':
            n=n[1];tt=base+mv.operands[1].imm
            if dp not in(2*n,4*n) or not s<=tt<e: return
            T[tt]=('v',dp//2);OFF[mv.address]=tt;t=tt+dp
        else: n=n[1]
        if not s<=t<e: return
        T[t]=('t',n)
        for k in range(n):
            x=base+struct.unpack_from('<H',d,t+2*k)[0]
            if s<=x<e: todo.append(x)
    while todo:
        a=todo.pop();hist=[]
        while s<=a<e and a not in I:
            i=one(d,a)
            if i is None or a+i.size>e: break
            I[a]=i;hist.append(i);m=i.mnemonic
            if m[0]=='j' or m[:4]=='loop' or m=='call':
                o=i.operands[0]
                if o.type==X86_OP_IMM:
                    if s<=o.imm<e: todo.append(o.imm)
                elif m=='jmp' and o.type==X86_OP_MEM: table(i,hist)
                if m=='jmp': break
            if m in('ret','retf','iret','ljmp'): break
            a+=i.size
    return I,T,OFF
def gen(n):
    f=FE[n];reg,s,e=f[:3];r=R[reg];d=r.data;ctx=Ctx(R,r);base=ctx.codebase(s);ext={}
    if r.sec and e==len(d):
        e0=e
        while e>s and d[e-1]==0: e-=1
    inner={x[1]:('far' if d[x[2]-1] in(0xcb,0xcf) else 'near') for x in match.FUN0 if x[0]==reg and s<x[1]<e}
    SW=s==0x19b94 and not r.sec      # the program swapper: its data lies in its code segment
    if SW: inner={0x1a494:'far'}
    if n=='f_2411d': inner={0x2411d+6*k:'near' for k in range(1,8)}      # one entry point per port
    I,T,OFF=flow(d,s,e,base,inner)
    if SW:       # assembler module: code reached through pointers set up at run time
        ok=set('in out mov push pop call ret retf jmp int cmp je jne jb jae ja jbe jcxz loop add sub adc sbb xor or and test inc dec mul div shl shr rcl rcr rol ror lds les lea stc clc cld std cli sti nop pushf popf cwde cbw cdq xchg movsb movsw stosb stosw lodsb lodsw lcall ljmp iret retf jg jge jl jle js jns neg not'.split())
        E=list(ENTRY)
        def explore(p):
            i=one(d,p)
            if i is None or i.mnemonic.split()[-1] not in ok: return {}
            J=flow(d,p,e,base,[])[0]
            for a,i in J.items():
                if i.mnemonic.split()[-1] not in ok or d[a:a+2] in(b'\0\0',b'\x53\x53') or i.mnemonic in('rol','ror','rcl','rcr','shl','shr') and i.operands[-1].type==X86_OP_IMM and i.operands[-1].imm!=1 or i.mnemonic in('lcall','ljmp') and len(i.operands)==2 or i.mnemonic=='int' and i.operands[0].imm not in(0x10,0x15,0x21,0x2f,0x67): return {}
            return J
        cand=[]
        for p in range(s,e):
            if d[p]==0 or p>s and not(d[p-1] in(0,0xc3,0xcb,0x90) or d[p-2]==0xeb or d[p-3]==0xe9 or d[p-3] in(0xca,0xc2) or d[p-3]==0xe8): continue
            J=explore(p)
            if len(J)>=5: cand.append((-len(J),p,J))
        I,T,OFF=flow(d,s,e,base,E);kn={};
        for a,i in I.items(): kn.update({x:a for x in range(a,a+i.size)})
        for _,p,J in sorted(cand,key=lambda z:z[:2]):
            K={x:a for a,i in J.items() for x in range(a,a+i.size)}
            if len(K)!=sum(i.size for i in J.values()) or any(kn.get(x,a)!=a for x,a in K.items()): continue
            if p not in kn: E.append(p);kn.update(K)
        I,T,OFF=flow(d,s,e,base,E)
    # gaps: dead code after a jump is code when it decodes up to the next known instruction, otherwise data
    p=s;S=[];TT=sorted(T)
    known=set()
    for a,i in I.items(): known.update(range(a,a+i.size))
    for t,(k,c) in T.items(): known.update(range(t,t+2*c))
    while p<e:
        if p in T: S.append((p,T[p],2*T[p][1]));p+=2*T[p][1];continue
        if p in I: S.append((p,I[p],I[p].size));p+=I[p].size;continue
        q=p
        while q<e and q not in I and q not in T: q+=1
        L=[];a=p
        while a<q:
            i=one(d,a)
            if i is None or a+i.size>q: break
            L.append((a,i,i.size));a+=i.size
        if a==q and SW and L and all(x[1].mnemonic.split()[-1] in ok and d[x[0]:x[0]+2]!=b'\0\0' for x in L): S+=L
        elif a==q and not SW and any(x[1].mnemonic in('jmp','ret','retf','iret','nop','pop','cli','push') for x in L) and not any(x[1].mnemonic in('das','aaa','daa','aas','arpl','bound','insb','outsb') for x in L): S+=L
        else: S.append((p,('b',q-p),q-p))
        p=q
    if SW:
        RF=set()
        for a,i,z in S:
            if isinstance(i,tuple): continue
            for o in i.operands:
                if o.type==X86_OP_MEM and (not o.mem.base and not o.mem.index or i.disp_size==2 and o.mem.base!=X86_REG_BP): RF.add(base+(o.mem.disp&0xffff))
                elif o.type==X86_OP_IMM and i.mnemonic=='mov' and i.op_str[:2] in('dx','si','di','bx') and i.operands[0].size==2 and 0x180<=o.imm<e-base: RF.add(base+o.imm)
        S2=[]
        for a,i,z in S:
            if not(isinstance(i,tuple) and i[0]=='b'): S2.append((a,i,z));continue
            c=[a]+sorted(x for x in RF if a<x<a+z)+[a+z]
            S2+=[(p,('b',q-p),q-p) for p,q in zip(c,c[1:])]
        S=S2
    starts={x[0] for x in S};lab=set()
    for a,i,z in S:
        if isinstance(i,tuple):
            if i[0]=='t': lab.update(base+struct.unpack_from('<H',d,a+2*k)[0] for k in range(i[1]))
            if i[0] in'tv': lab.add(a)
            continue
        if (i.mnemonic[0]=='j' or i.mnemonic[:4]=='loop' or i.mnemonic=='call') and i.operands[0].type==X86_OP_IMM and i.operands[0].imm in starts: lab.add(i.operands[0].imm)
    # data inside the function read through cs:
    def G(o):      # half of a far pointer: name the pointer
        k=next((k for k in(1,2,3) if o-k in FAR),0);nm='_g_%04x'%(o-k);ext.setdefault(nm,'byte');return nm+('+%d'%k if k else '')
    L_=lambda a:'L%03x'%(a-s)
    out=[]
    # function addresses: a relocated segment word and, a few instructions away, the offset that goes with it
    FA={};seq=[(a,i) for a,i,z in S if not isinstance(i,tuple)];fun={x[1] for x in match.FUN0 if x[0]=='root'}
    imm=lambda i: next((o.imm&0xffff for o in i.operands if o.type==X86_OP_IMM),None)
    for k,(a,i) in enumerate(seq):
        if len(i.operands)!=2 or i.mnemonic in('lcall','ljmp') or not any(q in r.rel for q in range(a,a+i.size)): continue
        v=imm(i)
        if v is None or v==image.DG: continue
        for dlt in (1,2,-1,-2,3,-3):
            if not 0<=k+dlt<len(seq): continue
            a2,j=seq[k+dlt];w=imm(j)
            if w is None or j.operands[-1].size!=2 or a2 in FA or j.mnemonic not in('mov','push'): continue
            if (v,w)==(0x1b1c,0): nm='_EGAVGA_driver_far'
            elif (v,w) in image.STUB or v*16+w in fun or v*16+w in image.LIB: nm=ctx.name(v,w)
            elif s<=v*16+w<e and not r.sec: nm=match.fname(reg,v*16+w)
            else: continue
            nm='_'+nm if re.match(r'f_|o\d',nm) else nm;FA[a]='seg '+nm;FA[a2]='offset '+nm;ext.setdefault(nm,'far') if nm!='_'+n else 0;break
    # data addresses: an offset next to an instruction that stores or pushes ds
    dsu=lambda j: (j.mnemonic=='push' and j.op_str=='ds') or (j.mnemonic=='mov' and j.op_str.endswith(', ds'))
    if not SW and n not in PORT:
        for k,(a,i) in enumerate(seq):
            if a in FA or i.mnemonic not in('mov','add') or len(i.operands)!=2 or any(q in r.rel for q in range(a,a+i.size)): continue
            v=imm(i);o=i.operands[1]
            if v is None or o.type!=X86_OP_IMM or i.operands[0].size!=2 or not(0x94<=v<0xb396 or 0xd31e<=v<0xe340): continue
            if any(0<=k+q<len(seq) and dsu(seq[k+q][1]) for q in(-1,-2,1,2)) and (i.size-2==i.operands[0].size or i.bytes[0]==0xc7 or i.size>=3): FA[a]='offset DGROUP:_g_%04x'%v;ext['_g_%04x'%v]='byte'
    def ins(a,i,z):
        m=i.mnemonic;ops=[];pre='';sm=0;fp=hasattr(i,'fp')
        if fp and m[0]!='f': return None
        for x in m.split()[:-1]: pre+=x+' '
        m=m.split()[-1];m=REN.get(m,m);rl=[q for q in range(a,a+z) if q in r.rel]
        if m[0]=='j' or m[:4]=='loop' or (m=='call' and i.operands[0].type==X86_OP_IMM):
            o=i.operands[0]
            if o.type==X86_OP_IMM:
                t=o.imm&0xffff if r.sec else o.imm
                if t in lab and s<=t<e: x=('short ' if m=='jmp' and z==2 else 'near ptr ' if z>2 else '')+L_(t)
                elif s<=t<e: return '\t%s\t$%+d'%(m,t-a)
                elif m=='call': x='_'+ctx.callname(i).lstrip('_');ext[x]='near'
                else: x='_'+match.fname(reg,t);ext[x]='near';x=('short ' if z==2 else 'near ptr ')+x
                if m=='jcxz' or m[:4]=='loop': x=x.replace('near ptr ','')
                return '\t%s\t%s'%(m,x)
        if m in('lcall','ljmp') and len(i.operands)==2:
            sg,of=i.operands[0].imm&0xffff,i.operands[1].imm&0xffff
            if a+3 not in r.rel: return None
            nm=ctx.name(sg,of);nm='_'+nm if re.match(r'f_|o\d',nm) else nm;ext[nm]='far';return '\t%s\tfar ptr %s'%(m[1:],nm)
        ismem=any(o.type==X86_OP_MEM for o in i.operands);hasreg=any(o.type==X86_OP_REG for o in i.operands)
        if m in STR:
            sg=[p_ for p_ in i.prefix if p_ in(0x2e,0x36,0x3e,0x26)]
            if sg:
                g={0x2e:'cs:',0x36:'ss:',0x3e:'ds:',0x26:'es:'}[sg[0]]
                if m=='xlatb': return '\txlat\tbyte ptr %s[bx]'%g
                return '\t%s\t%s'%(pre.strip() or m,(m+' ' if pre else '')+g) if 0 else None
            return '\t'+pre+m
        for o in i.operands:
            if o.type==X86_OP_REG: ops.append(i.reg_name(o.reg).replace('st(0)','st'))
            elif o.type==X86_OP_IMM:
                v=o.imm&(0xffff if o.size>1 else 0xff)
                if a in FA: ops.append(FA[a])
                elif n in PORT and (rl and v==0x3895 or m=='mov' and ops==['si'] and v==2): ext['_g_d192']='byte';ops.append(('seg' if rl else 'offset')+' _g_d192')      # the port table, addressed by its own segment
                elif rl and v==image.DG: ops.append('DGROUP')
                elif rl:
                    ops.append('seg MOD_TEXT') if v==(base>>4 if not r.sec else r.seg) else ops.append(None)
                elif a in OFF: ops.append('offset '+L_(OFF[a]))
                elif SW and base+v in starts and m=='mov' and o.size==2 and ops[0] in('dx','si','di','bx') and v>=0x180: lab.add(base+v);ops.append('offset '+L_(base+v))
                else: ops.append(hx(v))
            else:
                M=o.mem;b=[i.reg_name(q) for q in(M.base,M.index) if q];dp=M.disp&0xffff;sg=i.reg_name(M.segment)+':' if M.segment else '';w=SZ.get(o.size,'')
                if m in('les','lds','lcall','ljmp'): w='dword ptr '
                if m in('lea',): w=''
                sd=M.disp if M.disp<0x8000 else M.disp-0x10000
                if SW and (i.disp_size==2 and 'bp' not in b or not b) and s<=base+dp<e and sg in('','ds:','cs:'):
                    t=base+dp;k=max(x for x in starts if x<=t);lab.add(k)
                    t=w+(sg if sg=='cs:' else 'ds:')+L_(k)+('+%d'%(base+dp-k) if base+dp>k else '')+('[%s]'%'+'.join(b) if b else '')
                elif sg=='cs:' and (i.disp_size==2 or not b) and s<=base+dp<e and base+dp in starts:
                    lab.add(base+dp);t=w+sg+L_(base+dp)+('[%s]'%'+'.join(b) if b else '')
                elif not sg or sg=='ds:':
                    if not b: t=w+G(dp)
                    elif i.disp_size==2 and 'bp' not in b: t=w+G(dp)+'[%s]'%'+'.join(b)
                    else: t=w+'[%s%s]'%('+'.join(b),'' if not sd else '%s%s'%('+' if sd>0 else '-',hx(abs(sd))))
                else: t=w+sg+('[%s%s]'%('+'.join(b),'' if not sd else '%s%s'%('+' if sd>0 else '-',hx(abs(sd)))) if b else '[%s]'%hx(dp))
                ops.append(t)
        if None in ops: return None
        if m in('lcall','ljmp'): m=m[1:]
        if m in('xchg','test') and hasreg and not ismem and len(ops)==2 and i.operands[1].type==X86_OP_REG and 'ax' not in ops: ops=ops[::-1]
        if m in('shl','shr','sar','rol','ror','rcl','rcr','sal') and len(ops)==1: ops.append('1')
        return '\t%s%s\t%s'%(pre,m,', '.join(ops)) if ops else '\t'+pre+m
    lab0=None;ext0=None
    while (lab0,ext0)!=(len(lab),dict(ext)):       # labels found through cs: operands need a second look
        lab0=len(lab);ext0=dict(ext);out=[];at=[]
        skip=set()
        for a,i,z in S:
            if a in skip: continue
            if not SW and not isinstance(i,tuple) and d[a:a+3]==b'\x90\x0e\xe8' and a not in lab and a not in inner and not {a+1,a+2}&(lab|set(inner)):
                t=(a+5+struct.unpack_from('<h',d,a+3)[0]-base)%65536+base      # a far call TLINK shortened: nop / push cs / call near
                nm='_'+match.fname(reg,t)
                if nm=='_'+n or ext.get(nm)=='near': out+=['\tnop','\tpush\tcs','\tcall\tnear ptr '+nm];at+=[a,a+1,a+2];skip={a+1,a+2};continue      # TASM would shorten a call to itself without the nop
                out.append('\tcall\tfar ptr '+nm);at.append(a);ext.setdefault(nm,'far');skip={a+1,a+2};continue
            if a in inner: out.append('_%s\tlabel\t%s'%(match.fname(reg,a),inner[a]));at.append(a)
            if a in lab: out.append('%s\tlabel\tword'%L_(a) if isinstance(i,tuple) else L_(a)+':');at.append(a)
            if isinstance(i,tuple):
                if i[0]=='b':
                    for q in range(0,z,24) if any(d[a:a+z]) else (0,): out.append('\tdb\t'+db(bytes(d[a+q:min(a+z,a+q+24)]) if any(d[a:a+z]) else bytes(z)))
                    at.append(a);continue
                for k in range(i[1]):
                    v=struct.unpack_from('<H',d,a+2*k)[0];out.append('\tdw\t'+(L_(base+v) if i[0]=='t' and base+v in lab else hx(v)));at.append(a+2*k)
                continue
            x=ins(a,i,z)
            if x is None: x='\tdb\t%s\t\t; %s %s'%(', '.join(hx(y) for y in d[a:a+z]),i.mnemonic,i.op_str)
            if (a in FORCE.get(n,())): x='\tdb\t%s\t\t; %s'%(', '.join(hx(y) for y in d[a:a+z]),x.strip().replace('\t',' '))
            out.append(x);at.append(a)
    H=['; %s'%n,'\t.287\n\tEMUL' if any(hasattr(i,'fp') for a,i,z in S) else '',"MOD_TEXT\tsegment byte public 'CODE'",'MOD_TEXT\tends','DGROUP\tgroup\t_DATA','_DATA\tsegment word public \'DATA\'']
    H+=['\textrn\t%s:%s'%z for z in sorted(ext.items()) if z[1]=='byte' and not(n in PORT and z[0]=='_g_d192')]+['_DATA\tends']
    if n in PORT: H+=["_CONST\tsegment word public 'CONST'",'\textrn\t_g_d192:byte','_CONST\tends']      # addressed by its own segment, not through DGROUP
    H=H+['\textrn\t%s:far'%z[0] for z in sorted(ext.items()) if z[1]=='far']
    H+=['MOD_TEXT\tsegment byte public \'CODE\'','\tassume\tcs:MOD_TEXT, ds:DGROUP']+['\textrn\t%s:near'%z[0] for z in sorted(ext.items()) if z[1]=='near']
    H+=['\tpublic\t_%s'%n,'_%s\tlabel\tfar'%n if d[e-1] in(0xcb,0xcf) else '_%s\tlabel\tnear'%n]
    H+=['\tpublic\t_'+match.fname(reg,x) for x in sorted(inner)]
    return '\n'.join(x for x in H if x)+'\n'+'\n'.join(out)+'\nMOD_TEXT\tends\n\tend\n'
FORCE={}
FAR={s*16+o-image.DG*16-2 for s,o in image.rel if s*16+o-image.DG*16>=2}
PORT=('f_240b4','f_240de')
ENTRY=[0x19b94+0x13c1,0x19b94+0x1456,R['root'].data.find(bytes.fromhex('a0905032e4cd10e8')),R['root'].data.find(bytes.fromhex('bf10028cc88ec0be0a02')),R['root'].data.find(bytes.fromhex('558bec83ec04565706e88a06'))]
if __name__=='__main__':
    for n in sys.argv[1:]: print(gen(n))
