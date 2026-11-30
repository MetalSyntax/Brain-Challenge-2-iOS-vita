# Brain Challenge 2 (PS Vita) — Beta Release v0.1

First public beta build of the native iOS-to-PS Vita wrapper port of *Brain Challenge 2: Think Again!* (Gameloft, iOS v1.0.7). On physical PS Vita hardware the game boots through `MainWindow.nib`, renders 2D menus and 3D Irrlicht 1.4.2 scenes, supports profile creation and selection (with the PS Vita on-screen keyboard), saves progress, plays `.wav` sound effects and voice clips over OpenAL, and starts and plays multiple minigames via touch input. Background music via `AudioQueue` is still unimplemented and `controls.txt` still contains template placeholder labels.

## 📦 Release Package Contents

- **`brainchallenge2.vpk`** — the loader (Title ID `PSVBRC002`, version `01.00`), including the custom LiveArea. Contains no game code or assets.
- **`rebase.bin`** — relocation table for the v1.0.7 `BrainChallenge2` executable (`63,967` words).
- **`binds.bin`** — import slots for the Apple framework functions used by the executable (`5,271` slots).
- **`nib.txt`** — precompiled `MainWindow.nib` view hierarchy (`BrainChallenge2AppDelegate`, `320×480` `UIWindow` + `EAGLView`).
- **`controls.txt`** — button → touch mapping file (currently ships with template placeholder bindings; touch screen is used to play).

## 🛠️ What are rebase.bin and binds.bin?

The loader maps the armv6/Thumb-1 iOS executable at a fixed slide (`0x98000000`, image mapped at `0x98001000`). `rebase.bin` lists every word holding an absolute address that must be shifted by that slide, and `binds.bin` lists the import slots resolved against the native PS Vita iOS shims. Both files (along with `nib.txt`) are generated from your own decrypted executable by `tools/ios_prep.py` and `tools/nib_prep.py` when running:

```bash
tools/stage_data.sh
```

The attached files match *Brain Challenge 2: Think Again!* **v1.0.7** (`Brain Challenge 2 Think Again!_v.1.0.7.ipa`).

## 🚀 Player Installation Guide

1. **Requirements**: PS Vita on Custom Firmware (**Enso 3.60 / 3.65** recommended), `kubridge.skprx` enabled under `*KERNEL` in `ur0:tai/config.txt`, and `libshacccg.suprx` in `ur0:data/` (extracted with **ShaRKBR33D**).
2. **Game files**: a legally obtained, decrypted *Brain Challenge 2: Think Again!* **v1.0.7** iOS `.ipa` (`cryptid 0`). With Python 3 and `ffmpeg`, clone the repository, extract `Payload/BrainChallenge2.app/`, link it as `game_app` in the repo root, and run:
   ```bash
   tools/stage_data.sh
   ```
   This populates `ux0_data/brainchallenge2/` with `game_app/`, `rebase.bin`, `binds.bin`, `nib.txt`, `nibs/`, `controls.txt`, and converted `.ogg` music files.
3. **Copy** `ux0_data/brainchallenge2/` to `ux0:data/brainchallenge2/` on your PS Vita (or run `python3 -I tools/deploy_data.py` over VitaShell FTP).
4. **Install** `brainchallenge2.vpk` with VitaShell and launch from the LiveArea.
5. **Options**: hold **Select + Start** in game to open the video/options overlay (screen size, filter, MSAA, rotation, FPS cap, iPhone profile), saved to `ux0:data/brainchallenge2/options.txt`.

## 🎮 Controls

| Input | Action | Status |
| :---: | :--- | :---: |
| **Front Touchscreen** | Menus, profile entry, and minigame gameplay | ✅ Working |
| **Left Analog Stick** | `UIAccelerometer` tilt emulation (`PORT_ACCEL_FROM_STICK=1`) | 🧪 Not confirmed |
| **Physical Buttons (`controls.txt`)** | Template placeholders (`Gas`, `Brake`, `Nitro`, `Pause`) | ❌ Needs remapping |
| **Select + Start** | Port options menu | 🧪 Not confirmed |

## 📋 Changelog (v0.1)

- **Mach-O loader & Thumb-1 relocation**: `BrainChallenge2` is predominantly Thumb-1 code (`6,919` Thumb functions) without relocation entries → `tools/ios_prep.py` generates `63,967` rebase words and `5,271` import bind slots; `source/macho.c` maps the binary at `0x98001000` and executes `343` global initializers and `main()` at `0x0011F179`.
- **UIKit & Irrlicht 1.4.2 rendering**: `MainWindow.nib` precompiled to `nib.txt` instantiates `BrainChallenge2AppDelegate` and a `320×480` `EAGLView`, backed by `vitaGL` (`GLES 1.1`, `SOFTFP_ABI=1`) rotating the framebuffer to landscape on `960×544`.
- **Sound effects & voice prompts**: OpenAL (`source/openal.c`) + `AudioFile` (`source/audio.c`) decode and play `.wav` SFX and female countdown/feedback voice lines on hardware.
- **Saves & on-screen keyboard**: `Documents/` path mapping persists game saves to `ux0:data/brainchallenge2/Documents/save.bc`, and `SceIme` OSK input handles profile name entry.
- **Gameplay verified**: menus, profile selection/creation, and multiple minigames (`pushover`, `mathlogic`, `stressbus`, `animalcounter`, `triangles`, `numberhunter`) run at ~20–28.5 FPS on physical hardware (`logs/brainchallenge2_003.log`).

## ⚠️ Known Issues

- **Background music (BGM) unimplemented**: `.ogg` tracks are opened by `AudioFile` (`44100 Hz` stereo), but `_AudioQueueStart` and `_AudioQueueStop` are unimplemented in v0.1 (`E unimpl` in `logs/brainchallenge2_003.log`), so music is silent.
- **Template `controls.txt` bindings**: `controls.txt` still contains placeholder racing-template labels (`Gas`, `Brake`, `Nitro`, `Pause`); play using the front touchscreen.
- **Not verified on console yet**: `UIAccelerometer` left-stick tilt, physical button bindings, and the Select + Start options overlay (`PORT_ROTATION` updated to `2` / landscape left after log `003` showed rotation `1` inverted).
- **Unsupported online/system features**: Gameloft Live (`GLLiveViewController`), IGP (`IGPInfoSender`), and the iPod custom music picker (`MPMediaQuery`) are stubbed/unsupported.

Installation and build instructions: see [README.md](README.md).
