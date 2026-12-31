# harena_lumen

## 2026-12-30 - experiment: radiance cascades in the dungeon

- Lamps are not listed anywhere: `statua_lucens` finds emissive
  triangles in whatever is about to be drawn. Flames, crystals, wall
  lamps, explosions and even the white sword arc become lamps.
- Dungeon walls are drawn only 1.5 high and the near ones sink. The
  cells get upright walls, a hidden wall from 1.5 to 3.0 and a ceiling,
  else all light would leave upwards.
- The run with `-fixus` has the same signature with and without light:
  the fight does not know about it.
- The scene shader lights at most 8 lamps directly, 4 with shadows. A
  room with its neighbours holds 20-28 glowing things, so some lamps on
  screen do not shine on their wall. This is the main limit found.

## 2026-12-30, measurements and weak spots

`-lumen 2`, seed 7, graphics time per frame (sum of passes on the RTX card at
1920x1080; on the Mac the passes overlap, so only single passes are given,
at 1600x900). `harena: machina ms:` prints this at the end of a run.

- Alienware: cellar 3.9 -> 6.6 ms, large hall 4.2 -> 9.3, fire fight
  4.1 -> 9.4. The cascades are 0.2-0.7 (1.3 in the hall), lamp shadows
  1.0-1.5 (figures move near the lamps, so faces are redrawn), the rest is
  the scene pass, which now shades eight lamps.
- Mac mini: cascades 0.45 (hall 0.67), lamp shadows 0.8-1.8, scene pass
  2.7 -> 4.1 (cellar), 3.0 -> 5.4 (hall).
- The game thread waits for the card with the light on; frame time equals the
  graphics time at every size, so there is no hidden processor cost.

Weak spots: only eight lamps shine (a flame can glow and give no light); the
figure is dark between lamps; thin light lines through the gaps between wall
blocks; lamps 5-8 cast no shadow; upper floors of other kinds (2,4,5,7,8)
keep the old light.

The long frame when a new room's light arrived (28 ms on the Mac, 95 ms on
the Alienware) was `lux_reticulum_proximos`: every probe inside a wall
searched all probes. It now searches outward in shells and gives the same
answer (section `proximi` of probatio_lux_resultans compares with a full
search). Mac: 28 -> 1 ms for the step.

A second long frame (about 90 ms, once per run, only at 1920x1080 on the
Alienware) belongs to the hidden test window: it starts a frame every 4 ms
while the card needs 6 to 7, so frames pile up until the driver waits for all
of them. With 15 ms between frames the longest is the first one (32 ms).

## 2026-12-30 (evening): every lamp in view keeps light and shadow

Fran played it: shadows and light "flicker" while walking. Cause, measured
over 15 s in four rooms: `focus_eligere` ranked lamps by distance from the
player each frame; only the first 4 got a shadow and the first 8 any light.
Lamps within 9 units lost or gained their shadow 85 to 145 times.

Now `StatuaPictrixLux.foci_densi` (dungeon only): 32 lamps, all with shadow,
atlas 4608 x 6144 (12 faces x 16 rows, 384 pixels a face, about 108 MB).
Other users keep 8 / 4 / 512. A room has 20 to 30 lamps within 20 units, so
nothing in view competes for a place; lamps fade in between 20 and 17 units,
outside the picture. `HarenaLuminisNumeri.mutationes` counts lamps within
13 units that change state; bin/harena prints it at the end, and it must be 0
(it is, in all four rooms over 900 frames). Same rule without a graphics card:
section `ambulatio` of probatio_focus_electio.

What made it affordable (Mac mini, 1600x900, hall: 28 -> 8 ms a frame):
- each cube face draws only what touches its own pyramid
  (`_faciem_dividere`); before, every face drew everything near any lamp
  (13 -> 1.3 ms);
- faces that only went stale because something moved are redrawn at most 12 a
  frame, in turn (`FOCI_MOROSAE`), so a far moving shadow can lag a frame or
  two; a new lamp's faces are always drawn at once;
