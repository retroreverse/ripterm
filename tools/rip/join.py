"""join.py: put the separately compiled functions of a module into one object file.
Each function was compiled on its own; its bytes and fixups are taken over unchanged, calls between functions of the module become
references inside the segment, everything else stays an external name.  TLINK does the rest."""
import struct,re,omf
def rec(t,b): b=bytes([t])+struct.pack('<H',len(b)+1)+bytes(b);return b+bytes([-sum(b)&255])
def nm(s): s=s.encode('latin1');return bytes([len(s)])+s
def ix(n): return bytes([n]) if n<128 else bytes([0x80|n>>8,n&255])
CANON=re.compile(r'^_?(f_[0-9a-f]{5}|o\d+_[0-9a-f]{4})$',re.I)
def canon(n):
    m=CANON.match(n);return m[1].lower() if m else None
class Obj:
    """an object file under construction: segments with bytes, fixups (pos,loc,mode,frame,target,disp)"""
    def __init__(s,name): s.name=name;s.tasm=s.ovl=False;s.ln=[''];s.seg=[None];s.ext=[None];s.pub=[];s.exix={};s.grp=[]
    def lname(s,n):
        if n not in s.ln: s.ln.append(n)
        return s.ln.index(n)+1      # name 1 is the empty name
    def segment(s,name,cls,align=1,data=b'',fix=(),comb=2,length=None): s.seg.append(dict(name=name,cls=cls,align=align,comb=comb,data=data,fix=list(fix),len=len(data) if length is None else length));return len(s.seg)-1
    def extern(s,n):
        if n not in s.exix: s.ext.append(n);s.exix[n]=len(s.ext)-1
        return s.exix[n]
    def bytes(s):
        for g in s.seg[1:]: g['n']=s.lname(g['name']);g['c']=s.lname(g['cls'])
        G=[(s.lname(n),l) for n,l in s.grp];o=rec(0x80,nm(s.name))+(rec(0x88,b'\0\xa1\1TD') if s.ovl else b'')      # the comment BCC -Yo writes
        # memory model comment as BC++ writes it is not needed; names, segments, groups
        b=b''
        for n in s.ln:
            if len(b)+len(n)+1>900: o+=rec(0x96,b);b=b''
            b+=nm(n) if n or 1 else b''
        o+=rec(0x96,b)
        for g in s.seg[1:]: o+=rec(0x98,bytes([g['align']<<5|g['comb']<<2])+struct.pack('<H',g['len'])+ix(g['n'])+ix(g['c'])+ix(1))
        for n,l in G: o+=rec(0x9a,ix(n)+b''.join(b'\xff'+ix(k) for k in l))
        b=b''
        for n in s.ext[1:]:
            if len(b)+len(n)+2>900: o+=rec(0x8c,b);b=b''
            b+=nm(n)+b'\0'
        if b: o+=rec(0x8c,b)
        for n,k,a in s.pub:
            g=next((q+1 for q,(x,l) in enumerate(s.grp) if k in l),0);o+=rec(0x90,ix(g)+ix(k)+nm(n)+struct.pack('<H',a)+b'\0')
        for k,g in enumerate(s.seg):
            if k==0 or not g['data']: continue
            F=sorted(g['fix']);d=g['data'];p=0;q=0
            while p<len(d):
                e=min(len(d),p+1024)
                for f in F:       # BC++ starts a new record at a fixed-up word behind 1016 or a pointer behind 1020
                    if f[0]>=p+{3:1021,2:1023}.get(f[1],1017): e=min(e,f[0]);break
                o+=rec(0xa0,ix(k)+struct.pack('<H',p)+bytes(d[p:e]));b=b''
                r=q
                while r<len(F) and F[r][0]<e: r+=1
                for pos,loc,mode,fr,tg,dp in (F[q:r] if s.tasm else reversed(F[q:r])):          # BC++ lists the fixups of a record from the end, TASM from the start
                    v=0x8000|mode<<14|loc<<10|pos-p
                    x=bytes([v>>8,v&255]);fd=(fr[0]<<4)|(0 if dp else 4)|tg[0]
                    x+=bytes([fd])+(ix(fr[1]) if fr[0]<3 else b'')+ix(tg[1])+(struct.pack('<H',dp) if dp else b'')
                    if len(b)+len(x)>900: o+=rec(0x9c,b);b=b''
                    b+=x
                if b: o+=rec(0x9c,b)
                p=e;q=r
        return o+rec(0x8a,b'\0')
