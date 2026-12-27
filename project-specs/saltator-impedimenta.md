# What a second game found missing in the engine

Written while building `saltator`, the platformer (2026-12-26). It links
only core and kit libraries, never the walker, vicus or the app
framework. Each entry is something it had to write again, copy, or do
without.

**2026-12-27: all eight gaps in the first table are closed.** Each piece
is in the core and has a second user besides the platformer: the walker,
or the weather demo (`tools/tempestas.c`).

## Had to be written again

| What | Where it was locked up | Now |
|---|---|---|
| Fitting a character model to a height, and finding its clips by name ("run", "idle") | `mundus_forma`, `_scala_altitudinis` in `lib/mundus_pictura.c` (app code) | DONE: `statua_mensura`. Used by the walker (`mundus_forma`) and the platformer. |
| Reading a data file strictly (unknown attributes refused, line and cause named) | `include/genitor_lectio.h`, which includes `genitor.h` (generator kit) | DONE: `stml_stricte` (general library). Used by the generator files and the platformer's levels. |
| Recorded input that can be replayed | `lib/ambulator_iussum.c` (walker) | DONE: `acta_ludi`: axes, named actions and command lines per step. Used by the platformer and the weather demo. The walker does not record: its steps follow the frame time. |
| Keys and buttons to named actions, held and pressed, released when focus is lost | The walker spreads this over several places | DONE 2026-12-27: `ligamina` (core). The platformer uses it; the walker keeps its own key handling. |
| Reading plugin files and switching them on in order | `lib/ambulator_constitutio.c` (walker) | DONE: `constitutio_additamenta`, any order of files. Used by both games. |
| Opening window, renderer, model renderer, scene list and gamepad, and closing them in order | `ludus_fenestra` / `ludus_quadrum` (app framework) | DONE 2026-12-27: `proscaenium` (core), used by both games. `lib/saltator_fenestra.c` went from 276 lines to 135. |
| Fixed steps from real time, with a fraction for drawing between steps | Each game's loop | DONE: `gradus_aequi` in `horologium_ludi`. Used by the platformer and the weather demo. |
| A plain coloured box model | Nothing in `statua_structor` | DONE: `statua_structor_capsa`. Used by the platformer and the weather demo. |

## Awkward, but worked

- **Schemas are embedded per dialect.** A new `.canon` needs its own
  generator script before a program can check a file against it, so
  `saltator` checks in C and the schema is checked only by the test.
- **Two clocks.** DONE: `horologium_ludi` gives whole milliseconds, a
  60 Hz step is not whole; `gradus_aequi` hides this and loses no time.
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
  start now takes 0.6 s.** Before, it took about 6 seconds, 94% of it
  compiling 38 shaders; the level and the models take 20 ms. The walker
  gained the same way: 6.2 s to 1.3 s.

## Not there yet

- DONE 2026-12-27: sound. `sonus_brevis` (kit) plays a short sound through
  the output `sonus_ambiens` owns. The platformer's effects are computed;
  the background uses `ventus`, `frondes` and `aves_mane` from the shared
  library (all CC0, listed in `bibliotheca_rerum.stml`).
- The shared library has no recorded jump, landing, coin, checkpoint,
  hurt or goal sound. A file named `saltator_<name>.wav` is used instead
  of the computed sound once it is there and listed.
- No settings panel: the live panel is tied to the walker's window.
- No touch controls and no way for a player to change keys.
