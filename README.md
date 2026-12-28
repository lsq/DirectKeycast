# DirectKeycast

A lightweight keystroke visualizer for Windows 10/11. It shows the keys and mouse buttons you press in a floating overlay, which is handy for screencasts, live demos and teaching. Rendering uses Direct2D / DirectWrite; the settings window is built with [msimeui](https://github.com/metasequoiaime/msimeui).

DirectKeycast is a rewrite inspired by [KeyCastOW](https://github.com/brookhong/KeyCastOW). If you run into problems, please report them in [Issues](https://github.com/yldm-ai/DirectKeycast/issues).

![](https://i.postimg.cc/VLGnmh7W/image.png)

## Install

With [Scoop](https://scoop.sh/):

```powershell
scoop bucket add yldm https://github.com/yldm-ai/scoop-bucket
scoop install yldm/directkeycast
```

Or download `directkeycast.exe` or the portable ZIP from [Releases](https://github.com/yldm-ai/DirectKeycast/releases). It is a single executable for Windows 10/11 x64 with a statically linked C++ runtime, so no Visual C++ Redistributable is needed.

To update with Scoop, first exit DirectKeycast from its tray menu, then run:

```powershell
scoop update
scoop update directkeycast
```

## Usage

1. Start `directkeycast.exe`. It lives in the notification area (tray); only one instance runs at a time.
2. Type or click anywhere. The keys appear in the overlay (bottom right by default) and fade out after a short idle time. Shortcuts such as `Ctrl + Shift + S` are kept together.
3. Left-click the tray icon, or run `directkeycast.exe` again, to open the settings window. Right-click the tray icon for the quick menu.

| Hotkey | Action |
| --- | --- |
| `Ctrl + Alt + Shift + F11` | Show / hide the key overlay |
| `Ctrl + Alt + Shift + F10` | Enable / disable key logging |
| `Ctrl + Alt + Shift + F12` | Exit |

To exit, use the tray menu, press `Ctrl + Alt + Shift + F12`, or end the process in Task Manager.

### Settings

Changes apply immediately. The main pages are:

- **外观 (Appearance)**: a live overlay preview, dark / light / follow-system theme, overlay font and fallback font, font size (12–32 px), rainbow text, keycap background opacity, corner radius and border thickness.
- **浮层 (Overlay)**: enable the overlay, also show mouse buttons, idle delay before the overlay fades, number of rows (**显示排数**, 1–5) and the corner of the screen it appears in.

With more than one row, a full row moves upward and typing continues on a new bottom row; the oldest row disappears when the limit is reached. Each row keeps its own idle deadline and fades out linearly over 300 ms once it expires.

Settings are saved to `%LOCALAPPDATA%\DirectKeycast\config.toml`. You can also edit that file while DirectKeycast is closed; [`assets/config/config.toml`](assets/config/config.toml) documents every key:

```toml
[appearance]
theme_mode = "dark"          # "dark", "light" or "system"
font = "Cascadia Mono"
font_size = 24               # 12–32

[overlay]
show_mouse = true
fade_ms = 1500               # idle time before fading, in milliseconds
rows = 1                     # 1–5
position = "bottom-right"    # "bottom-right", "bottom-left", "top-right", "top-left"
```

## Build from source

Requirements: Visual Studio 2022 or 2026 with the "Desktop development with C++" workload, CMake 3.25+ and Git.

```powershell
git clone --recursive https://github.com/yldm-ai/DirectKeycast.git
cd DirectKeycast
.\scripts\llaunch.ps1
```

The scripts pick the newest installed Visual Studio, initialize the `msimeui` submodule if needed, and output to `build\bin\<Config>\directkeycast.exe`.

| Script | What it does |
| --- | --- |
| `scripts\lcompile.ps1` | Build Debug |
| `scripts\lcompile-release.ps1` | Build Release |
| `scripts\llaunch.ps1` | Build Debug, then run |
| `scripts\llaunch-release.ps1` | Build Release, then run |
| `scripts\lrun.ps1 [-Configuration Release]` | Run an existing build |
| `scripts\build.ps1` | The underlying script: `-Configuration Debug\|Release`, `-Preset auto\|vs2026\|vs2022`, `-Fresh`, `-Run` |

The wrappers forward extra arguments, for example `.\scripts\lcompile.ps1 -Preset vs2022 -Fresh`. You can also use the presets directly (`cmake --preset vs2026`, then `cmake --build --preset vs2026-release`) or open the folder in Visual Studio.

- Tests: configure with `-DDIRECTKEYCAST_BUILD_TESTS=ON`, build Release, then run `ctest --test-dir build -C Release --output-on-failure`.
- Packaging: after a Release build, `./scripts/package.ps1` creates a standalone EXE, a portable ZIP and `SHA256SUMS.txt` under `build/packages/<version>/`. Pass `-BuildDirectory <directory>` for a separate CMake build directory.
- clangd: `python .\scripts\prepare_env.py` generates `.clangd` with the paths of your checkout.

## Acknowledgements

DirectKeycast builds on the work of others:

- [KeyCastOW](https://github.com/brookhong/KeyCastOW) by brookhong (MIT): the original keystroke visualizer that this project reimagines.
- [msimeui](https://github.com/metasequoiaime/msimeui) (GPL-3.0): the Direct2D / DirectWrite / TSF GUI library used for the settings window (git submodule).
- [Material Symbols](https://github.com/google/material-design-icons) by Google (Apache-2.0): the settings sidebar icons.
- Microsoft Windows, Win32, Direct2D, DirectWrite and WIC, which belong to their respective owners.

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for details.

## License

DirectKeycast is free software, released under the [GNU General Public License v3.0](LICENSE) (GPL-3.0-only).