# run-time library data the functions use, and names the library asks for
LIBD={'007f':('_errno',0),'cae3':('__ctype',1),'cc18':('__streams',0x28)}
ALIAS={'f_06f07':'_main','f_071d9':'__graphgetmem'}
CASE={'_remove':'_unlink','___setcursortype':'__setcursortype'}
def merge(O,b):
    """add the variables of a separately compiled data source to the module"""
    m,_=omf.parse(b);mp={};DGN=[i for i,(n,l) in enumerate(O.grp) if n=='DGROUP']
    if not DGN: O.grp.append(('DGROUP',[]));DGN=[len(O.grp)-1]
    G=O.grp[DGN[0]][1]
    for i,g in enumerate(m.segs):
        if not g or g['cls'].upper()=='CODE': continue
        k=next((q for q,h in enumerate(O.seg) if h and h['name']==g['name']),None)
        if k is None:
            if not g['len']: continue
            k=O.segment(g['name'],g['cls'],2,b'')
        mp[i]=k;h=O.seg[k]
        if h['len'] and g['len']: raise ValueError('two sources for '+g['name'])
        if g['len']: h['len']=g['len'];h['data']=bytes(g['data']) if g['name']!='_BSS' else b''
        if k not in G and (g['name']!='_CONST' or g['len']): G.append(k)
    for i,k in mp.items():
        C=bytearray(O.seg[k]['data']);F=[]
        for p,loc,mode,fr,tg,dp,z in m.segs[i]['fix']:
            if tg[0]&3==2:
                x=m.ext[tg[1]];x='_EGAVGA_driver_far' if canon(x)=='f_1b1c0' else x;F.append((p,loc,mode,(1,DGN[0]+1) if x.startswith('_g_') else (5,0),(2,O.extern(x)),dp))
            else:
                t=mp[tg[1]] if tg[0]&3==0 else None;F.append((p,loc,mode,(1,DGN[0]+1),(0,t),dp))
        if m.segs[i]['len']: O.seg[k]['fix']=F
    O.pub+=[(n,mp[s],o) for n,s,o in m.pub if s in mp]
def dataonly(name,b,extra=()):
    O=Obj(name);O.segment(name+'_TEXT','CODE',1,b'');O.grp.append(('DGROUP',[]))
    if b: merge(O,b)
    else: O.grp=[]
    for n,c in extra: O.grp[0][1].append(O.segment(n,c,2,b''))
    return O.bytes()
