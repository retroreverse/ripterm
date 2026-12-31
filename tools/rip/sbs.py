import capstone,difflib,sys
C=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_16);C.skipdata=True
def lst(b,rel=set()):
    o=[]
    for i in C.disasm(bytes(b),0):
        t=i.mnemonic+' '+i.op_str
        if i.mnemonic[0]=='j' or i.mnemonic=='call':
            try:t=i.mnemonic+' %+d'%(int(i.op_str,16)-i.address)
            except: pass
        t=t.replace('word ptr','w').replace('byte ptr','b')
        o.append((i.address,t))
    return o
def show(a,b):
    A=lst(a);B=lst(b);sm=difflib.SequenceMatcher(None,[x[1].split()[0] for x in A],[x[1].split()[0] for x in B],autojunk=False)
    for op,i,j,k,l in sm.get_opcodes():
        n=max(j-i,l-k)
        for q in range(n):
            x=A[i+q] if i+q<j else ('','');y=B[k+q] if k+q<l else ('','')
            print('%4s %-34s %s %4s %s'%(('%03x'%x[0]) if x[1] else '',x[1],'|' if op!='equal' else (' ' if x[1]==y[1] else '~'),('%03x'%y[0]) if y[1] else '',y[1]))
