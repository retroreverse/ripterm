"""cmpf.py fn: source and side by side listing of the last try"""
import sys,pickle,image,match,sbs
r=pickle.load(open(image.WORK+'/res.pkl','rb'))
for n in sys.argv[1:]:
    f=[x for x in match.FUN if match.fname(x[0],x[1])==n][0];v=r[f[0],f[1]];print(n,v[0]);print(v[1])
    if v[2] is not None: sbs.show(image.R[f[0]].data[f[1]:f[2]],v[2])
