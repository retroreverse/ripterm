"""write src/app/*.c and src/link.json (addresses, segments, vectors, library placement) from the matched functions"""
import os,json,struct,shutil,pickle
import image,match,omf,pklite
from image import *
root=ROOT;A=root+'/src/app';shutil.rmtree(A,ignore_errors=True);os.makedirs(A)
L={'flags':match.OPT,'segments':sorted(set(SEGS)|{OVM}),'functions':{}}
V=[]
o=0x129d
while 1:
    b=ENDCODE+o
    if img[b]!=0xe8 or img[b+3]!=0xea: break
    of,sg,ix=struct.unpack_from('<HHH',img,b+4);V.append((ix,of));o+=10
L['vectors']=V
# modules start in the middle of a paragraph, so a few functions are addressed from the segment before
X={}
for nm,r in R.items():
    if nm=='dgroup': continue
    for a in r.rel:
        if a>2 and r.data[a-3]==0x9a:
            o,sg=struct.unpack_from('<HH',r.data,a-2);x=sg*16+o
            if 0x6030<=x and sg<OVM and max(q for q in SEGS if q*16<=x)!=sg: X['%05x'%x]=sg
L['symbol_segments']=X
FLAGS={'f_2d379':'-O1 -Og -Om -Ol -y','f_2bed6':'-O1 -Og','f_2ca83':'-O1 -Og'}      # sources that only match without -Om/-Ol
PADDED={'o33_0000':1494,'o51_0000':2204,'o67_0000':2012,'o01_0000':1266,'o12_0000':999,'o14_0000':1336,'o17_0000':8034,'o18_00da':3754,'o39_025a':783,'o44_0000':1774}      # end in a switch table: length without the paragraph padding
for f in match.FUN:
    n=match.fname(f[0],f[1])
    if not match.isok(n): continue
    x='c' if os.path.exists(match.OKDIR+'/%s.c'%n) else 'asm';shutil.copy(match.OKDIR+'/%s.%s'%(n,x),A);d=dict(section=f[0],offset=f[1],size=f[2]-f[1]-(2 if n=='o53_0174' else 0));z=match.opt(f[0],f[1])
    z=FLAGS.get(n,z)
    if f[0]!='root' and f[2]==len(R[f[0]].data):      # last function of an overlay: leave the paragraph padding out
        t=bytes(R[f[0]].data[f[1]:f[2]]).rstrip(b'\0');d['size']=len(t) if t[-1:] in(b'\xcb',b'\xc3') else PADDED.get(n,d['size'])
    if x=='asm': d['src']='asm'
    elif z!=match.OPT: d['flags']=z
    L['functions'][n]=d
# library: module -> {segment index: address}; data addresses deduced from the fixups, then checked by the build
low=img[:0x6030];lib={};ld={};lc={};placed={};skip=[]
mods=list(omf.lib(open(LIBDIR+'CL.LIB','rb').read()));names={p[2] for p in LIBPL}|{'CORELEFT','FNMERGE','FNSPLIT','READU','WRITEU','REALCVT'};LK=[]
EXTRA_LIB={'CORELEFT':(1,0x097b),'FNMERGE':(1,0x22ae),'FNSPLIT':(1,0x22d9),'READU':(1,0x37e6),'WRITEU':(1,0x458c),'REALCVT':(1,0x5e84)}
for m in mods:
    if m.name in placed: continue
    if m.name in EXTRA_LIB:
        k,a=EXTRA_LIB[m.name];lib.setdefault(m.name,{})[k]=a;placed[m.name]=m;LK.append((m,k,a));continue
    for k,sg in enumerate(m.segs):
        if sg and sg['cls'].upper()=='CODE' and sg['len']>=4:
            r=omf.find(low,sg)
            if len(r)==1 and (m.name in names): lib.setdefault(m.name,{})[k]=r[0];placed[m.name]=m;LK.append((m,k,r[0]))
own={}
for m,k,a in sorted(LK,key=lambda z:(z[2],{'HARD':0}.get(z[0].name,1),not z[0].name.startswith('F'),z[0].name in('UNLINK','_STPCPY','DOSVECT'))): own.setdefault(a,m.name)
for m,k,a in LK:
    if own[a]!=m.name: lib.pop(m.name,None);placed.pop(m.name,None)
LK=[z for z in LK if own[z[2]]==z[0].name]
pubs={}
for n,d in lib.items():
    for k,a in d.items():
        for p,s,o in placed[n].pub:
            if s==k: pubs[p]=(0,a+o)
