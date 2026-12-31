"""optn.py n opt... : how many of a sample of n functions match with each set of switches"""
import sys,random,match,time
random.seed(5);n=int(sys.argv[1]);S=random.sample([f for f in match.FUN if 40<f[2]-f[1]<260 and f[0]!='x'],n)
for o in sys.argv[2:]:
    t=time.time();match.OPT=o;r=match.attempt([((f[0],f[1]),f[0],f[1],f[2],{}) for f in S]);print('%4d %-40s %.0fs'%(sum(v[0]=='OK' for v in r.values()),o,time.time()-t),flush=True)
