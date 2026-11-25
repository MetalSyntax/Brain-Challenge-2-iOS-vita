<h1 align="center">
  <img src="extras/livearea/pic0.png" alt="Brain Challenge 2 PS Vita Banner" width="700"><br>
  Brain Challenge 2 · PS Vita Port
</h1>

<p align="center">
  <b>Native port of Brain Challenge 2: Think Again! (<!-- TODO: original developer -->) for PlayStation Vita and PlayStation TV.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=flat-square&logo=playstation" alt="Platform" />
  <img src="https://img.shields.io/badge/Origin-iOS-000000.svg?style=flat-square&logo=apple" alt="Origin" />
  <img src="https://img.shields.io/badge/Title%20ID-PSVBRC002-ff69b4.svg?style=flat-square" alt="Title ID" />
  <img src="https://img.shields.io/badge/Engine-Irrlicht--derived%20C%2B%2B-brightgreen.svg?style=flat-square" alt="Engine" />
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%20%2F%202.0%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Untested%20on%20console-lightgrey.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-features">Features</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

**Brain Challenge 2: Think Again!** is a brain-training game. This port targets the iOS package
`Brain Challenge 2 Think Again!_v.1.0.7.ipa` (version 1.0.7, MinimumOSVersion 2.2.1). The executable is `BrainChallenge2`,
an armv6 Mach-O built mostly in Thumb-1 code. The game uses a 3D engine derived from Irrlicht, with Lua scripting through
`lua_tinker` (`data/scripts`).

