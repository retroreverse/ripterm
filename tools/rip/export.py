"""export.py: write the matched functions as src/ripterm/<module>/<function>.C|ASM with DATA.C|ASM and MODULES.TXT"""
import os,re,shutil,io,contextlib
import objs,link,match,gendata,join
from image import *
OUT=ROOT+'/src/ripterm'
CN={'lib_5bb2':'read','lib_6e8f':'write','lib_4490':'fnsplit','lib_4465':'fnmerge','lib_21b8':'coreleft','lib_0a70':'F_FTOL@','remove':'unlink','__setcursortype':'_setcursortype',
    'g_007f':'errno','f_06f07':'main','f_071d9':'_graphgetmem','f_1b1c0':'EGAVGA_driver_far'}
NAME=lambda n: CN.get(n,n)
def c(t):
    for a,b in CN.items(): t=re.sub(r'(?<![\w])%s(?!\w)'%a,b,t)
    if re.search(r'\bg_cae3\b',t):
        t=re.sub(r'extern [^;\n]*\bg_cae3\b[^;\n]*;','extern char _ctype[];',t);t=re.sub(r'\bg_cae3\b','(_ctype + 1)',t)
    if re.search(r'\bg_cc18\b',t):
        t=re.sub(r'extern [^;\n]*\bg_cc18\b[^;\n]*;','extern char _streams[];',t);t=re.sub(r'&?\bg_cc18\b','(_streams + 40)',t)
    return t
def a(t):
    for x,y in CN.items():
        y='_'+y if not y.startswith('F_') else y
        t=re.sub(r'(?<![\w@])_?%s(?![\w@])'%x if x[:3]=='lib' else r'(?<![\w@])_%s(?![\w@])'%x,y,t)
    t=re.sub(r'(extrn\s+)_g_cae3',r'\1__ctype',t);t=re.sub(r'\b_g_cae3\b','__ctype+1',t);return re.sub(r'^; (\w+)',lambda m:'; '+NAME(m[1]),t)
def main():
    S=objs.sources();gendata.main()
    D={f[:-5] if f.endswith('.ASM') else f[:-3]:open(gendata.OUT+'/'+f,encoding='latin1').read() for f in os.listdir(gendata.OUT)};KIND={(f[:-5] if f.endswith('.ASM') else f[:-3]):f.rsplit('.')[-1] for f in os.listdir(gendata.OUT)}
    shutil.rmtree(OUT);os.makedirs(OUT);X=[]
    E={4:'',7:'',53:'',73:'',81:'',98:''};rw=link.rows()+[(r,'m%03d'%r,'root',0,0) for r in E]
    for i,nm,reg,lo,hi in sorted(rw,key=lambda r:(r[2]!='root',r[0])):
        if i in(56,57,58,162,163): continue
        fs=sorted((f[1],n,k,t) for n,(f,k,t) in S.items() if f[0]==reg and lo<=f[1]<hi);M=nm.upper();w=OUT+'/'+M;os.makedirs(w);at=[]
        if i in(9,91,92,93,94): at.append('assembled')
        if i in(55,91,92,93,94): at.append('word')
        if i==314: at+=['para','class=']
        if i==98: at.append('segment=CONST')
        if reg!='root': at.append('overlay')
        part='library' if reg=='root' and 58<i<200 else 'overlay' if reg!='root' else 'last' if i==314 else 'root'
        X.append('module %s %s %s'%(M,part,' '.join(x for x in at if x!='overlay')));o0=match.opt(reg,lo) if fs else None
        if any(k=='c' for *_,k,t in fs): X[-1]=X[-1].rstrip()+' : '+o0
        X[-1]=X[-1].rstrip()
        for s,n,k,t in fs:
            o=match.opt(reg,s);X.append('  %s.%s'%(NAME(n),k.upper())+(' : '+o if k=='c' and o!=o0 else ''));open(w+'/%s.%s'%(NAME(n),k.upper()),'w').write((c if k=='c' else a)(t).lstrip('\n'))
        if M in D: X.append('  DATA.'+KIND[M]);open(w+'/DATA.'+KIND[M],'w',encoding='latin1').write((c if KIND[M]=='C' else a)(D.pop(M)))
        if reg!='root': X.append('  public '+' '.join(NAME('o%s_%04x'%(reg[2:],o)) for o in R[reg].ent))
    open(OUT+'/MODULES.TXT','w').write('''; The modules of RIPTERM.EXE in link order.
;   module NAME root|library|overlay|last [attributes] [: BCC options]
; followed by its sources in the order of the code.  "public" lists the functions of an overlay that other modules call, in
; the order of their declaration; the rest are static.  assembled: the module was assembler (TASM), word / para: its alignment.
'''+'\n'.join(X)+'\n');print(len(X),'lines; data left over',list(D))
if __name__=='__main__': main()
