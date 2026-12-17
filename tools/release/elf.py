from pathlib import Path as P
import re,sys,shutil,subprocess as sp
out=P(sys.argv[1]);lib=out/'.support/lib'
files=[*out.glob('*Launcher'),out/'Build',*out.glob('platforms/*.so'),*lib.glob('*.so.*'),*out.glob('.support/bin/*'),*out.glob('.support/sdk/bin/*'),*out.glob('.support/sdk/lib/gcc/*/*/cc1plus'),*out.glob('.support/sdk/lib/gcc/*/*/collect2')]
names=set()
for f in files:
 for path in re.findall(r'=> (/\S+)',sp.check_output(['ldd',f],text=True)):
  name=P(path).name
  if re.match(r'lib(c|pthread|dl|m|mvec|rt|util|resolv|anl|nss_.*)\.so\.',name):continue
  if not (lib/name).exists():shutil.copy(path,lib/name)
  names.add(path)
pkgs=set(sp.check_output(['pacman','-Qoq',*names],text=True).split())
pkgs.update(['gcc','binutils','glibc','qt6-base','ffmpeg','gcc-libs'])
(out/'linux-packages.txt').write_text(sp.check_output(['pacman','-Q',*sorted(pkgs)],text=True))
for name in pkgs|{'common'}:
 f=P('/usr/share/licenses')/name
 if f.is_dir():shutil.copytree(f,out/'licenses'/name,dirs_exist_ok=True,ignore_dangling_symlinks=True)
