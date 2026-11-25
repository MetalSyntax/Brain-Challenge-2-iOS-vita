# Brain Challenge 2 — Progreso del port (iOS → PS Vita)

## 2026-11-24 — Inicialización y runtime (todo offline; falta solo probar en consola)

### Hecho
- `psvita-toolkit init --ipa "IPA/Brain Challenge 2 Think Again!_v.1.0.7.ipa" --name "Brain Challenge 2" --titleid PSVBRC002 --slug brainchallenge2 --vita-ip 192.168.3.15` (commit del scaffold).
- Binario `BrainChallenge2`: armv6, mostly **Thumb-1** (6919 Thumb functions, 20377 symbols), non-PIC, cryptid 0. MinimumOSVersion 2.2.1.
- Motor: Gameloft in-house C++ on an **Irrlicht-derived 3D engine** (Gameloft "Glitch" lineage: `BCSceneNodeFactory`, `BCAspriteSceneNode`, `AvatarManager`) + **Lua** scripting via `lua_tinker` (`data/scripts`). ObjC: `BrainChallenge2AppDelegate`, `EAGLView`, `Accelerometer`, `GLLiveViewController` (Gameloft Live), `cMP_Picker`, IGP catalog.
- Arranque: `MainWindow.nib` → delegate `BrainChallenge2AppDelegate`, `UIWindow` 320x480 + `EAGLView`, precompiled to `nib.txt`.
- Runtime iOS común sincronizado desde la maestra `Asphalt-Audi-RS3-iOS-vita` (`tools/sync_runtime.sh`); el boilerplate que copia el toolkit no se usa.
- `tools/ios_prep.py` → `rebase.bin` **63613** palabras, `binds.bin` **5271** slots / 573 símbolos. Modo: clásico sin relocs (heurístico + estructural). Cobertura de `__text`: 121.6%; 11849 candidatos rechazados (`DUDA` en `report.txt`).
- Cobertura de imports: todos resuelven (implementación, clase vacía autogenerada, NSString sintetizada o stub `unimpl` que lo registra).
- Maestra: se agregaron `vswprintf` (mismo camino que `swprintf`) y `wcstok` a `darwin.c`.
- Audio: OpenAL (`alGenSources`) for SFX; music through AudioFile/AudioQueue (`data/sound*`, `.m4a` → `.ogg` when present).
- Video: No `MPMoviePlayerController` import: no videos.
- Controles: Touch + `UIAccelerometer` → left stick; `controls.txt` for buttons.
- Rotación del drawable: 1 (Info.plist has no orientation — verify on console)
- Build OK: `psvita-toolkit build --preset debug` → `build/brainchallenge2.vpk`.
- Datos: `tools/stage_data.sh` → `ux0_data/brainchallenge2/`.

### Para probar en consola (Vita 192.168.3.15, VitaShell FTP 1337)
1. Instalar `build/brainchallenge2.vpk`.
2. `python3 -I tools/deploy_data.py` (sube `ux0_data/brainchallenge2/` → `ux0:data/brainchallenge2/`).
3. Requisitos: `kubridge.skprx` en `ur0:tai/config.txt` y `libshacccg.suprx`.
4. Si se cierra o queda en negro: `python3 -I tools/deploy_data.py --logs` y leer `logs/brainchallenge2_NNN.log` (+ `.psp2dmp`).
5. Rotación/filtro/pantalla: menú SELECT+START. Botones: `ux0:data/brainchallenge2/controls.txt` por FTP.

### Riesgos conocidos
- Thumb-1 code base (largest of the batch: 1.19 M instructions): literal-pool classification validated mainly on ARM binaries; check first crashes against `report.txt`.
- Gameloft Live (`GLLiveViewController`) and IGP need network/UIKit tables: avoid those menu entries.
