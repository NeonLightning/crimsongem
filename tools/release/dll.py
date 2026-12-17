from pathlib import Path as P
import re,sys,shutil,subprocess as sp
out=P(sys.argv[1])
available={f.name.lower():f for f in P('mingw64/bin').glob('*.dll')}
seen={f.name.lower() for f in out.rglob('*.dll')}
todo=[*out.rglob('*.exe'),*out.rglob('*.dll')]
missing=set()
while todo:
 f=todo.pop()
 for n in re.findall(r'DLL Name: (\S+)',sp.check_output(['objdump','-p',f]).decode(errors='ignore').lower().replace('dll name:', 'DLL Name:')):
  if n in seen:continue
  if n in available:
   src=available[n];shutil.copy(src,out);todo.append(src);seen.add(n)
  else:missing.add(n)
print("System imports to check",sorted(missing))
