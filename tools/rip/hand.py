"""hand corrections: python hand.py edits.txt
blocks:  @@ fn  /  - old  /  + new   (old must occur once; multi-line with several - or + lines)
applied to the decompiled source of the last run (or to work/hand/fn.c if it exists), compiled, compared, saved when equal"""
import sys,os,re,pickle,shutil,match,image,dos,score,difflib,sbs
from image import R,Ctx
res=pickle.load(open(image.WORK+'/res.pkl','rb'));FE={match.fname(f[0],f[1]):f for f in match.FUN};HD=image.WORK+'/hand';os.makedirs(HD,exist_ok=True)
def blocks(t):
    cur=None;o=[];n=[]
    def flush():
        nonlocal o,n
        if o or n: E[cur].append(('\n'.join(o),'\n'.join(n)));o=[];n=[]
    E={}
    for l in t.split('\n'):
        if l.startswith('@@'): flush();cur=l[2:].strip();E.setdefault(cur,[])
        elif l.startswith('- '):
            if n: flush()
            o.append(l[2:])
        elif l.startswith('+ ') or l=='+': n.append(l[2:])
        elif not l.strip(): flush()
        elif n: n.append(l)
    flush();return E
def show(o,c,C=1,mx=int(os.environ.get("MX","16"))):
    A=sbs.lst(o);B=sbs.lst(c);k=lambda x:x[1] if x[1][0]!='j' and x[1][:4]!='call' and x[1][:5]!='lcall' else x[1].split()[0]
    out=[]
    for op,i,j,q,l in difflib.SequenceMatcher(None,[k(x) for x in A],[k(x) for x in B],autojunk=False).get_opcodes():
        if op=='equal': out+=[(0,' ',x) for x in A[i:j]]
        else: out+=[(1,'-',x) for x in A[i:j]]+[(1,'+',x) for x in B[q:l]]
    H=[x for x,z in enumerate(out) if z[0]];keep=sorted({y for x in H for y in range(max(0,x-C),min(len(out),x+C+1))});last=-1
    for x in keep[:mx]:
        if x!=last+1: print('   ..')
        last=x;print('   %s %03x %s'%(out[x][1],*out[x][2]))
    if not H:
        d=[x for x in range(min(len(o),len(c))) if o[x]!=c[x]];print('   bytes differ at',[hex(x) for x in d[:8]])
        for q,w in zip(A,B):
            if q!=w: print('   ',q,w)
def main():
    E=blocks(open(sys.argv[1]).read());w=image.WORK+'/cc/hand';shutil.rmtree(w,ignore_errors=True);os.makedirs(w);J=[]
    for n,ed in E.items():
        vn=n;n=n.split('#')[0]
        f=FE[n];o=res[f[:2]];hp=HD+'/'+n+'.c'
        tx=open(hp).read() if os.path.exists(hp) else o[1]
        bad=0
        for a,b in ed:
            if a=='ALL': tx=b+'\n';continue
            if a.startswith('RE '): tx,c=re.subn(a[3:],b,tx,flags=re.M)
            else:
                c=tx.count(a);tx=tx.replace(a,b) if c==1 else tx
                if c!=1: print(vn,'EDIT count',c,repr(a[:80]));bad=1
            if c==0: print(n,'no match',a[:80]);bad=1
        J.append((vn,tx));open(w+'/T%d.C'%(len(J)-1),'w',newline='\r\n').write(tx)
    dos.run(w,match.cmds([('T%d'%k,match.opt(*FE[z[0].split('#')[0]][:2])) for k,z in enumerate(J)]),600)
    got=set()
    for k,(vn,tx) in enumerate(J):
        n=vn.split('#')[0]
        if n in got: continue
        f=FE[n];p=w+'/T%d.OBJ'%k
        if not os.path.exists(p):
            print('XX',vn,'compile error');q=[x for x in os.listdir(w) if x.upper().startswith('LOG')];print('\n'.join(l for l in open(w+'/'+q[0],errors='replace').read().split('\n') if re.match(r'(Error|Fatal) t%d\.c'%k,l)) if q else '');continue;q=[x for x in os.listdir(w) if x.upper().startswith('T%d.'%k) or x.upper()=='LOG.TXT' or x.upper().endswith('.OUT')]
            for x in q:
                if not x.upper().endswith('.C'): print(open(w+'/'+x,errors='replace').read()[-600:])
            continue
        import bcdec
        D={'f':match.reff(f)}
        hd=[l for l in tx.split('\n') if re.search(r'\b%s\('%n,l) and not l.rstrip().endswith(';') and l[:1]!=' ']
        D['cn']=n.upper() if hd and 'pascal' in hd[-1] else '_'+n
        r,c=match.compare(open(p,'rb').read(),D,Ctx(R,R[f[0]]),n)
        if r==0: match.saveok(n,tx);got.add(n);print('OK',vn,f[2]-f[1])
        else:
            open(HD+'/'+n+'.try.c','w').write(tx);res[f[:2]]=(('D',),tx,c,None)
            print('--',vn,r,None if c is None else score.score(bytes(R[f[0]].data[f[1]:f[2]]),c))
            if c is not None: show(bytes(R[f[0]].data[f[1]:f[2]]),c)
    pickle.dump(res,open(image.WORK+'/hand.pkl','wb'))
if __name__=='__main__': main()
