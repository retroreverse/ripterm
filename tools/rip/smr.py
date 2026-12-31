# smr.py lo hi N skip: smallest failing root functions of a range with listing (only differing lines and 1 context)
import pickle,image,match,sys,sbs,io,contextlib
r=pickle.load(open(image.WORK+'/res.pkl','rb')); L=[]
lo,hi,n,sk=int(sys.argv[2],16),int(sys.argv[3],16),int(sys.argv[4]),int(sys.argv[5])
for f in match.FUN:
    v=r.get((f[0],f[1]))
    if v and f[0]==sys.argv[1] and lo<=f[1]<hi and not match.isok(match.fname(f[0],f[1])): L.append((f[2]-f[1],f,v))
L.sort(key=lambda x:x[0]); print(len(L))
for m,f,v in L[sk:sk+n]:
    print('=====',match.fname(f[0],f[1]),m,v[0]); print(v[1][v[1].index('\n\n'):].strip() if '\n\n' in v[1] else v[1])
    if v[2] is not None:
        q=io.StringIO()
        with contextlib.redirect_stdout(q): sbs.show(image.R[f[0]].data[f[1]:f[2]],v[2])
        l=q.getvalue().split('\n'); k=[i for i,x in enumerate(l) if len(x)>40 and x[40] in '|~' and 'call' not in x[:12] and x[5:7]!='j']; s=sorted({j for i in k for j in (i-1,i,i+1) if 0<=j<len(l)}); print('\n'.join(l[j] for j in s[:40]))
