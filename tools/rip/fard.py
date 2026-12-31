import image,match,capstone,re,collections
C=collections.defaultdict(set)
for f in match.FUN:
    R=image.R[f[0]];d=bytes(R.data[f[1]:f[2]]);es=False;L=list(image.CSD.disasm(d,f[1]));last=[]
    for k,i in enumerate(L):
        if i.mnemonic=='mov' and i.op_str.endswith(', 0x2b7c') and any(i.address+q in R.rel for q in range(1,i.size)):
            for j in L[k:k+7]:
                for m in re.findall(r'(-? ?0x[0-9a-f]{3,4})\b',j.op_str):
                    v=int(m.replace(' ',''),16)&0xffff
                    if v!=0x2b7c and v>0x100 and j.mnemonic not in('lcall','call') and j.mnemonic[0]!='j': C[match.fname(f[0],f[1])].add('%04x'%v)
            C[match.fname(f[0],f[1])]|=set()
for k,v in C.items(): print(k,sorted(v))
