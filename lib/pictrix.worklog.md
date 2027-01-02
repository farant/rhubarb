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

## 2026-12-19 — GPU step 7 parts 2 to 4: the Metal backend

`lib/pictrix_macos.m` is the macOS body of `pictrix.h` (the stub
`lib/pictrix_posix.c` now serves Linux only; aedilis picks the
`_macos` variant by name). Written in one piece rather than three
slices, because the three card suites were the acceptance test for
all of it. On the Mac mini (Apple M2, over SSH) `probatio_pictrix`,
`probatio_pictrix_ordo` and `probatio_statua_pictrix` pass, also
with `MTL_DEBUG_LAYER=1 MTL_SHADER_VALIDATION=1` (Metal's API and
GPU validation: no complaint). This is the first time the Metal
text of the shader language draws; the shadow, sky, fog and tone
tests assert the same pixel values as on Direct3D.

How it differs from the Direct3D body, and why:

- **The window target is our own texture** (BGRA8, managed), not the
  layer's drawable. A frame is drawn and read back without the
  screen; `pictrix_praesentare` copies it into the CAMetalLayer's
  drawable when there is one of the same size. So tests run over
  SSH whatever the display does. Cost: one full-frame copy per
  present.
- **Metal records, Direct3D 11 executes.** A render pass (encoder)
  is opened when a target is set and closed when it changes; a
  clear is the pass's load action, so `pictrix_metam_ponere` opens
  the pass at once (a clear with no draw after it still happens).
  Read-back and timers commit the command buffer and start a new
  one.
