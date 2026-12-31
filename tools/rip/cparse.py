"""small parser/printer for the C subset used in src/app (function bodies): nested tuples in, text out"""
import re
TOK=re.compile(r'\s*(?:(0x[0-9a-fA-F]+[uUlL]*|\d+[uUlL]*)|([A-Za-z_]\w*)|("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|(<<=|>>=|\+\+|--|->|&&|\|\||<<|>>|<=|>=|==|!=|[-+*/%&|^]=|[-+*/%&|^~!<>=?:;,.(){}\[\]]))')
TYPE={'unsigned','signed','char','int','long','short','struct','void','far','near','_seg','huge','float','double'}
DECL=TYPE|{'register','static','extern','volatile','const','FILE'}
LV=[('||',),('&&',),('|',),('^',),('&',),('==','!='),('<','>','<=','>='),('<<','>>'),('+','-'),('*','/','%')]
class P:
    def __init__(s,t):
        s.t=[];p=0;t=t.rstrip()
        while p<len(t):
            m=TOK.match(t,p)
            if not m: raise SyntaxError(t[p:p+40])
            s.t.append(m[1] or m[2] or m[3] or m[4]);p=m.end()
        s.t.append('');s.i=0
    def pk(s,n=0): return s.t[min(s.i+n,len(s.t)-1)]
    def nx(s): s.i+=1;return s.t[s.i-1]
    def ex(s,x):
        if s.nx()!=x: raise SyntaxError('expected %s at %s'%(x,' '.join(s.t[max(0,s.i-8):s.i+4])))
    def until(s,ends):
        o=[]
        d=0
        while not(d==0 and s.pk() in ends):
            x=s.nx();d+=(x in'([{' if x else 0)-(x in')]}' if x else 0);o.append(x)
        return ' '.join(o)
    # expressions
    def expr(s):
        e=s.asg()
        while s.pk()==',': s.nx();e=('comma',e,s.asg())
        return e
    def asg(s):
        l=s.tern()
        if s.pk() in('=','+=','-=','*=','/=','%=','&=','|=','^=','<<=','>>='): o=s.nx();return ('asg',o,l,s.asg())
        return l
    def tern(s):
        c=s.bin(0)
        if s.pk()=='?': s.nx();a=s.expr();s.ex(':');return ('tern',c,a,s.asg())
        return c
    def bin(s,k):
        if k==len(LV): return s.un()
        a=s.bin(k+1)
        while s.pk() in LV[k]: o=s.nx();a=('bin',o,a,s.bin(k+1))
        return a
    def un(s):
        t=s.pk()
        if t in('!','~','-','+','*','&','++','--'):
            s.nx();e=s.un();return ('num','-'+e[1]) if t=='-' and e[0]=='num' and e[1][0]!='-' else ('un',t,e)
        if t=='(' and s.pk(1) in TYPE:
            s.nx();ty=s.until((')',));s.ex(')')
            return ('cast',ty,s.un())
        return s.post()
    def post(s):
        t=s.nx()
        if t=='(': e=s.expr();s.ex(')')
        elif re.match(r'[0-9]',t): e=('num',t)
        elif re.match(r'[A-Za-z_]',t): e=('id',t)
        elif t[:1] in('"',"'"): e=('num',t)
        else: raise SyntaxError('primary %r at %s'%(t,' '.join(s.t[max(0,s.i-8):s.i+4])))
        while 1:
            t=s.pk()
            if t=='(':
                s.nx();a=[]
                while s.pk()!=')':
                    a.append(s.asg())
                    if s.pk()==',': s.nx()
                s.nx();e=('call',e,tuple(a))
            elif t=='[': s.nx();e=('idx',e,s.expr());s.ex(']')
            elif t in('.','->'): s.nx();e=('mem',t,e,s.nx())
            elif t in('++','--'): s.nx();e=('post',t,e)
            else: return e
    # statements
    def block(s):
        o=[]
        while s.pk()!='}':
            x=s.stmt()
            if x!=('empty',): o.append(x)
        s.nx();return ('block',tuple(o))
    def body(s):
        x=s.stmt();return x if x[0]=='block' else ('block',() if x==('empty',) else (x,))
    def stmt(s):
        t=s.pk()
        if t=='{': s.nx();return s.block()
        if t==';': s.nx();return ('empty',)
        if t=='if':
            s.nx();s.ex('(');c=s.expr();s.ex(')');a=s.body();b=None
            if s.pk()=='else': s.nx();b=s.body()
            return ('if',c,a,b)
        if t=='while': s.nx();s.ex('(');c=s.expr();s.ex(')');return ('while',c,s.body())
        if t=='do': s.nx();b=s.body();s.ex('while');s.ex('(');c=s.expr();s.ex(')');s.ex(';');return ('do',b,c)
        if t=='for':
            s.nx();s.ex('(');r=[]
            for e in(';',';',')'):
                r.append(None if s.pk()==e else s.expr());s.ex(e)
            return ('for',r[0],r[1],r[2],s.body())
        if t=='switch': s.nx();s.ex('(');c=s.expr();s.ex(')');return ('switch',c,s.body())
        if t=='case': s.nx();e=s.tern_nocolon();s.ex(':');return ('case',e)
        if t=='default': s.nx();s.ex(':');return ('default',)
        if t=='goto': s.nx();n=s.nx();s.ex(';');return ('goto',n)
        if t=='return': s.nx();e=None if s.pk()==';' else s.expr();s.ex(';');return ('ret',e)
        if t in('break','continue'): s.nx();s.ex(';');return (t,)
        if t in DECL: x=s.until((';',));s.ex(';');return ('decl',x)
        if s.pk(1)==':' : s.nx();s.nx();return ('label',t)
        e=s.expr();s.ex(';');return ('expr',e)
    def tern_nocolon(s): return s.bin(0)
