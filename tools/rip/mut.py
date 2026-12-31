"""source mutations that keep the meaning but can change the code Borland C++ makes: muts(body) -> [(path,new subtree)]"""
import re
ASG={'+','-','*','/','%','&','|','^','<<','>>'}
COM={'+','*','&','|','^','==','!='}
SW={'<':'>','>':'<','<=':'>=','>=':'<='}
NEG={'==':'!=','!=':'==','<':'>=','>=':'<','>':'<=','<=':'>'}
NUM=lambda v:('num',str(v))
def inot(c):
    if c[0]=='un' and c[1]=='!': return c[2]
    if c[0]=='bin' and c[1] in NEG: return ('bin',NEG[c[1]],c[2],c[3])
    if c[0]=='bin' and c[1] in('&&','||'): return ('bin','||' if c[1]=='&&' else '&&',inot(c[2]),inot(c[3]))
    return ('un','!',c)
def isbool(c): return c[0]=='bin' and c[1] in('==','!=','<','>','<=','>=','&&','||') or c[0]=='un' and c[1]=='!'
def lit(e):
    try: return int(e[1].rstrip('uUlL'),0) if e[0]=='num' and e[1][:1] not in'"\'' else None
    except ValueError: return None
def pure(e):
    if e[0] in('asg','post','call'): return False
    if e[0]=='un' and e[1] in('++','--'): return False
    return all(pure(x) for x in e if isinstance(x,tuple) and x and isinstance(x[0],str))
