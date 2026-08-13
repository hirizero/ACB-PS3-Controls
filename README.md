# AC-PS3-Controls: PlayStation 3 Control Scheme Plugins

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x86-brightgreen.svg)]()
[![Game](https://img.shields.io/badge/Games-AC%20Brotherhood%20%26%20Revelations-red.svg)]()
[![Framework](https://img.shields.io/badge/Framework-AC--Definitive-orange.svg)](https://github.com/HenryPDT/AC-Definitive)

Native **AC Definitive Framework** ASI plugins that restore the classic **PlayStation 3 control scheme** for *Assassin's Creed Brotherhood* and *Assassin's Creed Revelations* on PC.

> [!NOTE]
> **Tested & Verified:** Built and tested using the **[AC-Definitive Framework](https://github.com/HenryPDT/AC-Definitive)** (`PluginLoader.asi`), but also compatible with standard **[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)** (`dinput8.dll`). Works with both Steam and Ubisoft Connect releases!

---

## 🎯 Supported Games

| Game | Plugin File | Primary Feature Restored |
| --- | --- | --- |
| 🗡️ **Assassin's Creed Brotherhood** | `ACB_PS3Controls.asi` | R1 Sprint & High Profile / L1 Target Lock |
| 🦅 **Assassin's Creed Revelations** | `ACR_PS3Controls.asi` | R1 Hookblade Sprint / L1 Target Lock |

---

## 🎮 What It Does

In the original PC releases of *Assassin's Creed Brotherhood* and *Revelations*, controller remapping in the options menu is locked. The default Xbox 360 controller layout hardcodes **High Profile / Parkour** to **Right Trigger (RT/R2)** and **Target Lock** to **Left Trigger (LT/L2)**.

These plugins hook `XInputGetState` and `XInputGetStateEx` at the DirectX layer to dynamically translate physical buttons to virtual states:

| Physical Button Pressed | In-Game Action Triggered | Original PC Binding |
| --- | --- | --- |
| **Right Bumper (RB / R1)** | **Sprint / Parkour / High Profile** | Right Trigger (RT) |
| **Right Trigger (RT / R2)** | **Secondary Weapon / Offhand / Bomb Throw** | Right Bumper (RB) |
| **Left Bumper (LB / L1)** | **Target Lock / Precision** | Left Trigger (LT) |
| **Left Trigger (LT / L2)** | **Camera Reset / Map / Head Look** | Left Bumper (LB) |

*(Note: Eagle Sense in Revelations remains mapped to L3 Left Stick Click).*

---

## ⚡ Prerequisites & Loader Options

1. **[AC-Definitive Framework](https://github.com/HenryPDT/AC-Definitive)** (by HenryPDT) - **(Recommended & Tested)**
   * Core mod framework and plugin loader (`PluginLoader.asi`) for *Assassin's Creed* PC games.
2. **[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)** (by ThirteenAG)
   * Standalone `dinput8.dll` ASI loader.

---

## 🚀 Installation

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

4. Launch the game! The PS3 control scheme will automatically be active.

---

## 🛠️ Compiling from Source

### Prerequisites:
* **Visual Studio 2022** (with C++ Desktop Development workload) or **MSVC Build Tools v17.x**.
* **32-bit (x86) MSVC Compiler** (`cl.exe`).

### Build Steps:
```cmd
git clone https://github.com/hirizero/ACB-PS3-Controls.git
cd ACB-PS3-Controls/src
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat"

:: Compile Brotherhood plugin:
cl /LD /O2 /Fe:ACB_PS3Controls.asi ACB_PS3Controls_Plugin.cpp /link /DLL user32.lib

:: Compile Revelations plugin:
cl /LD /O2 /Fe:ACR_PS3Controls.asi ACR_PS3Controls_Plugin.cpp /link /DLL user32.lib
```

---

## 🤝 Credits & Disclosures

* **Framework:** Built for [HenryPDT/AC-Definitive](https://github.com/HenryPDT/AC-Definitive).
* **Development:** Written and compiled in C++ with assistance from the **Antigravity AI** pair-programming assistant.
* **License:** [MIT License](LICENSE).
