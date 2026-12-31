# small.py N kind : smallest functions of a failure class
import pickle,image,match,sys,sbs
r=pickle.load(open(image.WORK+'/res.pkl','rb')); L=[]
for f in match.FUN:
    v=r.get((f[0],f[1])); 
    if v and v[0].startswith(sys.argv[2]) and not match.isok(match.fname(f[0],f[1])): L.append((f[2]-f[1],f,v))
L.sort(key=lambda x:x[0]); a=int(sys.argv[3]) if len(sys.argv)>3 else 0
print(len(L))
for n,f,v in L[a:a+int(sys.argv[1])]:
    print('=====',match.fname(f[0],f[1]),n,v[0]); print(v[1][v[1].index('\n\n'):].strip() if '\n\n' in v[1] else v[1])
    if v[2] is not None: sbs.show(image.R[f[0]].data[f[1]:f[2]],v[2])
