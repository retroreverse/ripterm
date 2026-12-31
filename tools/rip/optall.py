"""optall.py opt... : for every module, how many functions match with each set of switches"""
import sys,match,time,pickle,image,collections,os
def seg(f): return f[0] if f[0]!='root' else [x for x in image.SEGS if x*16<=f[1]][-1]*16
P=image.WORK+'/optall.pkl';T=pickle.load(open(P,'rb')) if os.path.exists(P) else {}
S=[f for f in match.FUN if f[0]!='root' or f[1]<0x24160]
for o in sys.argv[1:]:
    if o in T: continue
    t=time.time();match.OPT=match.NCHK=o;match.OPTSEG={};r=match.attempt([((f[0],f[1]),f[0],f[1],f[2],{}) for f in S]);T[o]={k for k,v in r.items() if v[0]=='OK'};print(o,len(T[o]),'%.0fs'%(time.time()-t),flush=True);pickle.dump(T,open(P,'wb'))
M=collections.OrderedDict()
for f in S: M.setdefault(seg(f),[]).append(f)
b0='-d -O1 -k'
for m,L in M.items():
    c={o:sum((f[0],f[1]) in T[o] for f in L) for o in T};b=max(c.values())
    if b>c.get(b0,0): print(m if isinstance(m,str) else '%05x'%m,len(L),'base',c.get(b0),{o:n for o,n in c.items() if n==b})
