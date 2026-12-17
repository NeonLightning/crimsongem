from pathlib import Path
s=Path('launcher/tools/launcher.cpp').read_text()
s=s.replace('#include <signal.h>', '''#ifdef _WIN32
#include <windows.h>
static bool alive(qint64 pid) {
  HANDLE h=OpenProcess(SYNCHRONIZE,FALSE,DWORD(pid));
  if (!h) return false;
  bool running=WaitForSingleObject(h,0)==WAIT_TIMEOUT;
  CloseHandle(h);
  return running;
}
#define GAME "../crimsongem.exe"
#define BUILDER "../Build.exe"
#else
#include <signal.h>
static bool alive(qint64 pid) { return ::kill(pid,0)==0; }
#define GAME "../crimsongem"
#define BUILDER "../Build"
#endif''').replace('"../crimsongem"', 'GAME').replace('#define GAME GAME','#define GAME "../crimsongem"').replace('::kill(pid, 0) != 0','!alive(pid)').replace('::kill(pid, 0) == 0','alive(pid)').replace('  umask(0077);','#ifndef _WIN32\n  umask(0077);\n#endif').replace('"scripts/build-game.sh"','BUILDER').replace('the Linux build','the native build').replace('together in build/linux.', 'together.').replace('  QDir().mkpath("logs");','  QDir().mkpath("logs");\n  QFontDatabase::addApplicationFont(kit.filePath("fonts/DejaVuSansCondensed.ttf"));')
Path("build/.work/release/launcher.cpp").write_text(s)
s=s.replace('QDir base(app.applicationDirPath());','''QDir base(app.applicationDirPath());
#ifndef _WIN32
  if(qEnvironmentVariableIsSet("CGS_PACKAGE_ROOT")) base=QDir(qEnvironmentVariable("CGS_PACKAGE_ROOT"));
#endif''').replace('game.setProgram(base.filePath(GAME));','''#ifdef _WIN32
    game.setProgram(base.filePath(GAME));
#else
    game.setProgram(base.filePath("../Play"));
#endif''')
Path("build/.work/release/launcher.cpp").write_text(s)
s=s.replace('"PSP    ◆    US 1.00    ◆    LINUX");','''#ifdef _WIN32
                 "PSP    ◆    US 1.00    ◆    WINDOWS");
#else
                 "PSP    ◆    US 1.00    ◆    LINUX");
#endif''')
Path("build/.work/release/launcher.cpp").write_text(s)
