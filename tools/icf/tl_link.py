"""tl_link.py: the TL's link once more with /VERBOSE into build/link/tl (link.cmd: its working directory and the
command line; link.log: LINK's output), for icfsim.py --target tl --dir build/link/tl. The command is the build's
(`ninja -t commands GildeGold_TL.exe`), the image and map go to build/link/tl. Build the TL first (dcp build)."""
import os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import target                                           # noqa: E402

build = target.build_dir()
cmd = target.commands('tl')[-1]
out = os.path.join(ROOT, 'build', 'link', 'tl')
os.makedirs(out, exist_ok=True)
cmd = cmd.replace('/NOLOGO /OUT:GildeGold_TL.exe', '/VERBOSE /NOLOGO /OUT:' + os.path.join(out, 'GildeGold_TL.exe'))
cmd = cmd.replace('/MAP:GildeGold_TL.map', '/MAP:' + os.path.join(out, 'GildeGold_TL.map'))
open(os.path.join(out, 'link.cmd'), 'w', encoding='utf-8').write(build + '\n' + cmd + '\n')
r = subprocess.run(cmd, cwd=build, shell=True, capture_output=True, text=True, errors='replace')
open(os.path.join(out, 'link.log'), 'w').write(r.stdout + r.stderr)
print('link exit', r.returncode)
