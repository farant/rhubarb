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

## 2026-12-18 (later): step 2, the card interface

Fran: "great! yes, lets start on step 2". Spec step 2: handles with
generations and names, the shutdown report, draw records, parameter
blocks, per-pass timers; one triangle, then one textured model.

What was added to `pictrix`:

- **Resources by handle** (rule 2). Three kinds: `PictrixCopia`
  (vertex, index or parameter buffer), `PictrixTextura`,
  `PictrixApparatus` (both shaders, vertex layout, blend, depth and
  face mode, all fixed at creation). The handle table is a separate
  pure library, `ansae` (index 16 bits + generation 16 bits, a name
  per slot), so it is tested on every platform. Each kind is created
  and freed in exactly one function. Names also go to the debug layer
  (`WKPDID_D3DDebugObjectName`), so RenderDoc and the layer's own
  messages show them.
- **Draws as data** (rule 3). `PictrixPictio` names everything one
  draw needs; `pictrix_pingere(p, records, n)` runs them in order.
  The executor sets the WHOLE state for every record, empty slots
  included, so nothing leaks from the record before. No redundant
  state filter yet: measure first.
- **Parameter blocks** (rule 4). Slots b0 frame, b1 pass, b2 material
  are buffers named in the record; b3 is per-draw data given as
  pointer + size and copied into one internal dynamic buffer. No
  value is set by name.
- **Mistakes are counted, not drawn.** A record naming a freed or
  wrong-kind resource is skipped and `pictrix_errores` goes up, with
  the text in `pictrix_error_ultimus`. Shader compile errors land in
  the same text with the compiler's line. `pictrix_destruere` frees
  what the caller forgot and adds that count to its result;
  `pictrix_rem_vivam_legere` names each one.
- **Depth**, reversed from the start (rule 7): D32 float, cleared to
  0, compare GREATER_EQUAL. Front faces are counter-clockwise, as in
  glTF and stereometria.
- **Card timers**: 16 slots, timestamp queries, a ring of 4 frames;
  the answer is read without waiting, so it is a few frames late.
  They work on the software device too.
- A fixed set of samplers, blend, depth and face states made at
  start (rule 10: nothing of that kind is created during play).

Decisions and things left out on purpose:

- An empty texture slot reads as WHITE (a 1x1 internal texture), the
  same meaning a Statua material without a texture has.
- A parameter block the shader reads but the record does not give is
  only reported by the debug layer (a warning), not by us.
- No sort key in the record and no delayed destruction yet. Both
  belong with passes (step 4). Freeing is immediate, which is safe in
  D3D11 because the context holds its own reference until the state
  is replaced.
- The 2D overlay now sets its full state too (no depth), because it
  runs after draws that leave depth on.
- sRGB textures exist as a format but the demo uses raw bytes: the
  target is still screen bytes until step 4 brings linear light.

The demo (`bin\pictrix_specimen.exe`, option `-statua VIA`) loads a
GLB fixture, builds one interleaved vertex buffer and one index
buffer, one texture per model texture, two apparatus (one-sided and
two-sided), and each frame fills one record per part of each node
from `statua_positura`. Its local three-line conversion of
`stereometria_perspectiva` to reversed depth is a stopgap: step 3
gives the conventions a tested home. Light is a plain lambert term in
screen-byte space, only so the shape reads; normals ignore
non-uniform scale and are not flipped for back faces.

Measured on this machine, window 1920x1080, fungus fixture (29
records) with the 960x540 overlay:

| Case | CPU work per frame | Card time, model | Card time, overlay |
|---|---|---|---|
| graphics card | 0.42 to 0.50 ms | 0.01 to 0.02 ms | 0.35 ms |
| software device (WARP) | 16.4 ms | not noted | not noted |

Without vsync the card ran 2040 frames a second (lapis fixture, 40
records). Debug-layer warnings 0, usage errors 0, resources left 0 in
every run.

Traps met:

- This PC scales the display, so a 320x200 test window has a 640x400
  back buffer. New pixel checks go through `_locus`, which maps
  nominal positions to the real size.
- A plant showed one check was weak: a vertex attribute past the end
  of the vertex was also rejected for a second reason (too few
  attributes for the shader), so removing the real check went
  unseen. The case now fails for that reason alone.
- Tests: 34 deliberate breakages (5 in ansae, 29 in pictrix); 33
  caught at once, the 34th after the fix above.

