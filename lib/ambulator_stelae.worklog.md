# Carved stones in the walker's world: worklog

## 2026-12-30

- Places: `stelae.c`, pure, from the seed, in the merchants' 256 m
  cells. It asks the camp index for the camp of the same cell and stays
  17 m away, so camps and caves never move because of stones. One extra
  stone beside each camp, 6.4 to 10.8 m from its middle.
- Every stone faces +z, where the walker's camera comes from. The face
  code needs no rotation, and the ground in front (5 m) is checked for
  slope and trees, because the camera stands there while you trace.
- In the pine region, seed 7, 64 cells: 45 stones (water 8, hill 11,
  wood 6, meadow 12, castle 4, cave 4), 9 camps, 7 with a stone.
- Which character: `stelae_notae.c`. An opened but unfinished stone
  keeps its character reserved, or two stones could end up the same.
- Save: `possessiones.stelae`, step VIII. Up to 512 stones; when full,
  the oldest finished one makes room (it can then be opened again).
- The lit faces (256 px) are made with the face of the playable stone,
  8 of 64 tiles per frame, only while nobody traces. Starting a stone
  resets that face, so a half-made one is simply made again later.
- While tracing the world stands still. Player, pets and weapon are
  only drawn elsewhere (`ambulator_stelae_seponere`); nobody is moved.
- The strike button opens a stone, but not while a creature within 9 m
  has seen you: then it strikes.
- Not done: the marks (two dots, circle, small letters, long mark) have
  no stroke data yet and never appear on stones. Kanji after all 92
  kana neither: such a stone gives one acorn.
- Key words are shown in kana, because the font subset lacks most of
  their kanji.

## 2026-12-30: after the first pictures on the MacBook

- A spruce 1.8 m to the side of a stone covered its face: the rule only
  knew trunks. Branches at eye height reach up to about 4.5 m (measured
  from the generated forms), so trees now keep 4.2 m from the line
  between the stone and the camera, bushes 2.5 m.
- A boulder stood where the fox waits. A boulder's real radius (0.5 to
  6 m) comes from its cell; `terrenum_saxi_radius` now gives it to
  everyone, and `terrenum_tesserae` uses the same function.
- From afar the background blur smeared a finished letter to nothing.
  Beyond 6 m a second plate with the bare letter, wider and emissive,
  stands 2 cm before the face. Closer, the carved grooves are enough.
- Longest step while looking for a place: 19 ms, in `antrum_cellae`
  itself (was already so); beside a camp 6 to 10 ms, once per camp.

## 2026-12-30: two leaks between a stone and the world

- The button that closes a finished stone (A) stays silent outdoors until
  it is let go, as when leaving the character list; otherwise a held A
  becomes a jump.
- A key given through the query port goes to the stone while one is being
  traced, like a key from the window.

## 2026-12-30: two islands, one seed

The old and the new island (`-insula 1`) share seed and size, but their
stones stand elsewhere. In the save the new island's size is written
negative (`7:-256:...`, `stelae_orbis_clavis`). Stones read on the old
island keep their key, so nothing in existing saves changes, and builds
from before this rule read the line without trouble.
