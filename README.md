# AC-PS3-Controls: PlayStation 3 Control Scheme Plugins

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20(x86%20%2F%20x64)-brightgreen.svg)]()
[![Games](https://img.shields.io/badge/Games-AC%20Brotherhood%20%7C%20Revelations%20%7C%20AC3%20Remastered-red.svg)]()
[![Framework](https://img.shields.io/badge/Framework-AC--Definitive%20%7C%20Ultimate%20ASI%20Loader-orange.svg)](https://github.com/HenryPDT/AC-Definitive)

Native ASI plugins that restore the classic **PlayStation 3 control scheme** for *Assassin's Creed Brotherhood*, *Assassin's Creed Revelations*, and *Assassin's Creed III Remastered* on PC.

> [!NOTE]
> **Tested & Verified:** Compatible with both **[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)** (`dinput8.dll`) and **[AC-Definitive Framework](https://github.com/HenryPDT/AC-Definitive)** (`PluginLoader.asi`). Works across Steam and Ubisoft Connect releases.

---

## Supported Games

| Game | Architecture | Plugin File | Primary Feature Restored |
| --- | --- | --- | --- |
| **Assassin's Creed Brotherhood** | 32-bit (x86) | `ACB_PS3Controls.asi` | R1 Sprint & High Profile / L1 Target Lock |
| **Assassin's Creed Revelations** | 32-bit (x86) | `ACR_PS3Controls.asi` | R1 Hookblade Sprint / L1 Target Lock |
| **Assassin's Creed III Remastered** | 64-bit (x64) | `AC3R_PS3Controls.asi` | R1 Free Run & High Profile / L1 Manual Aim |

---

## Changed Button Mappings

These plugins hook `XInputGetState` and `XInputGetStateEx` at the DirectX layer with zero input latency to swap the physical shoulder buttons back to the PS3 layout. Only the following 4 shoulder buttons are modified:

| Physical Controller Button | Action Triggered In-Game | Original PC Default Binding |
| --- | --- | --- |
| **Right Bumper (R1 / RB)** | **Sprint / High Profile / Free Run** | Right Trigger (R2 / RT) |
| **Right Trigger (R2 / RT)** | **Secondary Weapon / Tool Action / Bomb Throw** | Right Bumper (R1 / RB) |
| **Left Bumper (L1 / LB)** | **Target Lock / Manual Aim** | Left Trigger (L2 / LT) |
| **Left Trigger (L2 / LT)** | **Camera Reset / Center Camera / Weapon Wheel** | Left Bumper (L1 / LB) |

*(All other controller inputs—such as Face Buttons, D-Pad, Thumbsticks, and L3/R3 Click—remain 100% unchanged).*

---

## Prerequisites & Loader Options

1. **[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)** (by ThirteenAG)
   * Standalone `dinput8.dll` ASI loader (supports 32-bit and 64-bit games).
2. **[AC-Definitive Framework](https://github.com/HenryPDT/AC-Definitive)** (by HenryPDT)
   * Core mod framework and plugin loader for legacy Assassin's Creed games.

---

## Installation

1. Install Ultimate ASI Loader (`dinput8.dll`) or AC-Definitive into your game directory.
2. Download the latest release from [Releases](../../releases).
3. Copy the appropriate plugin into your game directory:

### For Assassin's Creed Brotherhood:
```
Assassins Creed Brotherhood/
└── scripts/
    └── plugins/
        └── ACB_PS3Controls.asi
```

### For Assassin's Creed Revelations:
```
Assassin's Creed Revelations/
└── scripts/
    └── plugins/
        └── ACR_PS3Controls.asi
```

### For Assassin's Creed III Remastered:
```
Assassin's Creed III Remastered/
├── AC3R_PS3Controls.asi
└── dinput8.dll
```
*(Can be placed in root folder next to `dinput8.dll` or inside `plugins/` / `scripts/`)*.

4. Launch the game. The PS3 control scheme will automatically be active.

---

## Compiling from Source

The repository is completely self-contained and requires no external SDK dependencies.

### Prerequisites:
* **Visual Studio 2022** (with C++ Desktop Development workload) or **MSVC Build Tools v17.x**.
* Optional: **CMake 3.15+**.

### Method 1: 1-Click Build Script (Recommended)
Simply clone the repository and run `build.bat`:
```cmd
git clone https://github.com/hirizero/AC-PS3-Controls.git
cd AC-PS3-Controls
build.bat
```
Output binaries will be compiled and placed in the `bin/` folder:
- `bin/ACB_PS3Controls.asi` (32-bit x86)
- `bin/ACR_PS3Controls.asi` (32-bit x86)
- `bin/AC3R_PS3Controls.asi` (64-bit x64)

### Method 2: CMake
```cmd
mkdir build && cd build

# To build 32-bit plugins (ACB, ACR):
cmake .. -A Win32
cmake --build . --config Release

# To build 64-bit plugin (AC3R):
cmake .. -A x64
cmake --build . --config Release
```

---

## Repository Structure

```
AC-PS3-Controls/
├── .gitignore                      # Ignores build artifacts (*.obj, *.asi, *.lib)
├── CMakeLists.txt                  # Cross-IDE CMake configuration (x86 & x64)
├── build.bat                       # 1-click MSVC compilation script
├── include/
│   └── IPlugin.h                   # Vendored AC-Definitive plugin API interface
├── src/
│   ├── Common/
│   │   └── XInputHook.hpp          # Cross-architecture XInput trampoline hook & remapping engine
│   ├── ACB_PS3Controls_Plugin.cpp  # AC Brotherhood plugin entry point (x86)
│   ├── ACR_PS3Controls_Plugin.cpp  # AC Revelations plugin entry point (x86)
│   └── AC3R_PS3Controls_Plugin.cpp # AC3 Remastered plugin entry point (x64)
├── LICENSE
└── README.md
```

---

## Credits & Disclosures

* **Framework:** Built for [HenryPDT/AC-Definitive](https://github.com/HenryPDT/AC-Definitive) and [ThirteenAG/Ultimate-ASI-Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader).
* **Development:** Written and compiled in C++ with assistance from the **Antigravity AI** pair-programming assistant.
* **License:** [MIT License](LICENSE).
