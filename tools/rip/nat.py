"""hand-written C: python nat.py file.txt
blocks '@@ fn[#variant]' followed by the C text of the function (and, where needed, its own extern/static/#define lines).  Every global, function or
library routine without a declaration of its own gets the declaration most of the matched sources use for it.
Compiled, compared, shown; saved to work/ok when every byte is equal."""
import sys,os,re,glob,collections,shutil,match,image,dos,score,hand
from image import R,Ctx
FE=hand.FE;D=collections.defaultdict(collections.Counter)
for p in glob.glob(image.WORK+'/ok_O1k/*.c'):
    for l in open(p):
        m=re.match(r'extern .*?\b([A-Za-z_]\w*)\s*(?:\(.*\)|\[\])?;\s*$',l)
        if m: D[m[1]][l.strip()]+=1
KW=set('if while for switch return sizeof case do else goto break continue default int char long unsigned far near void MK_FP'.split())
LIBD={k:'extern char far * far %s();'%k for k in 'strchr strrchr strupr strlwr strstr strcat strcpy malloc realloc memchr getenv strncpy strtok strpbrk'.split()}
LIBD.update(strlen='extern unsigned far strlen();',dos_getvect='extern long far dos_getvect();',atol='extern long far atol();',coreleft='extern unsigned long far coreleft();')
STDIO=set('fopen fclose fputc fgetc _fputc _fgetc fputs fgets fread fwrite fseek ftell fprintf sprintf printf unlink rename ungetc fflush setvbuf vsprintf puts gets fileno putc getc feof ferror remove perror'.split())
def nearcalls(n):
    """functions the reference reaches with a near call -> 1 near, 0 far (push cs)"""
    f=FE[n];c=Ctx(R,R[f[0]]);o={};pr=None
    for a,i in sorted(match.Lin(*f[:3]).ins.items()):
        if i.mnemonic=='call' and i.operands[0].type==2:
            try: o[c.callname(i)]=0 if pr is not None and pr.op_str=='cs' and pr.mnemonic=='push' else 1
            except Exception: pass
        pr=i
    return o
def full(tx,n):
    own=set(re.findall(r'^\s*(?:extern|static)\b.*?\b(\w+)\s*(?:\(.*\)|\[\w*\])?\s*[;{]',tx,re.M))|set(re.findall(r'^#define\s+(\w+)',tx,re.M))|set(re.findall(r'^\w[\w \*]*?\b(\w+)\s*\([^;\n]*\)\s*(?:\{|$)',tx,re.M))|{n}
    for l in re.findall(r'^extern .*$',tx,re.M): own|=set(re.findall(r'\b[gfo]\w*_[0-9a-f]+\b',l))
    H=[];ids=dict.fromkeys(re.findall(r'\b[gfo]\d*_[0-9a-f]{4,5}\b|\b[A-Za-z_]\w*(?=\s*\()',tx))
    if '<string.h>' in tx: own|=set('strchr strrchr strupr strlwr strstr strcat strcpy strlen memcpy memset memcmp memchr memmove memicmp strcmp stricmp strncpy strncmp strnicmp setmem movmem strtok strpbrk strspn strcspn'.split())
    if '<stdio.h>' in tx: own|=STDIO
    NC=nearcalls(n)
    for i in ids:
        if i in own or i in KW: continue
        if i in NC and i!=n:
            H.append('%s %s %s() { }'%('long' if any('extern long' in x for x in D[i]) else 'int','near' if NC[i] else 'far',i));continue
        if i in LIBD: H.append(LIBD[i])
        elif D[i]: H.append(D[i].most_common(1)[0][0])
        elif re.match(r'f_|o\d',i): H.append('extern int far %s();'%i)
        elif i in match.INTR: H.append(match.INTR[i])
        elif i.startswith('g_'): H.append('extern int %s;'%i if re.search(r'%s\s*(?:[-+|&^]?=|\+\+|--|[<>!&|+*/%%^)]\s*[^,;]*[;{)]|\?)|(?:--|\+\+|!|&)%s'%(i,i),tx) and not re.search(r'%s\s*[\[]|[(,]\s*%s\s*[,)](?!\s*(?:\{|\w|&|\|))'%(i,i),tx) else 'extern char %s[];'%i)
    if 'MK_FP' in tx and '#define MK_FP' not in tx: H.insert(0,'#define MK_FP(s,o) ((void _seg *)(s) + (void near *)(o))')
    return '\n'.join(H)+'\n\n'+tx.strip('\n')+'\n'
def main():
    J=[];w=image.WORK+'/cc/nat';shutil.rmtree(w,ignore_errors=True);os.makedirs(w)
    for b in re.split(r'^@@ ',open(sys.argv[1]).read(),flags=re.M)[1:]:
        h,_,tx=b.partition('\n');vn=h.strip();n=vn.split('#')[0];tx=full(tx,n)
        open(w+'/T%d.C'%len(J),'w',newline='\r\n').write(tx);J.append((vn,tx))
    dos.run(w,match.cmds([('T%d'%k,match.opt(*FE[z[0].split('#')[0]][:2])) for k,z in enumerate(J)]),600);got=set();best={}
    for k,(vn,tx) in enumerate(J):
        n=vn.split('#')[0]
        if n in got: continue
        f=FE[n];p=w+'/T%d.OBJ'%k
        if not os.path.exists(p):
            q=w+'/LOG.TXT';print('XX',vn,'compile error');print('\n'.join(l for l in open(q,errors='replace').read().split('\n') if re.match(r'(Error|Fatal) t%d\.c'%k,l,re.I)));continue
        r,c=match.compare(open(p,'rb').read(),{'f':match.reff(f),'cn':'_'+n},Ctx(R,R[f[0]]),n);o=bytes(R[f[0]].data[f[1]:f[2]])
        if r==0: print('OK',vn);match.saveok(n,tx);got.add(n);continue
        s=score.score(o,c) if c is not None else 9999
        if s<best.get(n,(9999,))[0]: best[n]=(s,vn,r,o,c,tx)
        else: print('--',vn,r,'%.1f'%s)
    for n,(s,vn,r,o,c,tx) in best.items():
        if n in got: continue
        print('--',vn,r,'%.1f'%s);hand.HD and open(hand.HD+'/%s.try.c'%n,'w').write(tx)
        if c is not None: hand.show(o,c)
if __name__=='__main__': main()