def emut(e,ctx):
    """alternatives for one expression node.  ctx: 'c' condition, 's' statement, 'v' value"""
    k=e[0];o=[]
    if k=='bin':
        op,a,b=e[1:]
        if op in COM: o.append(('bin',op,b,a))
        if op in SW: o.append(('bin',SW[op],b,a))
        if op in('<','<=','>','>=') and lit(b) is not None and lit(b)<32000 and 'L' not in b[1]:
            v=lit(b);o.append(('bin',{'<':'<=','<=':'<','>':'>=','>=':'>'}[op],a,NUM(v-1 if op in('<','>=') and op=='<' else v+1 if op in('<=','>') else v-1)))
        if op in('+','-') and a[0]=='bin' and a[1] in('+','-'):
            x,y=a[2],a[3];s1=a[1]
            o.append(('bin',s1,('bin',op,x,b),y))
            o.append(('bin',s1,x,('bin',op if s1=='+' else {'+':'-','-':'+'}[op],y,b)))
            if s1=='+': o.append(('bin','+',y,('bin',op,x,b)));o.append(('bin','+',('bin',op,y,b),x))
        if op=='+' and b[0]=='bin' and b[1] in('+','-'): o.append(('bin',b[1],('bin','+',a,b[2]),b[3]))
        if op=='-' and b[0]=='bin' and b[1] in('+','-'): o.append(('bin','-' if b[1]=='+' else '+',('bin','-',a,b[2]),b[3]))
        if op in'+-' and lit(b) is not None and 'L' not in b[1]:
            o.append(('bin','-' if op=='+' else '+',a,NUM(-lit(b)) if lit(b)<0 else NUM(-lit(b))))
        if op=='<<' and lit(b) in(1,2,3): o.append(('bin','*',a,NUM(1<<lit(b))))
        if op=='*' and lit(b) in(2,4,8,16): o.append(('bin','<<',a,NUM({2:1,4:2,8:3,16:4}[lit(b)])));o.append(('bin','*',b,a))
        if a[0]=='post' and op in('%','&','==','!=','<','>','<=','>='): o.append(('bin',op,('un',a[1],a[2]),b))
        if op in('==','!=') and lit(b)==0:
            o.append(('un','!',a) if op=='==' else a if ctx=='c' else ('un','!',('un','!',a)))
        if op in('&&','||') and ctx!='v': o.append(inot(('bin','||' if op=='&&' else '&&',inot(a),inot(b))) if 0 else ('un','!',('bin','||' if op=='&&' else '&&',inot(a),inot(b))))
        if op in('+','-') and a[0]=='asg': o.append(('comma',a,('bin',op,a[2],b)))
        if op in('>>','/','%','<','>','<=','>='):
            for w in('unsigned','int'): o.append(('bin',op,('cast',w,a),b))
        if op in('*','<<') and ctx!='c': o.append(('bin',op,('cast','long',a),b));o.append(('bin',op,('cast','unsigned',a),b))
        if op=='-' : o.append(('bin',op,('cast','unsigned',a),b))
    if k=='un':
        op,a=e[1:]
        if op=='!':
            if a[0]=='un' and a[1]=='!': o.append(('bin','!=',a[2],NUM(0)));o.append(('tern',a[2],NUM(1),NUM(0)))
            else: o.append(('bin','==',a,NUM(0)))
            if a[0]=='bin' and a[1] in NEG or a[0]=='bin' and a[1] in('&&','||'): o.append(inot(a))
        if op=='*' and a[0]=='bin' and a[1]=='+' : o.append(('idx',a[2],a[3]))
        if op=='*' and a[0]=='cast' and a[2][0]=='bin' and a[2][1]=='+': o.append(('idx',a,NUM(0)))
        if op in('++','--'):
            o.append(('asg',op[0]+'=',a,NUM(1)));o.append(('asg','=',a,('bin',op[0],a,NUM(1))))
            if ctx=='s': o.append(('post',op,a))
    if k=='post':
        op,a=e[1:]
        if ctx=='s': o+=[('un',op,a),('asg',op[0]+'=',a,NUM(1)),('asg','=',a,('bin',op[0],a,NUM(1)))]
    if k=='asg':
        op,l,r=e[1:]
        if op=='=' and r[0]=='bin' and r[1] in ASG and r[2]==l:
            o.append(('asg',r[1]+'=',l,r[3]))
            if lit(r[3])==1 and r[1] in'+-': o+=[('un',r[1]*2,l)]
        if op!='=': 
            o.append(('asg','=',l,('bin',op[:-1],l,r)))
            if lit(r)==1 and op in('+=','-='): o.append(('un',op[0]*2,l))
            if op in('/=','%=','>>='): o.append(('asg','=',l,('bin',op[:-1],('cast','unsigned',l),r)))
        if op=='=' and r[0]=='asg' and r[1]=='=': o.append(('asg','=',r[2],('asg','=',l,r[3])))
        if op=='=' and r[0]!='cast':
            for w in('char','int','unsigned','unsigned char','long'): o.append(('asg',op,l,('cast',w,r)))
        if op=='=' and isbool(r): o.append(('asg','=',l,('tern',r,NUM(1),NUM(0))))
    if k=='tern':
        c,a,b=e[1:];o.append(('tern',inot(c),b,a))
        if lit(a)==1 and lit(b)==0: o.append(c if isbool(c) else ('bin','!=',c,NUM(0)))
        if lit(a)==0 and lit(b)==1: o.append(inot(c))
    if k=='idx':
        a,b=e[1:]
        o.append(('un','*',('bin','+',a,b)))
        if b[0]=='bin': o.append(('idx',a,('cast','unsigned',b)));
        if b[0]=='bin' and b[1] in'+-': o.append(('idx',('bin','+',a,b[2]),b[3] if b[1]=='+' else ('un','-',b[3])))
        if a[0]=='bin' and a[1]=='+': o.append(('idx',a[2],('bin','+',a[3],b)));o.append(('idx',a[2],('bin','+',b,a[3])))
    if k=='cast':
        o.append(e[2])
        if e[1]=='char': o.append(('cast','unsigned char',e[2]))
        if e[1]=='int': o.append(('cast','unsigned',e[2]))
        if e[1]=='unsigned': o.append(('cast','int',e[2]))
        if '*' in e[1] and e[2][0]=='bin' and e[2][1]=='+' and 'char' in e[1] and e[1].count('*')==1:
            o.append(('bin','+',('cast',e[1],e[2][2]),e[2][3]))
    if k=='bin' and op=='+' and b[0]=='bin' and b[1] in('+','-','<<','*'):
        o.append(('bin','+',a,('cast','unsigned',b)))
    if k in('id','un','call','idx') and ctx=='c' and not isbool(e): o.append(('bin','!=',e,NUM(0)))
    if k=='comma' and e[1][0]=='asg' and e[2]!=e[1][2]:
        r=rep1(e[2],e[1][2],e[1])
        if r is not None: o.append(r)
    if k=='comma' and e[1][0]=='asg' and e[2]==e[1][2]: o.append(e[1])
    return o
