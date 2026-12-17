# Working on Crimson Gem Saga

Use a recursive checkout or run `git submodule update --init --recursive` to get the pinned pspdecrypt source. A Linux development build needs a C++20 compiler, Make, CMake, Ninja, pkg-config, rsync, Python 3, OpenSSL, zlib, Qt 6 Widgets, SDL2, SDL2_image, SDL2_ttf, OpenGL and FFmpeg development files.

Run these commands from the project root.

```sh
./scripts/prepare-linux.sh
./scripts/build.sh "/path/to/your/game.iso"
./scripts/run.sh --help
```

The first command builds the tools and graphical launcher without an ISO. For graphical setup open `build/linux/Crimson Gem Saga Launcher`. Rebuild an existing installation with `./scripts/build.sh`. The development installation under `build/linux` is private.

Keep changes to the title adapter in `game/platform/linux`, launcher changes in `launcher/tools` and shared recompiler or runtime changes in `toolchain/psprism`. Edit templates instead of generated sources. Use `scripts/test-launcher.sh` with Xvfb for launcher checks. Gameplay tests need locally created saves.

For bug reports include platform, package version, steps and observed behavior. Redact local paths. Never attach disc files, generated sources, decrypted binaries, saves or screenshots containing private information. Run `python3 tools/release/check-source.py` after staging changes. See [release checks](docs/RELEASE.md).
