import sys,pickle,image,match,re
r=pickle.load(open(image.WORK+'/res.pkl','rb'))
for n in sys.argv[1:]:
    k=[f[:2] for f in match.FUN if match.fname(*f[:2])==n][0];print('//',n,r[k][0]);t=r[k][1]
    print('\n'.join(l for l in t.split('\n') if not l.startswith('extern')) if t else '-')