def rep1(e,a,b):
    """first occurrence (evaluation order) of a replaced by b, None if absent"""
    if e==a: return b
    if e[0]=='asg':
        r=rep1(e[3],a,b)
        if r is not None: return e[:3]+(r,)
        if e[2]!=a:
            r=rep1(e[2],a,b)
            if r is not None: return e[:2]+(r,e[3])
        return None
    for i,x in enumerate(e):
        if i and isinstance(x,tuple) and x:
            if isinstance(x[0],str): r=rep1(x,a,b)
            else:
                r=None
                for j,y in enumerate(x):
                    q=rep1(y,a,b)
                    if q is not None: r=x[:j]+(q,)+x[j+1:];break
            if r is not None: return e[:i]+(r,)+e[i+1:]
    return None
def count(e,a): return (e==a)+sum(count(x,a) for x in e if isinstance(x,tuple))
def jumps(x): return x[0] in('ret','break','continue','goto')
def ends(b): return bool(b[1]) and (jumps(b[1][-1]) or b[1][-1][0]=='if' and b[1][-1][3] is not None and ends(b[1][-1][2]) and ends(b[1][-1][3]))
B=lambda *a:('block',tuple(a))
def allst(b):
    for x in b[1]:
        yield x
        for y in x:
            if isinstance(y,tuple) and y and y[0]=='block': yield from allst(y)
