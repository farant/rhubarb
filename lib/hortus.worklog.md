# hortus worklog

## 2026-12-30: the garden of found stones

- `hortus` has the rules only; `hortus_pictura` is the whole garden with
  no window of its own, so `lapis_scriptus` and the walker can both open
  it (same shape as `ambulator_hypogeum`). What is learned is the
  caller's `Eruditio`: the garden only counts practice, and says when to
  save (`hortum_mutatum`).
- Places follow the kana table (hiragana left of the path, katakana
  right, one row per consonant). A character not found yet has a flat
  plate in the grass, so the gaps can be seen.
- Straight rows of equal stones with flowers looked like a cemetery.
  Hence: jittered places, slanted broken tops, boulders at the foot,
  autumn bushes. Keep that in mind before making it tidier.
- Click to walk goes through the free band between two rows. With
  jittered places a straight line gets stuck behind neighbours; the test
  walks to all 92 stones in turn.
- `lapis_ludum_gradi` needs an open stone (it reads the face). In the
  garden there is none before the first practice, so `lapis_scaenam_gradi`
  skips it. This crashed once when the faces finished loading.
- Vowels run outward from the path on both sides, so the characters
  learned first (a, ka, shi, te) are in view at the entrance even when
  only four are found. On the left that reads right to left.
- About 45 slow frames at the start are the stone faces being carved,
  two per frame, under the black veil: not visible.

## 2027-01-01: reached from the command wheel too, and the remade figures

- The walker opens the garden from its wheel and returns to the same spot:
  `in_horto` without `in_electione`. Nothing is closed or opened in the
  save then, the world just stands still.
- The garden looked for the character only as a file in the collection.
  The remade fox, rabbit, raccoon and mushroom are built in code
  (`heros_plagula`) and have no file, so the player was the stand-in
  light. It asks `heros_plagula` first now, like the dungeon does.
