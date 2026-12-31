import capstone,difflib,re
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_16)
def norm(b):
    o=[];p=0;b=bytes(b)
    while p<len(b):
        i=next(md.disasm(b[p:p+15],p,1),None)
        if i is None: o.append('db');p+=1;continue
        m=i.mnemonic
        o.append(m if m[0]=='j' or m in('call','lcall') else m+' '+i.op_str);p+=i.size
    return o
def norm2(b):
    """instructions with jump targets as instruction indexes"""
    o=[];at={};J=[];p=0;b=bytes(b)
    while p<len(b):
        i=next(md.disasm(b[p:p+15],p,1),None);at[p]=len(o)
        if i is None: o.append('db');p+=1;continue
        m=i.mnemonic
        if m[0]=='j' and i.op_str.startswith('0x'): J.append((len(o),int(i.op_str,16)&0xffff))
        o.append(m if m[0]=='j' or m in('call','lcall') else m+' '+i.op_str);p+=i.size
    return o,[(k,at.get(t,-1)) for k,t in J]
_c={}
def score(orig,c):
    """0..: weighted count of instructions that differ; wrong jump targets count a quarter"""
    a,ja=_c.get(orig) or _c.setdefault(orig,norm2(orig));b,jb=norm2(c);n=0;mp={}
    for t,i,j,k,l in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if t!='equal': n+=max(j-i,l-k)+0.5
        else:
            for q in range(j-i): mp[i+q]=k+q
    B=dict(jb)
    for k,t in ja:
        if k in mp and mp[k] in B and mp.get(t)!=B[mp[k]]: n+=0.25
    return n