def smut(L,i,env):
    """alternatives for the statements L[i:...]: yields (n replaced, replacement tuple)"""
    x=L[i];k=x[0];nx=L[i+1] if i+1<len(L) else None
    if k=='while':
        c,b=x[1:]
        for n in(1,2):
            if len(b[1])>n-1 and all(y[0]=='expr' for y in b[1][-n:]) and not any(y==('continue',) for y in allst(b)):
                e=b[1][-n][1]
                for y in b[1][len(b[1])-n+1:]: e=('comma',e,y[1])
                r=('for',None,c,e,B(*b[1][:-n]));yield 1,(r,)
                if i and L[i-1][0]=='expr': yield -1,(('for',L[i-1][1],c,e,B(*b[1][:-n])),)
        if i and L[i-1][0]=='expr': yield -1,(('for',L[i-1][1],c,None,b),)
        yield 1,(('if',c,B(('do',b,c)),None),)
        if lit(c)==1: yield 1,(('for',None,None,None,b),)
        if c[0]=='bin' and c[1]=='&&': yield 1,(('while',c[2],B(('if',inot(c[3]),B(('break',)),None),*b[1])),)
    if k=='for':
        i0,c,n,b=x[1:]
        t=(('expr',n),) if n else ()
        if not any(y==('continue',) for y in allst(b)): yield 1,((('expr',i0),) if i0 else ())+(('while',c or NUM(1),B(*b[1],*t)),)
        if i0: yield 1,(('expr',i0),('for',None,c,n,b))
        if n and n[0]=='comma': yield 1,(('for',i0,c,n[2],B(*b[1],('expr',n[1]))),);yield 1,(('for',i0,c,('comma',n[2],n[1]),b),)
        if i and L[i-1][0]=='expr' and not i0: yield -1,(('for',L[i-1][1],c,n,b),)
        if b[1] and b[1][-1][0]=='expr' and n: yield 1,(('for',i0,c,('comma',b[1][-1][1],n),B(*b[1][:-1])),)
        if not c and b[1] and b[1][0][0]=='if' and b[1][0][3] is None and b[1][0][2]==B(('break',)): yield 1,(('for',i0,inot(b[1][0][1]),n,B(*b[1][1:])),)
    if k=='do':
        yield 1,(('do',x[1],x[2]),('empty',))
        if x[2][0]=='bin' and x[2][1]=='&&' : yield 1,(('do',B(*x[1][1],('if',inot(x[2][2]),B(('break',)),None)),x[2][3]),)
    if k=='switch':
        c,b=x[1:]
        if ('default',) not in b[1]: yield 1,(('switch',c,B(*b[1],*(() if b[1] and jumps(b[1][-1]) else (('break',),)),('default',),('break',))),)
        if b[1] and b[1][-1]==('break',): yield 1,(('switch',c,B(*b[1][:-1])),)
        # order of the cases
        P=[];cur=[]
        for y in b[1]:
            if y[0] in('case','default') and cur and jumps(cur[-1]): P.append(tuple(cur));cur=[]
            cur.append(y)
        P.append(tuple(cur))
        if all(jumps(p[-1]) for p in P if p) and len(P)<12:
            for q in range(len(P)-1): 
                R=P[:];R[q],R[q+1]=R[q+1],R[q];yield 1,(('switch',c,('block',tuple(z for p in R for z in p))),)
        if len(P)<=4 and pure(c) and all(p and p[-1]==('break',) for p in P):
            r=None;ok=True
            for p in reversed(P):
                h=[y for y in p if y[0]=='case'];d=('default',) in p;bd=[y for y in p[:-1] if y[0] not in('case','default')]
                if any(y==('break',) for y in allst(B(*bd))): ok=False;break
                if d: 
                    if r is not None: ok=False;break
                    r=B(*bd);continue
                cc=('bin','==',c,h[0][1])
                for y in h[1:]: cc=('bin','||',cc,('bin','==',c,y[1]))
                r=B(('if',cc,B(*bd),r))
            if ok and r and r[1]: yield 1,(r[1][0],)
    if k=='if':
        c,a,b=x[1:]
        # a switch with one case (the compiler then widens a char before comparing)
        q=c;neg=False
        if q[0]=='un' and q[1]=='!': q=q[2];neg=True
        if q[0]=='bin' and q[1] in('==','!=') and lit(q[3]) is not None:
            neg^=q[1]=='!=';p1,p2=(b or B(),a) if neg else (a,b)
            if not any(y==('break',) for z in(p1,p2) if z for y in allst(z)):
                T=[('case',q[3])]+list(p1[1])+([] if ends(p1) else [('break',)])
                yield 1,(('switch',q[2],B(*T,*((('default',),)+p2[1]+(() if ends(p2) else (('break',),)) if p2 is not None else ()))),)
        if b is not None:
            yield 1,(('if',inot(c),b,a),)
            if ends(a): yield 1,(('if',c,a,None),)+b[1]
            if ends(b): yield 1,(('if',inot(c),b,None),)+a[1]
            # one assignment in both arms
            if len(a[1])==len(b[1])==1 and a[1][0][0]==b[1][0][0]=='expr':
                p,q=a[1][0][1],b[1][0][1]
                if p[0]==q[0]=='asg' and p[1]==q[1]=='=' and p[2]==q[2]: yield 1,(('expr',('asg','=',p[2],('tern',c,p[3],q[3]))),)
                if p[0]==q[0]=='call' and p[1]==q[1] and len(p[2])==len(q[2]):
                    df=[z for z in range(len(p[2])) if p[2][z]!=q[2][z]]
                    if len(df)==1: z=df[0];yield 1,(('expr',('call',p[1],p[2][:z]+(('tern',c,p[2][z],q[2][z]),)+p[2][z+1:])),)
            if len(a[1])==len(b[1])==1 and a[1][0][0]==b[1][0][0]=='ret' and a[1][0][1] and b[1][0][1]: yield 1,(('ret',('tern',c,a[1][0][1],b[1][0][1])),)
            n=0
            while n<min(len(a[1]),len(b[1])) and a[1][-1-n]==b[1][-1-n]: n+=1
            if n:
                for m in{1,n}: yield 1,(('if',c,B(*a[1][:len(a[1])-m]),B(*b[1][:len(b[1])-m]) if len(b[1])>m else None),)+a[1][len(a[1])-m:]
            if c[0]=='bin' and c[1]=='&&' and len(b[1])<=2: yield 1,(('if',c[2],B(('if',c[3],a,b)),b),)
            if c[0]=='bin' and c[1]=='||' and len(a[1])<=2: yield 1,(('if',c[2],a,B(('if',c[3],a,b))),)
            # chain of comparisons
            v=None;q=x;C=[]
            while q is not None and q[0]=='if' and q[1][0]=='bin':
                W=[];z=q[1]
                while z[0]=='bin' and z[1]=='||': W.append(z[3]);z=z[2]
                W.append(z);W.reverse()
                if not all(w[0]=='bin' and w[1]=='==' and lit(w[3]) is not None and pure(w[2]) and (v is None or w[2]==v) for w in W): break
                v=W[0][2];C+=[('case',w[3]) for w in W]+list(q[2][1])+([] if ends(q[2]) else [('break',)]);q=q[3]
                if q is None or len(q[1])!=1 or q[1][0][0]!='if': break
                q=q[1][0]
            else: q=None if q is None else B(q)
            if v is not None and len([1 for y in C if y[0]=='case'])>1 and not any(y==('break',) for y in allst(x[2])):
                if q is not None: C+=[('default',)]+list(q[1])+[('break',)]
                yield 1,(('switch',v,B(*C)),)
        else:
            if ends(a) and nx is not None:
                for m in{1,len(L)-i-1}:
                    r=L[i+1:i+1+m]
                    if not any(y[0] in('label','case','default') for y in r): yield 1+m,(('if',c,a,B(*r)),)
            if c[0]=='bin' and c[1]=='&&': yield 1,(('if',c[2],B(('if',c[3],a,None)),None),)
            if c[0]=='bin' and c[1]=='||' and len(a[1])<=2 : yield 1,(('if',c[2],a,None),('if',c[3],a,None)) if ends(a) else (('if',c[2],a,B(('if',c[3],a,None))),)
            if len(a[1])==1 and a[1][0][0]=='if' and a[1][0][3] is None: yield 1,(('if',('bin','&&',c,a[1][0][1]),a[1][0][2],None),)
            if nx is not None and nx[0]=='ret' and len(a[1])==1 and a[1][0][0]=='ret' and nx[1] and a[1][0][1]:
                yield 2,(('ret',('tern',c,a[1][0][1],nx[1])),)
                if lit(a[1][0][1])==1 and lit(nx[1])==0: yield 2,(('ret',c if isbool(c) else ('bin','!=',c,NUM(0))),)
                if lit(a[1][0][1])==0 and lit(nx[1])==1: yield 2,(('ret',inot(c)),)
        # following statement copied into the arms, or the other way round
        if nx is not None and nx[0] in('expr','ret','goto','break','continue'):
            for m in(1,2):
                r=L[i+1:i+1+m]
                if len(r)==m and all(y[0] in('expr','ret','goto','break','continue') for y in r):
                    ja=() if ends(a) else r;jb=() if b is not None and ends(b) else r
                    if ja: yield 1+m,(('if',c,B(*a[1],*r),B(*(b[1] if b else ()),*jb)),)
                    if ends(B(*r)) and ja: yield 1+m,(('if',c,B(*a[1],*r),b),)+r
        # assignment taken out of the condition
        for g in first(c):
            yield 1,(('expr',g),('if',rep1(c,g,g[2]),a,b))
    if k=='expr':
        e=x[1]
        if e[0]=='asg' and nx is not None and pure(e[2]):
            v=e[2]
            if nx[0] in('if','switch','ret','expr') and nx[1] is not None:
                r=rep1(nx[1],v,e)
                if r is not None: yield 2,((nx[0],r)+nx[2:],)
                if e[1]=='=' and pure(e[3]):
                    r=rep1(nx[1],v,e[3]);
                    if r is not None and v[0]=='id': yield 2,((nx[0],r)+nx[2:],)
                    if r is not None and v[0]=='id': yield 1,()
            if nx[0]=='expr' and nx[1][0]=='asg' and nx[1][1]=='=':
                f=nx[1]
                if e[3]==f[3] and pure(e[3]): yield 2,(('expr',('asg','=',f[2],e)),);yield 2,(('expr',('asg','=',v,f)),)
                if f[3]==v: yield 2,(('expr',('asg','=',f[2],e)),)
        if e[0]=='asg' and e[1]=='=' and e[3][0]=='asg':
            f=e[3];yield 1,(('expr',f),('expr',('asg','=',e[2],f[2])))
            if pure(f[3]): yield 1,(('expr',('asg','=',e[2],f[3])),('expr',f));yield 1,(('expr',f),('expr',('asg','=',e[2],f[3])))
        if e[0]=='asg' and e[3][0]=='tern':
            t=e[3];yield 1,(('if',t[1],B(('expr',e[:3]+(t[2],))),B(('expr',e[:3]+(t[3],)))),)
        if e[0]=='call':
            for z,q in enumerate(e[2]):
                if q[0]=='tern': yield 1,(('if',q[1],B(('expr',('call',e[1],e[2][:z]+(q[2],)+e[2][z+1:]))),B(('expr',('call',e[1],e[2][:z]+(q[3],)+e[2][z+1:])))),)
                if q[0] in('id','un','num','cast') :
                    for w in('unsigned','int','long','char'): yield 1,(('expr',('call',e[1],e[2][:z]+(('cast',w,q),)+e[2][z+1:])),)
        if e[0]=='comma': yield 1,(('expr',e[1]),('expr',e[2]))
        if nx is not None and nx[0]=='expr':
            yield 2,(nx,x)
            if pure(e[2] if e[0]=='asg' else e) and e[0]=='asg': yield 2,(('expr',('comma',e,nx[1])),)
        for g in first(e):
            if g is not e: yield 1,(('expr',g),('expr',rep1(e,g,g[2])))
    if k=='ret' and x[1] is not None:
        if x[1][0]=='tern': t=x[1];yield 1,(('if',t[1],B(('ret',t[2])),B(('ret',t[3]))),);yield 1,(('if',t[1],B(('ret',t[2])),None),('ret',t[3]))
        if isbool(x[1]): yield 1,(('if',x[1],B(('ret',NUM(1))),None),('ret',NUM(0)));yield 1,(('if',inot(x[1]),B(('ret',NUM(0))),None),('ret',NUM(1)))
        for w in('char','int','long'): yield 1,(('ret',('cast',w,x[1])),)
    if k=='goto' and x[1] in env:
        r=env[x[1]]
        if r: yield 1,r
    if jumps(x) and nx is None: pass
