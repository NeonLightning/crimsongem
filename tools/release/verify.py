import pathlib as p,sys,re,hashlib,os
root=p.Path(sys.argv[1])
bad=re.compile(r'(^|/)(?:disc|original|states|ms0|logs|\.git|src/generated|generated|new-game|crimsongem(?:\.exe)?|complete|launcher\.ini|game/build|PSP_GAME)(/|$)|\.(?:iso|cso|pbp|at3|pmf|rgs|elf\.bin|bmp|sav|prx|sfo|pmp|dat|log|key|pem|pfx)$|/(?:guest_image|relocations|eboot)\.bin$|/(?:func_|native_unity_|shard_)\w+\.cpp$',re.I)
allowed={'recomplauncher.json','.support','platforms','licenses','LICENSE','THIRD_PARTY_NOTICES.md','LICENSING.md','linux-packages.txt','AppRun','Play','Build','Build.elf','Build.exe','Crimson Gem Saga Launcher','Crimson Gem Saga Launcher.exe','Crimson Gem Saga Launcher.elf','README.txt','release-id','crimsongem.desktop','crimsongem.svg','windows-packages.txt'}
if (root/'recomplauncher.json').read_bytes()!=p.Path(__file__).resolve().parents[2].joinpath('recomplauncher.json').read_bytes():sys.exit('Profile mismatch')
files=[]
for f in root.rglob('*'):
 n=f.relative_to(root).as_posix()
 if f.is_symlink() or bad.search(n) or (f.parent==root and f.name not in allowed and f.suffix.lower()!='.dll'):sys.exit('Forbidden: '+n)
 if f.parent==root/'.support' and f.name not in ('bin','lib','sdk','source','fonts'):sys.exit('Unexpected: '+n)
 if f.is_file():files.append(n)
print(len(files),'files checked',flush=True)

# Validate the actual platform entry, including case and Unix execute bits.
import json
profile = json.loads((root / 'recomplauncher.json').read_text())
windows = 'Build.exe' in files
entry = 'Build.exe' if windows else 'AppRun'
for phase, flag in [('prepare', '--prepare'), ('start', '--play')]:
    block = profile[phase]
    if entry not in block['program'] or block['args'][0] != flag:
        sys.exit(f'{phase} must use {entry} {flag}')
required = (['Build.exe', 'Crimson Gem Saga Launcher.exe'] if windows else
            ['AppRun', 'Build', 'Build.elf', 'Play', 'Crimson Gem Saga Launcher',
             'Crimson Gem Saga Launcher.elf'])
for name in required:
    if name not in files or (not windows and not os.access(root / name, os.X_OK)):
        sys.exit(f'Missing or non-executable program {name}')
