"""where in the machine code an Unsup was raised"""
import sys,match,bcdec,traceback,pickle,image
from image import R
res=pickle.load(open(image.WORK+'/res.pkl','rb'));pat=sys.argv[1];n=int(sys.argv[2]) if len(sys.argv)>2 else 6
for f in match.FUN:
    st=res[(f[0],f[1])][0]
    if not st[2:].startswith(pat) or n<=0: continue
    n-=1;ex=[None];oi=bcdec.Exec.__init__
    def ini(s,ff,oi=oi): oi(s,ff);ex[0]=s
    bcdec.Exec.__init__=ini
    try: match.source(*f[:3]);print(match.fname(*f[:2]),'fine')
    except Exception as e:
        x=ex[0];cur=getattr(x,'cur',None) if x else None
        tb=traceback.extract_tb(e.__traceback__);print('##',match.fname(*f[:2]),f[2]-f[1],repr(e)[:80],'at',cur and hex(cur),[q.name+':%d'%q.lineno for q in tb[-4:]])
        if cur:
            I=x.f.ins;K=sorted(I);k=K.index(cur) if cur in K else 0
            for a in K[max(0,k-9):k+4]: print('   %05x %s %s'%(a,I[a].mnemonic,I[a].op_str))
    bcdec.Exec.__init__=oi
