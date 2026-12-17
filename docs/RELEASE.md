# Release checklist

## Source review

Keep the Git tree limited to host software, the title adapter, the pinned pspdecrypt submodule, input fingerprints and documentation. Generated translations and disc data stay private. Check the index and the [current RecompLauncher schema](https://recomplauncher.com/schema/recomplauncher.json) with Python 3 and jsonschema.

```sh
mkdir -p build/.work
curl -fsSL https://recomplauncher.com/schema/recomplauncher.json -o build/.work/schema.json
python3 tools/release/check-source.py build/.work/schema.json
git diff --cached --stat
git submodule status
```

The source workflow checks the profile and shell syntax without using a game image. It has no publishing step. Review changed files separately. Filename checks cannot identify every possible piece of proprietary content.

## Offline kits

The packers use prepared Linux and Windows staging trees in `build/.work/release/{linux,win}`. They are maintainer tools for a provisioned build machine. A fresh checkout omits the compiler SDKs, platform libraries, AppImage runtime and Windows packaging tools. See `tools/release/stage.sh`, `compile.sh`, `win-runtime.sh` and the package inventories for inputs. Never stage an installation that has been run or a generated executable.

Refresh the host runtime archives, builder, launcher and included sources for both architectures before packing. Bump the build version in `launcher/tools/kit_version.hpp` for changes to the locally built game, the AppImage release ID in `meta.sh` and the Windows extraction marker in `setup.cpp` for new packages. Rebuild the Windows stub when changing that marker.

```sh
bash tools/release/meta.sh
bash tools/release/pack-linux.sh
bash tools/release/pack-win.sh
bash tools/release/check-packages.sh
```

The check compares the embedded profiles, verifies the Windows installer payload and writes `dist/SHA256SUMS`. Check that all bundled component notices, corresponding sources and build recipes are available for the exact versions distributed before publishing. Keep third-party source assets clearly named with `source`.

## RecompLauncher smoke test

Extract a clean portable archive into a disposable directory. On Linux test the unpacked AppImage too. In the extracted folder run the following with your own absolute ISO path.

```sh
export RECOMPLAUNCHER=1
export RECOMPLAUNCHER_DATA="$PWD/recompdata"
./AppRun --prepare "--game=/absolute/path/game.iso"
./AppRun --prepare
./AppRun --play
```

For Windows use PowerShell in the extracted ZIP.

```powershell
$env:RECOMPLAUNCHER = '1'
$env:RECOMPLAUNCHER_DATA = Join-Path $PWD 'recompdata'
.\Build.exe --prepare '--game=C:\Games\game.iso' | Out-Host
.\Build.exe --prepare | Out-Host
.\Build.exe --play | Out-Host
```

Check the first run builds offline and the second reports `Already built`. A wrong image should return 3 with `wrong-input game`. Confirm direct play reaches the system data prompt, and check the save paths under `recompdata/.support/game`. Test the standalone launcher separately with both environment variables unset. Discard the test installation privately.

In the [RecompLauncher developer tools](https://github.com/elripalda/RecompLauncher/blob/main/docs/DEVELOPERS.md#checking-your-file), add the portable folder and check Easy Setup, Play, backup and restore. No self-updater is included. Setup verifies the exact ISO SHA-256 after expanding any CSO v1 input. The profile accepts both extensions. The dump metadata comes from [Redump record 30582](http://redump.org/disc/30582/) in [PPSSPP’s Redump database](https://github.com/hrydgard/ppsspp/blob/master/assets/redump.csv). Check an uncompressed copy with `python3 scripts/check_iso.py game.iso --size 878641152 --crc32 fb3ba4ca --md5 bdd923d2f72e8145fb1741c0b3c0ae57 --sha1 ea69d5862b60df26161816007bf86d69ff1bd900`.

Run `python3 scripts/test-launcher-profile.py` to check every Settings choice against the game parser. For a play test, select Scale2x, 40% smoothing and integer scaling. Confirm the startup output reports those choices. Switch back to the in-game settings and verify the saved preferences take effect again.

## Publication

After approval, prepare a tagged GitHub release with the tested revision and notes from CHANGELOG.md. Attach the Linux AppImage and tar.gz, Windows portable ZIP, standalone Windows EXE and SHA256SUMS. RecompLauncher should use the portable ZIP on Windows. Never upload the development install, a test directory, a used kit or a game image. Verify downloads against the checksums. A public listing is a separate [catalog submission](https://recomplauncher.com/submit?platform=pc) after the repository and release are available.

### Skip Easy Setup regression test

Keep both managed variables set and invoke the same program with **no arguments**. Confirm that AppRun on Linux or Build.exe on Windows opens the graphical launcher, that Game setup works, and that preferences and logs stay in the managed data folder. Start the game and check that the original process remains alive until the game exits. Repeat from a path containing spaces. Run this test outside the clean staging tree.