- **A renewed mutable buffer gets a NEW MTLBuffer**; the old one
  still serves draws already recorded in this frame and is released
  at present. Same for the 2D table's texture when it is painted
  twice in a frame. Direct3D gets this for free (MAP_WRITE_DISCARD).
  Two new steps in `probatio_pictrix` hold it ("truncus intra
  quadrum renovatus", "duae tabulae uno quadro"); both were born
  red on the Mac with the reuse planted, and pass on Windows.
- **Pipeline state depends on the target's format** in Metal, so an
  apparatus keeps up to eight states (four colour formats x depth
  or not), made on first use; one is made at creation so a bad
  vertex layout is refused there. A depth-only pass uses no
  fragment function unless the apparatus is `sine_colore` (its
  fragment function only discards).
- **Bindings:** blocks at buffer 0..3 of both stages (per-draw block
  through `setVertexBytes`), vertices at buffer 4, instances at 5,
  as the emitter assumes. A block slot the draw does not give is
  bound to a buffer of zeros.
- **The 2D table fills the whole target** (as
  `fenestra_praesentare_pixela` stretches on a Mac); Windows uses
  the whole-multiple rule. `pictrix_tabulae_locus` answers for each.
- **Timers** use the command buffer's GPU start and end times: a
  timer slot gets its own command buffer, kept until complete and
  read at the next frame's start (polled, no callback thread). A
  timer left open is closed at present.
- **No debug layer to read:** `pictrix_vigilat` is FALSUM and
  `pictrix_monita` 0. `mollis` and `vigil` are ignored. Destroy
  reports the caller's leftover handles only; there is no Metal
  live-object report, so a leaked Metal object inside the backend
  is NOT detected by the tests.
- **Shadow map:** a Depth32Float target is read through
  `texture2d<float>`; it works on the M2 and validation does not
  object. Not tried on an Intel Mac.

Test changes: a missing backend is now a failure on macOS as on
Windows (`_sine_corpore` in the three suites), so a Mac without a
window server or Metal device fails instead of passing empty. The
deferred-release count for one texture is asserted as at least 1
(was 2, which counted Direct3D's two COM objects).

`tools/hospes.sh`: the Mac link line of the root test runner gains
`-framework Metal -framework QuartzCore` (the whole-archive link
needs them); `aedilis.stml` has the link rule for `pictrix_macos`.

Deliberate breakages on the mini, each against the three suites:
24 written, 17 red. Not caught, so untested on Metal (and not
checked whether Direct3D's tests catch the same): repeat sampler
made clamp; the colour write mask of a `sine_colore` apparatus on a
colour target; an empty texture slot above 0 inheriting the slot
below instead of white; no mip generation; sRGB texture format
replaced by plain; an ungiven block slot inheriting block 0 instead
of zeros. One more (no scissor rectangle) is redundant by design:
the viewport already clips.

Not proven: nothing was looked at by a person on a screen here;
vsync and presentation timing; behaviour when the window is
resized or moved between displays of different scale while
running; Intel Macs.

## 2026-12-19 — GPU step 7 part 5: the walker on a Mac

`tools/ambulator.c` needed no change to use Metal: it already asks
`pictrix_creare` and falls back. Built on the Mac mini with
`./tools/ambulator_struere.sh` (the aedilis link rule brings the
frameworks) and a world from `./tools/mundus_volumen.sh`.

New flag `-liber`: start in the free view, as if `v` had been
pressed once (the synthetic key takes the same path as a window
key). Without it the card renderer could only be reached by key
presses, which a script over SSH cannot send. So
`bin/ambulator -fenestra -machina -liber -secundae 3 -imago P`
writes a card-rendered picture on any platform.

On the mini that picture (1920 x 1080) shows the clearing lit, with
sun shadows, sky, fog and tone mapping, and matches the Direct3D
picture of the same command on Windows by eye (not compared pixel
for pixel; sizes differ). The walker reports 0 errors, and the same
run under Metal API and GPU validation is silent. NOT done: nobody
has walked around on a Mac screen with a controller; frame times on
the Mac were not measured (the walker draws one frame when nothing
moves).

Seen on the way: `compile_tools.sh` links every `build/*.o`, so a
checkout that built before this change keeps `build/pictrix_posix.o`
and the icon tool then fails with duplicate symbols on a Mac.
Delete `build/pictrix_posix.o` once (the known stale-object trap).

## 2026-12-19 - pictrix_macos.m did not build on macOS 27 (fixed from the officina line)

Found while merging origin/main (1db7c9ca5) into quinta on the
laptop (macOS 27, clang 21). Two calls are deprecated there and the
house flags make that an error: `MTLStorageModeManaged`
(`_texturam_metae`) and `synchronizeResource:`
(`pictrix_quadrum_legere`). The root objects did not build, so the
root suite ran nothing.

Change: the readable target is `MTLStorageModeShared`; the blit
encoder that only synchronized is gone. The read still happens
after `_mandata_mittere(p, VERUM)` (commit and wait), which is what
a shared texture needs. On Apple Silicon managed storage already
behaved as shared. Not checked: an Intel Mac with a discrete GPU,
where managed and shared differ; the house has none.

Measured on the laptop: probatio_pictrix 511, probatio_pictrix_ordo,
probatio_statua_pictrix 622 green; all three call
`pictrix_quadrum_legere`.

## 2026-12-26 - fixed-size target (pictures with no visible window)

`PictrixOptiones.latitudo/altitudo` (both above 0, at most
`PICTRIX_META_FIXA_MAXIMA` = 8192): the frame has exactly this size in
real pixels whatever the window's size, and `pictrix_praesentare`
sends nothing to the window; the frame is read back with
`pictrix_quadrum_legere`. Only one of the two set, or a value over the
limit: `pictrix_creare` returns NIHIL. Together with the new window
flag `FENESTRA_OCCULTA` (window created, never shown) this gives
pictures at any size, larger than the screen too, with nothing on
screen and no focus change.

Why a hidden window and not "no window at all": `pictrix_creare`
takes a Fenestra on both backends (Direct3D needs a window handle for
its swap chain; the walker's input and event loop hang off the
window). A never-shown window keeps every caller unchanged. A Mac
still needs a logged-in session for the window server.

How each backend does it:
- Direct3D: `_aream_legere` returns the fixed size instead of the
  client rectangle, so the swap chain is created and kept at that
  size; `Present` is skipped. The back buffer stays readable.
- Metal: `_aream_legere` returns the fixed size; the CAMetalLayer is
  not created at all (`p->stratum` stays nil), so `praesentare` finds
  no drawable and commits the frame without a blit.

Measured 12-26 (walker `-occulta`, see lib/ambulator.worklog.md):
1920x1080, 3840x2160 and 800x1400 on Direct3D (real card); 1920x1080
and 3840x2160 on Metal over SSH on the Mac mini. Suite section
`meta_fixa` uses 2561x1441 on a 320x200 hidden window.

Not checked: Metal with the display asleep or with nobody logged in.

## 2026-12-27 - compiled shaders kept on disk (Direct3D)

Start-up of both games was about 6 s, 94% of it `D3DCompile`: 38
shaders on every start, four large ones about 1.3 s each. Now a game
may pass `PictrixOptiones.umbratorum_sedes`, a directory, and the
compiled code is kept there (`umbratores_conditi`).

- The key is everything that can change the code: "Direct3D DXBC", the
  loaded d3dcompiler DLL (time stamp, size and checksum from its
  header), the flags, entry point, target and the whole source text.
  The whole key is stored and compared byte for byte; the SHA-1 only
  names the file. A second SHA-1 covers the file against damage.
- The graphics driver is not in the key on purpose: DXBC does not
  depend on it. The driver compiles DXBC to machine code itself and has
  its own cache for that.
- A shader that fails to compile is never stored.
- Two processes: each writes its own temporary file (process number in
  the name) and renames it into place.
- The library is off unless the game asks: vicus and the other apps
  behave as before.
- The directory is not cleaned. Every edit of a shader leaves its old
  file behind; `build/umbratores` can be deleted at any time.

Metal: no cache. An `MTLLibrary` made from source text cannot be
written to a file; the supported ways are the offline `metallib` tool
(not on a plain machine) and `MTLBinaryArchive`, which keeps pipelines
and still needs the library first. OpenGL: there is no such backend
here, `pictrix_posix.c` is empty.

Measured on the Alienware while another game ran (walker, hidden
window, one frame): no store 6.1-6.6 s, empty store 4.8 s, full store
1.25 s. Platformer: 2.8 s empty, 0.6 s full. An empty store is already
faster than none because 16 of the 38 compilations are repeats of the
same text (22 files). Three walkers started at once on an empty store,
three times: same picture, 22 files, nothing left over.

`pictrix_umbratores_versi` counts real compilations (warm start: 0).

## 2026-12-29 - Metal timers were expensive

A Metal timer used to need its own command buffer, so timing seven
passes cut every frame into pieces and the GPU could not overlap them:
walker on the mini 7.07 ms a frame with timers, 5.2 without.

- Timers now use counter samples (`MTLCounterSampleBuffer`): every
  encoder notes the start of its vertex stage and the end of its pixel
  stage. All frames are timed, nothing is cut: 5.65 ms.
- Measuring only some frames is a TRAP. With one cut frame in 128 the
  average looked fine, but that frame hung for 130 ms, probably the
  driver rearranging itself between the two kinds of frame. Look at
  the longest frame, not only at the mean.
- Pass times overlap (the GPU works on the vertices of the next pass
  while it fills pixels of this one), so they do not add up to the
  frame.
- Price: peak memory of the walker about +130 MB, the whole frame's
  geometry sits in one command buffer. Cutting once after the shadow
  pass gives half of that back and costs 0.6 ms; not done.
- A GPU without stage-boundary sampling has no timers: the values stay
  negative.

## 2026-12-30: Windows, the three tables were never cleared

`piscina` does not zero memory. `_res_creare` in `pictrix_macos.m` clears
`copiae`, `texturae` and `apparatus` after reserving them; the Windows file
did not. A new handle then found whatever lay there before, and releasing a
texture or apparatus that never got all its views released a stray pointer
(`_dimittere`, access violation). Fresh memory from the system is usually
zero, so it showed only once in a long while.

- Proof: address checker with all new memory filled with 0xBE. Without the
  three `memset` the drawing suite crashes at the first release, twice out
  of two; with them it ran through.
- It explains a crash of `probatio_statua_pictrix` seen once in a full run;
  that crash's address was not recorded, so the link is likely, not proven.
- `_piscinam_foedare` in both drawing suites now dirties the arena before
  every scene, so a table that is used without being set fails every time.
- `-DPISCINA_VENENUM=1` would not have found it: it poisons memory on
  `piscina_reficere` only, not on the first reservation.

## 2026-12-30 - A lost graphics device

Fran's walker froze on the Alienware after the driver reset the card.
Direct3D then answers every call with "device removed" for ever; the
renderer did not look, so the game went on drawing nothing.

- `pictrix_amissa(p)` says NULLA or the reason. The first failing call
  notes it (Present, target, Map, creations, ResizeBuffers) and asks
  `GetDeviceRemovedReason`. It never returns to NULLA.
- After that every drawing, reading and renewing call returns at once,
  creations give the zero handle, `pictrix_praesentare` is FALSUM.
  Callers need no new checks except one per frame.
- An ordinary failed creation (bad size, no memory) is NOT a loss: only
  the device's own answer decides.
- Test it with `PictrixOptiones.amissio_ficta = N` (lost after the N-th
  present). NEVER with `dxcap -forcetdr`: that resets the real card
  under every open program.
- Metal and the posix stub have the same call; Metal only ever reports
  the pretended loss.
- Windows' own record is the LiveKernelEvent 141 entry. It showed the
  same hang 16 times BEFORE this renderer existed (9 to 16 December), so
  the renderer is not needed to cause it.

## 2026-12-30 - Rebuilding a lost device in place

`pictrix_restituere` releases everything and creates device, swap chain,
target and fixed resources again inside the SAME `Pictrix`, so pointers
to it stay valid. This replaces "it never returns" above.

- All old handles become stale (the handle tables and their generations
  survive on purpose, so an old handle can never name a new resource).
- The old swap chain must be fully released first: a window accepts only
  one flip-model chain.
- It may fail while the driver is still resetting; the loss then stays
  and it can be called again. `proscaenium` does the waiting.
- `amissiones_fictae` = how many pretended losses in a row.
- Whoever keeps handles of their own must FORGET them (set to zero, not
  release: releasing a stale handle counts as an error) and create them
  again. `lamina`, `imagines_schirmi`, `tituli_schirmi`, `lapis_scaena`,
  `ambulator_stelae` and `sermo_mercatoris` have `..._restituere` or
  `..._oblivisci` for that.
- Trap in tests: frames without a read-back can outrun the GPU timers;
  the debug layer then notes "Begin is being invoked on a Query". That
  is by design (timers never wait), not a rebuild fault.
## 2026-12-31: Metal on the iPhone

- `lib/pictrix_ios.m` only includes `lib/pictrix_macos.m`; the few
  places that differ are `TARGET_OS_IPHONE` inside that file. Edit the
  Mac file, both follow.
- On iOS the view's own layer IS the CAMetalLayer (`layerClass` in
  `lib/fenestra_ios.m`); it is retained, not replaced. Its
  contentScaleFactor is capped at 2 there (native is 3) for heat.
- The 2D table keeps its own shape on iOS, centred at full height,
  instead of being stretched over the whole target as on the Mac. A
  phone is 19.5:9 and has a camera cutout at one end, so stretching
  put buttons under it. `pictrix_tabulae_locus` answers accordingly,
  so callers that ask it (touch, arrows) need nothing.

## 2027-01-01: Windows binds only what changed between two draws

- `_pictionem_pingere` used to set the WHOLE state for every draw (rule
  III). Since PICTRIX_TEXTURAE_MAXIMAE went from 4 to 8 for the lights,
  that is 8 textures and 8 samplers per draw, about 1300 draws a frame,
  paid even with all lights off.
- Now a `Ligatura` on the stack of `pictrix_pingere` remembers what the
  previous draw OF THE SAME CALL bound, and equal things are not bound
  again. Rule III still holds for callers: a draw never inherits
  anything, an empty place is still an empty place.
- The memory never outlives one `pictrix_pingere`. That is on purpose:
  changing the target makes D3D11 silently unbind textures, and the
  canvas and mip code bind things of their own.
- Measured (Alienware, hidden 1728x1080, 30 s, old town at night, two
  quiet runs each): 4.70 -> 4.39 ms per frame; "scaena" 0.39 -> 0.25,
  "umbrae" 0.30 -> 0.19. 45 scripted pictures byte for byte the same.
- Metal is not changed.

## 2027-01-01 - Metal: what the previous draw bound stays bound

`pictrix_windows.c` has compared each draw with the one before it since the lamp work; `pictrix_macos.m` still set pipeline, buffers, 16 textures and samplers and the material bytes for every draw. It now keeps a `Ligatura` too, empty at the start of every `pictrix_pingere` (the encoder may be new). Material bytes are compared by content.

Mini, processor time per frame, builds run in turn: town at night scene 0.87 to 0.35 ms, sun shadows 0.51 to 0.18, lamp shadows 0.36 to 0.14; walking by day 0.71 to 0.31 and 0.35 to 0.14. 18 pictures byte-identical; suites pictrix, pictrix_ordo and statua_pictrix pass.
