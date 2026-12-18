# pictrix worklog

## 2026-12-18 — step 1 of project-specs/pictura-gpu-spec.md

First GPU code in the tree: a Direct3D 11 device and swap chain on
the existing window, a clear colour, the 2D pixel table drawn over
it, and a readback for tests.

Design points:

- **Same window handle as GDI.** `fenestra_windows.c` still answers
  WM_PAINT with GDI. With a flip-model swap chain
  (`DXGI_SWAP_EFFECT_FLIP_DISCARD`) the GDI picture is not shown once
  the chain presents, so the two do not fight. If the system refuses
  flip, the old model is tried; that path has never run here.
- **Screen bytes, not linear light.** The back buffer is
  `R8G8B8A8_UNORM` with a plain view, and the table texture is the
  same format, so the 2D table passes through byte for byte (the
  tests check this exactly). The lit picture of step 4 gets its own
  high-range target and is encoded on the way here.
- **Table drawing needs no vertex buffer.** One triangle from
  `SV_VertexID`, viewport set to the rectangle that
  `windows_metam_computare` gives (same whole-number enlargement as
  the GDI path), point sampling.
- **C89 against COM.** `COBJMACROS` and the C interfaces; the system
  headers sit in `lib/systema_pictrix.h` and are included before
  `latina.h`, like `systema_windows.h`. It compiled first time under
  MSVC with no clash.
- **Shaders** are two small HLSL functions compiled at start with
  `D3DCompile` (d3dcompiler_47.dll, part of Windows). Step 6 replaces
  hand-written HLSL.
- **Debug layer.** Asked for with `vigil`; on this PC it is present
  (the "Graphics Tools" optional feature). If absent the device is
  made without it and `pictrix_vigilat` says so. `pictrix_monita`
  counts warnings and errors it has stored; tests require zero.
- **Leaks.** `pictrix_destruere` returns the device's remaining
  reference count after everything is released; tests require zero.
  This is not yet the handle system of rule 2 (step 2).

Measured on this PC (demo `bin/pictrix_specimen.exe`, work per frame
without the wait for the screen):

| Case | Work per frame |
|---|---|
| window 1920x1080, table 960x540 | 0.2 to 0.4 ms |
| full screen 3840x2160, table 960x540 | 0.36 ms |
| full screen 3840x2160, table 1920x1080 | 1.3 ms |
| software device (WARP), window | 2.5 ms |

The GDI path measured 6 to 7 ms for the same 960x540 table at 4K.
With vsync the demo holds 60.7 to 61.0 frames a second.

Traps met:

- `OMSetRenderTargets` must be called every frame: with the flip
  model, Present unbinds the target.
- A test that only checks pixels cannot tell whether the debug layer
  is active; the test prints it as a step line.

Not tried: the non-flip fallback, a lost device (driver reset,
remote desktop), a minimised window on screen (the code skips the
frame), more than one monitor, HDR displays.

Other platforms (same day): on the Macs `pictrix_creare` returns
NIHIL (lib/pictrix_posix.c) and the test checks only that. A credo
section with no assertion counts as failed, so the no-body path must
assert something; on Windows that same path is a declared failure,
so a broken setup cannot pass quietly. On Ubuntu `probatio_pictrix`
does not link, because there is no window layer there: it joins the
known Ubuntu failures (21 -> 22), like the other window tests. Clang
on Mac and Ubuntu rejected an unused parameter that MSVC let through.
