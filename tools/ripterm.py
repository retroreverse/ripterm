"""ripterm.py: build RIPTERM.EXE from src/ripterm with Borland C++ 3.1 (BCC, TASM, BGIOBJ, TLIB, TLINK 5.1)."""
import os,shutil,collections
from concurrent.futures import ThreadPoolExecutor
import bc,omf,omfjoin
H=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));SRC=H+'/src/ripterm'
LINKDATE='07/15/1993'          # TLINK writes the date of the link into the overlay information

class Module:
    def __init__(self, name, part, attributes, options):
        self.name = name
        self.part = part
        self.attr = attributes
        self.opt = options
        self.src = []
        self.entry = {}
        self.public = None


def modules():
    """Read source and overlay declaration order independently of DOS names."""
    result = []
    with open(SRC + '/MODULES.TXT', encoding='ascii') as manifest:
        for line in manifest:
            line = line.strip()
            if not line or line.startswith(';'):
                continue
            head, _, options = line.partition(' : ')
            key, *fields = head.split()
            if key == 'module':
                name, part, *attributes = fields
                module = Module(name, part, attributes, options)
                result.append(module)
            elif key == 'public':
                if module.public is None:
                    module.public = []
                module.public.extend(fields)
            else:
                module.src.append((key, options or module.opt))
                if not key.startswith('DATA.'):
                    entry, = fields
                    module.entry[key] = entry
    return result


def compile_plan(L):
    """Group sources with identical DOS compiler switches."""
    J=collections.defaultdict(list)
    for m in L:
        for f,o in m.src:
            if f.endswith('.ASM'): key='TASM /ml'+('' if f=='DATA.ASM' else ' /m9')
            else: key='BCC -c -ml '+('-d' if f=='DATA.C' else o+(' -Yo' if m.part=='overlay' else ''))+' -w- -IT:\\INCLUDE'
            J[key].append((m.name,f))
    A=[]          # (command, files) in portions
    for k,F in J.items():
        n=8 if k[0]=='B' else 1
        A+=[(k,F[i:i+n]) for i in range(0,len(F),n)]
    return A


def stage_sources(directory, plan):
    """Flatten one set of commands, using unique DOS names for the objects."""
    from pathlib import Path
    dest = Path(directory)
    dest.mkdir()
    source = Path(SRC)
    commands, names = [], {}

    def stage(path, name):
        text = path.read_text(encoding='latin1')
        (dest / name).write_bytes(text.replace('\n', '\r\n').encode('latin1'))

    stage(source / 'RIPTYPES.H', 'RIPTYPES.H')
    for command, files in plan:
        args = []
        for module, filename in files:
            stem = 'S%04d' % (len(names) + 1)
            names[stem] = (module, filename)
            name = stem + Path(filename).suffix
            stage(source / module / filename, name)
            args.append(name)
        tail = ';' if command.startswith('TASM') else ''
        commands.append('T:\\BIN\\%s %s%s' % (command, ' '.join(args), tail))
    return commands, names


def translate(L,work,jobs):
    """compile and assemble every source -> {(module, file): object}"""
    A=compile_plan(L)
    O={}
    def run(j):
        w='%s/c%02d'%(work,j)
        commands,N=stage_sources(w,A[j::jobs])
        cmd=[line+' >> LOG.TXT' for line in commands]
        bc.run(w,cmd,1800);log=open(w+'/LOG.TXT',errors='replace').read()
        for b,s in N.items():
            p=w+'/'+b+'.OBJ'
            if not os.path.exists(p): raise RuntimeError('%s/%s did not compile\n%s'%(*s,'\n'.join(x for x in log.split('\n') if 'rror' in x and b in x.upper())))
            O[s]=open(p,'rb').read()
    with ThreadPoolExecutor(jobs) as ex: list(ex.map(run,range(jobs)))
    return O


def link_inputs(L,O,w):
    """Join the objects and write the two DOS response files."""
    # Use OMF declarations for DGROUP fixups and secondary assembly entries.
    names={entry for m in L for entry in m.entry.values()}
    data_names=set()
    for (_,filename),obj in O.items():
        if filename.startswith('DATA.'):
            data_names.update(q for q,_,_ in omf.parse(obj)[0].pub)
        elif filename.endswith('.ASM'):
            names.update(q[1:] for q,_,_ in omf.parse(obj)[0].pub)
    for m in L:
        D=next((O[m.name,f] for f,_ in m.src if f.startswith('DATA.')),None)
        F=[(m.entry[f],'c' if f.endswith('.C') else 'asm',O[m.name,f])
           for f,_ in m.src if f in m.entry]
        a=dict(x.split('=') if '=' in x else (x,1) for x in m.attr)
        if F: b=omfjoin.join(m.name,m.name+'_TEXT',F,m.public,align=3 if 'para' in a else 2 if 'word' in a else 1,cls=a.get('class','CODE'),data=D,ovl=m.part=='overlay',tasm='assembled' in a,names=names,data_names=data_names)
        else: b=omfjoin.dataonly(m.name,D,[(a['segment'],a['segment'])] if 'segment' in a else (),data_names=data_names)
        open(w+'/'+m.name+'.OBJ','wb').write(b)
    P=collections.defaultdict(list)
    for m in L: P[m.part].append(m.name+'.OBJ')
    for f in ('BGIOBJ.EXE','EGAVGA.BGI'): shutil.copy(H+'/toolchain/bgi/'+f,w)
    wr=lambda n,t: open(w+'/'+n,'w',newline='').write(t+'\r\n')
    wr('LIB.RSP','RIPLIB.LIB /P64 '+' &\r\n'.join('+'+x for x in P['library']))
    wr('RIP.RSP','/c /s /o- '+' +\r\n'.join(['T:\\LIB\\C0L.OBJ']+P['root']+['EGAVGA.OBJ']+P['last']+['/o+']+P['overlay']+['/o-'])+'\r\nRIPTERM.EXE\r\nRIPTERM.MAP\r\n'+' '.join('T:\\LIB\\%s.LIB'%x if x!='RIPLIB' else 'RIPLIB.LIB' for x in ('OVERLAY','GRAPHICS','RIPLIB','EMU','MATHL','CL')))


def build(work,jobs=8):
    shutil.rmtree(work,ignore_errors=True);os.makedirs(work);L=modules();O=translate(L,work,jobs);w=work+'/link';os.makedirs(w)
    link_inputs(L,O,w)
    bc.run(w,['date '+LINKDATE,'BGIOBJ /F EGAVGA EGAVGA.OBJ _EGAVGA_driver_far > BGI.TXT','T:\\BIN\\TLIB @LIB.RSP > LIB.TXT','T:\\BIN\\TLINK @RIP.RSP > LINK.TXT'],600)
    t=open(w+'/LINK.TXT',errors='replace').read()
    if 'rror' in t or 'arning' in t or not os.path.exists(w+'/RIPTERM.EXE'): raise RuntimeError(t[-2000:])
    return w+'/RIPTERM.EXE',(sum(f.endswith('.C') for m in L for f,_ in m.src),sum(f.endswith('.ASM') for m in L for f,_ in m.src),len(L))
if __name__=='__main__':
    import sys;print(build(H+'/work/ripbuild'))
