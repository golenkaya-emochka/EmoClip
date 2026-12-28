# Changelog

## 0.1.9 - Precision & Desktop Tools
- Optional 8x pixel lens in precision mode (M), sampling the frozen original.
- EmoPin: one independent resizable topmost screenshot, 32 MiB limit, explicit close.
- Compact on-demand native settings window; tray controls and INI retained.
- Host regression for lens geometry and aspect fit (20,000 cases); existing tests retained.

## 0.1.8 - Personalization Update
- Explicit opt-in current-user startup toggle with path verification and stale-entry repair.
- Four appearance themes, optional selection dimensions, and configurable copy success notification.
- Portable INI preferences with bounded values and write-failure handling.
- Mock startup/preferences regression; prior capture, clipboard and lifecycle tests retained.

## 0.1.7.3 - Self-Healing Update
- Recover once from a transient snapshot API failure after successful cleanup; no retry on invalid geometry, topology changes, or failed cleanup.
- Recover missing hotkeys with bounded retries and tray fallback; no idle polling.
- Retry pre-write allocation failures and repair failed/invalid DIB publication within the same open clipboard transaction.
- Fault-injection regression (1,200 snapshot fault scenarios plus hotkey and clipboard failures).

## 0.1.7.2 - Lifecycle and Soak Validation
- Defer destruction until outer message dispatch returns; guard input reentry and tray menu nesting.
- Bound the diagnostic log to 1 MiB, reset with an explicit marker.
- Log private committed memory and working set at resource audit points.
- Add native non-destructive 2,000-cycle memory/GDI churn test and CI gate.
- Add host regression for deferred close and bounded log behavior.

## 0.1.7.1 - Foundation Hardening
- Validate mouse position, capture ownership, crop bounds and GDI flush.
- Recover from invalid DIBV5 with a verified DIB-only clipboard write.
- Guard delayed retries with clipboard owner and sequence; reject stale timer events.
- Cancel pending capture/copy on suspend/resume notifications; keep RAM cache.
- Add native non-destructive startup/GDI smoke test and Windows CI job.
- Strengthen native stress-test limits and resource assertions.

## 0.1.7 - Engineering Update
- Bounded tray recovery and stale timer guards.
- Cancel capture on display/DPI changes; limit desktop surface allocation.
- GDI cleanup audit and QPC operation timings.
- Native self-test adds 32 desktop snapshots; host engineering regression.

## 0.1.6 - Precision Update
- Live selection dimensions.
- Optional keyboard precision mode and visible-window capture.
- Dynamic DWM frame bounds, with Win32 fallback.
- Geometry and dirty-region regression test.

## 0.1.5 - Reliability Update
- Verified CF_DIB / CF_DIBV5 clipboard writes, retry timer, RAM recovery and status notifications.

## 0.1.4.1
- Minimal emo icon embedded.

## 0.1.4
- Incremental dirty-rectangle renderer.

## 0.1.3 and earlier
- Recovery and diagnostics, icon resources, native Win32 capture.
