# PICTURA GPU — pictor mundi per machinam graphicam

*Born 2026-12-18, from Fran's direction after the free camera ("we
will probably move soon more 'realistic' rendering approach while
keeping the low poly modeling") and a design talk the same day about
which decisions are expensive to get wrong.*

**Status: sequence APPROVED by Fran 2026-12-18** ("that sounds great!
yes, lets go ahead with step 1"). Steps 1 to 5 BUILT 2026-12-18
(lib/pictrix.worklog.md, lib/statua_pictrix.worklog.md; step 2 on
"great! yes, lets start on step 2", step 3 on "yes, that sounds great
lets go ahead"). The questions in VII are still open.
Section VIII lists what is not verified.

## I. Intent

The existing `$world` scene (`bin/ambulator`, the clearing, the same
models and the same free eye) is drawn by the graphics card instead
of `lib/statua_pictura.c`, on this Windows PC first. The game code
above the renderer does not change: it already hands over a list of
placed models and an eye. The CPU renderer stays, as the reference
picture for tests, the fallback where there is no graphics card, and
the renderer of the vicus panes.

Not in this work: new game features, new models, jumping, the web
view, Linux and Android.

## II. Rules (Fran, 2026-12-18)

Fran: "lets commit to those rules as you are suggesting for each of
the items"; for 8 to 10, "that sounds great".

1. **The extracted scene is plain data.** Placed models, lights and
   the eye, copied each frame, with no pointers back into the game.
2. **Resources are handles with a generation number**, created and
   destroyed in one place, each with a name. Destruction is delayed
   until the card is done with the resource. Shutdown reports
   anything still alive.
3. **A draw is data.** One self-contained record per draw (pipeline,
   buffers, parameters), sortable. No "bind, bind, draw" calls whose
   state leaks into the next draw.
4. **Shader parameters are grouped by how often they change:** frame,
   pass, material, draw. Nothing is set by name string.
5. **Passes declare what they read and write.** A feature is a pass.
   It can be switched off, its output shown on screen, and its time
   measured alone. Passes never reach into each other.
6. **One shader source**, translated to each backend. No shader is
   written by hand twice.
7. **Conventions, once:** linear colour with a high-range target,
   reversed floating-point depth, one handedness and unit (those of
   `stereometria`). Backends are Direct3D 11 and Metal. No OpenGL.
8. **Preparation also runs during play.** Turning a model or texture
   into card-ready data is a library, run off the frame, with results
   kept by a hash of the inputs. A handle may be "not ready yet".
9. **Nothing assumes the level is static.** Anything derived from the
   scene (walk map, culling data, merged meshes, a trace grid for
   bounced light) is kept per chunk of the world and rebuilt for that
   chunk when an edit happens.
10. **Materials are data** fed to a fixed set of pipelines known at
    startup. No shader or pipeline is created during play.

## III. What exists

Read at c495edd27 (rhubarb) and e495881 (solarium).

- **The seam is already there.** `statua_scaenam_pingere_oculo`
  takes a list of `StatuaLocata` and a `StatuaOculus`
  (include/statua_pictura.h); `lib/mundus_oculus.c` builds that list
  and the eye for the world. The GPU renderer takes the same input.
- **The window hands out its native handle.**
  `fenestra_obtinere_tractationem_nativam` (include/fenestra.h:431).
  Today the window only accepts a finished table of pixels
  (`fenestra_praesentare_pixela`).
- **Models carry little material data.** A `Statua` material is a
  texture index, an alpha threshold and flags: emissive, two-sided,
  repeat and mirror (include/statua.h:78). No roughness, metal or
  normal map.
- **Culling exists on the CPU:** a bounding sphere per model part
  (`statua_sphaerae_partium`).
- **solarium** (`../solarium`; on this PC `D:\code\solarium`) has a
  GPU interface (`rhi.h`, 215 lines), OpenGL and Metal backends, and
  a lit pipeline: sun with two shadow cascades, fog, god-rays, SSAO,
  bloom, tonemap. Its frame order is in `ATMOS.md`, its survey of
  techniques in `engine-ideas.md`.

**How to use solarium.** As a map of what is needed and of the traps
already met, not as code to carry over. Fran, 2026-12-18: the code
was written by earlier models, the god-rays and the lighting around
them may not have rendered correctly, "don't assume the code is
always correct or optimal". So each technique is derived again from
the literature and checked by picture. Three parts of its interface
break the rules above and are not copied: draws by bind calls
(rule 3), parameters set by name (rule 4), bare ids without a
generation (rule 2). Its hand-written shader pairs (2,329 lines,
`shaders.h`) are what rule 6 exists to avoid.

## IV. Layers proposed

Names are placeholders until the word check has seen them.

| Layer | Job | Knows about |
|---|---|---|
| card interface | handles, buffers, textures, pipelines, passes, draw records, timers | Direct3D or Metal only |
| surface | ties the card to a window: present, vsync, resize | card interface, `fenestra` handle |
| frame plan | ordered passes with named targets; switch, show, time | card interface |
| scene renderer | extracted scene in, draw records out; lighting passes | frame plan, `Statua` |
| preparation | `Statua` and images into card-ready data, by hash | `Statua`, card interface |

The existing 2D table of pixels (text, the doorway sign, panes) is
uploaded as a texture and drawn over the 3D picture, so nothing that
draws 2D changes.

## V. Sequence proposed

One step per turn, each ending in something to look at, as before.

1. **The card on the window.** Direct3D 11 device and surface on the
   window's handle, with the system's debug layer on. A cleared
   colour, the existing 2D table drawn over it, resize, full screen,
   vsync. A small demo program; `bin/ambulator` untouched.
2. **The card interface.** Rules 2, 3 and 4: handles with
   generations and names, the shutdown report, draw records,
   parameter blocks, per-pass timers. One triangle, then one textured
   model. Shaders are plain HLSL for now; there is one backend, so
   nothing is written twice.
   *Built:* the handle table is its own small library (`ansae`),
   tested on every platform. Decided while building: a record that
   names a freed resource is skipped and counted, never drawn with
   something else; an empty texture slot reads white; depth is
   reversed from the first depth buffer on; sorting of records and
   delayed destruction are left to step 4, where passes exist.
3. **`$world` without lighting.** Preparation of every model in the
   clearing (rule 8, cached by hash, still run at load), node
   animation (our models are rigid parts on a node tree; there is no
   vertex skinning to move to the card), the extracted scene from the
   existing list and eye,
   culling, instancing of repeated props. Checked against the CPU
   picture within a tolerance. A key in `bin/ambulator` switches
   between the CPU and GPU renderer.
   *Built:* the scene layer is `lib/statua_pictrix`; it takes the same
   list and eye as the CPU painter. The free view is the one the card
   paints; the fixed view stays a pre-dithered CPU picture. Real
   clearing: about 630 records a frame, 1.0-1.25 ms of card time.
   NOT built: instancing. Each part is its own record; at this count
   nothing forced it, and it moves to step 4 with sorting.
   Preparation is synchronous, at first use.
4. **The frame plan and a lit picture.** Rules 5 and 7: named passes,
   a high-range target, one sun, tonemap, and a debug key that shows
   any pass's output. This is the first "more realistic" picture.
   BUILT 12-18: `lib/pictrix_ordo` (the frame plan), render targets,
   instancing and delayed release in pictrix, and a lit path in
   `lib/statua_pictrix` with three passes (sky, scene, tonemap). In
   `bin/ambulator` P cycles CPU / lit / flat, O cycles the shown
   target, 1 2 3 switch passes. Sorting and instancing are in, but
   bought almost nothing in the clearing (597 parts -> 525 records):
   the level is one model with every prop baked in. That is a fact
   about the extracted scene, not the renderer; see
   lib/statua_pictrix.worklog.md. NOT as written here: lit tests
   check computed values and properties, not stored pictures (see VI).
   Also not built: cast shadows (step 5), specular light (no material
   data), targets of another size than the picture.
5. **Sun shadows and fog.** As passes that switch off cleanly.
   BUILT 12-18: pass `umbrae` (one 2048 shadow map from the sun,
   casters collected against the light box, cut-out and emissive
   handled, soft edge) and pass `nebula` (distance fog with height
   falloff, blended into the lit target). Fixed-size targets in the
   frame plan. In `bin/ambulator` keys 1 to 5 switch the passes and
   O also shows the shadow map. Not built: cascades (one map
   covers 36 units around the eye), sun in-scattering (god rays).
6. **The shader language**, small, translated to HLSL and to Metal's
   language, with the shaders from steps 2 to 5 moved onto it.
   APPROVED 12-18 in `project-specs/umbrator-spec.md`: own C-like
   language in our Latin, built as a materia client, translated at
   build time into one generated C file. Not built.
7. **The Metal backend**, so the same scene runs on the Macs. From
   here every new shader exists once. BUILT 2026-12-19
   (`lib/pictrix_macos.m`; the three card suites pass on the Mac
   mini, also under Metal's API and GPU validation; see
   lib/pictrix.worklog.md for what is not proven).
8. **Chunks.** Rule 9: the scene is held per chunk and derived data
   rebuilt per chunk. Done before the first technique that derives
   heavy data from the scene.
9. **Bounced light, as an experiment.** Radiance cascades against a
   per-chunk trace grid, with a plain sky-and-ambient term as the
   fallback. Ambient occlusion and bloom are small passes that can
   come before or after.

Why this order: steps 1 to 3 hold the rules that are costly to add
later, and end with the same picture as today so any difference is a
bug. The shader language waits until there are real shaders to shape
it, but comes before the second backend so rule 6 is never broken.
The risk in that choice is a card interface shaped by Direct3D alone;
to limit it, each interface function is checked against Metal's model
when written, using solarium's Metal backend as the worked example.

## VI. Testing

- **Reference pictures.** Read the GPU picture back and compare it
  with the CPU renderer's picture of the same extracted scene, within
  a stated tolerance. From step 4 on the two differ on purpose
  (lighting), so lit passes get their own stored pictures.
  (Step 4 as built does not store pictures: with three lighting
  terms the expected pixel can be computed, and a stored picture
  would only pin tuning numbers that will move. Revisit at step 5.)
- **Without a card.** Windows ships a software Direct3D device
  (WARP). If it works here, the suites run with no graphics card.
- **Leaks.** A test that creates and destroys everything must end
  with an empty shutdown report, and Direct3D's own live-object
  report must agree.
- **Plants**, as usual: each test is shown to fail when the code it
  covers is broken.

## VII. Open questions for Fran

1. **How realistic?** Our models have a texture and a few flags, no
   roughness or metal. Lighting and shadows alone need nothing more.
   Full physically based materials would mean new fields in `Statua`
   and in the prop tool.
2. **Where the shader language sits.** Step 6 as proposed, or
   earlier, before any lit shader is written.
3. **When the Mac matters.** Step 7 as proposed, or directly after
   step 3 to test the interface against two backends sooner.
4. **Names** for the libraries.

## VIII. Not verified

- Steps 2 to 9 are not built or measured.
- WARP runs on this PC and the step 1 tests use it. How closely it
  matches the real card on lit pictures is unknown (step 1 pictures
  are exact on both).
- Direct3D 11 from plain C89 compiles under MSVC beside `latina.h`
  (step 1). Only the small part of the API that step 1 uses is
  proven.
- solarium's renderer was read, not run. Which of its passes render
  correctly is unknown; Fran doubts the god-rays.
- Radiance cascades in full 3D: known to me from published
  descriptions only. Memory cost and quality on our scenes are
  unknown.
- The prior art cited in conversation (Frostbite, Unreal, Destiny,
  bgfx) was from memory, not checked against sources.