for m,k,a in LK:
    sg=m.segs[k]
    for p,loc,mode,fr,tg,dp,sz in sg['fix']:
        if loc not in(1,3,5,11) : continue
        x=struct.unpack_from('<H',img,a+p)[0]-struct.unpack_from('<H',sg['data'],p)[0]-dp&0xffff
        if tg[0]&3==0 and m.segs[tg[1]]['cls'].upper()!='CODE': lib[m.name].setdefault(tg[1],x)
        elif tg[0]&3==2:
            n=m.ext[tg[1]]
            if mode==0: 
                if n not in pubs: lc.setdefault(n,[0,(x+a+p+2)&0xffff])
            elif loc in(3,11) and img[a+p-1] in(0x9a,0xea): 
                if n not in pubs: lc.setdefault(n,[struct.unpack_from('<H',img,a+p+2)[0],x])
            elif n not in pubs: ld.setdefault(n,x)
for a,ns in LIB.items():
    for n in ns:
        if n not in pubs: lc.setdefault(n,[0,a])
for q in set(match.NPAR) if hasattr(match,'NPAR') else (): pass
import re
for a in range(0,0x6030): lc.setdefault('_lib_%04x'%a,[0,a]) if 0 else None
L.update(library={k:{str(i):v for i,v in d.items()} for k,d in lib.items()},libdata=ld,libcode=lc,library_skip=skip)
# Full link layout metadata so build.py needs zero reference reads during linking
exe_ref=open(root+'/ref/TM.EXE','rb').read()
T=list(pklite.tokens(exe_ref,0x60+0x290));groups,entry,_=pklite.trailer(exe_ref,T[-1][1])
assert sum(len(g) for g in groups)==len(R['root'].rel)
L['root_len']=len(img);L['ovl_len']=len(ov);L['entry']=list(entry);L['root_reloc_groups']=groups
L['c0l']={
    'segs':{'_TEXT':0,'_DATA':0,'_INIT_':0x4edc,'_INITEND_':0x4ef4,'_EXIT_':0x4ef4,'_EXITEND_':0x4ef4,'_BSS':0x4ef4,'_BSSEND':0xd040},
    'syms':{'_main':[0x0636,0x000c],'_C0L_ENTRY':[0,0],'_ovseg_3fa3':[0x3fa3,0]},
    'data_syms':{'__stklen':0x3d8e,'__nfile':0x4986},
}
L['data_sources']=[['APPDATA1.C',0x0094],['APPDATA2.C',0x2400],['SPAWNOD.C',0x4d02],['TAILDATA.C',0x4e9c]]
L['lib_data']=[
    ['ATEXIT',2,0x46e6,{}],['CTYPE',2,0x46e8,{}],['EXIT',2,0x47ea,{}],['FILES',2,0x47f6,{}],
    ['FILES2',2,0x4986,{}],['RAND',2,0x49b0,{}],['SETARGV',2,0x49b4,{}],['SETENVP',2,0x49c4,{}],
    ['SYSTEM',2,0x49c8,{}],['CTIME',2,0x49dc,{}],['PUTC',2,0x4bb2,{}],['SETVBUF',2,0x4bb4,{}],
    ['STAT',2,0x4bb8,{}],['TIMECVT',2,0x4bbc,{}],['TZSET',2,0x4bc8,{'3':0xca7a}],['FMODE',2,0x4bfc,{}],
    ['IOERROR',2,0x4c00,{}],['MKNAME',2,0x4c5c,{}],['VPRINTER',2,0x4c66,{}],['FBRK',2,0x4cce,{}],
    ['CVTFAK',2,0x4cd0,{}],['TMPFILE',2,0x4e98,{}],
    ['SETUPIO',4,0x4edc,{}],['SETARGV',3,0x4ee2,{}],['SETENVP',3,0x4ee8,{}],['TZSET',4,0x4eee,{}],
]
secs={}
for i in range(1,77):
    nm='ov%02d'%i if i<76 else 'dgroup';r=R[nm]
    seg,_,lo,hi,_,paras,nr,_,_,_=struct.unpack_from('<HHHBBHHHHH',img,ENDCODE+0xb71+18*i)
    order=[(s-seg)*16+o for o,s in r.rawrel]
    assert len(order)==len(r.rel) and set(order)==r.rel
    special={str((s-seg)*16+o):[o,s] for o,s in r.rawrel if s!=seg}
    d={'i':i,'seg':seg,'pos':(lo|hi<<16)*16,'paras':paras,'nr':nr,'reloc_order':order}
    if special: d['reloc_special']=special
    secs[nm]=d
L['sections']=secs
json.dump(L,open(root+'/src/link.json','w'),indent=0,sort_keys=True);print(len(L['functions']),'functions',len(lib),'modules',len(V),'vectors',len(ld),len(lc),len(secs),'sections')
