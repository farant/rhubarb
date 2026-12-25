# umbrator_metal worklog

## 2026-12-19 — the Metal emitter (build step 6)

`umbrator_metal_scribere` turns a checked unit into Metal Shading
Language text. The file started as a copy of `umbrator_hlsl.c`: the
output helpers, the tree walk and the statements are the same and
are DUPLICATED here, not shared (about 550 lines). What differs is
types, calls, the top-level declarations and the function shape.

### How the three hard points of the spec (section IV) came out

1. **Resources go down as parameters.** Metal has no global
   textures or blocks. An entry function receives the resources it
   uses (the checker's per-function sets, closed over calls) as
   `constant T& sedes [[buffer(N)]]`, `texture2d<float> t
   [[texture(N)]]`, `sampler c [[sampler(N)]]`; a helper receives
   the same without the attributes; every call appends them. The
   order is fixed (blocks by slot, textures by index, samplers by
   index) and the NAMES are the source's own, which works because
   the checker allows one name per unit and no shadowing.
2. **Entry shapes.** Vertex attributes become one struct
   `umbrator_ingressus_<function>` with `[[attribute(n)]]`, passed
   as `umbrator_in [[stage_in]]`; the body opens with `T p =
   umbrator_in.p;` for each, on the brace line, so the source's
   parameter names stay valid and line numbers do not move. The
   vertex index is `uint umbrator_K [[vertex_id]]` plus `int K =
   (int)umbrator_K;`. A pixel entry's parameter gets `[[stage_in]]`.
3. **Block access** needs nothing: the parameter is named after the
   slot, so `quadrum.lux` prints as written.

Small spellings: `m4 * x` stays `a * b`; `excide` is
`discard_fragment();`; helpers are `static`.

### A decision the Metal BACKEND inherits (GPU step 7)

Blocks bind at buffer index = slot number (0..3). In Metal the
vertex stage shares that index space with vertex data, so the
backend must bind vertex buffers at index 4 or above. Checked: a
pipeline with vertex data at index 4 links.

### What was verified, and how

The Mac mini has NO command-line Metal compiler (`xcrun metal` is
absent; installing it is not ours to do). The operating system's
runtime compiler is there, so two scratch Objective-C programs (in
`build/umbrator/` on the mini, NOT in the repo) were used:

- `newLibraryWithSource:` on the Metal text of all ten real shader
  files (`lib/umbratores/`) and the two emitter fixtures
  (`probationes/fixa/emissio/`): all compile, no warnings reported.
- A render pipeline built from each `vertices` + `pixela` pair
  (vertex descriptor from the function's own reflected attributes,
  vertex data at buffer 4): all ten link. Reflection shows every
  block, texture and sampler at the slot the source declares, and
  the block sizes equal the generated C structs (`Quadrum` 224
  bytes, `Propria` 48, the demo's `Propria` 160).
- `#line` works: a planted error was reported as
  `casus.umbrator:14:79`.

### NOT verified

- **Nothing has been drawn.** Clip space, depth range, texture
  origin and matrix layout are assumed equal to Direct3D's (spec
  section IV); only a Metal backend can show it.
- **The shadow map is read through `texture2d<float>`.** Whether
  Metal lets a depth-format texture bind there (and not only to
  `depth2d<float>`) is not checked; it compiles either way.
- **No gate compiles Metal text.** `probatio_umbrator_metal` checks
  the text only (exact text of one shader, forms, resources passed
  down, line fidelity). A change that keeps the text plausible but
  breaks Metal compilation is caught by nobody until someone runs
  the compiler by hand. A gate needs a small house tool around the
  runtime compiler; not built.
- Warnings: the runtime compiler returned none; whether it reports
  all the warnings the command-line compiler would is unknown.

## 2026-12-19 — the Metal text is now held by a gate (on a Mac)

The "no gate compiles Metal text" point above is closed.
`umbrator_metal_machina.h` (`_macos.m` over Metal.framework; stubs
for the other platforms) compiles a text with the system's runtime
compiler, warnings as errors, and links a named vertex + pixel pair
into a render pipeline (vertex descriptor from the function's own
attributes, vertex data at buffer 4). No reflection is used: the
binding and block-size readback of the first entry was a one-time
hand check and is NOT in the gate (that API is deprecated and the
house flags make deprecation an error).

`probatio_umbrator_metal_machina` runs every file of
`lib/umbratores/` and the two emitter fixtures through it. On a Mac
the compiler MUST be there (the count is asserted), so the gate
cannot pass empty; off the Mac it asserts the stub refuses.

Born red, on the mini, by breaking the emitter six ways and running
only this test: `discard;` for `discard_fragment();`, no `using
namespace metal;`, resources not passed at calls, the vertex index
local misnamed, `[[user(a..)]]` for `[[attribute(..)]]` — all red,
each with the Metal compiler's message naming our file and line.
NOT caught: `sample(c, uv, 0.0)` in place of `level(0.0)`; Metal
compiles it (with another meaning). The text test holds that one.

Other limits: it needs a machine with a Metal device (the mini over
ssh has one); `.m` files are outside examen (every `.m` in the repo
gets REICE: Apple's identifiers are unknown to it).

## 2026-12-19 — the Metal text draws

GPU step 7 gave us a Metal backend (`lib/pictrix_macos.m`). On the
Mac mini the card suites (`probatio_pictrix`, `probatio_pictrix_ordo`,
`probatio_statua_pictrix`) pass with the generated Metal text, also
under Metal's API and GPU validation, and assert the same pixel
values as Direct3D. So the assumptions listed above as unverified
now hold on an Apple M2: clip space, reversed depth, texture origin
and matrix layout match Direct3D's, and a Depth32Float shadow map
can be read through `texture2d<float>`. Still open: Intel Macs.

## 2026-12-25 - `excide` must end the function on Metal

Symptom (walker, far view on, Macs only): flickering sky-coloured
silhouettes of near trees and cliff in the hand-over band, in blocks,
changing every frame even when standing still; never on Direct3D.

Cause: `excide` came out as `discard_fragment();`. HLSL `discard` stops
the pixel shader; Metal's `discard_fragment()` only marks the pixel and
the function keeps running. On the M2 Macs here (macOS 27) a pixel cut
this way in the lit shader still wrote its depth, so the far thing that
should have shown through it failed the depth test. The validation layer
(`MTL_DEBUG_LAYER=1`) reports nothing.

Fix: `excide` now emits `{ discard_fragment(); return T(0); }` (`return;`
in a void function, `T{}` for a struct), so both backends stop at the
same place. The emitter keeps the current function's return type in
`Scriptor.typus_functionis`.

How it was found: two pictures of the same still scene (wind, sheep,
particles off, `-specula 40`) compared pixel by pixel on the Mac mini:
about 31,000 pixels differed before, 0 with `-longinqua 0`, 38 after.
Things ruled out first, all innocent: far ground pixels, texture
bookkeeping in statua_pictrix, pass load/store actions.

Not explained: why the depth write happened only sometimes (run to run
and frame to frame). Treat "code after a discard still runs on Metal" as
the rule and do not rely on it being harmless.

Note for scripted pictures on the Macs: `-ficta` camera turns were not
reliable over SSH when the display was asleep; `-specula N` gives a
fixed raised view without input.
