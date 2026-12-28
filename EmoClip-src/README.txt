EmoClip v0.1.9 - Precision & Desktop Tools (Windows 10/11 x64)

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
verify or was not available; an invalid advertised V5 is removed by a verified DIB-only rewrite. This does not guarantee a later paste or prevent other applications
from changing the clipboard. An empty selection never reports success.
Busy clipboard: retry every 50 ms for up to 2 s, without Sleep in the UI loop.
If the clipboard sequence or owner changes during retries, stop rather than
overwrite newer content. A zero sequence also stops automatic retry. Delayed
rendering can defer sequence changes, so this is a best-effort guard. A new capture cancels the previous automatic retry. A failed
copy retains the cached selection; Ctrl+Alt+V explicitly retries it. The cache
is capped at 256 MiB; transient transfer buffers and desktop bitmaps are extra.
Notifications are native non-activating Win32 windows, not Windows toasts.

The 0.1.4 dirty-rectangle renderer is retained; size label regions are also invalidated. The minimal emo icon from
0.1.4.1 is embedded. No manifest, no CRT, no services, no installation or admin.
GDI can fail with exclusive fullscreen, HDR, protected or secure desktop content.
Unsigned EXE; actual Windows execution is not available in the build environment.

Diagnostic log: %TEMP%\EmoClip.log (reset each launch and at 1 MiB, with LOG_RESET_SIZE_LIMIT marker). Events, timestamps,
selected Win32 error codes, no screenshot pixels, input text or window titles.

Optional native stress test: close EmoClip, then from PowerShell in its directory:
  Start-Process .\EmoClip.exe -ArgumentList '--self-test' -Wait -PassThru
  Get-Content "$env:TEMP\EmoClip.log" -Tail 10
WARNING: overwrites current clipboard 1000 times with synthetic test images.
Exit code 0 = both formats verified 1000 times and 32 snapshots with matching GDI counts; 3 = failure; 4 = instance busy.
Reports GDI/USER counts and 32 actual desktop snapshots with GDI cleanup.
Clipboard loop has a 120-second budget, checked between iterations.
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

Foundation hardening: validate mouse and GDI results, refuse invalid crop bounds,
recover bad V5 formats, protect retry timing, cancel pending operations on power
notifications. Last selection in RAM is retained. No rendering changes.
Native non-destructive smoke test (does not capture the desktop or touch clipboard):
  Start-Process .\EmoClip.exe -ArgumentList '--startup-test' -Wait -PassThru
Exit 0 = hidden window initialization and synthetic GDI DIB drawing succeed;
3 = failure; 4 = another instance running. Run with EmoClip closed.
CI runs this test on a hosted Windows runner; it is not interactive UI validation.
Linux reliability model: python3 test_reliability_model.py.

Lifecycle hardening: host destruction is deferred until the outer message
loop regains control, including close received during clipboard operations.
Ignore nested hotkeys, tray input and timer work during critical UI operations
or the tray menu. Timers resume normally after the menu closes. Private commit
(PRIVATE_KIB) and resident working set (WORKING_SET_KIB) are sampled at resource
audit points only; no idle timers or new DLL dependencies.

Native non-destructive churn test (close EmoClip first):
  Start-Process .\EmoClip.exe -ArgumentList '--soak-test' -Wait -PassThru
  Get-Content "$env:TEMP\EmoClip.log" -Tail 16
64 warmup cycles, then 2,000 synthetic GDI bitmap/DC and 1 MiB memory
allocation/touch/free cycles (60 s loop budget), GDI/USER count equality,
private commit growth <= 8 MiB, and a synchronous WM_CLOSE deferral check.
Reports private commit and working set in KiB. Does not read the desktop or
modify the clipboard. Exit codes: 0 pass, 3 failure, 4 another instance.
This is a short native stress test, not proof of days-long leak-free use.
Host lifecycle test: python3 test_lifecycle_model.py.

Self-healing: a failed snapshot can be retried once immediately, before the
overlay is shown, only on a transient API failure after successful cleanup
and unchanged desktop topology. A failed cleanup or display-size rejection
is not retried. Missing hotkeys are retried at 1-second intervals, at most 10
attempts per cycle including the initial attempt; tray menu, TaskbarCreated
and resume restart a bounded cycle only if a hotkey is missing. No successful
hotkey is re-registered. Clipboard allocation errors before publication get
up to three total attempts, guarded by clipboard sequence/owner on retries.
A failed initial DIB publication gets one retry while the clipboard remains
open. A failed DIB or V5 verification triggers one DIB-only repair in the
same transaction. No asynchronous retry after a failed clipboard close or
failed verification/SetClipboardData following mutation. RAM cache retained.
Host fault-injection test: python3 test_self_healing_model.py. Models do not
prove that all Windows API failures are recoverable; no process restart or
recovery of screenshots after process exit.

Personalization: right-click tray, choose Appearance. Classic retains the old
white frame and pink toast; other themes color the frame and accent. Selection
size can be hidden. Copy success notifications cycle normal (1000 ms), long
(2200 ms), off; retry/failure notifications remain enabled. Preferences are
read once at launch from EmoClip.ini beside the executable; menu changes are
written immediately and a failed save leaves the in-memory setting unchanged.
[Appearance] Theme=0..3, CopyNotification=0..2, ShowSize=0..1.

Startup: explicit Start with Windows menu action only, never automatic on launch.
Uses HKCU\Software\Microsoft\Windows\CurrentVersion\Run, value EmoClip,
REG_SZ quoted full executable path (limited to the documented 260-character
command line). Removes only that value on disable. A stale or malformed entry
can be updated or removed. Registry access failures are reported. The standard
Run key must exist and be writable. Windows Startup Apps can independently
disable the entry; menu reflects registration, not that OS approval state.
Use a permanent executable location before enabling; no service or task.
New static dependency: Windows system advapi32.dll.
Host mock test: python3 test_personalization_model.py.

Desktop tools (0.1.9): in precision mode (Shift+release), press M to toggle
an 8x lens; it follows the adjusted endpoint with arrow keys. The lens is
placed within the endpoint monitor, reads the frozen original, and does not
appear in the resulting crop. It is reset on cancellation/new capture. No
additional timer or background rendering. Right-click tray, choose Pin last
screenshot (EmoPin): one topmost resizable window holds an independent copy
of the current cache (up to 32 MiB). A later capture does not replace the pin;
choose the pin command again explicitly. Close with X, Esc or Close EmoPin
from tray. A visible pin is part of the desktop and can appear in new captures.
Settings... opens a native panel with startup, theme, size and notification
controls. Changes use the same registry/INI opt-in paths as tray commands.
System buttons and title bars follow Windows styling. Host test:
python3 test_ui_model.py (20,000 geometry cases, not interactive UI validation).
