# Drunken Goddess Reflux — Ultrawide Fix

Native ultrawide support for **Drunken Goddess Reflux** (`PUKEY_GODDESS_SHOT_TRICK`, Steam AppID `4150720`, Unreal Engine 5.8).

Implemented as a clean, standalone `version.dll` proxy written from scratch in C++ — no game files or executables are modified on disk, and all hooks locate their targets dynamically via AOB (array-of-bytes) signatures at runtime.

## Features

- **Any ultrawide resolution & aspect ratio:** Works dynamically for 21:9 (`2560x1080`, `3440x1440`, `5120x2160`), 24:10 (`3840x1600`), 32:9 (`3840x1080`, `5120x1440`, `7680x2160`), custom windowed ultrawide, and multi-monitor setups. Standard 16:9 displays remain identical to vanilla.
- **True Hor+ 3D rendering:** Removes forced 16:9 pillarboxing/letterboxing and enforces `AspectRatio_MaintainYFOV` so vertical FOV stays exact while horizontal FOV expands naturally with accurate 3D mouse raycasting.
- **Fullscreen screen effects:** Removes 16:9 clamping on screen glow / effect overlays so they span the full viewport.
- **Native ultrawide UI (no 16:9 UI boxing):**
  - Stretches the ornate picture frame (`WB_Common_Frame`) edge-to-edge using 9-slice (`ESlateBrushDrawType::Box`) so vertical borders stay crisp at 1:1 width while keeping logos, menus, and frame emblems centered.
  - Converts hardcoded 16:9 stretched anchors in in-game choice UI (`Root_Hand_Right`, `Hand_L`, `Hand_R`, etc.) to proper left/right edge-pinned anchors so `Lock In` and hand graphics stay aligned to screen edges without overlapping `Challenge Bonus`.

## Installation

1. Download `DrunkenGoddessReflux-Ultrawide.zip` from [Releases](https://github.com/Fredddi43/DrunkenGoddessReflux-Ultrawide/releases/latest) (or [build it yourself](#building-from-source)).
2. Extract `version.dll` into the game's `Win64` binaries folder:
   ```text
   <SteamLibrary>\steamapps\common\PUKEY_GODDESS_SHOT_TRICK\PUKEY_GODDESS_SHOT_TRICK\Binaries\Win64\version.dll
   ```
3. Launch the game normally through Steam.

### Linux / Steam Deck (Proton)

Wine uses its own built-in `version.dll` by default, so the patch is ignored unless you tell Wine to prefer the native one. In Steam, right-click the game → **Properties** → **General** → **Launch Options** and set:

```text
WINEDLLOVERRIDES="version=n,b" %command%
```

If `ultrawide_patch.log` doesn't appear in `Binaries/Win64/` after launching, the DLL isn't being loaded. Double-check this launch option.

## Uninstallation

Delete `version.dll` (and optionally `ultrawide_patch.log`) from the `Binaries\Win64\` folder. No game files are ever altered.

## Building from Source

Requires either **MinGW-w64 (`g++`)** or **Visual Studio / Build Tools (x64 Native Tools Command Prompt, `cl.exe`)**.

```bat
build.bat
```

Or compile directly with MinGW-w64:

```bat
g++ -shared -O2 -Wall -Wextra -Werror -static-libgcc -static-libstdc++ version.cpp version.def -o version.dll
```

## Troubleshooting

- On launch, the patch writes a brief status log to `ultrawide_patch.log` next to `version.dll`. All 5 patches should report `OK`.
- To capture a full UMG widget hierarchy dump for reporting an unfixed menu or HUD element, create an empty file named `ultrawide_patch_debug.txt` next to `version.dll`, reproduce the screen in-game, and attach `ultrawide_patch.log` to an issue.

## License

MIT — see [LICENSE](LICENSE).
