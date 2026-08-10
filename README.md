# ACB PS3 Control Scheme Plugin

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x86-brightgreen.svg)]()
[![Game](https://img.shields.io/badge/Game-Assassin's%20Creed%20Brotherhood-red.svg)]()
[![Framework](https://img.shields.io/badge/Framework-AC--Definitive-orange.svg)](https://github.com/HenryPDT/AC-Definitive)

Native **AC Definitive Framework** ASI plugin that restores the classic **PlayStation 3 control scheme** for *Assassin's Creed Brotherhood* on PC.

> [!NOTE]
> **Tested & Verified:** Built and tested using the **[AC-Definitive Framework](https://github.com/HenryPDT/AC-Definitive)** (`PluginLoader.asi`), but may also work using standard standalone **[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)** (`dinput8.dll`).

---

## 🎮 What It Does

In *Assassin's Creed Brotherhood* on PC, controller remapping in the options menu is locked. The default Xbox 360 controller layout maps **High Profile / Parkour** to **Right Trigger (RT/R2)** and **Target Lock** to **Left Trigger (LT/L2)**.

This plugin hooks `XInputGetState` and `XInputGetStateEx` at the DirectX layer to dynamically translate physical buttons to virtual states:

| Physical Button Pressed | In-Game Action Triggered | Original PC Binding |
| --- | --- | --- |
| **Right Bumper (RB / R1)** | **Sprint / Parkour / High Profile** | Right Trigger (RT) |
| **Right Trigger (RT / R2)** | **Secondary Weapon / Offhand** | Right Bumper (RB) |
| **Left Bumper (LB / L1)** | **Target Lock / Precision** | Left Trigger (LT) |
| **Left Trigger (LT / L2)** | **Camera Reset / Map** | Left Bumper (LB) |

---

## ⚡ Prerequisites & Loader Options

1. **[AC-Definitive Framework](https://github.com/HenryPDT/AC-Definitive)** (by HenryPDT) - **(Recommended & Tested)**
   * The core mod framework and plugin loader (`PluginLoader.asi`) for *Assassin's Creed* PC games.
2. **[Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader)** (by ThirteenAG)
   * Standalone `dinput8.dll` ASI loader (may also be used to load `.asi` plugins directly).

---

## 🚀 Installation

1. Install **[AC-Definitive](https://github.com/HenryPDT/AC-Definitive)** or Ultimate ASI Loader into your game directory.
2. Download **`ACB_PS3Controls_v1.0.0.zip`** from [Releases](../../releases).
3. Extract into your *Assassin's Creed Brotherhood* root directory (where `ACBSP.exe` resides).
4. Verify the file path:
   ```
   Assassins Creed Brotherhood/
   └── scripts/
       └── plugins/
           └── ACB_PS3Controls.asi
   ```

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
cl /LD /O2 /Fe:ACB_PS3Controls.asi ACB_PS3Controls_Plugin.cpp /link /DLL user32.lib
```

---

## 🤝 Credits & Disclosures

* **Framework:** Built for [HenryPDT/AC-Definitive](https://github.com/HenryPDT/AC-Definitive).
* **Development:** Written and compiled in C++ with assistance from the **Antigravity AI** pair-programming assistant.
* **License:** [MIT License](LICENSE).
