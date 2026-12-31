# recompile every saved source of the root modules with special switches; list those that no longer match
import match,image,sys
from image import R,Ctx
S=[f for f in match.FUN if match.isok(match.fname(f[0],f[1])) and (len(sys.argv)<2 or match.opt(f[0],f[1])==sys.argv[1])]
J=[];D={}
for f in S:
    n=match.fname(f[0],f[1]);p=match.OKDIR+'/%s.c'%n
    import os
    if not os.path.exists(p): continue
    J.append(((f[0],f[1]),open(p).read()))
C=match.compile_all(J);bad=[]
for (k,t) in J:
    f=next(x for x in S if (x[0],x[1])==k);n=match.fname(*k)
    try: d=match.source(*f[:3])[0]
    except Exception: d=dict(f=match.reff(f),head='')
    d['cn']='_'+n
    r=match.compare(C[k][0],d,Ctx(R,R[k[0]]),n)[0] if C[k][0] else 'nocompile'
    if r!=0: bad.append(n)
print(len(J),'checked; bad:',*bad)
