import sys,pickle,match,image,score,difflib
from image import R
res=pickle.load(open(image.WORK+'/res.pkl','rb'));FE={(f[0],f[1]):f for f in match.FUN};L=[]
for k,v in res.items():
    if not match.isok(match.fname(*k)) and v[0][0]=='D' and v[2] is not None:
        f=FE[k];o=bytes(R[k[0]].data[f[1]:f[2]]);L.append((score.score(o,v[2]),f[2]-f[1],match.fname(*k),o,v[2]))
L.sort(key=lambda x:x[:3]);lo,hi=int(sys.argv[1]),int(sys.argv[2])
import collections
print(len(L),'score<=3:',sum(x[0]<=3 for x in L),'<=8',sum(x[0]<=8 for x in L),'<=20',sum(x[0]<=20 for x in L))
for sc,sz,n,o,c in L[lo:hi]:
    a=score.norm(o);b=score.norm(c);h=[]
    for t,i,j,k,l in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if t!='equal': h.append('%s => %s'%(' ; '.join(a[i:j][:4]),' ; '.join(b[k:l][:4])))
    print(n,sz,sc,'  ||  '.join(h[:3])[:260])
