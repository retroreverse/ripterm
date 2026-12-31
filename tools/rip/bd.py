import pickle,image,sys,match
r=pickle.load(open(image.WORK+'/res.pkl','rb'))
for n in sys.argv[1:]:
    f=[x for x in match.FUN if match.fname(x[0],x[1])==n][0]; v=r[f[0],f[1]]; a=image.R[f[0]].data[f[1]:f[2]]; b=v[2]
    print(n,v[0],[('%x'%i,a[i:i+1].hex(),b[i:i+1].hex()) for i in range(len(a)) if a[i]!=b[i]][:12])