def E(e):
    k=e[0]
    if k in('id','num'): return e[1] if e[1][0]!='-' else '(%s)'%e[1]
    if k=='bin': return '(%s %s %s)'%(E(e[2]),e[1],E(e[3]))
    if k=='asg': return '(%s %s %s)'%(E(e[2]),e[1],E(e[3]))
    if k=='un': return '(%s%s)'%(e[1],E(e[2]))
    if k=='post': return '(%s%s)'%(E(e[2]),e[1])
    if k=='tern': return '(%s ? %s : %s)'%(E(e[1]),E(e[2]),E(e[3]))
    if k=='cast': return '((%s)%s)'%(e[1],E(e[2]))
    if k=='call': return '%s(%s)'%(E(e[1]),', '.join(T(a) if a[0]!='comma' else E(a) for a in e[2]))
    if k=='idx': return '%s[%s]'%(E(e[1]),T(e[2]))
    if k=='mem': return '%s%s%s'%(E(e[2]),e[1],e[3])
    if k=='comma': return '(%s, %s)'%(T(e[1]),T(e[2]))
    raise ValueError(k)
def T(e):
    """text without the outermost parentheses"""
    x=E(e)
    if e[0]=='comma': return '%s, %s'%(T(e[1]),T(e[2]))
    return x[1:-1] if e[0] in('bin','asg','un','post','tern','cast') else x
def S(x,d=1):
    I='    '*d;k=x[0];B=lambda b: [z for y in b[1] for z in S(y,d+1)]
    if k=='expr': return [I+T(x[1])+';']
    if k=='decl': return [I+x[1]+';']
    if k=='ret': return [I+('return;' if x[1] is None else 'return %s;'%T(x[1]))]
    if k in('break','continue'): return [I+k+';']
    if k=='goto': return [I+'goto %s;'%x[1]]
    if k=='label': return [I[4:]+x[1]+':;']
    if k=='case': return [I[4:]+'case %s:'%T(x[1])]
    if k=='default': return [I[4:]+'default:']
    if k=='empty': return [I+';']
    if k=='block': return [I+'{']+B(x)+[I+'}']
    if k=='if':
        o=[I+'if (%s) {'%T(x[1])]+B(x[2])
        if x[3] is not None:
            if len(x[3][1])==1 and x[3][1][0][0]=='if':
                y=S(x[3][1][0],d);return o+[I+'} else '+y[0].lstrip()]+y[1:]
            o+=[I+'} else {']+B(x[3])
        return o+[I+'}']
    if k=='while': return [I+'while (%s) {'%T(x[1])]+B(x[2])+[I+'}']
    if k=='do': return [I+'do {']+B(x[1])+[I+'} while (%s);'%T(x[2])]
    if k=='for': return [I+'for (%s; %s; %s) {'%tuple('' if y is None else T(y) for y in x[1:4])]+B(x[4])+[I+'}']
    if k=='switch': return [I+'switch (%s) {'%T(x[1])]+B(x[2])+[I+'}']
    raise ValueError(k)
def parse(text,fn):
    """source file -> (text before the body, body)"""
    L=text.split('\n');h=[i for i,l in enumerate(L) if re.search(r'\b%s\('%fn,l) and not l.rstrip().endswith(';') and l[:1] not in ' '][-1]
    b=next(i for i in range(h,len(L)) if L[i].rstrip()=='{')
    e=max(i for i in range(len(L)) if L[i]=='}')
    p=P('\n'.join(L[b+1:e+1]));return '\n'.join(L[:b]),p.block()
def show(pre,b): return pre+'\n{\n'+'\n'.join(z for y in b[1] for z in S(y))+'\n}\n'
if __name__=='__main__':
    import glob,image,sys
    for f in sorted(glob.glob(image.WORK+'/ok_O1k/*.c')):
        n=f.split('/')[-1][:-2]
        try: h,b=parse(open(f).read(),n);t=show(h,b);assert parse(t,n)[1]==b
        except Exception as e: print(n,type(e).__name__,str(e)[:150])
