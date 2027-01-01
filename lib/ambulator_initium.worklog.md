# ambulator_initium

## 2026-12-31 - one short start command

Fran's start commands were long, differed between the PC and the Mac, and
hid the town behind a dozen options.

- Remembered settings and menu worlds are option WORDS put in front of the
  typed ones, before `_optiones_legere` reads the line. No second list of
  defaults exists, and "typed wins" follows from the order.
- The memory is the value `initium.optiones` of the common settings table,
  so it lives in `build/ambulator/editiones.volumen` of the folder the
  walker runs in. Each folder has its own: a build of another branch never
  opens the playtest saves by accident. It must be set once per folder
  with `-memora`; it is never learned silently, or a one-off test save
  would become the usual one.
- Tests: read only where `_homo_ludit` holds. `-occulta`, `-ficta`,
  `-secundae`, `-passus`, `-fumus` and `-editiones 0` never see it.
- If the settings file exists but cannot be read, the walker refuses to
  start (unless `-possessiones` is typed) instead of opening other saves.
- The world cannot be exchanged inside a running walker: terrain, town and
  caves are built once. So the menu ends the run (`MundiTransitus`) and
  `principale` starts the next one with the world's words; the chosen
  character enters without a second menu.
- The town has no saved place (`AMBULATOR_MUNDUS_ALIUS`), so it never
  touches the places on the islands. Remove its line in MUNDI when the
  town stands on the new island.
- Two walkers of one folder can be open together: the second one reads the
  memory too (tried on macOS). A fixed-step hidden picture is byte for byte
  the same with no memory, with a contrary memory (`-hora 3 -insula 0`)
  and with `-editiones 0`.
- `chorda_ut_cstr` returns NIHIL for an empty chorda, not "". `_exemplar`
  in the library covers it; the first test run crashed there.

## 2026-12-31 (evening) - Potato by accident

Fran, first evening with the short command: "is it possible it's in
potato mode or something". The settings log showed `pictura.tuber`
flipped seven times in seven seconds in the start menu. Left and right
changed the picture, while the World line below it wanted LB/RB. Now left
and right (and LB/RB, `,` and `.`) change the world; the picture has View
or Tab. A value that is stored and changes the whole look must not sit on
the direction keys.
