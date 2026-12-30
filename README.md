<img src="assets/emoclip.png" alt="EmoClip's pink broken-heart icon" width="96" align="right">

# EmoClip

A little screenshot tool for Windows. No bloat, just clipping.

I started making EmoClip because the built-in screenshot shortcut didn't always work for me. I wanted something that would let me select a part of my screen, copy it and get back to whatever I was doing. A little bit of 2007 emo nostalgia made its way into the icon, too. Couldn't help myself, haha.

[**Download for Windows**](https://github.com/golenkaya-emochka/EmoClip/releases) · [Report a bug](https://github.com/golenkaya-emochka/EmoClip/issues) · [Changelog](CHANGELOG.md)

## Getting started

EmoClip is a portable Win32 application for Windows 10 and 11 (x64).

1. Download `EmoClip.exe` from [Releases](https://github.com/golenkaya-emochka/EmoClip/releases/latest) and put it in a folder of your choice.
2. Run it. You'll find EmoClip in the system tray.
3. Press **Ctrl + Alt + S**, drag to select an area, then release the mouse button.
4. Paste your screenshot with **Ctrl + V**.

No installer, .NET runtime or administrator rights are required. The executable is currently unsigned.

## Controls

| Shortcut | Action |
| --- | --- |
| Ctrl + Alt + S | Capture a region |
| Ctrl + Alt + V | Copy the last capture again |
| Esc / right-click | Cancel a capture |
| Shift + release mouse button | Keep the selection open for precise adjustment |
| Arrow keys | Move the end point by one pixel |
| Shift + arrow keys | Move the start point |
| Ctrl + arrow keys | Adjust by ten pixels |
| Enter | Confirm a precise selection |
| M (precision mode) | Toggle the 8× pixel lens |
| Hold Alt after the capture shortcut | Highlight a visible window; click to capture it |

You can also capture from the tray if the shortcut is already taken by another app.

## A few things I added along the way

- **Verified copying.** EmoClip checks the image after writing it to the clipboard. If the clipboard is temporarily busy, it retries for up to two seconds. The last capture stays in RAM so you can copy it again.
- **Precise selection.** Live dimensions, keyboard adjustment and a pixel magnifier when you need them.
- **EmoPin.** Right-click the tray icon to pin the last capture above other windows. Handy for comparing settings without switching back and forth.
- **Appearance.** Four color themes, optional selection dimensions and adjustable success notifications. Preferences are stored in `EmoClip.ini` beside the executable.
- **Start with Windows.** An optional tray setting, off by default. It registers EmoClip for your current Windows user; no service or scheduled task.

If you decide to move or remove EmoClip, disable its startup option first. If you have already moved it, use **Update startup path** from the new location.

## A few notes

EmoClip does not send screenshots anywhere, and it does not automatically save them to disk. The most recent capture is kept in RAM until it is replaced or the app exits. Windows clipboard history and other applications can retain their own copies.

The app captures visible desktop pixels using GDI. Exclusive fullscreen games, protected content and HDR may not capture correctly. A pinned image can appear in another screenshot if it is visible. The clipboard check confirms the write, but another app can still change the clipboard afterwards.

## Build from source

Written in C using native Win32 APIs. The build uses Clang, LLD and Python 3 on Linux; a Windows SDK is not required for this cross-build.

```sh
bash EmoClip-src/build.sh
```

[Build and test workflow](.github/workflows/build.yml) · [Technical documentation](EmoClip-src/README.txt)

The project has eight host-side regression tests and native Windows startup and resource-churn tests in CI. Full interactive desktop testing across Windows configurations is still a separate step. If you encounter a problem, the Windows build number, reproduction steps and relevant lines from `%TEMP%\EmoClip.log` are useful.

This is my first public release of EmoClip. I hope it comes in handy for someone else, too. Thanks for giving it a try!
