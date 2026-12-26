EmoClip v0.1.7 - Engineering Update (Windows 10/11 x64)

Close the previous instance using its tray menu, then run EmoClip.exe.
Ctrl+Alt+S: capture region; drag with LMB; release to copy.
Esc/right-click: cancel. Ctrl+Alt+V: copy the last screenshot again.
During a drag, release LMB while holding Shift to enter precision mode.
Arrows move the release endpoint by one pixel; Shift+arrows move the start
endpoint. Ctrl increases the step to 10 pixels. Enter confirms the crop.
The selection size is displayed while selecting. Hold Alt after the capture
hotkey is released to highlight a visible top-level window; click to copy it.
Window capture uses the frozen desktop, not hidden or obscured window contents.
DWM frame bounds are resolved dynamically, with GetWindowRect fallback.
Tray menu also offers Copy last screenshot, even if the retry hotkey is occupied.
The last successful selection is retained in process RAM until replaced or exit.
There is no screenshot file written by EmoClip. Windows clipboard history and
other applications may retain copies independently of EmoClip.

Copy: immediate readback and byte-for-byte verification of CF_DIB and, when
available, CF_DIBV5 while the clipboard is locked. The pink Copied toast means
CF_DIB was verified; Verified (DIB) indicates the optional V5 format did not
verify. This does not guarantee a later paste or prevent other applications
from changing the clipboard. An empty selection never reports success.
Busy clipboard: retry every 50 ms for up to 2 s, without Sleep in the UI loop.
If the clipboard sequence changes during retries, stop rather than overwrite
newer content. A new capture cancels the previous automatic retry. A failed
copy retains the cached selection; Ctrl+Alt+V explicitly retries it. The cache
is capped at 256 MiB; transient transfer buffers and desktop bitmaps are extra.
Notifications are native non-activating Win32 windows, not Windows toasts.

The 0.1.4 dirty-rectangle renderer is retained; size label regions are also invalidated. The minimal emo icon from
0.1.4.1 is embedded. No manifest, no CRT, no services, no installation or admin.
GDI can fail with exclusive fullscreen, HDR, protected or secure desktop content.
Unsigned EXE; actual Windows execution is not available in the build environment.

Diagnostic log: %TEMP%\EmoClip.log (reset each launch). Events, timestamps,
selected Win32 error codes, no screenshot pixels, input text or window titles.

Optional native stress test: close EmoClip, then from PowerShell in its directory:
  Start-Process .\EmoClip.exe -ArgumentList '--self-test' -Wait -PassThru
  Get-Content "$env:TEMP\EmoClip.log" -Tail 10
WARNING: overwrites current clipboard 1000 times with synthetic test images.
Exit code 0 = both formats verified 1000 times and 32 snapshots with matching GDI counts; 3 = failure; 4 = instance busy.
Reports GDI/USER counts and 32 actual desktop snapshots with GDI cleanup.
Does not test overlay rendering or native retry timer timing.

Manual busy clipboard test: in a separate PowerShell, run the following and
capture while it holds the clipboard (no admin needed):
  Add-Type 'using System.Runtime.InteropServices; public class ClipLock { [DllImport("user32.dll")] public static extern bool OpenClipboard(System.IntPtr h); [DllImport("user32.dll")] public static extern bool CloseClipboard(); }'
  if ([ClipLock]::OpenClipboard([IntPtr]::Zero)) { try { Start-Sleep -Seconds 5 } finally { [void][ClipLock]::CloseClipboard() } }
Expect failure/retained RAM if released after the 2s limit. Retry using the hotkey
or tray after the lock is released. Use a shorter lock to test automatic recovery.

Build: bash build.sh (clang, lld-link, Python 3; no Windows SDK required).
Optional output path argument. Mock test: python3 test_clipboard_model.py (clang
with ASan/UBSan on Linux). This executes extracted production clipboard functions
against a strict mock and verifies 1000 writes and failure/ownership scenarios.
Not a substitute for the native Windows test.

Precision geometry regression: python3 test_precision_model.py (Linux clang, ASan/UBSan).

Engineering update: bounded tray recovery (20 attempts, 500 ms interval; no
idle polling), cancel stale selection on display/DPI changes, guard delayed
capture and toast timers, check message loop failure. Desktop surfaces limited
to 384 MiB combined, independent of the existing 256 MiB cache cap. GDI cleanup
and counts, cache bytes and QPC timings (microseconds) are logged per operation,
not per mouse movement. Counts above baseline are diagnostic, not proof of leaks.
No actual presentation latency measurement or HDR improvement.