def first(e):
    """assignments in an expression that is evaluated first"""
    if e[0]=='asg':
        if e[1]=='=' and pure(e[2]): yield e
        yield from first(e[3]);return
    if e[0]=='tern': yield from first(e[1]);return
    if e[0]=='bin' and e[1] in('&&','||'): yield from first(e[2]);return
    if e[0] in('id','num'): return
    if e[0]=='call':
        if e[2]: yield from first(e[2][-1])
        return
    for x in e[1:]:
        if isinstance(x,tuple) and x and isinstance(x[0],str): yield from first(x);return
def labels(b,env,rest=()):
    L=b[1]
    for i,x in enumerate(L):
        if x[0]=='label':
            r=[]
            for y in L[i+1:]:
                if y[0]=='label': continue
                if y[0] not in('expr','ret','goto','break','continue'): r=None;break
                r.append(y)
                if y[0] in('ret','goto'): break
                if len(r)>4: r=None;break
            env[x[1]]=tuple(r) if r and r[-1][0] in('ret','goto') else None
        for y in x:
            if isinstance(y,tuple) and y and y[0]=='block': labels(y,env)
def used(b): return {y[1] for y in allst(b) if y[0]=='goto'}
def muts(body):
    out=[];env={};labels(body,env)
    def ew(e,path,ctx):
        for a in emut(e,ctx): out.append((path,('e',a)))
        k=e[0]
        for i,x in enumerate(e):
            if i and isinstance(x,tuple) and x:
                if isinstance(x[0],str):
                    c='v'
                    if k=='un' and e[1]=='!' or k=='bin' and e[1] in('&&','||') and ctx=='c' or k=='tern' and i==1: c='c'
                    ew(x,path+(i,),c)
                else:
                    for j,y in enumerate(x): ew(y,path+(i,j),'v')
    def bw(b,path):
        L=b[1]
        for i,x in enumerate(L):
            for n,r in smut(L,i,env):
                if n<0: out.append((path+(1,i-1),('s',2,r)))
                else: out.append((path+(1,i),('s',n,r)))
            k=x[0];p=path+(1,i)
            if k in('if','while','switch'): ew(x[1],p+(1,),'c' if k!='switch' else 'v')
            if k=='expr': ew(x[1],p+(1,),'s')
            if k=='ret' and x[1]: ew(x[1],p+(1,),'v')
            if k=='do': ew(x[2],p+(2,),'c')
            if k=='for':
                for q in(1,2,3):
                    if x[q]: ew(x[q],p+(q,),'c' if q==2 else 's')
            for q,y in enumerate(x):
                if isinstance(y,tuple) and y and y[0]=='block': bw(y,p+(q,))
    bw(body,());dmut(body,out)
    for b in props(body): out.append(((),('e',b)))
    for b in inline(body):
        out.append(((),('e',b)))
        for c in inline(b): out.append(((),('e',c)))
    out+=caseret(body)
    b=noread(body)
    if b: out.append(((),('e',b)))
    return out