The port does **not** use soloader or FalsoJNI. The decrypted Mach-O executable is loaded by the port's own Mach-O loader
at `vmaddr + 0x98000000`. The Objective-C, UIKit, Foundation and OpenGL ES calls it makes are served by the iOS runtime
shared with the other iOS ports, and rendering goes through [vitaGL](https://github.com/Rinnegatamante/vitaGL).

### 🧩 Runtime components

| Component | File(s) | Role |
| :--- | :--- | :--- |
| Mach-O loader | `source/macho.c`, `tools/ios_prep.py` | Maps segments, applies `rebase.bin` and `binds.bin`, resolves imports. |
| Assembly glue | `source/asm.S` | `call_guest*` and `objc_msgSend*` trampolines. |
| ObjC / Foundation / UIKit | `source/objc.c`, `source/foundation.c`, `source/uikit.c` | Runtime and framework shims. Boot path: `MainWindow.nib` to `BrainChallenge2AppDelegate`, 320x480 window with `EAGLView`. |
| Graphics | `source/gles.c` | GLES1 / GLES2 pipeline on vitaGL. |
| Audio | `source/openal.c`, `source/audio.c`, `source/coreaudio.c` | OpenAL for effects; AudioFile / AudioQueue over `.ogg` for music. |
| Options menu | `source/options.c` | SELECT + START menu (rotation, screen filter, and related settings). |
| Per-game files | `source/port_config.h`, `source/patch.c` | Port configuration and game-specific patches. |

---

## 🎮 Status & Playability

**Status: Untested on console**

The port has been initialized and built offline (`build/brainchallenge2.vpk`), and the data is staged. The first console
run has not been recorded yet.

- [x] **Repository, tools and inventory**: `psvita-toolkit init --ipa` scaffold, decrypted executable (`cryptid 0`),
  `rebase.bin` (63613 words) and `binds.bin` (5271 slots / 573 symbols) generated.
- [x] **Import coverage**: every import resolves to an implementation, an auto-generated empty class, a synthesized
  `NSString` constant, or a logged `unimpl` stub.
- [x] **Build**: `psvita-toolkit build --preset debug` produces `build/brainchallenge2.vpk`.
- [ ] **First console boot**: the log must reach `applicationDidFinishLaunching`.
- [ ] **Graphics**: first frame, correct orientation and textures (PVRTC / CgBI PNG).
- [ ] **Input**: touch, `controls.txt` calibration and accelerometer axis.
- [ ] **Audio and video**: SFX and music audible and looping; intro videos skipped or played without hanging.
- [ ] **Saves, language and stability**: saves persist across restarts, language picked from the Vita, 30-minute session.

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | 🧪 | Runtime and build ready. No console boot recorded yet. |
| Graphics / renderer | 🧪 | GLES1 / GLES2 on vitaGL. Orientation to be confirmed on console. |
| Audio & music | 🧪 | OpenAL for SFX; AudioFile / AudioQueue for music. |
| Video / cutscenes | ➖ | The binary does not import `MPMoviePlayerController`, so the port notes list no videos. |
| Physical buttons | 🧪 | Mapped through `controls.txt`. Not verified on hardware. |
| Analog sticks / camera | 🧪 | Accelerometer drives the left stick. Axis and sign to be checked on console. |
| Touch screen | 🧪 | Touch events mapped to `touchesBegan/Moved/Ended`. |
| Button remapping / port menu | 🧪 | SELECT + START options menu and `controls.txt`. Not verified on hardware. |
| Save data | 🧪 | Saves go to `ux0:data/brainchallenge2/Documents`. Persistence to be confirmed. |
| Native trophies | ❌ | Not implemented. |
| Languages | 🧪 | Vita language selection planned; not verified. |
| Performance | 🧪 | Not measured yet. |
| Online / IAP / ads | ❌ | Gameloft Live and in-game store menus need network/UIKit support; avoid those entries. |
| PS TV | 🧪 | Not tested yet. |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable · ❔ Not documented yet`

---

## 🎯 Controls

| Vita input | Action |
| :--- | :--- |
| Touch screen | Game interface (`touchesBegan`, `touchesMoved`, `touchesEnded`) |
| Left Analog / device tilt | Accelerometer input mapped to the left stick (`UIAccelerometer`) |
| Buttons | Set in `ux0:data/brainchallenge2/controls.txt` (edit over FTP) |
| SELECT + START | Options menu: rotation, screen filter |

---

## 📋 Prerequisites

1. A PS Vita or PS TV on Custom Firmware (**HENkaku** or **Enso**).
2. [**kubridge**](https://github.com/TheOfficialFloW/kubridge/releases) installed as a kernel plugin (`ur0:tai/config.txt` under `*KERNEL`).
3. `libshacccg.suprx` in `ur0:data/` (extract it with [**ShaRKBR33D**](https://github.com/Rinnegatamante/ShaRKBR33D/releases/latest)).
4. A legally obtained copy of **Brain Challenge 2: Think Again! 1.0.7** for iOS (`.ipa`), decrypted to `cryptid 0`.
   You provide this file yourself; it is not included in the repository.

---

## 📦 Installation

1. Install `build/brainchallenge2.vpk` on your console with **VitaShell**.
2. Stage the game data from your own IPA with `tools/stage_data.sh`, then upload it with `python3 -I tools/deploy_data.py`
   (this copies `ux0_data/brainchallenge2/` to `ux0:data/brainchallenge2/`).
3. Launch the game from the LiveArea.

### Final file structure in `ux0:data/brainchallenge2/`

```text
ux0:data/brainchallenge2/
├── game_app/        <- Decrypted app bundle from your own IPA (BrainChallenge2 + resources)
├── rebase.bin       <- Rebase table generated by tools/ios_prep.py
├── binds.bin        <- Import bind table generated by tools/ios_prep.py
├── controls.txt     <- Button bindings (editable by hand)
├── Documents/       <- Save data (created at runtime)
└── logs/            <- Runtime logs (brainchallenge2_NNN.log)
```

---

## 🐛 Known Issues

- **Not yet run on console**: boot, graphics, input, audio and saves are unverified.
- **Thumb-1 code base**: this is the largest of the batch (1.19 M instructions). Literal-pool classification was validated
  mainly on ARM binaries, so check the first crashes against `ux0_data/brainchallenge2/report.txt`.
- **Network-dependent menus**: Gameloft Live (`GLLiveViewController`) and the in-game store (IGP) need network and UIKit
  support. Avoid those menu entries.
- **Orientation**: the drawable rotation is set to `1`, because `Info.plist` has no orientation key. Verify on console.
- **Crash triage**: run `python3 -I tools/deploy_data.py --logs` to fetch the newest `logs/brainchallenge2_NNN.log` and the
  `.psp2dmp` dump. A PC at or above `0x98000000` maps to `PC - 0x98000000` in the Mach-O (`otool -tV`). A data abort at an
  address below `0x02000000` means a pointer was not rebased; look for it in `report.txt` (marked `DUDA`).

---

## 🔨 Building from Source

### Prerequisites

- [VitaSDK](https://vitasdk.org) (`$VITASDK`) with `kubridge`, `vitashark` and `pthread`.
- CMake 3.14+ and Make.
- Your own decrypted IPA, staged locally. It is never committed.

### Build steps

```bash
# Configure and compile the VPK (vitaGL is built automatically as an external project):
cmake -S . -B build
cmake --build build
```

This produces `build/brainchallenge2.vpk`. Development builds use `psvita-toolkit build --preset debug`.

---

## 📁 Project Structure

- `source/`: Mach-O loader, ObjC / UIKit / Foundation shims, graphics, audio, options menu and per-game patches.
- `tools/`: `ios_prep.py`, `stage_data.sh`, `deploy_data.py`, `sync_runtime.sh`.
- `vendor/vitaGL/`: vitaGL built with `SOFTFP_ABI=1`.
- `extras/`: LiveArea assets.
- `ux0_data/brainchallenge2/`: staged game data (not committed).
- `decompiled/`, `docs/`: analysis dumps.
- `PORTING_PLAN.md`: port plan and phase status.
- `port_progress.md`: progress log.

---

## 📜 Disclaimer

**Brain Challenge 2: Think Again!** is a trademark of its owner. The work presented in this repository is unofficial and is not
produced, endorsed, or sanctioned by the trademark owner or any affiliated entities.

This software does NOT contain original game code, binaries, copyrighted graphics, or game assets. The authors do not
promote or condone piracy in any way. To play, you must provide your own legally obtained, decrypted copy of the iOS app package.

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

- **<!-- TODO: original developer of Brain Challenge 2 -->**: original game.
- **MetalSyntax**: this port.
- **TheFloW**: for `kubridge` and foundational techniques for loading executables on PS Vita.
- **Rinnegatamante**: for [`vitaGL`](https://github.com/Rinnegatamante/vitaGL) and [`vitaShaRK`](https://github.com/Rinnegatamante/vitaShaRK).
- **Bythos**: for the [`kubridge`](https://github.com/bythos14/kubridge) plugin.
- Special thanks to the PS Vita homebrew and porting community.

---

## 📄 License

This repository does not include a LICENSE file. <!-- TODO: add the license for the loader code and state it here. -->
vitaGL (`vendor/vitaGL`) is licensed under LGPL-3.0. The game, its assets and its binaries are not distributed with this project.
