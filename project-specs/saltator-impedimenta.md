# What a second game found missing in the engine

Written while building `saltator`, the platformer (2026-12-26). It links
only core and kit libraries, never the walker, vicus or the app
framework. Each entry is something it had to write again, copy, or do
without.

## Had to be written again

| What | Where it is locked up now | Suggestion |
|---|---|---|
| Fitting a character model to a height, and finding its clips by name ("run", "idle") | `mundus_forma`, `_scala_altitudinis` in `lib/mundus_pictura.c` (app code) | A small core module over `Statua`: extent in the rest pose, scale to a height, clip by name. Belongs in step 5. |
| Reading a data file strictly (unknown attributes refused, line and cause named) | `include/genitor_lectio.h`, which includes `genitor.h` (generator kit) | Move the attribute reader into the core; it knows nothing about generators. `saltator_campus.c` has its own small copy. |
| Recorded input that can be replayed | `lib/ambulator_iussum.c` (walker) | Core: a recording of (steps, axes, action bits). `saltator_acta` is the draft. |
| Keys and buttons to named actions, held and pressed, released when focus is lost | The walker spreads this over several places | DONE 2026-12-27: `ligamina` (core). The platformer uses it; the walker keeps its own key handling. |
| Reading plugin files and switching them on in order | `lib/ambulator_constitutio.c` (walker) | Core, beside `constitutio_lectio`. My copy is simpler: a plugin must come after the ones it needs, and edits saved by the panel are not read. |
| Opening window, renderer, model renderer, scene list and gamepad, and closing them in order | `ludus_fenestra` / `ludus_quadrum` (app framework) | DONE 2026-12-27: `proscaenium` (core), used by both games. `lib/saltator_fenestra.c` went from 276 lines to 135. |
| Fixed steps from real time, with a fraction for drawing between steps | Each game's loop | A small addition to `passus_fixus` or `horologium_ludi`: milliseconds in, steps and fraction out, with a limit after a stall. |
| A plain coloured box model | Nothing in `statua_structor` | `statua_structor_capsa`, next to `statua_structor_gleba`. |

## Awkward, but worked

- **Schemas are embedded per dialect.** A new `.canon` needs its own
  generator script before a program can check a file against it, so
  `saltator` checks in C and the schema is checked only by the test.
- **Two clocks.** `horologium_ludi` gives whole milliseconds, a 60 Hz
  step is not whole. The loop keeps sixtieths of a millisecond so no
  time is lost; a library should hide this.
- **`-fixus` steps are whole milliseconds too** (`passus_fixus`), so the
  game uses it only to count frames for captures.
- **Text on screen** is a 320 x 180 pixel table scaled up over the
  picture. Good enough for a score, not for menus.
- **The camera looks straight ahead or turns by angle.** A side-on game
  wants "look at this point from there"; it had to work out the height
  itself.

## Found on the way

- **A gamepad reached a game that is not in front.** Windows gives the
  state of the controller to every program. Fixed for both games by
  `moderamen_frons` in the core.
- **DONE 2026-12-27: compiled shaders are kept in `build/umbratores`, a
  start now takes 0.6 s.** Before: start-up took about 6 seconds, 94% of
  it compiling shaders
  (38 at every start, `_umbratorem_vertere` in
  `lib/pictrix_windows.c`; four large ones take 5 seconds). The level
  and the models take 20 ms. Suggestion: keep the compiled shader in a
  file named by a hash of its text, the compiler's version and its
  options. The walker uses the same renderer, but was not measured.

## Not there yet

- No sound: place and animal sounds are walker or world code. A jump, a
  coin and a landing sound would be the first users of a core call that
  plays a short sound.
- No settings panel: the live panel is tied to the walker's window.
- No touch controls and no way for a player to change keys.
