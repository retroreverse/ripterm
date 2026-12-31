# per segment: matched/failing
import pickle,image,match,collections
r=pickle.load(open(image.WORK+'/res.pkl','rb')); S=collections.OrderedDict()
for f in match.FUN:
    v=r.get((f[0],f[1])); 
    if not v: continue
    k=f[0] if f[0]!='root' else '%05x'%([x for x in image.SEGS if x*16<=f[1]][-1]*16)
    q=S.setdefault(k,collections.Counter()); n=match.fname(f[0],f[1]); c='ok' if match.isok(n) else v[0][:1]; q[c]+=1; q['b'+c]+=f[2]-f[1]
for k,q in S.items():
    print('%s ok%d/%d D%d/%d U%d/%d'%(k,q['ok'],q['bok'],q['D'],q['bD'],q['U']+q['X']+q['E'],q['bU']+q['bX']+q['bE']),end=' ; ')