- 6 + 10 shadow samples a lamp instead of 10 + 16 (scene 10.5 -> 8.3 ms), and
  a pixel that is fully covered stops after the first 6. A sample count that
  depends on brightness was slower: the loop is no longer unrolled.

## 2026-12-30: many lamps at 2880x1864, 40 % cheaper with the same picture

The all-lamps version was slow at full MacBook size because the cost
is per pixel. Mac mini, `-fixus`, 900 frames, mean ms before / after:
hall 24.4 / 14.8, cellar 19.8 / 12.1, cave 22.2 / 13.5, fire fight
18.4 / 11.3. What was found, in order of what it saved:

- **A grid over the floor** (`_focos_cellare`, `foci_cellae`): up to
  256 square cells in x and z, each with the indices of the lamps whose
  radius touches it, filled on the processor every frame. Indices are
  packed four to a float in base 33 (`index + 1`, 0 ends), because the
  shader language has no integer bit operations and pictrix has no
  dynamic textures. The arrays are LAST in the frame's constants, so
  the shadow-face constants are uploaded without them. Read as
  `floor((p + 0.5) / 33)`: a plain division may round just below.
- **Shadow samples in halves**: the even samples of the same disc
  first; the odd ones only when the lamp is bright here (0.3) and the
  first half does not agree. Weaker than 0.006: no shadow test.
- **Depth first** (`praevii`, `solidi`): `discard` in the lit shader
  makes an Apple GPU shade surfaces that something nearer covers.
  Things that cut nothing out this frame are drawn depth only first
  (`sola_profunditas`), then lit with GREATER_EQUAL and no depth write.
  Only with `foci_densi`; outdoors and houses take the old road.

Dead end, do not repeat: a copy of the lit shader WITHOUT `discard` is
1 ms faster still, but then edges become two-pixel stairs. The likely
reason is that the GPU shares 2x2 blocks between triangles, and our
flat normals come from screen derivatives of exactly those blocks.
`[[early_fragment_tests]]` and `[[primitive_id]]` did not help.

## 2026-12-31: 85 % sharpness on very dense screens (Fran's choice)

`pictura.acumen` (0.85): share of the width and height at which the
scene is drawn, used only with the new dungeon light and only when the
window has 4 million pixels or more (`PICTURA_DENSA_PIXELA`), so
2560x1440 and below stay full. Text and hearts are drawn after the
enlargement and stay sharp. F9 or the settings panel changes it;
`-qualitas` and potato win over it. Mac mini 2880x1864, 900 frames,
two runs each: hall 14.98 to 11.72 ms, cellar 12.09 to 9.42.

## 2026-12-31: a lean dungeon shader (`antrum.umbrator`)

Taking the hall apart on the Mac mini (2880x1864, 12.7 ms): lamps 7.0,
of which shadows 3.6; sun and its shadow 0.6; bounced light 0.8. But
walking the lamp grid seemed to cost 2.7 ms on its own. It was not the
walking. Code that never runs still takes registers in the shader, and
the lit shader carries projected rock, weathering, snow, wetness, grass,
the horizon and the foramen, plus a second copy of the lamp loop.

`via_lucis.umbrator` now holds the body as a function with a constant
argument `plena`; `lucidus` calls it with 1 and `antrum` with 0, and the
compiler removes the rest. `antrum` draws what already had a depth-only
pass, and only without snow, wetness, grass colour or projected material;
everything else still goes through `lucidus`. DXBC: 85100 and 30852 bytes.

The lamp grid holds bit masks (4 masks of 8 lamps per cell) in place of
packed indices, so a lamp always sits at the same step of the loop: about
2%, and half the memory. One flat loop with a running state was much
slower (12.7 to 17 ms).

Mean ms, 300 frames, 2880x1864, before and after: hall 12.7 / 10.3,
cellar 10.0 / 8.0, cave 11.1 / 9.1, fire 13.3 / 10.7. Pictures identical
bit for bit (three rooms, two frames each).

