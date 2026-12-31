"""names of library data and code as the image uses them: read off the fixups of the library modules found in it"""
import struct,omf,image,collections
from image import *
def scan():
    Dn={};Cn=collections.defaultdict(set);PL={}
    M={}
    for ln in ('CL.LIB','GRAPHICS.LIB','OVERLAY.LIB','EMU.LIB'):
        for m in omf.lib(open(LIBDIR+ln,'rb').read()): M.setdefault((ln,m.name),m)
    c0,_=omf.parse(open(LIBDIR+'C0L.OBJ','rb').read())
    S,pl=libsyms(img)
    todo=[(M[tuple(p[2].split(':'))],p[0],p[1]) for p in pl if tuple(p[2].split(':')) in M]
    todo.append((c0,0,c0.segs[1]['len']))
    for m,a,e in todo:
        k=next(k for k,g in enumerate(m.segs) if g and g['cls'].upper()=='CODE' and g['len']==e-a);g=m.segs[k];PL[a]=(m.name,e-a)
        for n,s,o in m.pub:
            if s==k: Cn[a+o].add(n)
        loc={}
        for p,l,mode,fr,tg,dp,sz in g['fix']:
            if l not in(1,5,3,11): continue
            x=struct.unpack_from('<H',img,a+p)[0]-struct.unpack_from('<H',g['data'],p)[0]-dp&0xffff
            if tg[0]&3==2:
                n=m.ext[tg[1]]
                if mode==0: Cn[(x+a+p+2)&0xffff|0].add(n) if a<0x10000 else 0
                elif l in(3,11):
                    sg=struct.unpack_from('<H',img,a+p+2)[0]
                    if sg==DG: Dn.setdefault(n,x)
                    else: Cn[sg*16+x].add(n)
                else: Dn.setdefault(n,x)
            elif tg[0]&3==0 and m.segs[tg[1]]['cls'].upper()!='CODE': loc[tg[1]]=x
        for n,s,o in m.pub:
            if s in loc: Dn.setdefault(n,(loc[s]+o)&0xffff)
    return Dn,Cn,PL
if __name__=='__main__':
    D,C,P=scan();print(len(D),len(C),len(P));print(sorted((hex(v),k) for k,v in D.items())[:400])
