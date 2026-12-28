#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
build=$(mktemp -d); trap 'rm -rf "$build"' EXIT
make_lib() {
  local dll="$1"; shift
  { printf 'LIBRARY %s.dll\nEXPORTS\n' "$dll"; printf ' %s\n' "$@"; } > "$build/$dll.def"
  lld-link /lib /def:"$build/$dll.def" /machine:x64 /out:"$build/$dll.lib"
}
make_lib kernel32 GetProcAddress GetModuleHandleW LoadLibraryExW ExitProcess CreateMutexW GetLastError CloseHandle Sleep GetTempPathW CreateFileW WriteFile GetFileSizeEx GetTickCount64 QueryPerformanceCounter QueryPerformanceFrequency GlobalAlloc GlobalLock GlobalUnlock GlobalFree GlobalSize GetCommandLineW GetModuleFileNameW GetPrivateProfileIntW WritePrivateProfileStringW GetCurrentProcess K32GetProcessMemoryInfo
make_lib user32 SetProcessDPIAware RegisterClassExW CreateWindowExW DefWindowProcW DestroyWindow GetClientRect SetWindowTextW EnableWindow GetCapture RegisterHotKey UnregisterHotKey RegisterWindowMessageW GetMessageW TranslateMessage DispatchMessageW PostQuitMessage PostMessageW SendMessageW EndMenu IsWindow MessageBoxW LoadIconW LoadImageW LoadCursorW GetSystemMetrics GetDC ReleaseDC GetCursorPos GetKeyState EnumWindows IsWindowVisible IsIconic GetShellWindow GetWindowRect GetWindowLongPtrW GetClassNameW GetForegroundWindow SetForegroundWindow SetFocus SetWindowPos ShowWindow InvalidateRect UpdateWindow BeginPaint EndPaint FrameRect SetCapture ReleaseCapture OpenClipboard EmptyClipboard SetClipboardData CloseClipboard GetClipboardData GetClipboardSequenceNumber GetClipboardOwner MonitorFromPoint GetMonitorInfoW FillRect DrawTextW GetGuiResources CreatePopupMenu AppendMenuW DestroyMenu TrackPopupMenu SetTimer KillTimer
make_lib gdi32 CreateCompatibleDC CreateDIBSection SelectObject GetStockObject DeleteObject DeleteDC BitBlt StretchBlt StretchDIBits SetStretchBltMode GdiFlush PatBlt SetTextColor SetBkMode CreateSolidBrush SetDCBrushColor
make_lib shell32 Shell_NotifyIconW
make_lib advapi32 RegOpenKeyExW RegQueryValueExW RegSetValueExW RegDeleteValueW RegCloseKey
clang --target=x86_64-pc-windows-msvc -std=c11 -O2 -Wall -Wextra -ffreestanding -fno-builtin -fno-stack-protector -funwind-tables -c EmoClip.c -o "$build/EmoClip.obj"
python3 resources.py "$build/EmoClip.res"
lld-link /subsystem:windows /entry:entry /nodefaultlib /dynamicbase /nxcompat /highentropyva /manifest:no /out:"${1:-../EmoClip.exe}" "$build/EmoClip.obj" "$build/EmoClip.res" "$build/"*.lib
