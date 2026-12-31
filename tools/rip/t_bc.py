import dos,sys,omf
D=sys.argv[1]
dos.run(D,['T:\\BIN\\BCC -c -ml -d -O1 -k -w- '+sys.argv[2]+' A.C > O.TXT'],60)
print(open(D+'/O.TXT').read()[-200:])
m=omf.parse(open(D+'/A.OBJ','rb').read())[0]
print(m.ext,m.pub)
for g in m.segs:
    if g and g['fix']:
        print(g['name'],bytes(g['data']).hex(' '));[print('%x'%f[0],f[1:]) for f in g['fix']]
