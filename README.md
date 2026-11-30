<h1 align="center">
  <img src="extras/livearea/pic0.png" alt="Brain Challenge 2 PS Vita Banner" width="700"><br>
  Brain Challenge 2 · PS Vita Port
</h1>

<p align="center">
  <b>Native port of Brain Challenge 2: Think Again! (Gameloft) for PlayStation Vita and PlayStation TV.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=flat-square&logo=playstation" alt="Platform" />
  <img src="https://img.shields.io/badge/Origin-iOS-000000.svg?style=flat-square&logo=apple" alt="Origin" />
  <img src="https://img.shields.io/badge/Title%20ID-PSVBRC002-ff69b4.svg?style=flat-square" alt="Title ID" />
  <img src="https://img.shields.io/badge/Engine-Irrlicht%201.4.2%20%2B%20Lua-brightgreen.svg?style=flat-square" alt="Engine" />
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Playable%20%28beta%20v0.1%29-yellow.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-status--playability">Status &amp; Playability</a> •
  <a href="#-features">Features</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

An unofficial, native **iOS-to-PS Vita wrapper port** of *Brain Challenge 2: Think Again!* (iOS v1.0.7, originally developed by **Gameloft**). There is no Android `.so` and no JNI here: this port ships its own **Mach-O loader** and **Objective-C runtime** that map the decrypted armv6/Thumb-1 iOS executable (`BrainChallenge2`, from the 1.0.7 IPA) into PS Vita RAM and replace the Apple frameworks it uses (Foundation, UIKit, OpenGL ES, OpenAL, CoreAudio/AudioToolbox) with native implementations on top of **vitaGL**, **OpenAL** and the Vita system libraries. The game runs on Gameloft's **Irrlicht 1.4.2**-derived 3D engine with Lua scripting (`lua_tinker`).

### 🧩 Runtime components

| Component | File(s) | Role |
| :--- | :--- | :--- |
| Mach-O loader | `source/macho.c`, `tools/ios_prep.py` | Maps segments (`0x98001000`), applies `rebase.bin` and `binds.bin`, resolves imports. |
| Assembly glue | `source/asm.S` | `call_guest*` and `objc_msgSend*` trampolines. |
| ObjC / Foundation / UIKit | `source/objc.c`, `source/foundation.c`, `source/uikit.c` | Runtime and framework shims. Boot path: `MainWindow.nib` → `BrainChallenge2AppDelegate`, 320×480 window with `EAGLView`. |
| Graphics | `source/gles.c` | OpenGL ES 1.1 pipeline on vitaGL (`SOFTFP_ABI=1`). |
| Audio | `source/openal.c`, `source/audio.c`, `source/coreaudio.c` | OpenAL for `.wav` SFX and voice prompts; AudioFile/AudioQueue for music (BGM currently unimplemented). |
| Options menu | `source/options.c` | Select + Start overlay (screen size, filter, MSAA, rotation, FPS, iPhone profile). |
| Per-game config & patches | `source/port_config.h`, `source/patch.c` | Port configuration (`PORT_SLUG`, `PORT_ROTATION`, `PORT_ACCEL_FROM_STICK`) and frame-rate interval patches. |

---

## 🎨 LiveArea

