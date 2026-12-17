# Crimson Gem Saga

An unofficial native PC recompilation of **Crimson Gem Saga** for the Sony PSP. The Linux and Windows kits build the game on your computer from your own disc image. They include the recompiler, compiler, libraries and launcher. Setup works offline.

**No game code, playable executable, disc image or game assets are distributed.** Keep your installation private after setup.

## How to play

1. Dump your own **USA version 1.00** disc (ULUS10400) as an ISO or standard CSO v1. The uncompressed image is 878,641,152 bytes. Setup checks its [SHA-256](#checking-your-copy).
2. From the [GitHub Releases page](https://github.com/NeonLightning/crimsongem/releases/latest), choose one kit below. Allow at least 5 GB free on a writable local drive. You need a working OpenGL driver.
3. Open **Game setup**, select your ISO or CSO and start the build. The first run takes several minutes. When it finishes, choose **Run**.
4. Press **K** to confirm the memory stick prompts and create system data. Enable **Skip intro logos** to bypass the three publisher logos. The system-data prompts and opening movie still run. Press a face button, shoulder button, D-pad direction, Start or Select during a movie to skip it. On keyboard, **Enter** or **K** works. Press **Enter** at the title and **K** to start a new game.

| System | Package | Start |
| --- | --- | --- |
| Linux x86-64-v3 with X11 or XWayland | AppImage | Make it executable and run it. Without FUSE, use `--appimage-extract-and-run`. |
| Linux, same requirements | tar.gz | Extract the entire directory including `.support`, then run `./AppRun`. |
| 64-bit Windows 10 or 11 | Portable ZIP | Extract all files and open `Crimson Gem Saga Launcher.exe`. |
| 64-bit Windows 10 or 11 | Standalone EXE | Run the EXE to install per user. Open it again to start the launcher. |

GitHub's automatic source archives are for development. They omit the packaged compilers and the contents of Git submodules.

### RecompLauncher

[Open Crimson Gem Saga in the RecompLauncher catalog](https://recomplauncher.com/game/crimsongem). With **Skip Easy Setup** enabled, Play opens the graphical launcher. Choose **Game setup** there to build from your ISO or CSO. Both modes use the same managed save folders.

For a local build, extract the Linux tarball or Windows ZIP. In RecompLauncher enable **Developer tools** and choose **Add a build**. Select the directory containing `recomplauncher.json`. Choose your ISO or CSO in Easy Setup, let it finish compiling and press **Play**. Managed play skips the standalone launcher. Use **Esc** for the in-game menu.

RecompLauncher settings control window mode, display scaling, graphics filter, smoothing, audio and startup logos. Choose **Use in-game setting** to keep your saved filter, scaling or smoothing choice. The verified copy is the USA 1.00 ISO.

The [profile](recomplauncher.json) declares the required image, offline setup, launch command and save folders. The retained copy permits a rebuild after an update. See [integration and release checks](docs/RELEASE.md) for details.

### Checking your copy

The ISO's SHA-256 must be `5cab0a721bb149ba4c5662628b2a5a10428e179b38171e8f32ad7d5a067c62b6`. Check it with `sha256sum "game.iso"` on Linux or `Get-FileHash "game.iso" -Algorithm SHA256` in PowerShell. For CSO v1, setup expands the image locally and checks the resulting ISO. Allow about 838 MiB of extra temporary space. The compressed file has a different hash and may lack the verified badge in RecompLauncher. Modified or different regional images fail verification. Keep the original backup.

## Launcher controls

| Action | Keyboard | Controller |
| --- | --- | --- |
| Move or adjust a setting | Arrow keys | D-pad or left stick |
| Select or toggle | Enter | A or Start |
| Go back | Esc | B or Back |
| Switch settings tabs | Page Up / Page Down | LB / RB |
| Next control | Tab | Y |
| Parent folder in the ISO browser | Backspace | X |

Use the keyboard to type a custom save name. The launcher listens to controllers only while it has focus.

## In-game controls

| Keys | Action |
| --- | --- |
| WASD | Move |
| K / L | Confirm / back |
| I / Enter | Game menu / Start |
| Esc | Pause and open the native menu |
| F5 / F8 | Save / load a snapshot |
| F11 / F12 | Change display size / cycle filters |

The default view is 480 × 272. Use **Settings → Graphics → Map zoom** or **Esc → Video → Map zoom** to widen supported maps in 5% steps up to +50%. The pause preview stays frozen until you resume. Small rooms limit the view automatically. Dialogue keeps the current map view and draws portraits and text at their usual screen size. Unsupported maps use the native view. Choose **Off** to restore the original camera.

The filter dropdown previews a filter before you apply it. Cheats start disabled. Keep a separate save before changing Gelder, skill points or experience.

## Back up your progress

Copy both `.support/game/ms0` (memory stick) and `.support/game/states` (snapshots) from the appropriate base below. Keep each `.rgs.bmp` preview with its `.rgs` file.

- **RecompLauncher** uses `recompdata` inside the managed installation.
- **Portable ZIP or writable tarball** uses the extracted directory.
- **AppImage** uses `$XDG_DATA_HOME/crimsongem`, defaulting to `~/.local/share/crimsongem`.
- **Windows EXE** uses `%LOCALAPPDATA%\CrimsonGemSaga`.

## Development status

Early testing covers startup, movie playback, New Game, inn dialogue, village movement, menus and snapshot reload. Later scenes, combat, credits and physical controller behavior still need testing. See [known limitations](CHANGELOG.md) and [building from source](CONTRIBUTING.md).

## Credits and licensing

Built with PSPrism, [pspdecrypt](https://github.com/John-K/pspdecrypt), Qt, SDL and FFmpeg. The [license](LICENSE), [licensing notes](LICENSING.md) and [third-party notices](THIRD_PARTY_NOTICES.md) and [component sources](docs/SOURCES.md) cover the software. All rights in the original game remain with their respective owners. This independent project has no affiliation with the game's developers or publishers.
