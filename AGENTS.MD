# AGENTS.md

Quick reference for AI coding agents in this repo. It is the only agent doc
tracked in git, so it is self-contained. Read it before you change code.

ioQuake3-Wii is a Wii port of ioQuake3. It builds a separate `boot.dol` for
Quake III Arena, Open Arena, Team Arena, CLASSIC (the Dreamcast version) and
Mod Selector. Each boots from the Homebrew Channel and reads its game data from
SD or USB. There is no debugger. The maintainer tests every change on real
hardware; "HW-confirmed" below means that test passed. Don't call a change
done before it is HW-confirmed.

---

## Current status (2026-10-07, except where a row gives a later date)

| Area | Status |
|---|---|
| Q3A (`make dol`) | Stable with QVM game code: bot matches, big maps (JIT), mirrors, screenshots and repeated map changes HW-confirmed. `make dol` now links native game code instead: built, **not HW-confirmed**. |
| Open Arena (`make oa`) | Works with interpreted QVMs. Native 0.8.8 game code: built, **not HW-confirmed**. |
| Team Arena (`make ta`) | Works, HW-confirmed 2026-10-03: boot, gameplay, RoQ cinematics, pure online servers. Game code is linked into the DOL as native PPC. Included in releases 1.3.3 and 1.4 (the latest, 2026-11-23). |
| CLASSIC (`make classic`) | The Dreamcast version, moved from the `q3dc-wii` repo into `dreamcast/` on 2026-12-23. The maintainer confirmed that the `q3dc-wii` build works. `ioQuake3-Classic.zip` in release 1.4 is the older crossplay app, not this one. |
| Mod Selector (`make modsel`) | Boot-time picker that sets `fs_game` to any `<dev>:/quake3/<mod>/` folder with a `.pk3`. It skips `baseq3`, `baseoa`, `missionpack` and `dcq3` (`Wii_ScanModDirs`). The `dcq3` skip is newer than release 1.4 and **not HW-confirmed**. |
| Native GX renderer | Default. HW-confirmed: 2D/3D, effects, mirrors/portals (CPU clip, 2026-10-04), decal depth offset (2026-10-03), CMPR textures (TA only so far, 2026-10-03). Open: visual parity vs OpenGX. |
| TV picture geometry | VI width 704, logical 640x480 in every mode, `wii_[xy]offset`/`wii_[xy]stretch` overscan cvars. Built, **not HW-confirmed**. |
| Input | GC pad, Wiimote + Nunchuk (IR aim), Classic Controller, Wii U GamePad (vWii), USB keyboard/mouse, wired USB pads (PS3, PS4, DualSense, Switch Pro). Xbox USB pads are unsupported. |
| Network | Online play and the server browser work. Downloads are enabled. |

### Open issues

- **Mods-menu crash.** Switching `fs_game` back and forth through the retail
  Mods menu (`Com_GameRestart`: full client, FS, cvar and net restart) crashes
  after one or two round trips. Root cause unknown. Get a debug-build
  `diag.txt` of the crash before you patch anything.
- **`r_dynamiclight 0` crashes release builds** at boot; a debug build with
  the same cmdline boots. Users can trigger it: Game Options has a Dynamic
  Lights switch, and the cvar is `CVAR_ARCHIVE`, so the setting persists.
  Deleting the saved config clears it. For TA or a mod, check
  `baseq3/q3config.cfg` too: they load it when their own config is missing.
  The boot cmdline sets the misspelled `r_dynamic 0` on purpose (it does
  nothing, dynamic lights stay on). Don't "fix" the typo: the correct name
  would trigger this crash. Diagnosis needs a hardware debugger (USB Gecko +
  GDB).