def dmut(body,out):
    L=body[1];n=0
    while n<len(L) and L[n][0]=='decl': n+=1
    D=[x[1] for x in L[:n]];w=lambda N:out.append(((1,0),('s',n,tuple(('decl',d) for d in N))))
    for i,d in enumerate(D):
        R=D[:i];Q=D[i+1:]
        if '*' not in d and '[' not in d:
            t=d.split();v=t[-1]
            if d.startswith('register '): w(R+[d[9:]]+Q)
            elif 'long' not in t: w(R+['register '+d]+Q)
            if 'unsigned' in t: w(R+[d.replace('unsigned ','')]+Q)
            elif 'struct' not in t: w(R+['unsigned '.join(re.match(r'(register |)(.*)$',d).groups())]+Q)
            if t[0]=='int' and ',' in d: 
                vs=[z.strip() for z in d[4:].split(',')];w(R+['int '+', '.join(vs[::-1])]+Q)
                for z in vs: w(R+['int '+', '.join(y for y in vs if y!=z),'unsigned '+z]+Q)
        if i+1<len(D): w(R+[D[i+1],d]+D[i+2:])
        w(R+['int zz%d'%i,d]+Q)
    if not D: out.append(((1,0),('s',0,(('decl','int zz'),))))
def apply(t,path,r):
    if not path:
        assert r[0]=='e';return r[1]
    if r[0]=='s' and len(path)==2:
        L=t[1];i=path[1];return ('block',L[:i]+r[2]+L[i+r[1]:])
    i=path[0];return t[:i]+(apply(t[i],path[1:],r),)+t[i+1:]
