import os,subprocess,sys,shutil
from pathlib import Path
TC=Path(__file__).resolve().parents[2]/'toolchain/bc31'
CONF="[sdl]\noutput=texture\n[dosbox]\nmemsize=32\nstartup_verbosity=quiet\n[cpu]\ncore=dynamic\ncputype=pentium\ncpu_cycles=max\n[mixer]\nnosound=true\n[autoexec]\n"
def run(work,cmds,timeout=300):
    work=Path(work).resolve(); (work/'RUN.BAT').write_text('\r\n'.join(['@echo off','set PATH=T:\\BIN;Z:\\']+cmds)+'\r\n')
    conf=work/'dosbox.conf'; conf.write_text(CONF)
    env=dict(os.environ,SDL_VIDEODRIVER='dummy',SDL_AUDIODRIVER='dummy',XDG_CONFIG_HOME=str(work/'xdg'))
    env.pop('DISPLAY',None);env.pop('WAYLAND_DISPLAY',None)
    a=['timeout',str(timeout),'dosbox-staging','--noprimaryconf','--nolocalconf','--conf',str(conf),
       '-c',f'mount t "{TC}" -ro','-c',f'mount c "{work}"','-c','c:','-c','call RUN.BAT','-c','exit']
    with (work/'dosbox.log').open('w') as f: return subprocess.run(a,env=env,stdout=f,stderr=subprocess.STDOUT).returncode
