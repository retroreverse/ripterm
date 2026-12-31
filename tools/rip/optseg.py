"""optseg.py lo hi opt... : matches in an address range of the root (or a region name) with each set of switches"""
import sys,match,time
a=sys.argv[1:]
if a[0]=='root': S=[f for f in match.FUN if f[0]=='root' and int(a[1],16)<=f[1]<int(a[2],16)];a=a[3:]
else: S=[f for f in match.FUN if f[0] in a[0].split(',')];a=a[1:]
for o in a:
    match.OPT=match.NCHK=o;match.OPTSEG={};r=match.attempt([((f[0],f[1]),f[0],f[1],f[2],{}) for f in S]);ok={k for k,v in r.items() if v[0]=='OK'}
    print('%3d/%d %6d bytes %s'%(len(ok),len(S),sum(f[2]-f[1] for f in S if (f[0],f[1]) in ok),o),[v[0][:40] for v in r.values() if v[0][0] in 'UXE'][:3],flush=True)
