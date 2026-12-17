Crimson Gem Saga  |  Offline native build kit  |  US 1.00  |  ULUS10400

Supply your own US 1.00 PSP ISO or CSO v1. No game or game assets are included.
Setup expands CSO locally. Allow 838 MiB extra for the temporary ISO.
The supported ISO is 878641152 bytes, SHA-256
5cab0a721bb149ba4c5662628b2a5a10428e179b38171e8f32ad7d5a067c62b6.

Use an x86-64 PC with a working OpenGL driver. Allow at least 5 GB free
on a writable local drive and several minutes for the first build. For best
results use an SSD. The toolchain runs locally without a network connection.

Linux (modern x86-64-v3, X11 or XWayland)
  Make the AppImage executable and run it. Without FUSE, run it with
  --appimage-extract-and-run. Its data lives in $XDG_DATA_HOME/crimsongem
  or ~/.local/share/crimsongem by default.
  For the tar.gz, extract the whole folder and run ./AppRun from there.
  Keep the hidden .support folder. Use ./AppRun --prepare "/path/game.iso"
  for unattended setup and ./AppRun --play for direct launch.

Windows (64-bit Windows 10/11)
  Run the setup EXE. The tools install under %LOCALAPPDATA%\CrimsonGemSaga.
  Run the same EXE again to reopen the launcher or open Crimson Gem Saga
  Launcher.exe in that directory. For unattended setup, use Build.exe
  with the full path to the ISO or CSO in quotes.

Use the arrows, D-pad or left stick to navigate. Enter or A selects and
Esc or B goes back. LB/RB or Page Up/Down switches settings tabs. Tab
or Y moves focus. X or Backspace goes up a folder in the ISO browser.

Select Game setup, choose your ISO or CSO, and build. Check Details for progress.
Run starts the game. K confirms, L goes back, Enter is Start, WASD moves,
Esc pauses. F5 saves a snapshot and F8 loads. F11 changes display scaling
and F12 changes filters. Map zoom in Video widens supported fields by up
to 50%. Dialogue keeps the chosen view. Skip intro logos leaves system
prompts intact. Press a game button during a movie to skip it.
After updating, run setup again to rebuild from your retained disc copy.
Save data is in .support/game/ms0 and .support/game/states.
Back up both directories before moving or replacing an installation.
Only share the untouched package. After setup, the local folder contains
private generated code, assets, a copy of the ISO, and your saves.

The project source, including the setup and host adapters, is in
.support/source. See LICENSE, LICENSING.md, THIRD_PARTY_NOTICES.md and
licenses for component notices. Dependency versions are in the package lists.
Upstream sources and build recipes are available from the MSYS2 MINGW-packages
repository, Arch Linux packaging, CachyOS, libsdl-org, FFmpeg-Builds, 7-zip.org
and AppImage/type2-runtime. Component licenses continue to apply.

RecompLauncher
  For a local build, extract the Windows ZIP or Linux tarball. Add the folder
  containing recomplauncher.json in Developer tools. Select your own ISO or CSO in
  Easy Setup and press Play after the build. The managed build and both save
  directories live under recompdata. Keep this directory private.
  The portable Windows ZIP also works standalone. Extract it to a writable
  directory and open Crimson Gem Saga Launcher.exe.