- **Player-model browsing fills the hunk** ("Memory is low. Using deferred
  model."). The hunk resets only on map load. `r_lodbias` can't help: the
  GEKKO MD3 loader loads LoD 0 only.
- **Native GX visual parity vs OpenGX.** Suspects: RGB565/RGB5A3
  quantization, the mip chain and `GX_LIN_MIP_LIN` bias, wrap/clamp mapping,
  TEV env modes (ADD/DECAL/BLEND), alpha-test and blend mapping in `GL_State`.
- **The QVM interpreter has no `dataAlloc` bound** on scalar loads/stores
  (`vm_interpreted.c` masks with `dataMask` only), so a bad address can reach
  past the QVM's allocation. The JIT checks the bound. OA and TA mod QVMs run
  in the interpreter.
- **Interlaced default video mode** can crop the top of the picture on some
  TVs (in the display's deinterlacer). Users pick 240p/264p at the boot
  prompt. An automatic switch to those modes was rejected: it halves the
  resolution for everyone.
- **`r_anaglyphMode`** does nothing useful under native GX (`qglColorMask` is
  a no-op). Not a goal.
- **`r_measureOverdraw`** is unsupported under native GX, which has no stencil
  path.

---

## Build

- Use the **devkitPro MSYS2 shell** (Start → devkitPro → MSYS2). Git Bash
  doesn't set `DEVKITPRO`/`DEVKITPPC` and the Makefile stops.
- Fresh clone → `make dol`. The ioQ3 sources are vendored and patched in
  `code/`: no patch step, no submodule. Needs `ppc-zlib` and
  `ppc-libjpeg-turbo` (`pacman -S ppc-zlib ppc-libjpeg-turbo`).

| Command | Output | App path |
|---|---|---|
| `make dol` | `build/boot.dol` (Q3A) | `<dev>:/apps/ioquake3/` |
| `make oa` | `build_oa/boot.dol` (Open Arena) | `<dev>:/apps/openarena/` |
| `make ta` | `build_ta/boot.dol` (Team Arena) | `<dev>:/apps/teamarena/` |
| `make classic` | `build_classic/boot.dol` (Dreamcast version) | `<dev>:/apps/ioquake3-classic/` |
| `make modsel` | `build_modsel/boot.dol` (Mod Selector) | `<dev>:/apps/ioquake3-modselect/` |
| `make debug`, `oa-debug`, `ta-debug`, `classic-debug`, `modsel-debug` | same dirs, debug build | same paths |
| `make all-flavors` | Q3A + OA + TA + CLASSIC release | |
| `make clean` | removes every `build*/` dir | |

- `<dev>` is `sd:` or `usb:`. The app paths are the ones the Makefile prints.
  The release zips use other folder names: `ioQuake3-Wii`, `OpenArena-Wii`,
  `ioQuake3-TeamArena`, `ioQuake3-ModSel` and `ioQuake3-Classic`. The app
  doesn't depend on its folder name.
- **Use the hyphenated debug targets.** `make ta debug` is two goals: a
  release TA build plus a Q3A debug build. It writes no TA logs.
- Defaults: native GX renderer, JIT for QVMs on Q3A and Mod Selector,
  `WII_MAXFPS=60`. Overrides: `WII_VM_NATIVE=0` (interpreter),
  `WII_OPENGX=1` (legacy OpenGX renderer), `WII_MAXFPS=30`,
  `WII_FSGAME=<mod>` (always boots that mod), `WII_GX_PROFILE=1` (writes GP
  counters to `diag.txt`; needs a debug target). CLASSIC uses none of these
  flags.
- OA and TA set `override WII_VM_NATIVE := 0`. Don't remove it: the JIT would
  starve their map loads (see [VMs](#vms)).
- Header and CFLAGS edits rebuild automatically (`-MMD` dep files and
  `$(BUILD)/.cflags-stamp`). Only a renderer-backend switch needs
  `make clean`; the `$(BUILD)/.backend-*` stamp aborts the build otherwise.
- Release builds define `NDEBUG` (no asserts, no `HUNK_DEBUG` headers). Debug
  builds define `WII_DEBUG`.
- **Compile-rule zones:** `-DWII_INCLUDE_NET` pulls in `code/sys/wii_net.h`.
  Only the port-layer dirs and the explicit `net_ip.o` rule set it. Never add
  it to the default rule, which compiles vendored ioQ3: `huffman.c`'s static
  `send()` collides with BSD `send()`. A vendored file that needs sockets gets
  its own per-file rule, as `net_ip.c` does.

### Game data

- Q3A and Mod Selector: `<dev>:/quake3/baseq3/pak*.pk3`, plus any mod folder.
- OA: `<dev>:/quake3/baseoa/pak*.pk3`.
- TA: `baseq3/` + `<dev>:/quake3/missionpack/pak*.pk3`.
- CLASSIC: `<dev>:/quake3/dcq3/`, made from a US Dreamcast disc with
  `dreamcast/code/dc/tools/dc_extract.py`.

`Wii_MountSD` mounts SD and uses `sd:/quake3` if it exists. Only otherwise
does it mount USB and use `usb:/quake3` (Wii Mini has no SD slot). Every path,
config, `qkey` and log uses that root (`wii_dev_root`).

---

## Code layout

- `code/sys/`, `code/audio/`, `code/input/`, `code/renderer/`: Wii port layer.
  - `sys/wii_main.c`: `main()`, boot prompts, storage mount, boot cmdline.
  - `sys/wii_sys.c`: `Sys_*`, `Wii_MEM2_Init`, `calloc`/`mmap` wrappers,
    sound shims (`S_Init`), `GLimp_*`.
  - `sys/wii_glimp.c`: GX/VI init, video modes, `Wii_GX_EndFrame`.
  - `sys/wii_modules.c`, `sys/wii_module.ld`: native game modules (Q3A, OA, TA).
  - `sys/wii_platform.h`: force-included in every TU. Wii sizing and
    identity overrides (integer literals, not strings).
  - `renderer/tr_gx*.c`, `tr_gx.h`: native GX backend. `renderer/qgl_wii.c`:
    `qgl*` bindings.
  - `input/wii_input.c`: all controllers. `input/wii_usb_hid.c`: wired USB
    pads.
- `code/qcommon/`, `code/client/`, `code/server/`, `code/botlib/`,
  `code/renderergl1/`, `code/renderercommon/`: vendored ioQ3, patched in
  place. Edit directly; most Wii changes sit under `GEKKO`, `WII_*` or flavor
  `#ifdef`s.
- `code/cgame/`, `code/game/`, `code/ui/` (missionpack UI): VM-side code.
  TA compiles them into the DOL; Q3A compiles `cgame`, `game`,
  `code/ui/ui_syscalls.c` and `code/q3_ui/` (unmodified upstream menu). Mod
  Selector uses only the headers. `ui/menudef.h` (repo root) is their
  `../../ui/` include.
- `oa/`: OpenArena 0.8.8 gamecode (`oa-0.8.8` branch of OpenArena/gamecode,
  unmodified) with its own qcommon headers. Only OA's native modules use it.
- `libs/opengx/`: prebuilt patched OpenGX for `WII_OPENGX=1`.
  `libs/wiidrc/`: Wii U GamePad library.
- `dreamcast/`: CLASSIC. A separate program with its own Makefile, engine copy,
  Wii port layer (`code/wii/`) and Dreamcast game code (`code/dc/`). It shares
  no source with `code/`, so a fix that both need must go into both.
- **Not in the repo:** a QVM toolchain, game data.

---

## Memory (88 MB: 24 MB MEM1 + 64 MB MEM2)

`Wii_MEM2_Init` (`wii_sys.c`) measures Arena2 (about 52 MB under IOS58) and
reserves a bump region at its top. The hunk and the JIT's code buffers live in
the bump. All other dynamic memory comes from sbrk: free MEM1 after the DOL
image, then MEM2 below the bump. On Q3A and Mod Selector, the hunk leaves 1 MB
of the bump as headroom for the JIT code buffers. A fixed bump shrinks only if
Arena2 is smaller than it.

| Region | Mod Selector | Q3A | OA | TA |
|---|---|---|---|---|
| MEM2 bump | fixed 33 MB | fixed 29 MB | fixed 26 MB (+64 KB) | `min(Arena2 - SBRK_RESERVE, 40 MB)`, `SBRK_RESERVE` = 27 MB |
| Hunk (`hunk_mb`, `wii_main.c`) | bump - 1 MB = 32 MB | bump - 1 MB = 28 MB | whole bump = 26 MB | whole bump: 25 MB at 52 MB Arena2 |
| sbrk in MEM2 | about 19 MB | about 23 MB | about 26 MB | 27 MB |
| Zone (sbrk) | 8 MB | 8 MB | 8 MB | 8 MB |
| Sound pool (`com_soundMegs 2`, sbrk) | about 6 MB | about 6 MB | about 6 MB | about 6 MB |
| Native game modules (static MEM1, mostly bss) | none | about 4 MB | about 6.7 MB | about 8.4 MB |
| FAT read cache | 128 KB | 512 KB (release), 128 KB (debug) | 128 KB | 128 KB |
| GX FIFO / XFBs / stack | 256 KB / 2 XFBs / 512 KB, MEM1 | same | same | same |

- Read `Wii_MEM2_Init` (`wii_sys.c`) and `hunk_mb` (`wii_main.c`) before you
  change any `*Megs` value or reserve.
- **Don't move the non-TA arm onto the `SBRK_RESERVE` formula.** Tried
  2026-07-17: it broke the old CLASSIC build on hardware. The fixed 33 MB is
  HW-proven for Mod Selector. Q3A's 29 MB and OA's 26 MB leave sbrk more MEM2,
  to make up for the MEM1 their modules took; tune them from a debug
  `diag.txt`.
- Never size the bump without a floor for sbrk (a fixed 40 MB once crashed
  boot).
- TA's modules are native because its QVMs needed about 12 MB of hunk.
- TA's 27 MB = 18 MB (zone, sound, overhead incl. Bluetooth/WPAD) + 9 MB for
  the MEM1 its modules took. Before you retune it, read `hunk_remaining=` and
  `fordblks` from a `ta-debug` `diag.txt`. Trust `mallinfo().fordblks` only;
  `arena`/`uordblks` read back wrong on this libogc.
- `__wrap_calloc` sends requests of 16 MB or more to the bump. That is how the
  hunk gets there.
- The bump can't free. A buffer that is later freed must go through a reuse
  table like `s_vmcode` (JIT code buffers), or come from sbrk instead.
- Texture buffers use `memalign(32)`/`free` (sbrk), never the bump:
  `R_DeleteTextures` frees them on map change.
- FAT cache: 16 pages (512 KB) only on the Q3A release build. Never on TA, OA,
  Mod Selector or debug builds (on the old CLASSIC it caused the JIT's "Not
  enough memory"). Every mounted device gets its own cache, so USB is mounted
  only when SD has no `quake3` dir.
- `com_soundMegs`, `com_maxfps` and `vm_*` are `CVAR_ARCHIVE`: a saved config
  overrides the cmdline.

---

## VMs

- **JIT** (`WII_VM_NATIVE=1`; Q3A mods, and all game code in Mod Selector)
  needs `HAVE_VM_COMPILED` in `wii_platform.h` and `|| defined(GEKKO)` in
  `vm_powerpc.c`'s top guard. devkitPPC doesn't define `__powerpc__`, so
  without the `GEKKO` test the file compiles empty and the link fails. Mod
  Selector also needs `vm_*` = 2 (cmdline `vm_ui` and `Wii_Input_SetCvars()`).
- The JIT gives **no FPS gain** (the game is render-bound) and adds a short
  compile stall at each map load. Its value is lower hunk use: compiled code
  lives in the bump, outside the hunk. Compile-time IR comes from a 512 KB
  chunked arena reset at both ends of `VM_Compile`.
- `VM_LoadQVM` (`vm.c`, GEKKO arm) sizes `dataAlloc` to the real data plus the
  64 KB stack, without rounding up to a power of 2. `dataMask` still comes from
  the rounded size, so it can reach past `dataAlloc`. The JIT bounds-checks loads
  and stores against `dataAlloc` (`needsDataAllocCheck`); so do `VM_BlockCopy`
  and `VM_ArgPtr`.
- **OA and TA mod QVMs always run in the interpreter:** three resident JIT
  code buffers starve the map load. OA's QVMs are also larger.
- **Native modules** (`WII_NATIVE_MODULES`: Q3A, OA, TA; never Mod
  Selector). The stock cgame, qagame and ui compile to PPC with the engine's
  exact `CFLAGS` plus `-fno-common $(MOD_FLAGS) -D<MOD> -DvmMain=vmMain_<mod>
  -DdllEntry=dllEntry_<mod>`. Each is `ld -r`-linked with
  `code/sys/wii_module.ld`; `objcopy -G` keeps only the entry points and the
  `.data`/`.bss` markers global. `wii_modules.c` restores pristine `.data` and
  zeroes `.bss` on every load.
  - `MOD_FLAGS`: TA `-DMISSIONPACK`; Q3A `-fsigned-char` (as in a QVM); OA also
    `-fno-strict-aliasing`.
  - Never give the modules struct-affecting defines the engine doesn't have.
    An abandoned Elite Force port failed on that kind of ABI mismatch.
  - Undefined symbols left in the modules must be libc/libm only. Re-check
    with `nm -u` after a game-code sync.
  - The native modules load only when `vm_*` = 0 and the current game dir is
    the stock one: `baseq3`, `baseoa` or `missionpack`
    (`Sys_WiiUseBuiltinModule`). The cmdline (`vm_ui`),
    `Wii_Input_SetCvars()` and `Com_GameRestart` set `vm_*` to 0.
    `Com_GameRestart` must do it **after** `Com_ExecuteCfg`: a stale archived
    `1` would load the QVMs onto the hunk.
  - Pure servers: native cgame/ui run only when `FS_WiiStockVM()` finds the
    QVM in a matching stock pak (baseq3 pak6-8, OA `pak6-patch088`,
    missionpack pak0-3); it marks that pak referenced so the `cp`
    check passes. qagame is never pure-checked.
  - No sandbox: a game-code bug is a DSI crash, not `ERR_DROP`.

---

## Renderer (native GX, `WII_NATIVE_GX=1`)

Files: `tr_gx.c` (state, draw path, projection, portal clip),
`tr_gx_texture.c` (uploads, CMPR, readbacks), `tr_gx.h` (never include it from
`code/sys/`; use a bare `extern`), `qgl_wii.c`, plus `WII_NATIVE_GX` arms in
`renderergl1/` and `sys/wii_glimp.c`.

- Call `GX_InvVtxCache()` before indexed draws whose arrays changed and after
  any direct/indexed descriptor flip. Without it: garbled text and models.
- `GXBE_Upload32` runs inside `Upload32` at level 0 with the final scaled
  buffer. Formats: 16-bit RGB565 or RGB5A3, or 4 bpp CMPR, encoded on the CPU
  at load time. `gx_want_cmpr` picks CMPR for opaque picmip images and opaque
  2D art from 256 px; TA 2D from 128 px, fonts excluded. Alpha never goes CMPR
  (GX has no DXT5). Never CMPR: lightmaps (`IMGFLAG_NO_COMPRESSION`), `*`
  builtins (incl. `*scratch` cinematics), images under 8x8. `R_CreateImage` passes the hint via
  `GXBE_SetUploadImage`; the next upload consumes it.
- `texnum` is 0-based, a counter into `s_gx_texobjs[GX_MAX_TEXOBJS]` (2048).
- `tess` is `aligned(32)` for `GX_SetArray`.
- `GXBool`, `GXCompare` and `GXTexMapID` are anonymous enums in this libogc:
  don't declare variables of those types.
- A GX perspective projection uses 6 elements only (`[0][0] [0][2] [1][1]
  [1][2] [2][2] [2][3]`) with `zGX = (zGL - w) / 2`. No oblique near plane is
  possible, so portal/mirror clipping is done on the CPU in `GXBE_DrawTess`
  (`GXBE_SetClipPlane`).
- Decal polygon offset emulates both GL terms: a constant NDC bias in the
  projection and a per-vertex slope pull in `GXBE_DrawTess`. The slope term
  is load-bearing (marks sank into floors without it).
- Staging ring: `GX_SetDrawSync(0)` and `s_syncToken = 0` always together. On
  ring-alloc failure, `GX_DrawDone` right after `GX_End`, never deferred.
- Never call `ogx_*` in a native build: `ogx_prepare_swap_buffers` stomps the
  ring's fence tokens.
- `GLimp_Init()` calls `Wii_GX_Init()` (idempotent), because every
  `vid_restart` runs `Wii_GX_Shutdown()`. Framebuffers are allocated once
  (`if (!s_framebuf[0])`).
- `Wii_GX_EndFrame` has no `VIDEO_WaitVSync()`: hard vsync halves FPS.
- TV picture: the engine always sees a logical 640x480. The 240p/264p line
  scale and the overscan border are applied in `GXBE_MapRect`; every new
  viewport, scissor or readback must go through it. `WII_VI_WIDTH` (704)
  widens the VI horizontally only. Never fix overscan with vertical VI
  fields. The EFB-to-XFB copy scissor stays full size.
- Never use `r_fastsky 1`: it silently kills portal and mirror rendering.
- The frame-time ceiling is the render backend (`bk`, about 13-16 ms of a
  22 ms frame), not the VMs. For FPS, cut geometry. An unbuilt option is a
  hybrid indexed emitter for world surfaces; first measure whether `bk` is
  dispatch-bound or FIFO-bound.
- OpenGX fallback: `libs/opengx/` carries load-bearing patches (viewport Y,
  `glDepthRange` sets the viewport and its dirty flag, 2D projection origin
  0). Re-apply them if you re-vendor. Never add an `fb_height` field. OpenGX
  `printf` doesn't reach the console; use `wii_diag()`.

---

## Boot, cmdline and shutdown

- Boot order (`wii_main.c`): console → `Wii_MEM2_Init` → mount →
  `Wii_Input_Init` → video-mode prompt → mod picker (Mod Selector) →
  `Wii_Net_Init` → `Wii_Input_USBHIDInit` → audio → `Wii_GX_Init` →
  `Com_Init` → `Wii_Input_SetCvars()` → frame loop.
  `Wii_Input_USBHIDInit` must stay after `Wii_Net_Init`: calling it earlier
  hangs the console.
- Video mode is chosen at boot with a d-pad prompt
  (`Wii_VideoModeBootPrompt`), not at build time: default
  (`VIDEO_GetPreferredMode`), 240p NTSC (`TVNtsc240Ds`) or 264p PAL
  (`TVPal264Ds`, 50 Hz). After 10 seconds without a choice it takes the
  default.
- **Cmdline limit:** `Com_ParseCommandLine` splits at most **31** `+` lines
  (`MAX_CONSOLE_LINES` 32; slot 0 is the prefix). Extra lines merge silently
  into the previous line's value. Current use: Q3A/Mod Selector 30
  (31 with `fs_game`), OA 29, TA 30 (incl. `fs_game missionpack`). Recount
  before you add a `+set`. Cvars that don't gate `FS_InitFilesystem` go in
  `Wii_Input_SetCvars()`, which runs after `Com_Init`. A `+set` on a cvar
  that is registered later as `CVAR_ARCHIVE` is unreliable.
- `Sys_Milliseconds` subtracts a base `gettime()`. Without it the `int`
  overflows, `NET_Sleep` spins and the boot hangs on a black screen.
- `Wii_Net_Init` uses 3 DHCP retries (20 hung boot with no network).
  `NET_Sleep` skips `select()` on an empty fd set (libogc hangs on it).
- Shutdown: writes to SD or USB go in `IN_Shutdown` (FS still alive), never
  in `Sys_Quit` (runs after `FS_Shutdown`).
- Exit: `exit(0)` returns to the Homebrew Channel. Never call
  `SYS_ResetSystem(SYS_RETURNTOMENU, …)`. Power button: `WPAD_Shutdown()`,
  then `SYS_ResetSystem(SYS_POWEROFF, 0, 0)`; without `WPAD_Shutdown()` the poweroff fails silently.
- Power/reset callbacks run in IOS context. They only latch flags; the main
  loop runs `Com_Quit_f()`.

---

## Input

- Priority: wired USB pad → Wii U GamePad → Classic → Nunchuk → Wiimote → GC
  pad, plus USB keyboard/mouse. Everything goes through `Wii_Input_Frame()`.
- The button label tables in `cl_keys.c` (`Key_KeynumToString`) are parallel
  to the button maps in `wii_input.c` (`s_gc_buttons` etc.). Change both.
- `wii_binds_{gc,wm,cc,drc,usb}.cfg` are saved in `IN_Shutdown` with
  canonical `JOYn` names (`wii_keynumstr_raw = 1`). Friendly labels ("A",
  "ZR") don't parse back.
- Menu bind capture (`MenuRawLayer`): holding the modifier (Minus; GC Z; USB
  Back/Share) in a menu switches emission to the in-game `K_JOYn` map;
  tapping it alone emits its own code. Never emit a menu key and a JOY code
  for one press. Keep modifier codes outside `K_JOY1`-`K_JOY4`. New menu-key
  paths must respect the raw layer and its release-suppression mask.
- Analog triggers go through `InjectKey()`; `key_held[]` is the only edge
  source. A controller-type switch calls `ReleaseAllKeys()`.
- `cl_sensitivity` is the only user aim-speed control. `j_yaw`/`j_pitch` are
  fixed and force-set every boot.
- Aim assist (`CL_AimAssistUpdate` in `cl_input.c`) is on by default
  (`cl_aimAssist 1`). GC L+R or Classic ZL+ZR toggles it. It is blocked for
  the Wiimote and while a USB mouse is connected. The serverinfo key
  `sv_allowAssist` decides whether a server allows it; without the key, only
  servers that aren't pure do.
- A newly connected Classic Controller reports no buttons until
  `WPAD_SetDataFormat` is called again (`wii_input.c` and
  `Wii_BootPad_Poll`).
- USB HID (`wii_usb_hid.c`):
  - Never call `USB_SetConfiguration()`.
  - Every IPC buffer is heap `memalign(32)`, never on the stack.
  - `USBHID_MAX_REPORT` (64) must cover the largest report of any pad.
  - No blocking IOS calls and no file I/O (incl. `wii_diag`) in IOS
    callbacks. Set a flag for `USBHID_Poll()` instead.
  - Hotplug by polling `USB_GetDeviceList()`, never
    `USB_DeviceChangeNotifyAsync()` (froze the console on attach).
  - Scan class 0x03 (HID) and 0xFF (vendor).
  - Each `_Parse()` outputs up = negative Y; `USBPad_Input_Frame()` must not
    negate again. The Switch Pro's stick Y direction is unverified on
    hardware.

---

## Audio

- `S_Init` in `wii_sys.c` bypasses `snd_main.c`. It must register every sound
  command `snd_main.c` would (`play`, `music`, `stopmusic`), or they leak to
  the server as "unknown cmd".
- The sound shims in `wii_sys.c` must delegate to the outermost `S_Base_*`
  functions, never an inner helper (that broke background music).
- ASND uses `ASND_SetInfiniteVoice` + `ASND_GetTickCounterVoice`; the
  callback version raced and played on one speaker.
- `ResampleSfxRaw` must not `LittleShort()`: samples are already
  native-endian (a second swap gives static).
- `MAX_RAW_SAMPLES` stays 16384 (4096 gives crunchy RoQ audio). Keep the
  `SND_setup` null checks.
- Sounds are stored as mono 4:1 ADPCM, so a full bot match fits the sound pool
  without reloads during a game.

---

## Filesystem and network

- `MAX_RELIABLE_COMMANDS` stays 64 (16 broke servers with custom content).
  `PACKET_BACKUP` 16, `MAX_DOWNLOAD_WINDOW` 48.
- `fs_game` is `CVAR_INIT`, so the console can't set it. To switch mods from
  the console, use `game_restart <mod>`.
- `Sys_ListFiles` honors `filter`, `wantsubs` and the `"/"` directory-only
  convention.
- `files.c` never loads `autoexec.cfg` or the saved config from a `.pk3` or
  `.pk3dir` (downloads are on, so a server could push one).
- `weapnext`/`weapprev` are registered engine-side (`cl_input.c`) so they
  don't leak to the server as "unknown cmd" during a cgame reload.

---

## Flavor rules

- **OA** (`-DSTANDALONEOA`): must **not** define `STANDALONE`; the legacy
  protocol and master name need the `#ifndef STANDALONE` paths.
  `GAMENAME_FOR_MASTER` is "Quake3Arena" ("openarena" gives "Game
  mismatch"). Master `dpmaster.deathmask.net`. Config `oaconfig.cfg`.
- **TA** (`-DSTANDALONETA`; defines `STANDALONE`): `BASEGAME` stays `baseq3`.
  `+set fs_game missionpack` puts missionpack first in the search path. With `BASEGAME "missionpack"`, baseq3's `ui.qvm`
  (API 4) shadows missionpack's (API 6) and the native-module gate fails.
- **CLASSIC**: none of the flavor rules above apply, nor does the
  [Memory](#memory-88-mb-24-mb-mem1--64-mb-mem2) section. `HEAP_MB` in
  `dreamcast/Makefile` is the part of MEM2 that `malloc` keeps; the hunk takes
  the rest. CLASSIC uses network protocol 43. Keep the `zpack-classic.pk3`
  checks in `code/qcommon/files.c` and `code/sys/wii_main.c`: the old CLASSIC
  left that pak in `baseq3` on users' cards, and its QVMs would override Q3A's.

---

## Debugging on hardware

Build a debug target. Logs go to `<dev>:/quake3/`:
- `boot.txt`: boot timeline; the failure comes after the last line.
- `diag.txt`: engine diagnostics, `Sys_Error` trace, VM load/compile, hunk
  and `mmap` failures (grep `hunk_remaining=`, `Hunk_Alloc FAILED`, `mmap:`).
- `crash.txt`: an early checkpoint, written once storage is mounted. Its
  presence doesn't mean a crash.

Rules:
- `wii_diag()` keeps one file handle open and only `fflush`es. Never
  open/close per call: it stalls the GX FIFO mid-frame and corrupts frames.
- `wii_diag_sync()` adds `fsync`, so the line survives a crash. Use it on
  load and error paths only, never per frame.
- If a symptom appears in several different builds, check the state they share
  before the code: the saved config (`q3config.cfg`, `oaconfig.cfg`),
  `wii_binds_*.cfg`, or the SD card. Rename the config before you ask for a
  rebuild. For TA or a mod, rename `baseq3/q3config.cfg` too: they load it
  when their own config is missing.
- Release builds hide the auto full-screen console while disconnected or
  loading (`cl_console.c`); debug builds keep it for boot output.

---

## Do not re-chase (settled on hardware)

- The JIT, `r_vertexLight 1` or SIMD for FPS (Broadway has no AltiVec). The
  cost is backend geometry and draw volume.
- `r_lodbias` (no effect: only LoD 0 is loaded).
- Oblique near-plane projection on GX (caused the black q3dm0 mirror).
- `VIDEO_WaitVSync()` or a `VIDEO_GetCurrentFramebuffer()` guard in
  `Wii_GX_EndFrame` (the guard made frame pacing unplayable).
- CMPR through OpenGX (crashes). The native GX encoder is separate.
- The `SBRK_RESERVE` formula for non-TA builds.
- Automatic switch of the interlaced default mode to 240p/264p.
- Xbox One/Series/360 USB pads: vendor class 0xFF crashes inside libogc/IOS
  on the first report. Also `USB_DeviceChangeNotifyAsync()` and
  `USB_SetConfiguration()`.
- Wii Mini USB2 or IOS reload.
- vWii RAM (fixed at 88 MB) or CPU clock (fixed by c2w_patcher).
- Quake3e beyond the `.pk3dir` fix (ppc64 JIT, VBO/GLSL renderers); the
  macro-op interpreter (no gain).
- `MAX_RELIABLE_COMMANDS` below 64, `MAX_RAW_SAMPLES` below 16384, more than
  3 DHCP retries, an `fb_height` field in OpenGX.

---

## Keeping this file current

Edit the relevant section in place when a rule, build command or status
changes. Keep the dates of hardware tests; other history belongs in git.