def tmap(t,f):
    """rebuild a tree bottom up with f applied to every node"""
    r=tuple(tmap(x,f) if isinstance(x,tuple) else x for x in t);return f(r) if r and isinstance(r[0],str) else r
def subst(t,a,b): return b if t==a else tuple(subst(x,a,b) if isinstance(x,tuple) else x for x in t)
def asgs(t,v):
    if t and t[0]=='asg' and t[2]==v: yield t
    for x in t:
        if isinstance(x,tuple): yield from asgs(x,v)
def scalars(body):
    """names of plain local variables"""
    for x in body[1]:
        if x[0]=='decl' and '[' not in x[1] and 'struct' not in x[1]:
            w=re.sub(r'\b(register|unsigned|signed|int|char|long|far|volatile)\b|\*','',x[1])
            yield from(z.strip() for z in w.split(','))
def undecl(body,v):
    L=[]
    for x in body[1]:
        if x[0]=='decl' and re.search(r'\b%s\b'%v,x[1]):
            m=re.match(r'((?:(?:register|unsigned|signed|int|char|long|far|volatile|\*)\s*)+)(.*)$',x[1]);vs=[z.strip() for z in m[2].split(',') if z.strip()!=v] if '*' not in m[1] else []
            if vs: L.append(('decl',m[1]+', '.join(vs)))
            continue
        L.append(x)
    return ('block',tuple(L))
