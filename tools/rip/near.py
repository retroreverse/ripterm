"""compact list of the first difference of every compiling, non-identical function"""
import pickle,difflib,sys,match,image,sbs
r=pickle.load(open(image.WORK+'/res.pkl','rb'));F={(f[0],f[1]):f for f in match.FUN};o=[]
def norm(t):
    a=t.split(' ',1)
    if a[0][0]=='j' or a[0] in('call','lcall'): return a[0]
    import re
    return re.sub(r'\[0x[0-9a-f]{3,4}\]|\[0\]','[G]',re.sub(r'\[bp [-+] (0x)?[0-9a-f]+\]','[bp]',t))
for k,v in r.items():
    if not v[0].startswith('D') or v[2] is None: continue
    f=F[k];d=image.R[k[0]].data[f[1]:f[3]];A=[x[1] for x in sbs.lst(d)];B=[x[1] for x in sbs.lst(v[2][:len(v[2])])]
    a=[norm(x) for x in A];b=[norm(x) for x in B];sm=difflib.SequenceMatcher(None,a,b,autojunk=False)
    ops=[z for z in sm.get_opcodes() if z[0]!='equal'];n=sum(max(j-i,m-l) for _,i,j,l,m in ops)
    o.append((n/len(A)**.5,n,len(A),match.fname(*k),v[0],[(' ; '.join(A[max(0,i-1):j][:5])+'  =>  '+' ; '.join(B[max(0,l-1):m][:5])) for _,i,j,l,m in ops[:2]]))
o.sort()
lo,hi=int(sys.argv[1]),int(sys.argv[2])
for x in o[lo:hi]: print(x[3],x[4],'n=%d/%d'%(x[1],x[2]));[print('     ',z[:230]) for z in x[5]]