Windows trap: bcd92331c and 269a4c6d3 cannot draw there at all. fxc
reports a return in the middle of `foci_umbrosi` as X4000 (value possibly
not set), and warnings are errors. Metal says nothing.
`probatio_umbratores_vertuntur` (new) compiles the game's own shaders with
D3DCompile and needs no graphics card. Run it on Windows after every
shader change, before handing out a hash. (`probatio_umbrator_hlsl` only
compiles copies in its fixture folder.)

Checked afterwards (71ee07dcd). Alienware, 1920x1080, graphics time
(`summa`) of the first dungeon version and this one: hall 8.4 / 4.2 ms,
cellar 5.9 / 3.8, cave 6.2 / 3.8, fire 8.2 / 5.2. Bakery room in the
walker, four alternating runs: 3.0 / 2.2 ms a frame. Outdoors identical
bit for bit. MacBook, hall, 2880x1864, four alternating runs: 13.8 to
19.3 ms at full sharpness, 10.6 to 15.0 at 85%. `scaena` rose with every
run there: steady load or other programs, not settled.

## 2026-12-31: joined with 670b57c46 and the new characters (7202f6daa)

- `lucidus.umbrator` had grown the see-through petal (TRANSLUCIDA) in
  the main line while the body moved to `via_lucis.umbrator` here. It is
  in `via_lucis` now, with its own `solis` normal: only the sun uses the
  turned one, the lamps keep the true flat face.
- Two answers to the same question met in `terrenum_tesserae.c` (tiles
  one can stand on, and points collected by workers); one function,
  `_triangulum_proicere`, does both.
- `-oppidum` with `-locus-graniti` is refused: both fill the same table
  of fixed works.

### The outdoor shader carries no lamps

Measured on the mini on the new island (1920x1080, alternating runs
against 7202f6daa): the general shader with lamps and bounced light in
it cost 6.9-7.2 ms a frame instead of 6.3-6.6, with neither in use. So
`apertus.umbrator` paints whatever has no lamp in `StatuaPictrixLux`, and
`lucidus` only comes in when `foci_numerus` or `resultus_vis` is set.
Times are level again and the island and town pictures are bit-identical
to 7202f6daa. The three extra pipelines are made at the start, so a
first lamp doesn't cause a hitch.

A comparison with `-electio 1` hidden shows only the character menu. Use
`-terrenum 1 -orbis 512 -insula 1 -calor 50 -vestita -machina -liber
-initium-x 174 -initium-z 1735 -gyrus 330` for the island a player gets.
It caught a real merge slip: petals took the sky light with the
unturned normal.

The fading houses (`cedens`, velum) cost 0.3 ms a frame on the island in
the same way, so `apertus` leaves them out too: a fading thing is given to
`lucidus` while `velum_adest`. Lesson: anything added to `via_lucis` goes
behind one of the constants `plena` or `lumina`, or every outdoor pixel
pays for it.

## 2026-12-31: the light reaches caves in the walker, and is the default

Until now only `bin/harena -hypogeum -lumen N` had this light. The walker's cave dungeon (`lib/ambulator_hypogeum.c`) never created a HarenaLumen, so `-lumen` there changed house rooms only.

- `ambulator_hypogeum_lumen_ponere` creates the light the first time it is wanted (together with the shadow atlas and shaders, before the first dungeon frame) and hands on/off and brightness over every frame.
- One setting for rooms and dungeons: `pictura.lumen` (default on), brightness `pictura.claritas`, F7 / F8. `-lumen N` wins over both. F9 (`pictura.acumen`) works inside caves; outside the scale goes back to full.
- Potato (`pictura.tuber`) keeps the old light in dungeons, in the walker and in harena.
- `bin/harena` without `-lumen` now follows the same setting too, except in fixed runs (`-fixus`, `-acta`): those keep the old picture so that comparisons stay valid.
- To see a cave without playing: the walker prints `antrum proximum: x z` at the start; begin 1.5 units in front of it with `-antra 2` (goes in and plays by itself) or `-antra 3` (goes in and soon out). Island seed 1: `-initium-x 43 -initium-z 1575`, 400 frames of `-passus 16`.