def clean(body):
    """statements left without effect"""
    def f(t):
        if t[0]=='block': return ('block',tuple(x for x in t[1] if x!=('expr',('num','0'))))
        return t
    return tmap(body,f)
def noread(body):
    """a stored value that nothing reads is a temporary of the compiler: remove such locals"""
    ch=False
    for v in list(scalars(body)):
        V=('id',v);A=list(asgs(body,V))
        if A and count(body,V)==len(A) and all(a[1]=='=' for a in A):
            def f(t):
                if t[0]=='expr' and t[1][0]=='asg' and t[1][2]==V: return ('expr',t[1][3]) if not pure(t[1][3]) else ('expr',('num','0'))
                if t[0]=='asg' and t[2]==V: return t[3]
                return t
            body=undecl(clean(tmap(body,f)),v);ch=True
    return body if ch else None
def props(body):
    """a local that is set once from a pure expression, written out where it is used"""
    for v in list(scalars(body)):
        V=('id',v);A=list(asgs(body,V))
        if len(A)==1 and A[0][1]=='=' and pure(A[0][3]) and count(body,V)>1 and count(A[0][3],V)==0 and count(body,('un','&',V))==0:
            e=A[0][3];a=A[0]
            def f(t):
                if t==('expr',a): return ('expr',('num','0'))
                return e if t==a else t
            def g(t): return e if t==V else t
            b=clean(tmap(body,lambda t:f(t)))
            b=tmap(b,g) if a not in list(asgs(b,V)) else b
            yield undecl(b,v)
def kids(t):
    """children in (rough) order of evaluation"""
    if t[0]=='asg': return [3,2]
    if t[0]=='for': return [1,2,4,3]
    if t[0]=='do': return [1,2]
    return range(1,len(t))
def inline(body):
    """locals that may be common subexpressions the compiler kept: every read becomes the last value stored (in text order)"""
    for v in list(scalars(body)):
        V=('id',v);A=list(asgs(body,V))
        if not A or not all(a[1]=='=' and pure(a[3]) and count(a[3],V)==0 for a in A) or count(body,('un','&',V)): continue
        if count(body,V)==len(A): continue
        cur=[None];bad=[False]
        def go(t):
            if t==V:
                if cur[0] is None: bad[0]=True;return t
                return cur[0]
            if t[0]=='asg' and t[2]==V: cur[0]=go(t[3]);return cur[0]
            if t[0]=='expr' and t[1][0]=='asg' and t[1][2]==V: cur[0]=go(t[1][3]);return ('expr',('num','0'))
            r=list(t)
            for i in kids(t):
                x=t[i]
                if isinstance(x,tuple) and x:
                    r[i]=go(x) if isinstance(x[0],str) else tuple(go(y) if isinstance(y,tuple) else y for y in x)
            return tuple(r)
        b=go(body)
        if not bad[0]: yield undecl(clean(b),v)
def caseret(body):
    """a return in a switch moved to a case of its own at the end"""
    def each(t,path):
        if t[0]=='switch':
            L=t[2][1]
            for i,x in enumerate(L):
                if x[0] in('case','default') and i+1<len(L) and jumps(L[i+1]):
                    if i+2<len(L) or 1:
                        R=L[:i]+(L[i+2:] if not(i and L[i-1][0] in('case','default')) else L[i+1:])
                        yield path+(2,),('e',('block',R+(x,L[i+1])))
                        yield path+(2,),('e',('block',(x,L[i+1])+R))
        for i,x in enumerate(t):
            if isinstance(x,tuple) and x:
                if isinstance(x[0],str): yield from each(x,path+(i,))
                else:
                    for j,y in enumerate(x):
                        if isinstance(y,tuple): yield from each(y,path+(i,j))
    yield from each(body,())
