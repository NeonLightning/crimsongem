# Changelog

## v0.1.4

- Choose a USA 1.00 ISO or CSO v1 in the launcher or RecompLauncher Easy Setup. Setup expands CSO offline, verifies the ISO and retains it for rebuilds. Allow 838 MiB of extra temporary space.

## v0.1.3

- Navigate the launcher, ISO browser, save states and settings with a controller or keyboard.
- Widen supported maps by up to 50% in the launcher or pause menu. Dialogue keeps the map camera steady while portraits and text stay at their usual screen size.
- Skip all three startup logos without skipping the system-data prompts. Press a game button during a movie to skip playback. The scripted New Game prologue is separate.
- Rebuild the local game after updating the offline kit. Setup can reuse the retained disc copy.

## v0.1.2

- Choose window mode, display scaling, graphics filter, smoothing, audio and startup logo behavior in RecompLauncher.
- Let RecompLauncher recognize the USA 1.00 ISO using the size and CRC32 from Redump entry 30582. Offline setup still verifies the SHA-256.
- Test every launcher setting against the game’s command-line parser in CI.

## v0.1.1

- Open the graphical launcher when RecompLauncher starts the game with Skip Easy Setup enabled.
- Keep manual setup, preferences, logs and saves in the managed data folder. Keep the launch process running until the game closes.
- Identify the GitHub repository in the profile and check each package for the required launch programs.

## v0.1.0

- Build a native executable offline from the US 1.00 PSP ISO on Linux and Windows.
- Launch through the desktop interface or use the RecompLauncher profile for unattended setup and direct play.
- Use the in-game pause menu, live filter previews, quicksaves, named snapshots and optional cheats.
- Keep the internal resolution fixed at 480 × 272. Display resizing and filtering remain available.

### Known limitations

Only one ISO fingerprint is supported. The Linux kit targets modern x86-64-v3 processors and X11 or XWayland. Callback delivery during mutex waits and semaphore status reporting remain incomplete. The opening logo skip can show a brief frame. Full-game compatibility is unconfirmed.