def join(name,segname,start,funcs,publics,libname,align=1,size=None,cls='CODE',data=None,ovl=False,tasm=False):
    """funcs: [(name,offset,size,kind,object)]; publics: names in the order they are to be declared; returns object bytes, problems"""
    O=Obj(name);O.tasm=tasm;O.ovl=ovl;end=max(o+z for n,o,z,k,b in funcs)-start if size is None else size;C=bytearray(end);FX=[];bad=[];own={n:o-start for n,o,z,k,b in funcs}
    PF=[(omf.parse(b)[0],n,o,z,k) for n,o,z,k,b in funcs]
    for m,n,o,z,k in PF:                                  # labels inside assembler sources
        base=next(a for q,g,a in m.pub if canon(q)==n);
        if k=='asm':
            for q,g,a in m.pub:
                if canon(q) and canon(q)!=n: own.setdefault(canon(q),o-start+a-base)
    code=O.segment(segname,cls,align,C);dg=None
    def dgroup():
        nonlocal dg
        if dg is None: O.segment('_DATA','DATA',2,b'');O.grp.append(('DGROUP',[len(O.seg)-1]));dg=1
        return dg
    def const():          # the segment of the port table, not its group
        q=[i for i,g in enumerate(O.seg) if g and g['name']=='_CONST']
        return q[0] if q else O.segment('_CONST','CONST',2,b'')
    for m,n,o,z,k in PF:
        cs=next(g for q,g,a in m.pub if canon(q)==n);sg=m.segs[cs];lo=next(a for q,g,a in m.pub if canon(q)==n)
        inv={a:canon(q) for q,g,a in m.pub if g==cs and canon(q)}
        hi=sg['len'] if k=='asm' else min([sg['len']]+[a for a in inv if a>lo])
        if hi-lo>z: hi=lo+z
        if hi-lo<z-15: bad.append((n,'size %d expected %d'%(hi-lo,z)))
        c=bytearray(sg['data'][lo:hi]);at=o-start;done=set();w=lambda q: struct.unpack_from('<H',c,q)[0]
        def inside(t):      # offset in the compiled segment -> offset in the module
            if lo<=t<hi: return at+t-lo
            if t in inv and inv[t] in own: return own[inv[t]]
            raise KeyError('reference to %x'%t)
        try:
            for p,loc,mode,fr,tg,dp,fz in sg['fix']:
                if not lo<=p<hi: continue
                q=p-lo;done.add(q);kt,ti=tg[0]&3,tg[1];pos=at+q
                if kt==2:
                    x=m.ext[ti];cx=canon(x)
                    if x[3:] in LIBD and x.startswith('_g_'):
                        y,ad=LIBD[x[3:]];struct.pack_into('<H',c,q,(w(q)+ad)&0xffff) if ad else 0;FX.append((pos,loc,mode,(5,0),(2,O.extern(y)),dp));continue
                    if x=='_g_d192' and k=='asm' and n in('f_240b4','f_240de'): FX.append((pos,loc,mode,(0,const()),(2,O.extern(x)),dp));continue
                    if x.startswith('_g_'): fr_=(1,dgroup());FX.append((pos,loc,mode,fr_,(2,O.extern(x)),dp));continue
                    if cx in own:
                        if mode==0 and loc==1: struct.pack_into('<H',c,q,(own[cx]-(pos+2)+w(q))&0xffff)
                        elif mode==0 and loc==0: c[q]=(own[cx]-(pos+1)+c[q])&255
                        elif loc==2: FX.append((pos,2,mode,(5,0),(0,code),0))
                        else: struct.pack_into('<H',c,q,(own[cx]+w(q)+dp)&0xffff);FX.append((pos,YO.get(loc,loc) if ovl and mode and k=='asm' else loc,mode,(5,0),(0,code),0))
                        continue
                    if cx=='f_1b1c0': x='_EGAVGA_driver_far'
                    elif cx: x='_'+cx
                    else: x=libname(x);x=CASE.get(x,x)
                    FX.append((pos,loc,mode,(5,0),(2,O.extern(x)),dp))
                elif kt==0:
                    if m.segs[ti]['cls'].upper()=='CODE':
                        if loc==2: FX.append((pos,2,mode,(5,0),(0,code),0))
                        else: struct.pack_into('<H',c,q,inside(w(q)+dp));FX.append((pos,YO.get(loc,loc) if ovl and mode and k=='asm' and w(q) in own.values() else loc,mode,(5,0),(0,code),0))
                    else: FX.append((pos,loc,mode,(1,dgroup()),(1,dgroup()),0));loc==2 or bad.append((n,'data reference'))
                else: FX.append((pos,loc,mode,(1,dgroup()),(1,dgroup()),0));loc==2 or bad.append((n,'group reference'))
            p=0
            if k=='c':
                for q in CALLS(c):
                    if q+1 in done: continue
                    t=(lo+q+3+struct.unpack_from('<h',c,q+1)[0])&0xffff
                    if not lo<=t<hi and t in inv: struct.pack_into('<H',c,q+1,(own[inv[t]]-(at+q+3))&0xffff)
        except KeyError as e: bad.append((n,str(e)))
        C[at:at+len(c)]=c
    O.seg[code]['data']=bytes(C);O.seg[code]['len']=len(C);O.seg[code]['fix']=FX
    O.pub=[('_'+n,code,own[n]) for n in publics if n in own]+[(ALIAS[n],code,own[n]) for n in own if n in ALIAS]
    if data:                                              # the module's own variables: (bytes, [(name, offset)])
        dgroup();merge(O,data)
    if 'f_06f07' in own: O.extern('__setargv__')      # what BCC asks for when main has arguments
    return O.bytes(),bad,own
YO={1:5}      # BCC -Yo: offsets of functions are 'loader resolved', TLINK takes them from the overlay stub
def CALLS(c):
    q=c.find(b'\xe8')
    while q>=0 and q+3<=len(c): yield q;q=c.find(b'\xe8',q+1)
