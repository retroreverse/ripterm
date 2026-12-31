"""compile a scratch C file and list each function's code"""
import sys,os,shutil,dos,omf,sbs,image,match
src=open(sys.argv[1]).read();opt=sys.argv[2] if len(sys.argv)>2 else match.OPT
w=image.WORK+'/probe';shutil.rmtree(w,ignore_errors=True);os.makedirs(w);open(w+'/T.C','w',newline='\r\n').write(src)
dos.run(w,['T:\\BIN\\BCC -c -ml %s -w- -IT:\\INCLUDE T.C > LOG.TXT'%opt]);
if not os.path.exists(w+'/T.OBJ'): print(open(w+'/LOG.TXT').read());sys.exit()
m,_=omf.parse(open(w+'/T.OBJ','rb').read());s=m.segs[1];P=sorted((o,n) for n,sg,o in m.pub if sg==1)
for (o,n),(e,_) in zip(P,P[1:]+[(s['len'],0)]): print(n,e-o,'; '.join(t for _,t in sbs.lst(s['data'][o:e]) if t not in('push bp','mov bp, sp','pop bp','retf ','mov sp, bp')))
