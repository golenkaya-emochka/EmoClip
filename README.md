# EmoClip

Lightweight native Win32 screen capture utility for Windows 10/11 x64. No bloat, just clipping.

## Controls (v0.1.9)

- **Ctrl+Alt+S**: select a screen region; release the mouse button to copy.
- **Shift + release**: hold the selection for precision adjustment. Arrows adjust the end point; Shift+arrows adjust the start point; Ctrl increases the step to 10 px. Enter confirms.
- **Alt**: hold after releasing the capture hotkey to highlight a visible window; click to capture its visible desktop bounds.
- **Ctrl+Alt+V**: copy the last screenshot again from RAM.
- **Esc / right-click**: cancel.
- **M in precision mode**: toggle the 8x pixel lens; arrows update the active endpoint.
- **Pin last screenshot (EmoPin)** in the tray: open or replace one independent, always-on-top, resizable snapshot. Close it with the title-bar X or Esc.

If a hotkey is occupied, tray capture remains available and missing hotkeys are retried up to ten times. Opening the tray menu, Explorer restart or system resume starts a new bounded recovery cycle. EmoClip verifies clipboard writes, retries a busy clipboard without blocking the UI, retains the latest capture in RAM, and shows its own non-activating status notifications. No .NET, UWP, service, network or installation dependency. GDI capture of protected content, exclusive fullscreen and HDR may be limited. Window capture uses visible desktop pixels, not hidden window contents.

## Startup and appearance

Right-click the tray icon. **Start with Windows** explicitly adds or removes the current user's `HKCU\Software\Microsoft\Windows\CurrentVersion\Run` value named `EmoClip`. Disabled by default on a fresh install; launching the executable never creates the entry. Move the EXE only after disabling startup, or use **Update startup path** from its new location. Windows Startup Apps can independently disable a registered entry. No administrator privileges, service or scheduled task required.

**Appearance** offers Classic (original white border), Emo Pink, Violet and Ice themes, selection dimensions on/off, and a cycling success notification setting (normal 1 s, long 2.2 s, off). Retry/failure notifications remain visible. Changes are saved to `EmoClip.ini` beside the executable; a failed write leaves settings unchanged. Existing capture and clipboard behavior is preserved. Native Windows integration testing remains deferred; the new preference/startup tests use mocked API calls.

**Settings...** opens an on-demand compact native panel for startup, theme, dimensions and copy notification. The original tray controls remain available. EmoPin retains a separate RAM copy (maximum 32 MiB), does not modify the clipboard, and is included in visible desktop captures if present. The lens reads the frozen original and is never burned into the crop. No additional DLLs or background timers.

## Build and tests

From the repository root on Linux with clang, lld-link and Python 3:

```sh
bash EmoClip-src/build.sh
python3 EmoClip-src/test_clipboard_model.py
python3 EmoClip-src/test_precision_model.py
python3 EmoClip-src/test_engineering_model.py
python3 EmoClip-src/test_reliability_model.py
python3 EmoClip-src/test_lifecycle_model.py
python3 EmoClip-src/test_self_healing_model.py
python3 EmoClip-src/test_personalization_model.py
python3 EmoClip-src/test_ui_model.py
```

The build produces `EmoClip.exe` in the repository root. See [the full documentation](EmoClip-src/README.txt) for diagnostics, limitations and the native Windows clipboard stress test. The tests exercise production functions against a host-side model; native Windows smoke tests run in CI with `--startup-test`. CI also runs `--soak-test` (2,000 synthetic GDI and memory churn cycles; no desktop or clipboard access). Full interactive capture, hotkeys and clipboard behavior still require a real desktop session.

## Roadmap

- 0.1.7: engineering hardening (tray, display changes, resources, timings)
- 0.1.7.1: failure paths, stale timers, power transitions, clipboard format fallback, native startup CI
- 0.1.7.2: deferred close, reentry guards, bounded diagnostics, native memory/GDI churn CI
- 0.1.7.3: bounded self-healing and fault injection
- Next: clipboard formats and privacy controls
- 0.1.8: opt-in startup and portable appearance settings
- 0.1.9: optional pixel lens, single pinned snapshot and settings panel
- Future: configurable hotkeys
- 0.2.0: stability and compatibility validation