Not tried: more than a few dozen records per frame (no batching or
instancing yet), textures with real mip chains judged by eye, a lost
device, the Mac (no body there; step 7).

## 2026-12-18 - step 3 additions

For lib/statua_pictrix and the walker:
- `pictrix_visum_ponere`: a viewport for `pictrix_pingere`, clamped
  to the target, reset at the start of every frame. The game's 3D
  picture sits inside a pane, not the whole window.
- `pictrix_tabulae_locus`: where a rectangle of the 2D pixel table
  lands on the target (the table is stretched over the window).
- `PICTRIX_FACIES_POSTERIOR`: cull the front face, for mirrored
  parts.
- Depth compare is now GREATER, not GREATER_EQUAL (see
  lib/statua_pictrix.worklog.md).
- `stereometria_perspectiva_inversa` now lives in the maths library;
  the demo's own three-line conversion is gone.

## 2026-12-18 - step 4 additions: render targets, instancing, delayed release

- **Render targets are textures.** `pictrix_metam_creare` gives a
  PictrixTextura that can also be drawn into: RGBA8, RGBA16F (linear
  light, rule 7) or depth (D32 float, read back as one red channel).
  `pictrix_metam_ponere` says where `pictrix_pingere` draws from now
  on; both handles zero = the window. A draw record that reads the
  target currently being written is refused and counted, not left to
  the driver.
- **Depth only.** With no colour target the pixel shader is not
  bound at all (the debug layer complains otherwise). So alpha
  cut-out does not work in a depth-only pass. Step 5 (shadows) will
  have to decide what to do about cut-out leaves.
- **A failed `metam_ponere` leaves NO target set**, and draws are
  skipped and counted until a valid one is set. Drawing into
  whatever was bound before would hide the mistake.
- **Instancing.** An attribute can be marked per-instance; the record
  names an instance buffer, a first instance and a count. Zero count
  means one, so old records are unchanged.
- **Delayed release (rule 2).** A resource released inside a frame
  stops being nameable at once (its handle is refused) but the card
  object lives until the frame is presented, because records already
  submitted may still use it. `pictrix_solvendae` reports how many
  are waiting. Outside a frame, release is immediate as before.
- The start of a frame and the 2D overlay both go back to the window
  target, so a pass that leaves an offscreen target bound cannot
  swallow the overlay.

Not built: several colour targets at once, mip chains for targets,
multisampling, targets with a size given as a fraction of the window
(pictrix_ordo recreates its targets on resize itself).

## 2026-12-18 - pipelines that write no colour

`PictrixApparatusDescriptio.sine_colore`: the pixel shader returns
nothing and exists only to `clip`. Such a pipeline keeps its pixel
shader in a depth-only pass, where every other pipeline has it
removed. Needed for cut-out leaves in the shadow map. Without the
flag a depth-only pass behaves as before.

## 2026-12-19 — the demo's shader comes from the shader language

`tools/pictrix_specimen.c` no longer carries `FONS_STATUAE`; its
source is `lib/umbratores/specimen.umbrator`, generated into
`include/pictrix_specimen_umbratores.h` and
`lib/pictrix_specimen_umbratores.c`. The old shader cast the view
matrix to 3x3 for the normal; the language has no 3x3 type, so the
source writes `(propria.visio * f4(normalis, 0.0)).xyz`, which is
the same product. The demo has no test: it was run once in a window
and looked at (model lit and textured, 0 debug-layer warnings, 0
usage errors, 0 live objects at exit).

## 2026-12-19 — GPU step 7 part 1: the descriptor carries both shader texts

`PictrixApparatusDescriptio.fons` is now two fields, `fons_hlsl` and
`fons_metal`. Each backend reads its own and refuses a descriptor
without it. Chosen over one combined "shader" struct because every
caller already holds both texts as generated strings
(`UMBRATOR_<T>_HLSL`, `_METAL`), and the smallest change wins.

The card tests' four hand-written HLSL shaders are gone: they are
now `probationes/fixa/pictrix/{basis,excisor,instantiae,ordinis}
.umbrator`, generated into `include/pictrix_probatio_umbratores.h` +
`lib/pictrix_probatio_umbratores.c` by the same script as the real
ones (a fourth pair). So the same tests can run against Metal. Two
hand-written texts remain on purpose: the deliberately broken shader
in `probatio_pictrix` (one text per backend, both name `nihil`) and
each backend's own blit.

No Metal code yet. Windows: the four card suites pass unchanged on
the generated shaders (mip sampling through `lege` included).