<table>
  <tr>
    <th align="center">Icon (<code>icon0.png</code>)</th>
    <th align="center">Startup (<code>startup.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/icon0.png" alt="Brain Challenge 2 LiveArea Icon" width="128"></td>
    <td align="center"><img src="extras/livearea/startup.png" alt="Brain Challenge 2 LiveArea Startup" width="280"></td>
  </tr>
  <tr>
    <th align="center">Background (<code>bg0.png</code>)</th>
    <th align="center">Banner (<code>pic0.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/bg0.png" alt="Brain Challenge 2 LiveArea Background" width="420"></td>
    <td align="center"><img src="extras/livearea/pic0.png" alt="Brain Challenge 2 LiveArea Banner" width="420"></td>
  </tr>
</table>

---

## 🎮 Status & Playability

**Status: Playable (beta v0.1)** — on physical PS Vita hardware, the game boots through `MainWindow.nib`, renders 2D menus and 3D Irrlicht scenes, handles profile creation and selection (including the PS Vita on-screen keyboard), and starts and plays multiple minigames via touch input. Background music (BGM) via `AudioQueue` is still unimplemented and `controls.txt` still carries template placeholder labels (see [Known Issues](#-known-issues)).

- [x] **Mach-O loader & ObjC runtime**: maps `BrainChallenge2` at `0x98001000` (`0x00001000`–`0x004B2000`, entry `0x00010E78`) with `63,967` rebase words, `5,271` import slots (`2` unimplemented imports), `82` CFStrings, `19` game ObjC classes (`109` total), and `343` initializers. *Verified on console.*
- [x] **Graphics**: OpenGL ES 1.1 → **vitaGL** (`SOFTFP_ABI=1`). Draws a `320×480` framebuffer rotated to landscape on the `960×544` Vita screen; `9,384` frames and `559,448` draw calls rendered in a single console session across menus, 3D coach/background scenes, and minigames. *Verified on console.*
- [x] **Menus, profiles & minigames**: profile creation/selection (with `SceIme` OSK input) and multiple minigames (`pushover`, `mathlogic`, `stressbus`, `animalcounter`, `triangles`, `numberhunter`) start and run. *Verified on console.*
- [x] **Touch screen**: front touchscreen input (`touchesBegan` / `Moved` / `Ended`) drives all menus and minigames. *Verified on console.*
- [x] **Sound effects & voice**: OpenAL decodes and plays `.wav` SFX and female countdown/feedback voice clips (`22050 Hz` mono). *Verified on console.*
- [x] **Saves**: progress is written to `ux0:data/brainchallenge2/Documents/save.bc`. *Verified on console.*
- [x] **Performance**: runs at roughly `20–28.5 FPS` during gameplay in debug console logs (`25–27 FPS` typical inside minigames). *Verified on console.*
- [ ] **Background music (BGM)**: `.m4a` tracks are converted to `.ogg` and opened by `AudioFile` (`44100 Hz` stereo), but `_AudioQueueStart` and `_AudioQueueStop` are unimplemented in the console-tested build, so music does not play.
- [ ] **Physical button bindings & accelerometer**: `UIAccelerometer` is wired to the left stick and `controls.txt` maps 6 buttons, but `controls.txt` still contains template placeholder labels and physical controls have not been calibrated or verified on console.

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | ✅ | Title screen, menus, profile creation/selection, and multiple minigames verified on hardware |
| Graphics / renderer | ✅ | vitaGL (GLES 1.1) with Irrlicht 1.4.2; `320×480` rotated to landscape on `960×544` |
| Sound effects & voice | ✅ | `.wav` SFX and voice clips via OpenAL verified on hardware |
| Background music | ❌ | `AudioFile` opens `.ogg` tracks, but `_AudioQueueStart` / `_AudioQueueStop` are unimplemented in v0.1 |
| Video / cutscenes | ➖ | Executable does not import `MPMoviePlayerController` |
| Touch screen | ✅ | Front touchscreen drives menus and minigames |
| Physical buttons | ❌ | `controls.txt` still has placeholder racing-template bindings (`Gas`, `Brake`, `Nitro`, `Pause`) |
| Analog sticks / accelerometer | 🧪 | `UIAccelerometer` mapped to the left analog stick (`PORT_ACCEL_FROM_STICK=1`); not verified on console |
| Port options menu | 🧪 | Select + Start opens video/options panel (`source/options.c`); not verified in the console log |
| Save data | ✅ | Saves to `ux0:data/brainchallenge2/Documents/save.bc` verified on console |
| Native trophies | ➖ | Not implemented |
| Languages | ✅ | System language detection (`es` observed in log) and multi-language assets load on console |
| Performance | ✅ | ~20–28.5 FPS (`25–27 FPS` typical in minigames) measured on hardware |
| Online / IAP / iPod picker | ❌ | Gameloft Live (`GLLiveViewController`), IGP (`IGPInfoSender`), and `MPMediaQuery` iPod music picker are unsupported |
| PS TV | 🧪 | Listed in the platform badge; no separate PS TV test recorded |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable`

---

## 🎯 Controls

Brain Challenge 2 is played primarily with the **front touchscreen** on PS Vita. Physical button bindings in `ux0:data/brainchallenge2/controls.txt` still ship with placeholder entries from the shared template and are not calibrated for this game yet.

| Input | Action | Status |
| :---: | :--- | :---: |
| **Front Touchscreen** | Menus, profile entry, and minigame gameplay | ✅ Working |
| **Left Analog Stick** | `UIAccelerometer` tilt emulation (`PORT_ACCEL_FROM_STICK=1`) | 🧪 Not confirmed |
| **Physical Buttons (`controls.txt`)** | Template placeholders (`Gas`, `Brake`, `Nitro`, `Pause`) | ❌ Needs remapping |
| **Select + Start** | Port options menu (see below) | 🧪 Not confirmed |

> [!TIP]
> You can edit `ux0:data/brainchallenge2/controls.txt` over FTP (480×320 logical landscape coordinates) without recompiling if you want to bind physical buttons to specific screen regions.

### Options menu (Select + Start)

Hold **Select + Start** in game to open the options overlay at the bottom of the screen. **Up/Down** selects a row, **Left/Right** or **Cross** changes the value, and **Circle** or **Start** saves to `ux0:data/brainchallenge2/options.txt` and closes.

| Row | Values | Notes |
| :--- | :--- | :--- |
| **Screen size** | ORIGINAL ASPECT · FULL SCREEN | Default: original aspect (side bars). Full screen stretches to `960×544`. |
| **Screen filter** | BILINEAR (SMOOTH) · SHARP BILINEAR | Default: sharp bilinear (`320×480 x2`). |
| **Anti-aliasing (MSAA)** | OFF · 2X · 4X | Default: `OFF`. Applies after restarting the game. |
| **Rotation** | NONE · LANDSCAPE RIGHT · LANDSCAPE LEFT | Configured default: `LANDSCAPE LEFT` (`PORT_ROTATION=2`; console log 003 used `1`). |
| **Frame rate** | ORIGINAL (20 FPS) · 30 FPS · 60 FPS | Adjusts the `drawView` timer interval. |
| **iPhone profile** | IPHONE 2G · IPHONE 3G · IPOD TOUCH 2G · IPHONE 3GS · IPOD TOUCH 3G | Default: `iPhone2,1` (iPhone 3GS). Applies after restart. |

---

## 📋 Prerequisites

1. **CFW & Plugins**: PS Vita or PS TV on Custom Firmware (**Enso 3.60 / 3.65** recommended) with [`kubridge`](https://github.com/bythos14/kubridge) under `*KERNEL` in `ur0:tai/config.txt`:
   ```ini
   *KERNEL
   ur0:tai/kubridge.skprx
   ```
2. **Shader Compiler**: `libshacccg.suprx` must be in `ur0:data/` (extract it with [**ShaRKBR33D**](https://github.com/Rinnegatamante/ShaRKBR33D/releases/latest)).
3. **Game Files**: a legally obtained, decrypted **Brain Challenge 2: Think Again! v1.0.7** iOS `.ipa` (`Brain Challenge 2 Think Again!_v.1.0.7.ipa`, FairPlay `cryptid 0`). Open it as a ZIP, extract `Payload/BrainChallenge2.app/`, and run `tools/stage_data.sh` on a PC (see [Building from Source](#-building-from-source)) to generate `rebase.bin`, `binds.bin`, `nib.txt`, and `.ogg` music files.

---

## 📦 Installation

1. **Copy to the Vita** (`ux0:data/brainchallenge2/`):
   ```text
   ux0:data/brainchallenge2/
     game_app/      the contents of Payload/BrainChallenge2.app/ (BrainChallenge2 executable and data)
     rebase.bin     rebase table generated from the executable (63,967 words)
     binds.bin      import table generated from the executable (5,271 slots)
     nib.txt        precompiled MainWindow.nib (generated by stage_data.sh)
     nibs/          precompiled view-controller nibs (generated by stage_data.sh)
     controls.txt   button -> touch mapping (template defaults; editable without recompiling)
     options.txt    created automatically by the options menu
     Documents/     created automatically — your save games (save.bc)
     logs/          created automatically — brainchallenge2_NNN.log, one per run
   ```
2. **Install VPK**: install `brainchallenge2.vpk` (Title ID `PSVBRC002`) with **VitaShell**.

### ⚙️ Options

Settings are saved to `ux0:data/brainchallenge2/options.txt` by the Select + Start menu. The file can also be edited manually over FTP (`filter=bilinear|sharp`, `msaa=0|2|4`, `rotation=0|1|2`, `stretch=0|1`, `fps=original|30|60`, `device=iPhone2,1`).

---

## 🐛 Known Issues

- **Background music (BGM) does not play**: music tracks are converted to `.ogg` and opened via `AudioFile`, but `_AudioQueueStart` and `_AudioQueueStop` are unimplemented in v0.1 (`E unimpl: _AudioQueueStart` / `_AudioQueueStop` in `logs/brainchallenge2_003.log`). SFX and voice clips via OpenAL work normally.
- **Template `controls.txt` labels**: `ux0_data/brainchallenge2/controls.txt` still contains placeholder racing labels (`Gas (right pedal)`, `Brake (left pedal)`, `Nitro`, `Pause`). Use the front touchscreen to play.
- **Orientation**: `Info.plist` specifies no orientation; console run `brainchallenge2_003.log` ran with `rotation=1` (upside down on Vita). `PORT_ROTATION` in `source/port_config.h` has been updated to `2` (landscape left) and can also be switched at runtime via Select + Start.
- **Unimplemented iOS stubs**: the iPod custom music picker (`MPMediaQuery` / `MPMediaItemCollection` / `MPMediaPropertyPredicate`), `UILabel` styling methods, and `NSDateFormatter` return empty stubs; avoid Gameloft Live (`GLLiveViewController`) and the in-game catalog (`IGPInfoSender`), which attempt unsupported network calls.
- **Logs & crash dumps**: runtime logs are written to `ux0:data/brainchallenge2/logs/brainchallenge2_NNN.log`. System crash dumps (`.psp2dmp`) are written by the PS Vita to `ux0:data/` (not inside the game folder).

---

## 🔨 Building from Source

### Prerequisites

- [VitaSDK](https://vitasdk.org/) (`$VITASDK`, softfp) with `vitashark`, `openal`, `vorbis`/`ogg`, `freetype`, `libpng`, `zlib`, `bzip2`, `mathneon`, and `kubridge`. `vitaGL` is vendored in `vendor/vitaGL/` and built automatically with `SOFTFP_ABI=1`.
- CMake 3.14+, Make, Python 3 (for `tools/`), and `ffmpeg` (for converting `.m4a`/`.mp3`/`.caf` audio to `.ogg`).
- Your own decrypted `Payload/BrainChallenge2.app` folder, linked as `game_app` in the repository root (never committed).

### Compilation Commands

```bash
git clone https://github.com/MetalSyntax/Brain-Challenge-2-iOS-vita.git
cd Brain-Challenge-2-iOS-vita
ln -s /path/to/Payload/BrainChallenge2.app game_app

# Stage console data into ux0_data/brainchallenge2/
# (copies the bundle, generates rebase.bin / binds.bin / nib.txt, converts music to .ogg)
tools/stage_data.sh

# Build eboot.bin / brainchallenge2.vpk
export VITASDK=$HOME/vitasdk
cmake -S . -B build
cmake --build build
```

This produces `build/brainchallenge2.vpk`.

### Deploy & Debug (over VitaShell FTP)

```bash
python3 -I tools/deploy_data.py          # upload ux0_data/brainchallenge2/ to ux0:data/brainchallenge2/
python3 -I tools/deploy_data.py --logs   # fetch logs and .psp2dmp crash dumps into ./logs/
```

A crash PC at or above `0x98000000` minus `0x98000000` is the Mach-O offset in `BrainChallenge2` (`otool -tV` or `python3 -I tools/annotate.py`). A data abort below `0x02000000` indicates a missing rebase (check `ux0_data/brainchallenge2/report.txt`). Architecture and progress notes: [`PORTING_PLAN.md`](PORTING_PLAN.md) and [`port_progress.md`](port_progress.md).

---

## 📁 Project Structure

- `source/`: Mach-O loader, Objective-C / UIKit / Foundation shims, vitaGL renderer, OpenAL / AudioFile layer, options menu, input, and per-game configuration (`port_config.h`, `patch.c`).
- `tools/`: `stage_data.sh`, `ios_prep.py` (rebase and binds tables), `nib_prep.py`, `deploy_data.py` (FTP upload / log fetch), `annotate.py`, `sync_runtime.sh`.
- `vendor/vitaGL/`: vendored vitaGL built with `SOFTFP_ABI=1`.
- `extras/livearea/`: LiveArea assets (`icon0.png`, `pic0.png`, `bg0.png`, `startup.png`, `template.xml`).
- `PORTING_PLAN.md`: Port architecture and phase checklist.
- `port_progress.md`: Progress log.

---

## 📜 Disclaimer

**Brain Challenge 2: Think Again!** is a registered trademark of **Gameloft**. The work presented in this repository is unofficial and is not produced, endorsed, or sanctioned by Gameloft or any affiliated entities.

This software does NOT contain original game code, binaries, copyrighted graphics, or game assets. The authors do not promote or condone piracy in any way. To play, you must provide your own legally obtained, **decrypted** copy of the iOS `.ipa`.

---

## ☕ Support My Work

This project is **free** and will stay free. If you enjoy it, a tip from **$1** helps me keep porting games to the PS Vita:

<p align="center">
  <a href="https://ko-fi.com/metalsyntax"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi"></a>
</p>

- **Ko-fi:** [ko-fi.com/metalsyntax](https://ko-fi.com/metalsyntax)
- **PayPal:** [paypal.me/MetalSyntax](https://paypal.me/MetalSyntax)
- **Bitcoin (BTC):** `133HdCsaWxdjTfmwpgGVykByhNBV338uRc`

**Ko-fi supporters get:**
- **Early access** to new ports before their public release (test builds of upcoming projects).
- **Data preparation scripts and step-by-step guides** to set up your own game files for each new port.
- A say in which games I port next.

> Game files are never distributed. You always need your own legally obtained copy of the game.

---

## 👥 Credits

- **Brain Challenge 2: Think Again!** is intellectual property of **Gameloft**.
- **MetalSyntax**: PS Vita port.
- **vitaGL** graphics library by [Rinnegatamante](https://github.com/Rinnegatamante/vitaGL).
- **kubridge** plugin by [Bythos](https://github.com/bythos14/kubridge) (originally by TheFloW).
- **OpenAL**, **libvorbis**, **libogg**, **FreeType**, **libpng**, and **zlib** projects.
- The **iOS Mach-O loader** and shared iOS runtime build on [`ios-loader-boilerplate`](https://github.com/MetalSyntax/ios-loader-boilerplate) and sibling iOS ports ([`PES-2011-iOS-vita`](https://github.com/MetalSyntax/PES-2011-iOS-vita), [`HAWX-vita`](https://github.com/MetalSyntax/HAWX-vita), [`Ferrari-GT-Evolution-vita`](https://github.com/MetalSyntax/Ferrari-GT-Evolution-vita)).
- Special thanks to the PS Vita homebrew and porting community.

---

## 📄 License

No `LICENSE` file is currently present in the root of this repository for the loader code. `vitaGL` (`vendor/vitaGL`) is licensed under **LGPL-3.0**. The game, its assets, and its original executable are not distributed with this project.
