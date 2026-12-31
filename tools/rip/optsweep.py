import match,sys,collections
sel=match.FUN;out={}
for o in ['-O1','-O1 -Oc','-O1 -Og']:
    match.OPT=o;r=match.attempt([((f[0],f[1]),f[0],f[1],f[2],{}) for f in sel]);ok={k for k,v in r.items() if v[0]=='OK'};out[o]=ok
    print(o,len(ok),sum(f[2]-f[1] for f in sel if (f[0],f[1]) in ok),'new vs base',len(ok-out.get('-O1 -Oc',set())),flush=True)
import pickle;pickle.dump(out,open('../work/optsweep.pkl','wb'))
n=lambda k:match.fname(*k)
A,B,C=out['-O1'],out['-O1 -Oc'],out['-O1 -Og']
print('O1 only',[n(k) for k in A-B],'Oc not O1',[n(k) for k in B-A],'Og not O1',[n(k) for k in C-A],'O1 not Og',[n(k) for k in A-C])
