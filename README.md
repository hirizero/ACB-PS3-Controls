# AC-PS3-Controls: PlayStation 3 Control Scheme Plugins

[![Build and Release](https://github.com/hirizero/AC-PS3-Controls/actions/workflows/build.yml/badge.svg)](https://github.com/hirizero/AC-PS3-Controls/actions/workflows/build.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x86-brightgreen.svg)]()
[![Game](https://img.shields.io/badge/Games-AC%20Brotherhood%20%26%20Revelations-red.svg)]()
[![Framework](https://img.shields.io/badge/Framework-AC--Definitive-orange.svg)](https://github.com/HenryPDT/AC-Definitive)

Native **AC Definitive Framework** ASI plugins that restore the classic **PlayStation 3 control scheme** for *Assassin's Creed Brotherhood* and *Assassin's Creed Revelations* on PC.

> [!NOTE]
> **Tested & Verified:** Built and tested using the **[AC-Definitive Framework](https://github.com/HenryPDT/AC-Definitive)** (`PluginLoader.asi`), but also compatible with standard **[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)** (`dinput8.dll`). Works with both Steam and Ubisoft Connect releases.

---

## Supported Games

| Game | Plugin File | Primary Feature Restored |
| --- | --- | --- |
| **Assassin's Creed Brotherhood** | `ACB_PS3Controls.asi` | R1 Sprint & High Profile / L1 Target Lock |
| **Assassin's Creed Revelations** | `ACR_PS3Controls.asi` | R1 Hookblade Sprint / L1 Target Lock |

---

## Changed Button Mappings

These plugins hook `XInputGetState` and `XInputGetStateEx` at the DirectX layer to swap the physical shoulder buttons back to the PS3 layout. Only the following 4 shoulder buttons are modified:

| Physical Controller Button | Action Triggered In-Game | Original PC Default Binding |
| --- | --- | --- |
| **Right Bumper (R1 / RB)** | **Sprint / Parkour / High Profile** | Right Trigger (R2 / RT) |
| **Right Trigger (R2 / RT)** | **Secondary Weapon / Bomb Throw** | Right Bumper (R1 / RB) |
| **Left Bumper (L1 / LB)** | **Target Lock** | Left Trigger (L2 / LT) |
| **Left Trigger (L2 / LT)** | **Camera Reset / Center Camera** | Left Bumper (L1 / LB) |

*(All other controller inputs—such as Face Buttons, D-Pad, Thumbsticks, and L3/R3 Click—remain 100% unchanged).*

---

## Prerequisites & Loader Options

1. **[AC-Definitive Framework](https://github.com/HenryPDT/AC-Definitive)** (by HenryPDT) - **(Recommended & Tested)**
   * Core mod framework and plugin loader (`PluginLoader.asi`) for *Assassin's Creed* PC games.
2. **[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)** (by ThirteenAG)
   * Standalone `dinput8.dll` ASI loader.

---

## Installation

1. Install **[AC-Definitive](https://github.com/HenryPDT/AC-Definitive)** or Ultimate ASI Loader into your game directory.
2. Download the latest release from [Releases](../../releases).
3. Copy the appropriate plugin into your game's `scripts/plugins/` directory:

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

4. Launch the game. The PS3 control scheme will automatically be active.

---

## Compiling from Source

The repository is completely self-contained and requires no external SDK dependencies.

### Prerequisites:
* **Visual Studio 2022** (with C++ Desktop Development workload) or **MSVC Build Tools v17.x** (32-bit x86).
* Optional: **CMake 3.15+**.

### Method 1: 1-Click Build Script (Recommended)
Simply clone the repository and run `build.bat`:
```cmd
git clone https://github.com/hirizero/AC-PS3-Controls.git
cd AC-PS3-Controls
build.bat
```
Output binaries will be placed in the `bin/` folder.

### Method 2: CMake
```cmd
mkdir build && cd build
cmake .. -A Win32
cmake --build . --config Release
```

---

## Repository Structure

```
AC-PS3-Controls/
├── .github/
│   └── workflows/
│       └── build.yml               # Automated CI build and release packaging
├── .gitignore                      # Ignore build artifacts (*.obj, *.asi, *.lib)
├── CMakeLists.txt                  # Cross-IDE CMake configuration (32-bit x86)
├── build.bat                       # 1-click MSVC compilation script
├── include/
│   └── IPlugin.h                   # Vendored AC-Definitive plugin API interface
├── src/
│   ├── Common/
│   │   └── XInputHook.hpp          # Shared XInput trampoline hook & remapping engine
│   ├── ACB_PS3Controls_Plugin.cpp  # AC Brotherhood plugin entry point
│   └── ACR_PS3Controls_Plugin.cpp  # AC Revelations plugin entry point
├── LICENSE
└── README.md
```

---

## Credits & Disclosures

* **Framework:** Built for [HenryPDT/AC-Definitive](https://github.com/HenryPDT/AC-Definitive).
* **Development:** Written and compiled in C++ with assistance from the **Antigravity AI** pair-programming assistant.
* **License:** [MIT License](LICENSE).
