# Ginger Ale: every module

Ginger Ale is the game engine in this repository: a set of C89 libraries
that a game calls. It is not a framework. The game owns `main` and the
loop, and picks the modules it wants.

This page lists every module once: its layer, what it is for, and one
call to start from. `./tools/strata.sh` compares the page with
`strata.stml` and with the headers. It fails when a module is missing,
listed twice, in the wrong layer or family, or when an example calls a
function that its header does not declare.

## How to read it

The layers, from the bottom up. A module may include its own layer and
the layers below it, never one above.

1. `systema`: the general rhubarb libraries (memory, strings, files,
   windows, images). They know nothing about games and are not listed
   here; see `docs/faq.html` for how to use them.
2. `nucleus`: the core of the engine.
3. `supellex`: kits that several games can use.
4. `ludus`: the games: the walker, the platformer `saltator`, the fight
   room `harena`, and `vorago`, where a hole in a meadow swallows
   everything. Each has only what it needs itself.

To start a game of your own, read [new-game.md](new-game.md): one command
copies the starter game `tiro`, which already has menus, settings, sound
and saved games.

Each header starts with its purpose and, for most modules, a block
called `USUS` with a longer example. Five small programs show whole
games without the walker:

- `tools/iactator.c`: a character, its controls and camera, and throwing.
- `tools/vulcanus.c`: terrain on its own height function, with its own lake
  and its own list of plants.
- `tools/tempestas.c`: sky, weather, light and ambient sound.
- `tools/scansor.c`: climbing a cliff and a house by holds found in the
  shapes.
- `probationes/probatio_statua_locatae.c`, section `pictura`: the
  smallest drawing of a scene.

The walker itself is split by feature into `ambulator_nexus_X`. To add a
feature to it (options, step, keys, wheel, drawing, save), follow
`project-specs/ambulator-divisio.md`.

For a complete second game, read `saltator`: a side-on platformer with
levels in text files, live level editing, sound, saved games and a
settings table, all without the walker. Start in `tools/saltator.c`; its
libraries are listed under `ludus` below.

For a fight seen from above at an angle, read `harena`: one room, waves of
slimes and sporelings, exact replays, and every combat number adjustable
in the game. Start in `tools/harena.c`. With `-hypogeum` it is a
dungeon crawl instead, for one or two players: generated floors with a
key, a gate, a hoist and stairs down.

Short words used in the examples: `p` or `piscina` is a memory arena,
`tabula` the table of settings, `ms` milliseconds since the last frame,
`dt` or `secundae` the same in seconds.

## `nucleus`

### `constitutio`

Settings that the game, plugins and the player can change while it runs,
with undo and saved games.

| Module | What it is for | Start with |
|---|---|---|
| `constitutio` | One table of declared values. Defaults, generators, plugins, hand edits and player progress are stacked in layers, and the highest layer that says something wins. | `constitutio_ansa(tabula, "aura.vis", CONSTITUTIO_FRACTUS, &causa)` |
| `constitutio_valor` | One value with its type, and the rule for which values are allowed. | `constitutio_valor_fractus(0.6f)` |
| `constitutio_acta` | Keeps edits in a file, with undo and redo. | `constitutio_acta_aperire(tabula, CONSTITUTIO_MANUS, volumen, NIHIL, piscina, &causa)` |
| `constitutio_lectio` | Turns the text of plugin files into declarations and values. | `constitutio_plagulas_instituere(tabula, plagulae, n, piscina, &vitia, NIHIL)` |
| `constitutio_additamenta` | Reads plugin files from disk and turns them on for this run. | `constitutio_additamenta_onerare(tabula, viae, viarum, piscina, vitia)` |
| `constitutio_canon` | The schema for plugin files, built into the program. Generated. | `constitutio_canon_textus(piscina)` |
| `constitutio_mores` | Declares the fields of a module's settings struct and keeps the struct up to date. | `constitutio_mores_instituere(tabula, "aura", I, MORES, n, &mores, &causa)` |
| `constitutio_rogatio` | Answers text questions about the table (list, one value, why). | `constitutio_rogationi_respondere(tabula, linea, responsum, capacitas)` |
| `constitutio_tabella` | A panel in the game for choosing settings and changing them while playing. | `constitutio_tabella_mutare(&tabella, I, tempus, piscina)` |
| `optiones_ludi` | Reads the words of the start command. Each part of a game declares its options in a table; reader, defaults and help text all come from it. | `optiones_ludi_legere(partes, n, argc, argv, &causa)` |
| `ludus_servatus` | Saved games: one file per save, written all or nothing, damage detected. | `ludus_servatus_aperire(via, &forma, tabula, piscina, &notitia)` |
| `ludus_exemplaria` | Backups beside a save: a copy before each run writes to it, and the way back when the save is damaged. The player is asked by the game, not here: the walker, the platformer and the hole game all ask "Open this backup?". | `ludus_exemplar_condere(via, &forma)`, `ludus_exemplar_quaerere(via, &forma, piscina, &exemplar)`, `ludus_exemplar_restituere(via, exemplar.via, &forma, piscina, &laesa)`, `ludus_exemplar_tempus_scribere(exemplar.tempus, textus)` |
| `ludus_exemplaria_index` | Internal: which backup files of a save exist, by exact name. | `ludus_exemplaria_enumerare(via, "tuta", piscina)` |
| `ludus_servatus_interna` | Private header: checks a save while holding its lock. | use `ludus_servatus` |

### `pictrix`

The graphics card.

| Module | What it is for | Start with |
|---|---|---|
| `pictrix` | Draws in a window with the graphics card (Metal or Direct3D 11). | `pictrix_creare(piscina, fenestra, &optiones)` |
| `pictrix_notae` | What the graphics layer tells the flight recorder: uploads, shader compiling, waiting for the display, times of the passes. | `pictrix_commentarium_ponere(pictrix, commentarius)` |
| `pictrix_ordo` | Runs the drawing passes of a frame in order and creates the targets between them. | `pictrix_ordo_creare(piscina, pictrix, horologium)` |
| `pictrix_ordo_umbratores` | The shader text of the passes. Generated. | `UMBRATOR_MONSTRATOR_HLSL` |
| `umbratores_conditi` | Keeps compiled shaders on disk, so that later starts are quick. | `umbratores_conditi_legere(sedes, partes, n, piscina, &codex)` |
| `imagines_schirmi` | Pictures with soft edges or glow, drawn over the finished scene: letters, halos, a fade. | `imagines_schirmi_incipere(&im, w, h)`, then `imagines_schirmi_rectangulum(...)` |
| `imagines_schirmi_umbratores` | Its shader text. Generated. | `UMBRATOR_IMAGO_SCHIRMI_METAL` |

### `scaena ludi`

What a game opens at the start, and its controls.

| Module | What it is for | Start with |
|---|---|---|
| `introitus` | Starts the game from `principale`. On the iPhone it waits for the system to give a window, then runs the same function. | `redde introitus_currere(argc, argv, _ludus);` |
| `proscaenium` | Opens window, graphics and gamepad in the right order, and closes them again. | `proscaenium_fenestram_aperire(&p, piscina, &configuratio)` |
| `ligamina` | Binds keys and buttons to named actions: held, or just pressed. | `ligamina_ictum(&l, ACTIO_SALIT)` |
| `baculus_digiti` | A stick under one finger on a touch screen: it starts where the finger lands, a drag steers, a short tap is reported apart. | `baculus_digiti_legere(&b, &dextrorsum, &deorsum)` |
| `moderamen_tactile` | An on-screen gamepad: a stick and buttons under the fingers that report like a real gamepad, so a game's gamepad controls work on a touch screen. | `moderamen_tactile_eventum_accipere(&m, &event, width, height)`, then `moderamen_tactile_haurire(&m, time, &notice)` |
| `moderamen_tactile_pictura` | Draws the on-screen gamepad over the game. | `moderamen_tactile_picturam_pingere(&p, &m, width, height, piscina)` |

### `initia ludi`

What every game needs around its rules: start options, menus, the
player's settings and save slots. The game keeps its own loop and calls
these; sound is in the family `soni_ludi`. [new-game.md](new-game.md) shows them
together.

| Module | What it is for | Start with |
|---|---|---|
| `cursus_ludi` | The start options every game shares (window size, hidden test runs, pictures at given frames, recording), opening the window with them, and where a player's files live. | `cursus_ludi_initiare(&c, "tiro")`, then `cursus_ludi_pars(&c)` in the option list |
| `index_ludi` | Menu pages: buttons, values and lines of text, the same with keys, mouse and gamepad. | `index_ludi_bullam(&page, COMMAND, "Play")`, then `index_ludi_curare(...)` each frame |
| `mores_ludi` | The player's settings, remembered between runs: sound, music, full screen and the game's own, each one line on a menu page. | `mores_ludi_aperire(&m, via, TABLE, n, &mine, piscina)` |
| `loculi_ludi` | Save slots for a menu page: what is in each, whether it can be opened, emptying one (the old file is kept). | `loculi_ludi_initiare(&l, folder, &form, III)` |

### `lamina`

A picture that stays on the screen.

| Module | What it is for | Start with |
|---|---|---|
| `lamina` | Keeps one rectangle of a pixel table on the graphics card and draws it each frame. It is sent again only when you say it changed; moving it costs nothing. | `lamina_initiare(&l, pictrix)`, `lamina_renovare(&l, table, x, y, w, h, piscina)` on a change, then `lamina_pingere(&l)` each frame |
| `lamina_umbratores` | Its shader text. Generated. | `UMBRATOR_LAMINA_HLSL` |

### `textus`

Text from real font files, in Japanese first, with readings, English
under the words a player has found and sounds over the letters learned.

| Module | What it is for | Start with |
|---|---|---|
| `loquela` | A character speaks: one line in a bubble over the head, letter by letter. | `loquela_dicere(&l, text, words, n, w, h)`, then `loquela_gradui` and `loquela_pingere` |
| `dictum` | Lays out one marked line (`[id\|written\|reading]`). Learning a word never moves the line. | `dictum_componere(&d, text, words, n, &form, piscina)` |
| `dicta_tabula` | Reads words and lines from two TSV files. | `dicta_tabulam_legere(&t, words, lines, &bad, piscina)` |
| `kana` | Hiragana and katakana: which letters make one sound, and what a player has learned of them. | `kana_unitas(text, at, &known, &unit)` |
| `eruditio` | The one list of letters and words a player has learned, per language, with the order letters were found and how often each was practised. Saved in `possessiones`. | `eruditio_signum_discere(&e, LINGUA_IAPONICA, sign)`, `eruditio_verbum_discere(&e, LINGUA_IAPONICA, id)` |
| `bulla` | Draws the speech bubble and its tail. | `bulla_pingere(&b, pixels, w, h, piscina)` |
| `glyphotheca` | Keeps drawn letters for reuse. | `glyphotheca_initiare(&g, piscina, n, bytes)` |
| `runae_linea` | Where a line of any script may break (Unicode). | See `runae_linea.h` |
| `runae_linea_tabulae` | Its tables. Generated. | `RUNAE_LINEA_PRIMUS` |
| `fusura` | Reads OpenType and TrueType fonts. | See `fusura.h` |
| `lineamenta` | Outlines made of lines and curves. | See `lineamenta.h` |
| `atramentum` | Fills outlines with exact coverage, the same bits on every computer. | `atramentum_pingere(&a, &outline, num, den, 0, piscina)` |

### `statua`

3D models and drawing them.

| Module | What it is for | Start with |
|---|---|---|
| `statua` | A 3D model with its skeleton and animations, and its pose at a moment. | `statua_positura(statua, cyclus, tempus, matrices)` |
| `statua_pictura` | Draws models on the processor, without a graphics card. | `statua_scaenam_pingere(locatae, n, &visus, latitudo, altitudo, &exitus, piscina)` |
| `statua_glb` | Reads a GLB model file. | `statua_glb_legere(octeti, piscina)` |
| `statua_glb_scriptor` | Writes a model as a GLB file. | `statua_glb_scribere(statua, tituli, piscina)` |
| `statua_structor` | Builds a model from triangles, boxes and other shapes in code. | `statua_structor_capsa(s, materia, imum, mensura)` |
| `statua_concursus` | Finds places where two faces of a model lie almost on top of each other and would flicker. | `statua_concursus_quaerere(piscina, statuae, n, 0.03f, 0.05f, inventi, summum, &memoria)` |
| `statua_mensura` | Measures a model, scales it to a height and finds an animation by name. | `statua_cyclum_invenire(statua, "run", NIHIL)` |
| `statua_iunctio` | Joins several models into one. | `statua_coniungere(basis, addendae, n, piscina)` |
| `statua_copia` | Copies a finished model into one compact block, so the memory its builder used can be freed. | `statua_copiare(statua, communia, n, piscina)` |
| `statua_textus` | Gets a finished model ready for the graphics card on a worker thread, so uploading it takes less time in a frame. | `statua_texere(statua, piscina)` |
| `statua_locatae` | The list of everything to draw this frame. | `statua_locatae_addere(l, &locata)` |
| `statua_praeparatio` | Hands new models to the graphics card a few per frame, nearest first. A model in view never waits. | `statua_locatas_paulatim_parare(l, sp, &oculus, latitudo, altitudo, &mores, &numeri)` |
| `statua_pictrix` | Draws placed models with the graphics card: light, shadows, sky, fog, water. | `statua_pictrix_creare(piscina, pictrix, pictiones)` |
| `statua_pictrix_umbratores` | The shader text for models. Generated. | `UMBRATOR_PLANUS_HLSL` |
| `stereometria` | Vectors, rotations and matrices. | `stereometria_vector(x, y, z)` |

### `lux`

Lamps and the light that walls give back. All of it is off until a game asks for it. Pictures and timings without the game: `bin/lumen`.

| Library | What it does | First call |
| --- | --- | --- |
| `focus_electio` | Many lamps, eight drawn: picks the nearest and strongest, fades the last one in and out, lets four of them cast soft shadows. Also the flicker of candles, torches and fires. | `focus_eligere(omnes, numerus, locus, maximum, electi, indices)` |
| `lumen_campi` | Outdoor fires and lanterns at night: light, soft shadows and bounced light in a box that travels with the player without visible jumps. By day it does nothing. | `lumen_campi_accendere(l, series, serierum, locus, nox, tempus, &lux)` |
| `statua_lucens` | Finds what glows in a model (flame, crystal, gem) and makes lamps of it, so nobody describes them twice. | `statua_lucens_legere(statua, fontes)` |
| `lux_cellae` | Turns placed models into small coloured cells, for light rays. | `lux_cellas_struere(piscina, locatae, numerus, &arca)` |
| `lux_memoria` | Bounced light worked out once per room; each frame only adds the lamps up at their present strength, so flicker costs almost nothing. | `lux_memoriam_creare(piscina, cellae, &reticulum, &petitio)` |
| `lux_resultans` | Brings that light to the graphics card, or works it out there every frame with radiance cascades. | `lux_resultantem_currere(r, &petitio, &colores)` |
| `lux_resultans_umbratores` | The shader text for it. Generated. | `UMBRATOR_RADII_HLSL` |

### `mathematica`

| Module | What it is for | Start with |
|---|---|---|
| `mathematica` | Sine, cosine, arctangent, power, exponential and logarithm with the same bits on every machine. For generated worlds and physics. | `mathematica_sinus(angulus)` |

### `particulae`

| Module | What it is for | Start with |
|---|---|---|
| `particulae` | Small short-lived things: dust, snow, leaves, sparks. | `particulae_emittere(p, &recepta, x, y, z, n, NIHIL)` |

### `auditus`

| Module | What it is for | Start with |
|---|---|---|
| `mixtura` | Mixes many sounds into one stream, with volume, position and loops. | `mixtura_creare(piscina, &forma)` |
| `auditus` | Plays the mix through the computer's sound output. | `auditus_aperire(mixtura, &forma, piscina)` |

### `musica`

Music as written notes. A game normally uses `sonus_musicus`, which uses
these.

| Module | What it is for | Start with |
|---|---|---|
| `carmen` | A piece of music, read from the song book `carmina.stml`. | `carmina_invenire(&liber, titulus)` |
| `carmina_infixum` | The song book inside the program (generated; `carmen` reads it). | |
| `cantus` | A tune as notes and rests, and when each one sounds. | `cantus_legere` |
| `acordum` | Chords. | `ACORDUM_MAIOR` |
| `comitatus` | An accompaniment made from chords. | `comitatus_acorda_legere` |
| `cantor` | Plays a piece note by note while the program runs. | `cantor_incipere(cantor, carmen, 0)` |
| `concentus` | The players: hands out voices and sends the notes to the mixer. | `concentus_creare(piscina, &forma, &exitus)` |

### `moderamen`

Gamepads. A game normally uses `proscaenium` and `ligamina`, which use
these.

| Module | What it is for | Start with |
|---|---|---|
| `moderamen` | What a gamepad reports: sticks, triggers, buttons, connected or not. | `moderamen_lectio_bulla(&lectio, MODERAMEN_BULLA_INFERA)` |
| `moderamen_fictum` | A pretend gamepad played from a line of text, for tests. | `moderamen_fictum_ponere(&f, "1 0 0 0 0 2")` |
| `itinerarium` | A tour through a game played by the computer: named stops, walking to a place, waiting, checking, pictures. | `itinerarium_legere(piscina, textus, &linea)` |
| `moderamen_fons` | Reads the real gamepads of this computer. | `moderamen_fons_aperire(&moderamen, piscina, FALSUM)` |
| `moderamen_fons_forma` | Converts each system's numbers into one common form. | `moderamen_forma_axis(valor)` |
| `moderamen_fons_xinput` | The testable half of the Windows reader. | `moderamen_xinput_lectio(&status)` |
| `moderamen_instrumentum` | The testable half of the `bin/moderamen` tool. | `moderamen_instrumentum_linea(&notitia, &identitas, initium, linea)` |
| `moderamen_frons` | Silences gamepads while the game's window is not in front. | `moderamen_frons_haurire(&frons, &moderamen.anulus, in_fronte, &notitia)` |
| `moderamen_intentum` | Turns a reading into what the player wants: a direction and actions. | `moderamen_intentum(&lectio)` |
| `moderamen_introitus` | The one entrance through which every reading comes in. | `moderamen_initiare(&moderamen)` |
| `moderamen_lusor` | Treats all connected gamepads as one player. | `moderamen_lusor_intentum(&lusor)` |
| `moderamen_sedes` | Remembers which gamepad sits in which seat. | `moderamen_sedilia_assidere(&sedilia, &identitas)` |
| `moderamen_stml` | Saves recorded gamepad input as a file and reads it back. | `moderamen_legere_stml(textus, piscina, intern)` |
| `moderamen_zona` | Ignores small stick movements near the centre. | `moderamen_zona_applicare(&lectio, zona)` |

### `solum`

| Module | What it is for | Start with |
|---|---|---|
| `mundus_solum` | A map of where a body can walk, stand and swim, made from a level model. | `mundus_solum_struere(locus, piscina)` |

### `collisio`

Moving boxes among boxes: geometry only, no gravity and no drawing.

| Module | What it is for | Start with |
|---|---|---|
| `collisio` | Moves a box, stops it at walls and floors, carries it on moving platforms. | `collisio_movere(&corpus, capsae, numerus, motus, FALSUM, &effectus)` |

### `opera`

Time, background work, and tools for testing a running game.

| Module | What it is for | Start with |
|---|---|---|
| `opifices` | Runs work on background threads, with no shared memory. The threads run one step below the game, so a busy computer does not hold up a frame; while the game waits for them they run at normal level. This is set on Windows only: macOS does it by itself, and a lower class there gave no clear gain (numbers in lib/opifices.worklog.md). | `opifices_mittere(o, opus, &ingressus, octeti, memoria)` |
| `commentarius` | The flight recorder: notes how long every part of every frame takes, on every thread and on the graphics card, and saves the seconds around a slow frame. | `commentarius_creare(&optiones, piscina)`, then `commentarius_quadrum(c)` once per frame |
| `commentarius_graphum` | Draws the last frames as a small graph over the game, slow ones red, with the last cause. | `commentarius_graphum_pingere(c, tabula)` |
| `commentarius_lectio` | Reads those files: causes, slow frames, what ran in one frame. Used by bin/commentarius. | `commentarius_legere(via, piscina)` |
| `commentarius_onus` | Tells the recorder how busy the computer is, and how much of that is other programs. Asks on a background thread. | `commentarius_onus_curare(&onus, commentarius, opifices)` |
| `commentarius_pagina` | The timeline page of bin/commentarius pagina. Generated. | `COMMENTARII_PAGINA` |
| `memoriale` | Records a play session so that it can be replayed or filmed again later: raw keys and gamepad, the length of every step, the path, what happened, and a copy of the save it started from. One folder per session; the disk is written on a background thread. Bookmarked sessions are kept, old others are deleted. | `memoriale_creare(&optiones, piscina)`, `memoriale_incipere(m, save)`, then `memoriale_gradus(m, ms)` and `memoriale_curare(m)` each step |
| `stamen` | Threads and locks, the same on every system. Used by `opifices`. | `stamen_incipere(functio, ctx)` |
| `auscultator` | A local port on which a running game can be asked things. | `auscultator_creare(via_portus)` |
| `captura` | Saves pictures of a running game when asked or at set frames. | `captura_petitioni_respondere(&c, scriptor, ctx)` |
| `passus_fixus` | Counts time in frames, so that a test run is always the same. | `passus_fixus_promovere(&p)` |
| `horologium_ludi` | The game clock: when the next frame starts, equal steps, frame statistics. | `horologium_ludi_quadrum(&h, &ms)` |
| `acta_ludi` | Records what the player wanted at each step and plays it back. | `acta_ludi_addere(&acta, &voluntas)` |
| `rogationes` | Gives a game its own question words on the local port. | `rogationes_curare(&r)` |
| `insomnia` | Asks macOS not to slow a hidden run down; does nothing elsewhere. The window code holds it by itself while a hidden window is open. | `insomnia_ponere("game", VERUM)` |
| `signatura` | Hashes the state of a game into a few named numbers, so that two runs can be compared step by step. | `signatura_addere(&s, part, &data, bytes)`, then `signatura_scribere(&s, line, sizeof line)` |

### `res`

| Module | What it is for | Start with |
|---|---|---|
| `bibliotheca_rerum` | Finds models and sounds that live outside git. | `bibliotheca_rerum_invenire(&b, collectio, via, NIHIL, exitus, mensura)` |
| `bibliotheca_rerum_index` | The list of those files with origin and licence, and a check against the disk. | `index_rerum_iudicare(index, radix, piscina, &causa)` |

## `supellex`

### `mundus`

A character in a level.

| Module | What it is for | Start with |
|---|---|---|
| `mundus` | Bodies that walk, jump, climb and swim on the ground. | `mundus_gradi(&mundus, dt)` |
| `mundus_locus` | Places things in a level from a level file. | `mundus_locus_legere(textus, piscina)` |
| `mundus_ostia` | Doors that lead from the level into a picture scene. | `mundus_ostia_legere(volumen, locus, piscina)` |
| `scaena_titulus` | The rule for a valid scene name. | `scaena_titulus_validus(titulus)` |
| `mundus_forma` | Fits a model to a body: scale, and which animation for which state. | `mundus_forma(statua, piscina)` |
| `mundus_oculi_situs` | Places the camera behind a body and keeps it out of walls. | `mundus_oculum_ponere(&mundus, 0, altitudo, &situs, &oculus)` |
| `mundus_lusor` | The character that the player controls, with its camera. | `mundus_lusor_gradi(&l, dt)` |
| `mundus_lusor_constitutio` | Camera settings of that character in the settings table. | `mundus_lusor_constitutio_instituere(tabula, &l.mores, &causa)` |

### `tormentum`

| Module | What it is for | Start with |
|---|---|---|
| `tormentum` | A character throws itself to a far target: the arc, countdown and flight. | `tormentum_incipere(&t, x, y, z, facies)` |
| `tormentum_lusor` | Aiming, high camera and buttons for the player's character. | `tormentum_lusor_curare(&i, &l, dt)` |
| `tormentum_lusor_constitutio` | Its settings in the settings table. | `tormentum_lusor_constitutio_instituere(tabula, &i.mores, &causa)` |

### `unda`

| Module | What it is for | Start with |
|---|---|---|
| `unda_lusor` | Surfing on a wave of earth: twice running speed over any ground, up cliffs and across water. Works in any game built on `mundus_lusor`. | `unda_lusor_incipere(&u, &l)`, `unda_lusor_curare(&u, &l, dt)` |
| `unda_lusor_constitutio` | Its settings (`unda.*`) in the settings table. | `unda_lusor_constitutio_instituere(tabula, &mores, &causa)` |
| `unda_pictura` | The wave itself: slabs of earth, sand, rock, snow or water that burst up along the path, the long boulder under the feet, and the crest left at the end. | `unda_picturam_gradui(p, &u, genus, dt)` |
| `unda_scintillae` | The charge made visible: glowing shards circle the rider, more and closer as the charge grows, with a golden ring when it is full. | `unda_scintillas_gradui(s, &u, x, y, z, altitudo, dt)` |
| `unda_positura` | The surfing pose for any character: sideways, knees bent, arms out, with a throw and a landing. | `unda_posituram_locare(p, &u, &locata)` |

### `circuli_undae`

| Module | What it is for | Start with |
|---|---|---|
| `circuli_undae` | Rings to surf through: an invisible second surfer rides ahead under the same rules and rings are laid where it went, gold ones on the arc of its charged jump. Keeps the combo, its timer and multiplier, and the score. | `circuli_undae_curare(&c, &nota, &u, &l, dt)` |
| `circuli_undae_constitutio` | Its settings (`circuli.*`): rings on or off, combos on or off, how far apart the rings stand, how long the timer is. | `circuli_undae_constitutio_instituere(tabula, &mores, &causa)` |
| `circuli_pictura` | The rings themselves: glowing blue and gold hoops that grow in, pulse when next, and burst into sparks when taken. | `circuli_picturam_locare(p, &c, index)` |
| `circuli_nota` | A character's best score and longest combo as one line of text for the save. | `circuli_notam_legere(&nota, linea)` |
| `circuli_dux` | An automatic rider that follows the rings and makes the charged jumps, for tests and films. | `circuli_dux_agere(&d, &c, &u, &l)` |

### `aliger`

| Module | What it is for | Start with |
|---|---|---|
| `aliger` | How a pedal-powered flapping machine flies and rolls: diving gains speed, climbing spends it, pedalling beats the wings and climbs for as long as you like. Tree crowns push it aside. Numbers only, no picture. | `aliger_gradi(&a, &campus, &voluntas, dt)` |
| `aliger_constitutio` | Its settings (`aliger.*`) in the settings table. | `aliger_constitutio_instituere(tabula, &mores, &causa)` |
| `aliger_lusor` | Puts the player's character on the machine: getting on and off, the stick, the camera. Works in any game built on `mundus_lusor`. | `aliger_lusor_evocare(&u, &l)`, `aliger_lusor_curare(&u, &l, dt)` |
| `aliger_statua` | Moves the parts of the machine's model: wings, wires, pedals, wheels, handlebar, tail. | `aliger_statuam_locare(p, &aliger, y, &locata)` |
| `aliger_vocatio` | Brings the empty machine to its owner from behind: it rolls where the ground allows, and flies in where it does not. | `aliger_vocationem_incipere(&v, &a, stat, &campus, x, y, z, facies, unde)` |
| `arborum_comae` | Turns tree models into soft bodies, measured from their own shape, so something flying brushes off the leaves. Low shrubs are ignored. | `arborum_comae_colligere(&c, locatae, n, x, z)`, `arborum_comae_tangere(&c, x, y, z, radius, &normalis, &altum)` |
| `sessor_positura` | Seats any character on any vehicle: hips on the saddle, feet on the pedals, hands on the handlebar. | `sessor_posituram_locare(p, &sedes, facies, &locata)` |

### `charta`

Maps drawn by hand on old paper. Knows nothing about any world.

| Module | What it is for | Start with |
|---|---|---|
| `charta_stilus` | Ink lines that tremble a little, washes, and the paper itself. A picture may be a window into a bigger sheet, so pieces join without a seam. | `charta_creare(piscina, latitudo, altitudo, semen)`, then `charta_fenestram_ponere(c, x0, y0, l, a)` for a piece |
| `charta_signa` | The signs of the map: mountains, trees, rocks, castle, camp, cave, compass rose. | `charta_signum(c, CHARTA_SIGNUM_PICEA, x, y, altitudo, semen)` |
| `charta_notitia` | What a traveller knows of a square map: unknown, seen from afar, visited, something found there. Packs into a save as one short line. | `charta_memoriam_condere(&m, &notitia, semen, insula)`, `charta_memoriam_reddere(&m, semen, insula, &notitia)` |

### `conclave`

The inside of a house as a small world of its own. The plan is plain data: the size of the house, its door and windows and its trade decide what stands where, where light comes from and how the camera looks. It knows no town and no style.

| Module | What it is for | Start with |
|---|---|---|
| `conclave` | Lays out a room: things, lamps, steps, the spot where you enter. The same house always gets the same room. `conclave_iudicare` counts mistakes and must say 0. | `conclave_petitio_ordinaria(&p); conclave_disponere(&p, &c)` |
| `conclave_visus` | How a room is seen and walked: the camera (its kind is part of the plan), the light for this hour, the walkable floor. | `conclave_oculum_ponere(&c, x, y, z, ratio, &oculus)` |
| `conclave_lumen` | The light of a room: soft lamp shadows and light coming back from the walls, prepared on a worker thread; one brightness setting. | `conclave_lumen_accendere(l, &c, &status, ad, claritas, &lux)` |
| `conclave_forma` | Small shapes that styles build furniture from. | `conclave_capsa(&f, color, t0, t1, y0, y1, d0, d1)` |

### `munia`

What the places of a village are for. A place is plain data: what it needs, what it gives, where it likes to stand, who works there and how, and which traces the work leaves. It knows no town and no shapes, so the same well or bakery can be dressed in any style.

| Module | What it is for | Start with |
|---|---|---|
| `munia` | Picks the best spot for each place, lays out its parts, checks once that everything it needs comes from somewhere, and writes the daily errands. Places and supplies can be switched off while a game runs. | `munia_struere(piscina, &petitio)` |

### `areolae`

Divides any outline, holes included, into evenly sized cells that share their borders. It draws nothing and does not know what the cells are for: vines use the borders for stems, and a village could use them for lanes and plots.

| Module | What it is for | Start with |
|---|---|---|
| `areolae` | Evenly spread points, the cell around each point, and one net of corners and borders. Some cells can be made larger. | `areolae_ambitum_addere(forma, puncta, n, AREOLAE_ADDIT)`, then `areolae_facere(piscina, forma, &mores)` |

### `pampinus`

Vines with leaves, flowers and berries that fill any shape and never overlap. The method follows Lingdong Huang's description of [Non-overlapping floral patterns](https://www.media.mit.edu/projects/non-overlapping-floral-patterns/overview/) (MIT Media Lab); the code is our own.

| Module | What it is for | Start with |
|---|---|---|
| `pampinus` | The vines as lines only, one thing in each cell. | `pampinus_facere(piscina, rete, &mores)` |
| `pampinus_charta` | Draws them in ink on a `charta`. On stone, `lapis_faciem_caelare` cuts the same lines. | `pampinum_in_charta_ducere(c, pampinus, &mores, x, y)` |
| `pampinus_ora` | The border of a square sheet, made once and drawn into any window of it. | `pampinus_oram_facere(piscina, &mores, NIHIL)` |

`tools/pampinus.c` makes three example pictures: `pampinus ora` (a border around a finished map), `pampinus littera` (the initial of Psalm 1) and `pampinus lapis` (a carved stone).

### `muri`

Stone walls that fall into ruin. They know nothing of castles.

| Module | What it is for | Start with |
|---|---|---|
| `muri` | One wall, stone by stone, and how it falls down over the ages. | `muri_struere(piscina, &consilium, &praecepta, altitudo, datum)` |
| `muri_arcus` | Round arches of wedge stones over doors, windows and lanes, and the exact shape of every cut stone. Off unless the plan asks for them. | fill `MuriConsilium.arcus`; `muri_lapidis_partes(murus, cellula, partes, maximum)` |
| `muri_anguli` | Corner stones that alternate long and short, straight sides at doors and windows, and a solid shape per stone. Off unless asked for. | set `MuriPraecepta.angulares`; `muri_partis_solidum(murus, &pars, stratum, contractio, &solidum)` |
| `muri_pes` | Walls on a slope: level courses, foot stones cut to the ground on each side of the wall, one level top if asked. Off unless asked for. | set `MuriPraecepta.pes`; `muri_humus(murus, linea, s)` |
| `muri_statua` | Turns a ruined wall into a model. A house nobody enters can leave out what is never seen (`MuriStatuaMateriae.clausura`): about a quarter of the triangles. | `muri_statua_murum_longinquum_addere(s, materia, murus, &facies)` |
| `muri_materia` | The stone and brick textures. | `muri_materia_generare(piscina, petra, tegula, semen, &materia)` |
| `muri_aureum` | Reads the reference walls that the tests compare with. | `muri_aureum_legere(piscina, via, &aureum)` |

### `orbis`

| Module | What it is for | Start with |
|---|---|---|
| `orbis` | The coarse shape of a generated world: land, sea, height, rivers, lakes. | `orbis_mundus(semen)` |
| `orbis_alveus` | River beds and banks: how a river shapes the ground near it. | `orbis_alveos_parare(piscina, aqua, libra, flumina)` |
| `orbis_cataractae` | Where a river of the island runs down a stepped schist waterfall, and how far the ground sinks under the rock there. | `orbis_cataractas_eligere(piscina, flumina, loca, locorum)` |
| `orbis_flumen` | Rivers as smooth lines with a width and a water level, with stepped falls. | `orbis_flumina_computare(piscina, &mundus, aqua)` |
| `orbis_insula` | A whole island built in the order the rocks formed: granite range, schist flanks, one volcano with a crater lake, tuff ravines. Says which rock is where. | `orbis_insulam_creare(piscina, &mundus, latus)` |
| `orbis_insulae_loca` | Where the big rock shapes stand on such an island: schist fins, ridges and waterfalls, granite domes, spires, tors and mountain bowls (whose hollow it also digs). | `orbis_insulae_loca_schisti(insula, aqua, loca, capacitas)` |
| `orbis_taenia` | The river water as triangles for the renderer. | `orbis_taenias_facere(piscina, flumina)` |
| `orbis_viae` | A road network between the places people go to: least-effort ways over slopes, fords, bridges and passes that join up, from busy road to footpath. Whole numbers only; it reads a height table and changes no ground. | `orbis_vias_computare(piscina, &terra, &mores, fines, n)` |
| `orbis_viae_condita` | Keeps a computed road network as bytes, with a fingerprint of the land and places it came from, so that later starts are quick. | `orbis_vias_ex_octetis(piscina, octeti, signum)` |

### `terrenum`

| Module | What it is for | Start with |
|---|---|---|
| `terrenum` | Generated ground from a seed: height, material and colour at any point. | `terrenum_regio(semen, plaga)` |
| `terrenum_hedera` | Ivy and moss on tuff walls, only in closed, shady ravines. | `terrenum_hederam_struere(&regio, &moles, semen, piscina, &umor)` |
| `terrenum_longinqua` | The far land around the near tiles, in less detail. | `terrenum_longinqua_creare(&regio, radius, piscina)` |
| `terrenum_moles` | Solid rock faces on steep ground. | `terrenum_molem_struere(&regio, x0, z0, latus, &forma, piscina, &exitus)` |
| `terrenum_petra` | Which rock is at a place, schist or granite. Plants and water can ask it too. | `terrenum_petrae_confinium(&petrae, punctum)` |
| `terrenum_statua` | A piece of ground as a model. | `terrenum_statuam_struere(&regio, x0, z0, latus, passus, piscina)` |
| `terrenum_tesserae` | Endless ground: builds tiles near a point and drops distant ones. | `terrenum_tesserae_creare(&regio, pictura, gressus, piscina)` |
| `terrenum_tofi_loca` | Test lands that tuff makes: a ravine, a spur, a slab hill with springs, a sunken road. | `terrenum_tofi_locum_ponere(TERRENUM_TOFI_VALLIS, &regio, &locus)` |
| `terrenum_graniti_locus` | A test valley with the big granite shapes at full size. | `terrenum_graniti_locum_ponere(&regio, &locus)` |
| `terrenum_tofi_solum` | Lets tuff decide what grows: dry tops, damp ravine floors. | `terrenum_tofi_regioni_dare(&tofus, &regio)` |
| `terrenum_tofus` | Tuff on steep ground: level hard and soft beds, fallen blocks, sand at the foot. | `terrenum_tofum_struere(&tofus, &campus, x0, z0, latus, labor, piscina, &exitus)` |
| `terrenum_umor` | Moss in the gaps of schist cliffs, wet streaks, and small springs. | `terrenum_umorem_struere(&regio, &petrae, &moles, piscina, &umor)` |
| `terrenum_viae` | Roads in the ground: level across, cut into the uphill side, banked on the downhill side, never steeper than the land forces them. Gives `terrenum` the nearest road at any point, and it colours the road and keeps plants and stones off it. | `terrenum_vias_parare(piscina, &regio, viae, x0, z0, latus)`, then set `regio.via` |
| `terrenum_vivum` | Keeps near tiles, far land and horizon ready around a moving player. | `terrenum_vivum_parare(&v, &regio, radius)` |

### `viae_opera`

| Module | What it is for | Start with |
|---|---|---|
| `viae_opera` | What a road needs where it meets water, and its milestones: stone arch bridges for carts, timber bridges for mule tracks, stepping stones at fords, a Roman column with its number. Each comes as a picture and a plain shape to walk on. | `viae_pontem_struere(piscina, &transitus, texturae, &opus)` |

### `viatores`

| Module | What it is for | Start with |
|---|---|---|
| `viatores` | Travelers on the roads as a timetable: who is where at which hour of the game year. Nothing is stepped or saved, so sleeping through the night moves them on. Draws nothing. | `v = viatores_creare(piscina, viae, longitudines, pondera, n, semen, 48)`, then `viatores_iter` and `viatores_locus` |

### `orbis_terrenum`

| Module | What it is for | Start with |
|---|---|---|
| `orbis_terrenum` | Lets the coarse world shape the generated ground: height, lakes, rivers and biomes. Also gives an island its climate: warm south coast, cool north and mountains. `orbis_terrenum_insulam_parare` takes the shape from `orbis_insula` instead, and `orbis_terrenum_saxa_dare` then puts schist and tuff where that island has them. | `orbis_terrenum_parare(piscina, &mundus, latus, &regio, &vitium)` |

### `oppidum_situs`

| Module | What it is for | Start with |
|---|---|---|
| `oppidum_locatio` | Places a town in the world and turns it to one of 16 directions. The only spot where town axes and world axes meet: points, statues, sun and ground height. | `oppidum_locatio(x, z, libra, directio)` |
| `oppidum_situs` | Where hill towns could stand on a generated island: finds places, scores each one (slope, tower knob, cliff, tuff, water, road, fields) and gives the direction the town goes down. The town generator still has to judge the place. | `oppidum_situs_quaerere(piscina, &terra, &mores, tenentur, numerus, loca, capacitas)` |

### `pictura_qualitas`

| Module | What it is for | Start with |
|---|---|---|
| `pictura_qualitas` | Reads one line of words into rendering quality: picture scale, shadow size, texture size and so on. For the tools' `-qualitas`. | `pictura_qualitatem_legere(textus, &qualitas)` |
| `pictura_constitutio` | Picture settings: rooms, dungeon sharpness, night lamps (`pictura.nox`), and the "Potato" picture as one shared setting, off by default: a simpler picture for slow machines, same game. | `pictura_constitutio_instituere(tabula, &mores, &causa)` |

### `gramen`

| Module | What it is for | Start with |
|---|---|---|
| `gramen` | Grass for one tile of ground, as a single model. | `gramen_copia(&regio, x, z, altitudo, clivus)` |

### `arboretum`

| Module | What it is for | Start with |
|---|---|---|
| `arboretum` | The tree and boulder models that generated ground uses, for each season. | `arboretum_genus_gignere(&a, piscina, genus, tempus)` |

### `aura`

| Module | What it is for | Start with |
|---|---|---|
| `aura` | Weather that changes slowly: clouds, rain, snow, wetness, wind. | `aura_gradi(&aura, dt)` |
| `aura_constitutio` | Weather settings in the settings table. | `aura_constitutio_instituere(tabula, &mores, &causa)` |
| `aura_lux` | Applies the weather to the light, fog and drawn clouds. | `aura_in_lucem(&aura, &nubes, &lux)` |

### `acies`

| Module | What it is for | Start with |
|---|---|---|
| `acies_visus` | Depth of field around the character: strength, looking far, looking up. | `acies_visus_in_lucem(&status, &lux)` |
| `acies_visus_constitutio` | The blur strength in the settings table. | `acies_visus_constitutio_instituere(tabula, &mores, &causa)` |

### `cadentia`

| Module | What it is for | Start with |
|---|---|---|
| `cadentia` | How snow, rain and leaves fall: sizes, speeds, numbers. | `cadentia_mores_ordinarii()` |
| `cadentia_constitutio` | Those numbers in the settings table. | `cadentia_constitutio_instituere(tabula, &mores, &causa)` |
| `cadentia_viva` | Snow, rain and leaves falling around the viewer. | `cadentia_viva_curare(&v, &mores, &status, NIHIL, NIHIL, NIHIL, ms)` |

### `diurnum`

| Module | What it is for | Start with |
|---|---|---|
| `diurnum` | Day and night: sun, sky and light for an hour of the day. | `diurnum_status(hora)` |

### `lapides_scripti`

Stones with one character under moss: brush, watch, trace, learn. Try
it with `bin/lapis_scriptus`. G goes to the garden, where every stone
found so far stands and can be traced again (`-hortus -nota all` shows
it full).

| Module | What it is for | Start with |
|---|---|---|
| `ductus` | The strokes of all hiragana and katakana, in order (KanjiVG, CC BY-SA 3.0: credit `DUCTUS_AUCTOR`). | `ductus_invenire(0x304B)` |
| `ductus_tabula` | The stroke data. Generated by `tools/ductus_generare.sh`. | through `ductus` |
| `scalprum` | Judges a hand (or a stick) that follows the strokes. Nobody can fail. | `scalprum_litteram(&s, littera, NIHIL)` |
| `lapis_facies` | The face of the stone as pixels: moss, grooves, glow. | `lapis_faciem_creare(piscina, semen)` |
| `lapis_statua` | The stone as models in a scene, and which character unit is under the mouse. | `lapis_statuam_creare(&l, piscina, facies, semen)` |
| `lapis_ludus` | The course of play: moss, watching, tracing, learned. Reports events for sound and sparks. | `lapis_ludum_incipere(&l, facies, runa)` |
| `lapis_pampinus` | Vines carved around the letter, on a share of the letters; the same letter always has the same vines. The share is one number, `pars`; in the walker it is the setting `stelae.pampini`, 0.25 by default. The work for a new letter is spread over three frames. | `lapis_pampinum_ligare(&o, facies)`, `o.pars = 0.25f`, then `lapis_pampinum_curare(&o)` every frame |
| `lapis_scaena` | One stone in play in a scene, at any place: light in the strokes, sparks, sounds, the rising syllable. | `lapis_scaenam_incipere(&s, runa, FALSUM, origo)` |
| `lapis_natura` | Grass, trees, rocks and clods around the stones, and their light. | `natura_locare(index, &forma, x, y, z, angulus, scala)` |
| `tituli_schirmi` | Smooth text labels over the picture, with a dark band behind them. | `titulum_schirmi_parare(&tituli, &t, "ka", px)` |
| `hortus` | The rules of the garden: where each of the 92 stones stands, walking, choosing one, practice. No pictures. | `hortus_gradi(...)`; see `probatio_hortus.c` |
| `stelae_notae` | Which character each stone of a world holds in this save, how the game picks one for an untouched stone, and the key word that ties a character to its place. | `stelam_aperire(&notae, &eruditio, &id, locus)` |
| `hortus_pictura` | The whole garden for any game that opens and closes it. | `hortum_intrare(p, &eruditio, persona)` |

### `scidularium`

Ring binders with word cards, one book per language. Try it with
`bin/scidularium` (`-usus` lists the controls). There the
lists say what is in the pockets. In the walker (I, or Cards on the
wheel) the pockets show what the player has found: see
`ambulator_nexus_scidulae`.

What is in a book stands in `scidulae/LANGUAGE.stml`: pages, words,
pictures, the sentence on the back, and whether a word is unknown, only
met, or owned. Books so far: Latin, Japanese, Welsh. Another language is
one line in `SCIDULARII_LINGUAE` (`lib/scidularium_visus.c`), the count
in `include/scidularium_visus.h`, and its list. Pictures are plain files in
`rhubarb-assets/assets__communia/scidulae`; replace one and press R.

Covers: `tegumenta/LANGUAGE-1.png`, `-2.png` and so on are line drawings
for the front, `LANGUAGE-angulus.png` one corner (drawn for the top
left), `LANGUAGE-dorsum.png` the small stamp of the spine. Tables: `mensae/NAME-color.png`, with
`NAME-normal.png` and `NAME-roughness.png` if there are any, all of one
size and tiling; T goes through them, `nux` is the
first. A name ending in `-mixta` (`NAME-mixta-color.png`) mixes in a turned
copy to hide the repeat, for stone only. Papers
for the inside of the covers: `chartae/NAME.png`, one sheet per cover,
upright 4:5; P goes through them and the plain dark lining. To try any
picture as a cover: `./tegumentum.sh drawing.png` (`-usus` lists the
keys).

| Module | What it is for | Start with |
|---|---|---|
| `scidularium_liber` | How the book moves: sheets that bend and fall, the cover, dragging a page, which pocket is where. No pictures. | `liber_petere(&liber, 3)`, then `liber_gradi(&liber, seconds)` every frame |
| `scidularium_index` | Reads the list of one book. | `scidularium_indicem_legere(&index, via, piscina)` |
| `scidularium_imago` | Makes the front, the back and the empty pocket of a card as pixels. | `scidulae_frontem_componere(...)` |
| `scidularium_pictura` | Draws table, binder, sheets, and the one card held in front of the eye. | `scidularium_pingere(...)`; see `lib/scidularium_visus.c` |
| `scidularium_visus` | The whole view of the binders, with its keys, gamepad and sounds, for any program that opens and closes it. Which cards are owned comes from the caller. | `scidularium_visum_creare(&v, &options, piscina)`, `scidularium_visum_parare(&v)` once per frame until ready, then `_agere` and `_pingere` |
| `typarium` | Turns a black line drawing into a gold stamp: removes paper grain and specks, makes one solid and one outlined version. | `typarium_facere(&drawing, &options, piscina, &result)`; `bin/typarium` |
| `scidularium_materia` | Leather, wood and tuff for the binder and its table, and the small gold ornaments. | `scidularium_corium_generare(piscina, &image)` |
| `scidularium_opera` | Reads card pictures, covers, papers and tables on background threads, so opening a binder or finding a card does not hold up a frame. | `scidularium_opus_mittere(opifices, &request, files, piscina)`, then `opifices_metere` |
| `scidularium_umbratores` | Their shader text. Generated. | `UMBRATOR_SCIDULARII_FOLIUM_HLSL` |

### `aspergo`

| Module | What it is for | Start with |
|---|---|---|
| `aspergo` | Mist and droplets at waterfalls. | `aspergo_curare(&a, x, z, ventus, ms)` |
| `statua_fluentum` | Reads the flowing water of placed models as river water plus mist sources. | `statua_fluentum_legere(piscina, locatae, numerus)` |

### `heros`

The player figures made by us, and the way their limbs bend.

| Module | What it is for | Start with |
|---|---|---|
| `heros` | The joints of a player figure; takes off cap, pack or stick. | `heros_partes_celare(matrices, HEROS_PARS_SARCINA)` |
| `heros_corpus` | Body proportions of one animal: leg, arm and tail length, widths, head size; bends points of the common body to it. | `heros_corpus_computare(&corpus, &proportiones)` |
| `heros_cunicula` | The rabbit seamstress. | `heros_cunicula(piscina)` |
| `heros_descriptio` | Reads one character file (`heroes/fox.stml`) into a finished figure with all its moves. | `heros_descriptionem_legere(textus, heros_fons_directorii, "heroes", piscina)` |
| `heros_formae` | Tubes, cloth, buttons and raised stars from which player figures are made. | `heros_lineas(f, articulus, genus, x, lineae, n, latera, 0.0f, NIHIL)` |
| `heros_fungus` | The mushroom traveller. | `heros_fungus(piscina)` |
| `heros_gestus` | Writes one move into a character file and leaves the rest as it was. The move editor below uses it. | `heros_gestum_scribere(textus, "attack_1", notae, n, piscina)` |
| `heros_mores` | How one animal carries the shared moves: bouncy, heavy, sneaky, arm swing, lean, tail. | `heros_mores_adhibere(&mores, incessus, phasis, &habitus)` |
| `heros_otia` | Table of short idle moves any character can borrow: look far, stretch, doze off, tap a foot. | `heros_otia_generis("vulpes", &n)` |
| `heros_alopex` | The arctic fox: round furry head, snow goggles, striped scarf, quilted coat with a fur-trimmed hood that goes up and down, laced boots. Parts only; the figure is `heroes/arctic_fox.stml`, in the game as "Arctic fox". | `heros_alopecis_genus()` |
| `heros_salamandra` | The salamander smith: glowing spots, long tail, ember creature, shovel and poker; in the game as "Salamander smith". | `heros_salamandra(piscina)` |
| `heros_suricata` | The meerkat: striped shirt, sailor collar with hood, whistle, very wide cloth trousers, telescope. Parts only; the figure is `heroes/meerkat.stml`, in the game as "Meerkat lookout". | `heros_suricatae_genus()` |
| `heros_draco` | The dragon wizard: crooked hat, gold glasses with colored lenses, starry robe, denim jacket, striped tail, staff with a lantern. Parts only; the figure is `heroes/dragon_wizard.stml`, in the game as "Dragon wizard". | `heros_draconis_genus()` |
| `heros_unicornis` | The unicorn: spiral horn, crown, long rainbow braid, floor-length gown with wide striped sleeves, apricot cape with a train. The gown is woven with little flowering plants after the Unicorn Tapestries. Gown and cape are cloth; attacks are made with the horn. Parts only; the figure is `heroes/unicorn.stml`, in the game as "Unicorn". | `heros_unicornis_genus()` |
| `heros_motus` | Every animation the walker and the dungeon ask for. | `heros_motus_addere(statua, piscina)` |
| `heros_pannus` | The loose clothes of the player's figures as cloth (the raccoon's, fox's and mushroom's jacket, the rabbit's long skirt): which joints and limb sizes. | `heros_pannus_creare(piscina, statua, tituli)` |
| `heros_officina` | Watches one character file and rebuilds the figure when it is saved, while the game runs. | `heros_officina_curare(o, ms)` |
| `heros_partes` | The ready parts of every figure by name ("vulpes.cauda"), for any other animal to borrow. | `heros_partem_invenire("vulpes.cauda", XII, &genus)` |
| `heroes_infixi` | The text of all `heroes/NAME.stml` sheets inside the program, written by `tools/heroes_infigere.sh`; run it again when a sheet changes. | `heroes_infixi()` |
| `heros_plagula` | Hands our own figures to the games as if they were model files. | `heros_plagula("statuae/fox-remade.glb", piscina)` |
| `heros_procyon` | The raccoon wizard. | `heros_procyon(piscina)` |
| `heros_vestiarium` | The wardrobe: fits any garment, hat or goggles to any animal by measuring both bodies, and tells cloth what kind of garment it is. | `heros_vestem_aptare(&aptatio, &vestis, &scissa, &nova, &corpus)` |
| `heros_vulpes` | The fox tinkerer. | `heros_vulpes(piscina)` |
| `pannus_lusoris` | Lets the player's figure wear its cloth in a game, whichever figure it is now. | `pannus_lusoris_vestire(p, sp, tituli, ms, &l, &velum)` |
| `membrum_flexum` | Bends an arm or a leg so that its end reaches a point. | `membrum_flectere(radix, meta, a, b, polus)` |

### `fumarium`

| Module | What it is for | Start with |
|---|---|---|
| `fumarium` | Smoke from chimneys: slow puffs that rise and go with the wind, stronger or weaker with the fire. | `fumarium_curare(&f, x, z, ventus, ms)` |

### `incola`

People for villages and farms, badgers and crows, built from one recipe of
sizes, clothes and colours.

| Module | What it is for | Start with |
|---|---|---|
| `incola` | Builds a villager from a recipe: townsman, clerk, widow and more. | `incola_struere(&p, piscina)` |
| `incola_fabrica` | The rings, cloths and painted patches of which villagers are made. | `incola_fabrica_creare(piscina, pingere, res)` |
| `incola_instrumenta` | What working villagers hold: bucket, basket, sack, peel, bread, rope. | `incola_instrumenta_creare(piscina)` |
| `incola_motus` | Standing, talking, walking, and the coachman's horn. | `incola_motus_addere(statua, &p, piscina)` |
| `incola_vita` | Where villagers go, when they stop, step aside and chat. Draws nothing. | `incola_vitam_creare(piscina, &rete, semen, 20)` |

### `incola_picta`

| Module | What it is for | Start with |
|---|---|---|
| `incola_faber` | The blacksmith of a town: the homemade smith figure, walking, talking and working at the anvil like a villager. | `incola_fabrum_ponere(&f, &vita->incolae[k], m)` |
| `incola_vita_pictura` | Puts the villagers of `incola_vita` into the scene. | `incola_vitam_locare(pictura, index, x, z)` |

### `motus`

Watching and judging how two-legged figures move. `bin/motus_inspector FIGURE`
lists what is broken in every animation; `-charta OUT.html` writes a page to
watch it from all sides, `-tabula OUT.png` a picture sheet.
`bin/motus_officina heroes/NAME.stml` serves the same page for one character
file, with sliders that change the poses; a walker started with `-figura` and
that file follows.

| Module | What it is for | Start with |
|---|---|---|
| `sceletus` | Finds the joints of any two-legged model; angles, limits, soles, centre of weight. | `sceletus_legere(&s, statua, tituli, piscina)` |
| `motus_acta` | Records a movement frame by frame and works out when each foot stands. | `motus_acta_ex_cyclo(&a, &s, 0, "walk", natura, piscina)` |
| `motus_iudex` | Finds what is broken: backward knees, sliding feet, hands inside the body, jerks. | `motus_iudicare(&acta, vitia, 128)` |
| `vestis_iudex` | Finds a thigh or shin that pokes through cloth. | `vestis_iudicare(&sceletus, matrices, &locatio, &rete, vitia)` |
| `motus_charta` | One HTML page to scrub through the movements from all sides. | `motus_chartam_incipere(&c, &s, "fox", piscina)` |
| `motus_tabula` | One picture of a movement: eight moments from the side and the front. | `motus_tabulam_pingere(&imago, &acta, vitia, numerus, piscina)` |
| `pendula` | Tail, ears, bag and pan swing behind any posture. | `pendula_agere(&p, matrices, &locatio, ventus, dt)` |
| `artus` | Hand to a point, feet onto uneven ground, head towards a target, weight over the feet, within the limits of the joints. | `artus_bracchium_tendere(&s, matrices, 0, meta, 1.0f)` |
| `gressus` | Walking and running worked out from leg length and speed; the standing foot never slides. | `gressum_parare(&g, &s, 1.2f, NIHIL)` |
| `pedes` | Feet follow slopes and stairs under any walking movement: soles tilt, knees bend, the hips follow softly. Looks only. | `pedes_aptare(&p, &s, matrices, &locatio, solum, ctx, in_solo, dt)` |
| `cucullus_lusoris` | Draws the hood of the player's figure up or down and plays the movement between them. | `cucullus_lusoris_aptare(&c, otium, sursum, cum_motu, &l)` |
| `vultus_lusoris` | Turns the head of the player's figure to whoever is talking, smoothly and within its neck limits. | `vultus_lusoris_aptare(v, tituli, ms, &oculi, &l)` |
| `otium_lusoris` | After the player has stood still a while, plays one of the character's own idle moves, never the same twice in a row, and stops at once without a jump. | `otium_lusoris_aptare(o, ms, vacat, &l)` |
| `manus_lusoris` | Lets the player's figure reach for a thing in the world, such as a door handle: the hand goes there smoothly and the elbow follows. | `manus_lusoris_aptare(m, tituli, ms, 0, &ansa, &l)` |
| `lucerna_lusoris` | The lantern a figure carries really gives light at night, without casting shadows: one row per figure that has one. | `lucernam_lusoris_accendere(&q, nox, secundae, &lux)` |

### `sagittarius`

A player figure draws the bow, fitted to its own body.

| Module | What it is for | Start with |
|---|---|---|
| `heros_sagittarius` | A player figure draws the bow: hands follow handle and string, chest turns. | `heros_sagittarium_locare(&s, &arcus, mundi, &locata)` |
| `heros_tractus` | Fits the bow to a figure: measures arms, chest and hat, then picks handle, draw length, chest turn and elbow. | `heros_tractum_metiri(&t, statua, scala)` |

### `motus_figurae`

| Module | What it is for | Start with |
|---|---|---|
| `motus_figurae` | The list of all figures built in code, so that each is checked. | `motus_figuram_struere(0, &figura, piscina)` |

### `pulvis`

| Module | What it is for | Start with |
|---|---|---|
| `pulvis` | Dust, snow or splashes under the feet of any body. | `pulvis_curare(&p, &corpus, PULVIS_TERRA, 0.0f, ventus, ms)` |
| `pulvis_mundus` | Lets `pulvis` read a body from `mundus`. | `pulvis_corpus_mundi(&persona, &corpus)` |

### `pugna`

A fight in a flat room or on real ground: strikes in a combo, dash, stomp,
health, enemies and waves. It draws nothing and gives the same result on every machine.

| Module | What it is for | Start with |
|---|---|---|
| `pugna` | The whole fight, advanced one fixed step at a time. | `pugna_gradi(&pugna, &mores, voluntates, PUGNA_DT)` |
| `pugna_mores` | All combat numbers in one place. | `pugna_mores_ordinarii()` |
| `pugna_constitutio` | The same numbers in the settings table. | `pugna_constitutio_instituere(tabula, &mores, &causa)` |
| `pugna_automaton` | A simple machine player for tests and demonstrations. | `pugna_automaton_voluntas(&pugna, ZEPHYRUM)` |
| `pugna_elementa` | Elements in a fight, whoever brings them. Frost slows, then freezes; a hit on a frozen enemy shatters it, hurts it more and chills its neighbours; ice on the floor chills whoever stands on it. Fire burns over time and spreads; an enemy that dies burning leaves flames. Lightning jumps to four more enemies and stuns. They react: fire on a frozen or chilled enemy is a steam burst, lightning on a burning one explodes, ice carries lightning to everyone standing on it, ice and fire on the floor put each other out. | `pugna_elementa_tangere(&e, pugna, PUGNA_ELEMENTUM_FRIGUS, index, 0.5f)`, `pugna_elementa_maculam_ponere(...)`, then `pugna_elementa_gradi` each step |
| `pugna_solum` | Real ground for the fight, read from the walk table: slopes, cliffs, water. | `pugna_solum_incipere(&s); pugna_in_terra_incipere(&pugna, &mores, &s.terra, I, semen)` |
| `gigas` | The mossy golem boss: boulder, ground slam with waves, sweep, openings, three stages. Works in its own room, in another room, or on hills. | `gigas_incipere(&g, &pugna, &mores, &gigantis, I, semen)`, elsewhere `gigas_ponere` and `gigas_curare` |
| `gigas_mores` | Size, health, warnings and speeds of the golem (`gigas`) and the troll (`trux`), as settings. | `gigas_mores_instituere(tabula, &gigantis, &causa)`, `trux_mores_instituere` |
| `gigantes` | One to three bosses at once: they take turns, keep apart and wake together. The troll clubs a strip, leaps, whirls and charges; a wall stuns it. | `gigantes_ponere(&gg, &pugna, &mores, &truces, II, x, z, ax, az)`, then `gigantes_curare` |

### `merces`

What fights pay for: a purse, a merchant's three offers, bought upgrades and
small helpers. It knows nothing about pictures or about the dungeon, so any
game that uses `pugna` can have it.

| Module | What it is for | Start with |
|---|---|---|
| `peculium` | The purse, the prices, the shop from a seed, and what each item changes on a fighter. The currency is named in one place. | `peculium_tabernam_struere(&p, &mores, semen, profunditas, &taberna)`, then `peculium_emere`; before each step `peculium_augere` |
| `mercatura` | A shop at any place in a world: which ware the player stands at, buying it with one press, and the words to show. | `mercatura_gradui(&m, places, x, z, dt)` each frame, `mercatura_emere` on a press |
| `praeda` | Beaten creatures scatter coins, which fly to a player who comes near. | after `pugna_gradi`: `praeda_gradi(&praeda, &mores, &pugna, PUGNA_DT)` |
| `scidulae_praeda` | When a beaten creature or boss drops a word card, and its flight to the player; never more cards than are still missing. Chances are settings: `scidulae.hostis`, `scidulae.gigantis`, `scidulae.mora`. | after `pugna_gradi`: `scidulae_praedam_gradui(...)`, then `scidulae_praedam_tradere(&s)` says how many arrived |
| `asseclae` | Pets that follow the players and attack awake enemies. | `asseclae_gradi(&a, &mores, numerus, &pugna, &pugna_mores, PUGNA_DT)` |

### `possessiones`

What the player owns in every part of a game: one plain record that the
overworld keeps, a dungeon borrows and gives back, and one file remembers.

| Module | What it is for | Start with |
|---|---|---|
| `possessiones` | The purse, the bought items, the pets and the skill tree, saved between play sessions. Writing happens only when something changed. | `possessiones_aperire(via, piscina, &p, &status)`, later `possessiones_servare(s, &p, tempus)` |
| `possessiones_discrimen` | Names every value that differs between two saves. Used by bin/servata_conferre. | `possessiones_discernere(&a, &b, print, ctx)` |

### `pedisequi`

| Module | What it is for | Start with |
|---|---|---|
| `pedisequi` | Small animals that follow a leader loosely: each wants to go somewhere, the caller moves it over its own ground. Works in the dungeon and in the open world. | `pedisequi_sentire(&c[k], &dux, laxitas, dt)`, `pedisequi_velle(c, numerus, k, &dux, locus, &mores, dt, &vx, &vz)`, then `pedisequi_renuntiare` |

### `personae_ludi`

| Module | What it is for | Start with |
|---|---|---|
| `personae_ludi` | The characters you can play, in the fight room and in the walker: name, model file, reach. | `personam_ludi_invenire("golem")` |

### `ornatus_lusoris`

| Module | What it is for | Start with |
|---|---|---|
| `ornatus_lusoris` | The one change of looks a character can have, such as a hood up or down: one row per character, D-pad down and the command wheel switch it, the save keeps it. The character's own drawing reads `pars`, 0 to 1. | `ornatus_ponere(&o, ornatus_forma("arctic-fox"), saved)`, then `ornatus_gradui(&o, ms)` each frame |

### `gigas_pictura`

| Module | What it is for | Start with |
|---|---|---|
| `gigas_pictura` | Draws the golem, its boulders, ground warnings and waves anywhere; the caller adds dust. | `gigas_picturam_locare(gp, index, pars, mundi)` |
| `gigas_sonus` | The golem's sounds through the caller's ambient sound, quieter with distance. | `gigas_sonum_gradui(&s, &ambiens, &gigas, x, z, 45.0f)` |

### `arcus`

The bow: a straight shot, beside the thrown acorn. It uses the rules of
`iactus`, so its skills are rows in a table too.

| Module | What it is for | Start with |
|---|---|---|
| `arcus` | What one arrow does, and what each of the 21 bow skills changes. | `arcus_sagitta(&base)`, then `arcus_componere(&base, IACTUS_VEXILLUM(ARCUS_IGNEA), &shot)` |

### `ictus`

Skills for the melee swing. The tree has the same shape as those of the
acorn and the bow; `artes` holds the points for all three.

| Module | What it is for | Start with |
|---|---|---|
| `ictus` | The names and one-line descriptions of the 21 melee skills, in the order of the tree. | `ictus_modi_descriptio(ICTUS_FALX)` |

### `pugna_ictus`

| Module | What it is for | Start with |
|---|---|---|
| `pugna_ictus` | What the melee skills do in a fight: longer and wider swings, longer combos, flying blades, the whirlwind, the frost ring, the line of fire, thunder on a slam. Works in the dungeon and in the open world; without skills the fight stays exactly as it was. | set `ictus.lusores[k].modi`, then `pugna_ictus_ante(&ictus, &pugna)` before and `pugna_ictus_gradi(&ictus, &pugna, &mores, &elementa, PUGNA_DT)` after every step |

### `telum`

| Module | What it is for | Start with |
|---|---|---|
| `telum` | Which ranged weapon is in hand and when it shoots: throws that come back one by one, or a bow that is drawn while the button is held and shoots on release. | `telum_manum_gradi(&manus, ...)` once every step, for whoever holds the weapon |

### `artes`

The skill trees of the thrown acorn, the bow and the melee swing. They are one
plain struct without pointers, so a game can keep it beside the purse and carry
it from place to place. A player has one pool of points for all the trees: a
point spent in one is gone for the others until it is given back.
`artes.nodi[player]` is the acorn's tree, `artes.nodi[ARTES_ARCUS(player)]` the
bow's and `artes.nodi[ARTES_ICTUS(player)]` the melee one; `artes.tela[player]`
is the weapon in hand. After reading the saved lines call `artes_conciliare`:
a player who spent more than the pool holds gets every point back, once.

| Module | What it is for | Start with |
|---|---|---|
| `artes` | Points to spend, seven branches of three skills, free respec, eight saved builds with names, a notebook of synergies, and all of it as one line of text. | `artes_incipere(&a)`, `artes_mutare(&a, player, IACTUS_FRIGIDA)`, then `iactus.modi[player] = a.nodi[player]` |
| `artes_tabella` | The screen for it: five pages (acorn, bow, melee, builds, notebook) drawn into a 320 x 180 pixel table, worked with four directions and a few buttons. | `artes_tabella_agere(&t, &a, ARTES_ACTIO_ELIGERE)`, `artes_tabella_pingere(&t, &a, pixels, piscina)` |

### `experientia`

The character's level. Everything beaten gives experience points (XP), and
each level gives one skill point for the shared pool of `artes`. Any part of a
game needs two calls: `experientia_dare` to award XP and `experientia_gradus`
to ask the level. The level is not stored by itself: it is the number of points
earned plus one, so an old save has the level its points deserve.

| Module | What it is for | Start with |
|---|---|---|
| `experientia` | What each monster gives, how much each level needs, the state of the XP bar. One table, all of it settings: `artes.experientia.*` for the monsters, `artes.gradus.primus` and `artes.gradus.crescit` for the curve. | `experientia_dare(&visus, &artes, &mores, EXPERIENTIA_LIMAX, 1)`, `experientia_gradus(&artes)`; after a fight step `experientia_victos_numerare(&pugna, victi)` and `experientia_curare(&visus, &artes, &mores, victi, dt)` |

### `iactus`

A thrown attack that can be changed by modifiers. `iactus` is only numbers
and rules: an attack is a row of numbers (how many, how far, how often it
bounces), and a modifier is a row in a table that changes some of them, so a
new modifier needs no new code. `missilia` makes the thrown things fly.

| Module | What it is for | Start with |
|---|---|---|
| `iactus` | What one throw does, and what each of the 21 skills changes. Every combination works, in any order. | `iactus_componere(&base, IACTUS_VEXILLUM(IACTUS_FINDE), &throw)` |

### `missilia`

| Module | What it is for | Start with |
|---|---|---|
| `missilia` | Thrown and shot things in a fight: flight in an arc or in a straight line, hits, bounces between enemies and off walls, little turrets, and where a throw would land. | `missilia_iacere(&m, &throw, player, x, y, z, ground, dx, dz)`, then `missilia_gradi` after `pugna_gradi` |

### `lampyrides`

| Module | What it is for | Start with |
|---|---|---|
| `lampyrides` | Fireflies on warm evenings: three kinds, each with its own flash, computed from place and time without storing any of them. The caller says where grass, damp ground and forest edges are. | `lampyrides_locare(&l, &mores, &caelum, &spectator, tempus, &terra, scintillae, capacitas)` each frame, into `StatuaPictrixLux.scintillae` |

### `corvi`

| Module | What it is for | Start with |
|---|---|---|
| `corvi` | A flock of crows at one place: most circle in a column above it, some sit at the perches the caller gives, all sit at night, and sitting ones fly up when somebody comes close. Knows no ground and draws nothing. | `corvi_incipere(&g, semen, &mores, &sedes, nox)`, then `corvi_gradi(&g, &mores, dt, nox, x, z)` each step |
| `corvi_duces` | Three crows that come from behind the player, pass low overhead and fly ahead to a place, so that the way there is seen without looking up. | `corvi_duces_evocare(&d, semen, x, z, solum, &meta)`, then `corvi_duces_gradi(&d, &mores, dt, sola, x, y, z)` while `d.numerus` |
| `corvi_pictura` | The crow itself, built in code: twelve wing poses, gliding, sitting, pecking. Drawn at any distance and never blurred. | `corvi_picturam_struere(&p, piscina)`, then `corvi_picturam_locare(&p, &avis, scala, index)` |

### `aves`

Small birds that live around the player and nowhere else: they appear out of
sight, go about their business, fly off when somebody runs up and settle
again. They never circle; circling belongs to the crows and means a dungeon.

| Module | What it is for | Start with |
|---|---|---|
| `aves` | Robins that run, stop, peck, pull worms (more after rain) and sing at dawn and dusk; blue jays and chickadees that move from tree to tree in parties; cardinals; a goldfinch flock on the meadow; gulls on the sea shore; a woodpecker that climbs and drums on trunks. Knows no ground: the caller gives height, how good a spot is, where the shore is, and the perches. | `aves_incipere(&a, semen)`, then `aves_gradi(&a, &mores, &locus, dt)` each step |
| `aves_pictura` | The seven birds, built in code: eight wing poses, gliding, standing, running, pecking, tugging, singing, and for the woodpecker clinging and hammering. One draw per bird. | `aves_picturam_struere(&p, piscina)`, then `aves_picturam_locare(&p, genus, aves_forma(&avis), aves_locatio(...), glans, index)` |
| `aves_rami` | Where a bird can sit in a tree, and where a woodpecker can cling to its trunk, found from the tree model itself, so it works for every species. | `aves_ramos_colligere(&r, trees, n, x, z, radius)`, then `r.rami`, `r.numerus` and `r.trunci`, `r.truncorum` |
| `aves_voces` | Their songs and calls, from the sheet `musica/voces_avium.stml`; four variants of each. | `aves_voces_aperire(&v, piscina)`, then `aves_vocem_reddere(&v, VOX_TURDI_CANTUS, 0, samples, capacity)` |
| `voces_avium_infixum` | That sheet, built into the program. Generated: edit the sheet, then run `tools/voces_avium_infigere.sh`. | `voces_avium_infixum_textus(piscina)` |

To write a new call, edit the sheet and listen with
`bin/voces_audire musica/voces_avium.stml -vox NAME -via x.wav`; nothing has to
be compiled. Two general libraries of the `systema` layer read the sheet and
make the sound; they serve any creature or knock, not only birds. The header
of `sonus_phrasis` explains syllables, breath, two voices and struck wood, the
header of `sonus_phrasis_liber` the text format.

### `trames`

The first of four parts of a tower defence map (with `caterva`, `turres` and
`propositum`), each without a picture and without knowing the game around it.
`harena_bellum` puts them together.

| Module | What it is for | Start with |
|---|---|---|
| `trames` | A lane: a bent line with a width. Where is a point along it, which lane is nearest. | `trames_addere(&lane, x, z)`, then `trames_locus(&lane, distance, side, &x, &z)` |

### `caterva`

| Module | What it is for | Start with |
|---|---|---|
| `caterva` | An endless stream of enemies along lanes. They turn on a player who comes near, and can be lured to a point. | `caterva_gradi(&c, &mores, lanes, count, &pugna, &pugnae, dt)` before `pugna_gradi` |

### `commilito`

| Module | What it is for | Start with |
|---|---|---|
| `commilito` | An ally the computer plays, on any floor: who it is and its skill build come from a seed, and each step it says what it wants to do. | `commilito_incipere(&c, semen, personarum, vetita, COMMILITO_PUNCTA)`, then `commilito_velle` and `commilito_gradi` each step |
| `commilito_sermones` | What each character says when they join you, their skills as one line of text, and their background colour. | `commilito_sermones_addere(&scene, &ally, seed)` |

### `scaena_sermonis`

| Module | What it is for | Start with |
|---|---|---|
| `scaena_sermonis` | A short scene where someone walks in and talks: lines that type themselves out, one press for the next, another to skip. Any speaker. | `scaena_sermonis_incipere(&s)`, `scaena_sermonis_addere(&s, who, name, text, extra)`, then `scaena_sermonis_gradi(&s, next, skip)` each step |
| `scaena_sermonis_tabula` | Draws that scene: dimmed surroundings, a large box and the place for a portrait. | `scaena_sermonis_pingere(&s, table, arena, colour, hint, &window)`; draw the character in `window` with `harena_picturam_effigiem_pingere` |

### `turres`

| Module | What it is for | Start with |
|---|---|---|
| `turres` | Friendly towers: a plain one and one with exploding shots. A new kind is a row of numbers. Sleeping towers wake when told. | `turrim_addere(&t, TURRIS_DISPLODENS, FALSUM, x, y, z)`, then `turres_gradi` after `pugna_gradi` |

### `propositum`

| Module | What it is for | Start with |
|---|---|---|
| `propositum` | A place to defend for some seconds: when the time runs, when it breaks, when it is done. | `propositum_gradi(&p, someone_is_there, dt)` |

### `antrum`

| Module | What it is for | Start with |
|---|---|---|
| `antrum` | Cave entrances in the cliffs of a generated world, from the seed: flat dry ground in front, a steep wall behind. | `antra_curare(&antra, &regio, x, z)` each frame, then `antra_proximum(&antra, x, z)` |
| `antrum_statua` | The stone gate itself, with torches, and simple boxes that stop the walker. | `antrum_statuas_struere(&s, piscina, k)`, placed with `antrum_locatio(&os)` |

### `mercator_pictura`

| Module | What it is for | Start with |
|---|---|---|
| `forma_locanda` | A model with its standing pose, height and foot point, ready to be placed anywhere. | `forma_locanda_facere(piscina, statua, &forma)`, then `forma_locanda_addere(index, &forma, x, y, z, angulus)` |
| `asseclae_pictura` | The pets, for any game: four forms that walk, leap at a foe and hurry back. | `asseclae_picturam_struere(&p, piscina)`, then `asseclam_locare(&p, index, k, &pet, seconds)` for each |
| `asseclae_effectus` | What the pets just did, for any game: hit sparks by kind, the puffling's cloud with a ring to its true edge, the bloomling's heal flying to you. | `asseclae_effectus_struere(&e, piscina)`, then `asseclae_effectus_locare` each frame |
| `mercator_pictura` | The merchant badger, the campfire and the crate, for any game: he greets, looks at the player and nods. | `mercator_picturam_struere(&p, piscina)`, then `mercator_actum_gradui` and `mercator_locare` |
| `praeda_pictura` | Dropped acorns as models that spin on the ground and fly to you, smooth between fight steps. | `praedae_picturam_struere(&p, piscina)`, then `praedam_locare` each frame |
| `merces_pictura` | The wares as models (crystal, boots, feather, shoes, berry), with a rug and a small table to lie on. | `merces_picturam_struere(&p, piscina)`, then `mercem_locare` |

### `rota_iussuum`

A wheel of commands to choose from by pointing.

| Module | What it is for | Start with |
|---|---|---|
| `rota_iussuum` | A wheel of rare commands: hold a button, point, let go; a short tap keeps it open. Knows names, icons and why something is not possible now, not what a command does. | `rota_addere(&r, "Camp", ICON, NIHIL, ACTIO)` for each command, `rota_aperire(&r)`, then `rota_solvere(&r)` when the button is let go |
| `rota_iussuum_pictura` | Draws that wheel, its icons and the reason a command is refused, on a 320 x 180 sheet. | `rota_iussuum_pingere(&r, tabula, piscina, help)` |

### `pernox`

A night skipped at a campfire.

| Module | What it is for | Start with |
|---|---|---|
| `pernox` | Skipping the night at a campfire: question, fade, night, fade, morning. Says exactly once when the world must move on. Numbers only. | `pernoctem_rogare(&v)`, then `pernox_promovere(&v, ms)` each frame |

### `sermo`

| Module | What it is for | Start with |
|---|---|---|
| `sermo_bulla` | A speech bubble over somebody's head: one line, typed out, fading at the end; several bubbles make room for each other. | `sermo_bullam_dicere(&b, textus, 0)`, then `sermo_bullam_pingere` after the scene |
| `sermo_vicanorum` | Who in a village says what, and when: a greeting, lines by trade, place, weather and hour, and talks you overhear. Each people has its own language pack (`linguae/iaponica`, `linguae/latina`). | `sermo_vicanorum_linguam_addere(&s, LINGUA_LATINA, "linguae/latina", "latina.ttf", piscina)`, then `sermo_vicanorum_gradui` each frame |

### `sermo_mercatoris`

What a merchant says and when, in his own language.

| Module | What it is for | Start with |
|---|---|---|
| `sermo_mercatoris` | He greets, names the real price, advises a poor customer, gives thanks, and talks when idle. Words and letters get English and sounds only once learned. Text comes from a language pack (`linguae/iaponica`). | `sermo_mercatoris_incipere(&s, "linguae/iaponica", piscina)`, `sermo_mercatoris_gradui(&s, &status, ms)`, then `sermo_mercatoris_pingere` after the scene |

### `nidi`

| Module | What it is for | Start with |
|---|---|---|
| `nidi` | Where enemies live in the world, from the seed; a cleared home stays empty for a while. | `nidi_quaerere(&nidi, x, z, 0.0f, 80.0f, aptus, ctx, exitus, XII)` |

### `plastica`

Models written as text: shapes, creatures with joints, and their motions.

| Module | What it is for | Start with |
|---|---|---|
| `plastica` | Reads such a text and builds the model. | `plastica_legere(textus, piscina)` |
| `plastica_membrum` | Finds the angles of a two-part limb so that its end reaches a point. | `plastica_membrum_solvere(...)` |
| `plastica_motus` | Poses and motions of a creature. | `plastica_figura_legere(textus, ZEPHYRUM, piscina)` |
| `plastica_textura` | Small patterns painted on the surfaces. | `plastica_textura_generare(...)` |

### `campanae`

Bells, computed as sums of fading tones: no recordings. A bell is a line in `musica/campanae.stml` (note or size, metal thickness, clapper hardness, unevenness, crack). Listen without compiling: `bin/campana_audire musica/campanae.stml -via x.wav oppidi:3`; add `-metire` to measure pitches and fade times in the result.  The sound itself is made by the general libraries `campana` and `campana_liber`.

| Module | What it is for | Start with |
|---|---|---|
| `campanae_infixum` | That sheet, built into the program. Generated: edit the sheet, then run `tools/campanae_infigere.sh`. | `campanae_infixum_textus(piscina)` |
| `campana_horae` | When a town bell rings: strokes by the game's clock, faster when the day is short, then after a pause the Angelus at six, noon and six (setting `campana.angelus`). | `campana_horae_gradui(&h, &mores, hour, day_seconds, dt, strokes)` |
| `campana_statua` | The bell to look at: turned bronze under a wooden yoke, with its clapper. | `campana_statuam_struere(&c, piscina, 0.9f, 1.35f)` |

### `sonus_loci`

| Module | What it is for | Start with |
|---|---|---|
| `sonus_loci` | How loud each background sound should be, from season, hour and place. | `sonus_loci_promovere(&s, &locus, dt)` |
| `sonus_ambiens` | Plays the background sounds, and calls placed in the world. | `sonus_ambiens_curare(&s, tempus_anni, hora, ms, legere, ctx)` |
| `cantus_virgae` | A theremin for one stick: the pitch glides and leans towards a five-note scale. | `cantus_virgae_moderari(&a, held, x, y)` |
| `sonus_brevis` | Plays one short sound: a jump, a coin, a landing. | `sonus_brevis_sonare(&s, &nummus, 1.0f, 0.0f)` |
| `sonus_musicus` | Plays a piece of music from the song book while the game runs, in a loop, and fades when the place changes. | `sonus_musicus_petere(&m, "fodina")` |
| `sonus_perpetuus` | A sound that lasts as long as something happens, such as wheels on a rail. | `sonus_perpetuus_ponere(&p, 0.5f, 0.0f)` |
| `sonus_plagula` | Finds the file of a named sound, QOA or WAV (the QOA wins when both are there; the WAV is the original), and reads either. | `sonus_plagulam_invenire(&bibliotheca, "ventus", NIHIL, via, mensura)` |
| `sonus_ignis` | A burning fire you can hear: a low murmur without end and wood that crackles at random. Falls silent by itself when the game stops asking for it. | `sonus_ignis_ponere(&ignis, 0.8f, 0.0f)` |

### `soni_ludi`

Sound effects and music for a game, from one table and song titles.

| Module | What it is for | Start with |
|---|---|---|
| `soni_ludi` | A table of short sounds and one song at a time, with volumes that can change while playing. | `soni_ludi_aperire(&s, "tiro", TABLE, n, NIHIL, NIHIL, piscina)` |

### `sonus_terrae`

| Module | What it is for | Start with |
|---|---|---|
| `sonus_terrae` | Tells `sonus_loci` how much forest, water and rock is near on generated ground. | `sonus_terrae_locum_legere(&t, x, z, &locus)` |

### `grex`

| Module | What it is for | Start with |
|---|---|---|
| `grex` | Animals that live by themselves: sheep that graze, flock and flee. | `grex_curare(grex, x, z, radius, aptus, ctx)` |
| `grex_constitutio` | Sheep settings in the settings table. | `grex_constitutio_instituere(tabula, &mores, &causa)` |

### `genitor`

Models made by code from a few parameters, a seed and a season.

| Module | What it is for | Start with |
|---|---|---|
| `genitor` | What a generator is: its parameters, their limits and defaults. | `genitor_petitio_ordinaria(g, &petitio)` |
| `genitores` | The list of generators that one game has. | `genitores_addere(&index, g)` |
| `genitores_ordinarii` | Adds all the generators below to that list. | `genitores_ordinarios_addere(&index)` |
| `genitor_acer` | Sugar maples. | `genitor_acer()` |
| `genitor_acus_graniti` | A cluster of granite spires standing over broken rock. | `genitor_acus_graniti()` |
| `genitor_betula` | White birches, yellow birches, and birches growing on rock. | `genitor_betula()` |
| `genitor_cautes` | A granite outcrop carved as one solid mass. | `genitor_cautes()` |
| `genitor_circus_graniti` | A steep granite mountain bowl, open on one side, with a small lake. | `genitor_circus_graniti()` |
| `genitor_conifera` | Red spruces, white pines, and balsam firs (upright or wind-stunted). | `genitor_picea()` |
| `genitor_conus_tofi` | A tuff cone or pillar, bare and pointed or under a hard cap. | `genitor_conus_tofi()` |
| `genitor_culmus` | Dune grass and cattails. | `genitor_ammophila()` |
| `genitor_cupressus` | Italian cypress, a dark flame-shaped column. | `genitor_cupressus()` |
| `genitor_electa` | The folder of saved favourites of a generator. | `genitor_electa_servare(radix, &electum, clavis)` |
| `genitor_electum` | One saved favourite: parameters and seed as a file. | `genitor_electum_legere(&index, textus, piscina, &electum, causa)` |
| `genitor_filix` | Ferns: tall lady ferns that turn gold, and low evergreen Christmas ferns, and hart's-tongue ferns. | `genitor_athyrium()` |
| `genitor_frutex` | Blueberry shrubs, from a low heath mat to a tall bush. | `genitor_vaccinium()` |
| `genitor_granitum` | A block that shows the granite surface. | `genitor_granitum()` |
| `genitor_cataracta_schisti` | A stream falling over stepped schist ledges, with still water in the pools. | `genitor_cataracta_schisti()` |
| `genitor_iugum_schisti` | A lopsided schist ridge: a smooth ramp on one side, broken ledges on the other. | `genitor_iugum_schisti()` |
| `genitor_hedera` | Ivy as a mat on the ground. | `genitor_hedera()` |
| `genitor_lapis` | A block that shows a generated stone texture. | `genitor_lapis()` |
| `genitor_latifolia` | Beeches, white ashes, basswoods, hazel, sweet chestnut, holm oak, umbrella pine and broom. | `genitor_fagus()` |
| `genitor_lectio` | Reads generator parameters from a file, strictly. | `genitor_lectio_parametra(causa, nodus, g, &petitio, dispersiones, fixa, FALSUM)` |
| `genitor_moles` | Adds the plain block that the two block generators use. | `genitor_moles_addere(s, materia, latitudo, altitudo, crassitudo, tegula)` |
| `genitor_pinnae_schisti` | Schist fins: thin walls of rock standing in a row. | `genitor_pinnae_schisti()` |
| `genitor_rupes_schisti` | A schist cliff with fallen slabs at its foot; one setting picks how the sheets lean. | `genitor_rupes_schisti()` |
| `genitor_rupes_tofi` | A tuff cliff: a plain wall, a hard cap over a hollow, or steps. | `genitor_rupes_tofi()` |
| `genitor_saxum` | Granite boulders. | `genitor_saxum()` |
| `genitor_scaena` | A small test place with generated things standing in it. | `genitor_scaena_struere(&descriptio, piscina)` |
| `genitor_scaena_plagula` | Reads such a test place from a file. | `genitor_scaena_plagula_legere(&index, textus, piscina, quaesitor, ctx, &plagula)` |
| `genitor_schistus` | A schist outcrop: thin sheets that all tilt one way. | `genitor_schistus()` |
| `genitor_strues_graniti` | A tor: weathered granite blocks stacked in piles. | `genitor_strues_graniti()` |
| `genitor_scopulus` | Granite outcrops made of separate blocks. | `genitor_scopulus()` |
| `genitor_tentorium` | Tents in five shapes: ridge, cone, pavilion, market stall, hooped; varied by seed. | `genitor_tentorium_variare(semen, -1, &petitio)` |
| `genitor_tholus_graniti` | A bare granite dome with peeling shells; whole, cut in half, or shaped by ice. | `genitor_tholus_graniti()` |

### `granitum`

| Module | What it is for | Start with |
|---|---|---|
| `granitum` | The parameters that all granite things share. | `granitum_unitates(pedes)` |
| `granitum_campus` | The mineral grains inside the rock, at any point in space. | `granitum_campus_parare(valores, semen, texellum, strata, &campus)` |
| `granitum_iuncturae` | Where the rock is cracked into blocks. | `granitum_iuncturae_parare(valores, semen, &iuncturae)` |
| `granitum_moles` | Turns a shape given as a function into a granite mass with fallen blocks round it. | `granitum_molem_struere(&moles, structor)` |
| `granitum_superficies` | A granite texture for flat surfaces. | `granitum_superficies_generare(&petitio, piscina, &textura)` |

### `schistus`

| Module | What it is for | Start with |
|---|---|---|
| `schistus` | The tilt, sheets and cracks that all schist things share. | `schistus_campum_parare(valores, &campus)` |
| `schistus_moles` | Carves a body of schist out of whole slabs; the caller says where the body is. | `schistus_molem_sculpere(&m, labor, &anguli, &triangula)` |
| `schistus_petra` | What every schist generator shares: rock axes, gentle waves, and putting the surface on. | `schistus_petram_parare(valores, semen, &petra)` |
| `schistus_ruina` | A pile of fallen flat slabs at the foot of a wall. | `schistus_ruinam_struere(&ruina, &vestis, structor)` |
| `schistus_superficies` | The two schist textures: pale sheet faces, dark striped edges. | `schistus_superficies_generare(&petitio, piscina, &textura)` |

### `solidum`

| Module | What it is for | Start with |
|---|---|---|
| `solidum` | A solid that can be added to, cut and worn down, then turned into a mesh. | `solidum_creare(piscina, lata, alta, longa, gradus, origo)` |

### `strues`

| Module | What it is for | Start with |
|---|---|---|
| `strues` | A stack of level rock beds, hard and soft in turn, and the cliff outline they give. | `strues_alternare(&strues, altitudo, 2, 0.5f, 0.55f, 0.2f, -0.2f, 3.0f)` |

### `tofus`

| Module | What it is for | Start with |
|---|---|---|
| `tofus` | The beds and upright cracks that all tuff things share. | `tofus_struem_parare(valores, altitudo, &strues)` |
| `tofus_superficies` | The two tuff textures: speckled hard rock with pits, sandy soft rock with level lines. | `tofus_superficies_generare(&petitio, piscina, &textura)` |

### `polyhedrum`

| Module | What it is for | Start with |
|---|---|---|
| `polyhedrum` | The faces of a convex shape given by planes. | `polyhedrum_facies(plana, n, ambitus, facies)` |

### `vehiculum`

Karts and the tracks they drive on, for any game. The module knows no dungeon,
no race and no picture: ground and walls come from two functions of the caller,
and a road made with `curriculum` supplies both. A kart stands on four springs,
drifts, saves up a boost while it drifts, jumps and does tricks. All of it is
strict arithmetic, so the same inputs give the same race on every system.

| Module | What it is for | Start with |
|---|---|---|
| `vehiculum` | One kart: springs, steering, drift, boost, walls, spinning out, karts bumping into each other. | `vehiculum_gradi(&v, &mores, &campus, &voluntas, dt)` |
| `vehiculum_constitutio` | Its settings (`vehiculum.*`) for the settings panel. | `vehiculum_constitutio_instituere(tabula, &mores, &causa)` |
| `curriculum` | A closed road from a few points: height, banking, walls or open edges, jumps, boost pads, and a driver that follows it. | `curriculum_struere(&via, puncta, numerus, piscina)`, `curriculum_campus(&via)` |

### `pannus`

Loose cloth on a figure: a coat's skirt, a cape. For looks only.

| Module | What it is for | Start with |
|---|---|---|
| `pannus` | A net of points hung on threads: gravity, movement and wind move it, limbs push it out, it never tangles. | `pannus_gradi(p, sedes, membra, ventus, dt)` |
| `pannus_statua` | Turns stiff parts of a model into such a cloth and draws the model's own surface on it. | `pannus_statua_creare(piscina, statua, &forma)` |

### `corpora`

Rigid bodies that fall, collide, slide, roll, bounce and sleep. The same
start gives the same bits on every machine and with any number of threads.

| Module | What it is for | Start with |
|---|---|---|
| `corpora` | The world: add bodies, step it, read placements and hits, save and restore. | `corpora_creare(piscina, NIHIL, NIHIL)`, `corpora_gradi(mundus, opifices)` |
| `corpora_forma` | Shapes (sphere, capsule, convex solid made from points) with volume, balance point and inertia. | `corpora_convexum_struere(puncta, n, &convexum)` |
| `corpora_index` | Finds which bodies are near each other, in a box, or on a line. | `corpora_index_creare(piscina, foliorum, margo)` |
| `corpora_tactus` | Where two shapes touch: up to four points, direction and depth. | `corpora_tactus_quaerere(&fa, &sa, &fb, &sb, margo, &memoria, &t)` |
| `corpora_iter` | What a small fast thing meets on its way in one step, also things that move, the ground and targets that are not bodies; whether a straight line is free of walls; the nearest point of a shape. | `corpora_iter_quaerere(mundus, &iter, metae, n, &offensio)`, `corpora_linea_patet` |
| `corpora_vis` | A blast: pushes and spins bodies near a place, stopped by walls, and lists all it reached, also targets that are not bodies. | `corpora_vim_effundere(mundus, &vis, metae, n, tacti, capacitas)` |
| `corpora_solum` | Flat ground with one round hole: where a shape touches ground, rim and wall. | `corpora_solum_quaerere(&solum, &forma, &situs, NIHIL, margo, &t)`; in a world: `corpora_foramen_petere` |
| `corpora_clivus` | Uneven ground from heights on a square grid: a table of numbers, or a function sampled in tiles as bodies move. No round hole in it. | `corpora_clivus_tabulae(piscina, x, z, latus, &tabula)`, then in a world: `corpora_clivum_ponere(mundus, &mores)` |
| `corpora_articuli` | Joints between two bodies, or a body and the fixed world: ball, distance, weld, hinge, slider. Any joint can break above a force or torque. Limits (also a cone for the ball and a rope), springs and motors can be set and changed while the game runs; a ball can have friction. Long chains, heavy loads and shelves hold when their joints are marked to be solved exactly. | `corpora_articulos_parare(mundus, piscina, capacitas)` once, then `corpora_articulum_addere(mundus, &mores)`; limits, spring, motor: `corpora_articulum_regere(mundus, joint, &regimen)`; breaks: `corpora_rupturae`; exact: `corpora_articulos_exactos_parare` once, then `corpora_articulum_exacte_solvere(mundus, joint, VERUM)` |
| `corpora_articuli_exacti` | Internal: solves all exact joints that hang together at once. | use `corpora_articuli` |
| `corpora_articuli_exacti_interna` | Private header of `corpora_articuli_exacti`. | use `corpora_articuli` |
| `corpora_articuli_solutor` | Internal: keeps joints together while bodies move. | use `corpora_articuli` |
| `corpora_articuli_solutor_interna` | Private header of `corpora_articuli_solutor`. | use `corpora_articuli` |
| `corpora_articuli_tabula` | Internal: the fixed-size table of joints and which body has which. | use `corpora_articuli` |
| `corpora_articuli_tabula_interna` | Private header of `corpora_articuli_tabula`. | use `corpora_articuli` |
| `corpora_mobile_genus_interna` | Private header: the type of a moving body, without functions. | use `corpora` |
| `corpora_mobile_interna` | Private header: how the two solvers see a moving body. | use `corpora` |
| `corpora_quaterna_interna` | Private header: four numbers at once (`QUATERNA_ADDERE` and others; SSE2 on Intel, NEON on Apple and ARM, plain C elsewhere, same bits). | use `stereometria` |
| `corpora_solutor` | Internal: moves groups of touching bodies. | use `corpora` |
| `corpora_interna` | Private header: reads places and shapes of a world, for `corpora_iter` and `corpora_vis`. | use `corpora` |
| `corpora_solutor_interna` | Private header: the state of the world, for `corpora` and `corpora_solutor`. | use `corpora` |
| `corpora_tactus_interna` | Private header: distance between shapes, and the slow contact search for tests. | use `corpora_tactus` |
| `corpora_vector_interna` | Private header: small vector functions as static copies, for speed. | use `stereometria` |

For a world of small or thin things (coins, plates, cups) create it with
`corpora_mores_minuti()` instead of `NIHIL`: stacks then keep their height,
for about twice the step time.

A heap has far more contacts than things that stand about. Give its world
room for them (`capacitas.tactus`, about 32 for each solid part)
and look at `paria_omissa` in `corpora_numeri`: it counts contacts that
were left out, and nothing else tells you.

`bin/corpora_specimen` draws two shapes and their contacts to a PNG. With
`-scaena acervus -series build/pile` it runs a whole world and saves eight
pictures; `-mensura` prints the time per step. `-scaena clivus -semen 3`
lets rocks, barrels and balls tumble down a hillside of the game's terrain.
`-scaena articuli -oculus 0 8 17 -gradus 180` shows the five joints side by
side: lantern, bucket, gate, portcullis, and a shelf that a ball breaks off.

Joints stay within 5 mm in ordinary use and 1 cm after hard knocks, as long
as the heavier of two jointed bodies weighs at most about ten times the
lighter one. At 30 to 1 expect 1.5 cm, at 100 to 1 over 3 cm.

For more than that, mark the joints as exact. All of them are then solved
together, without changing any weight. A 20-link chain carrying 100 links'
weight stays within its length instead of stretching by half, and a welded
shelf of eight one-metre boxes sags under 1 mm instead of 67 cm. Falling, such
a chain costs about 0.1 to 0.25 ms per step instead of 0.04; at rest nothing.
A motor, spring or limit on an exact joint feels the whole weight behind it, so
a motor turns 100 kg through a 1 kg axle without shaking. A chain with a limit
in every hinge still goes past them under heavy load. `-scaena catenae -oculus 0 8 23
-gradus 400` draws both kinds side by side.

### `compages_rerum`

Things a game can touch, made of blocks.

| Module | What it is for | Start with |
|---|---|---|
| `compages` | Things made of several blocks: model and collision shapes from the same points. | `compages_conum(&s, COMPAGES_UTRUMQUE, materia, a, ra, b, rb, 8)` |

### `fauces`

A hole that a game steers, that swallows things and grows. `vorago` is
built on it; any game with a `corpora` world and a flat floor can use it.

| Module | What it is for | Start with |
|---|---|---|
| `fauces` | The rules: steering, opening and closing, growth, what was swallowed, handing over a character. | `fauces_incipere(&fauces, NIHIL, altitudo, x, z)`, then the five calls under `USUS` |
| `fauces_pictura` | What is seen: the shaft, and marking a floor so that the hole can be cut in it. | `fauces_solum_aperire(statua)`, `fauces_puteum_struere(piscina, NIHIL, 0)` |

### `ignis`

Things that burn on a fuse and explode; one blast lights the next, a few
steps later, so a chain ripples. The game turns the list of what was
reached into damage by its own rules.

| Module | What it is for | Start with |
|---|---|---|
| `ignis` | Fuse, chain and explosion of any body in a `corpora` world. | `ignis_ponere(&ignis, corpus)`, `ignis_accendere(&ignis, mora)`, `ignes_gradi(...)` each step |
| `ignis_area` | The demo yard without pictures: barrels, crates, dummies, a player who lights, pushes and throws. | `ignis_aream_creare(&area, piscina)`, `ignis_aream_gradi(&area, &voluntas)` |

`bin/ignis_specimen` is the yard in a window (`./tools/ignis_specimen_struere.sh`):
W A S D walk, F lights the nearest barrel, E lifts and throws, R starts
again. `-dux` plays a script, `-mensura` runs it without a window.

A neighbour close to a blast catches fire; one farther off is thrown,
and a barrel on its side then rolls for three to five seconds.
`ignis_dolium_struere` makes such a barrel; its weight, friction and
rolling resistance are plain numbers in `IgnisDolium`.

### `fixus`

| Module | What it is for | Start with |
|---|---|---|
| `fixus` | Whole-number arithmetic and noise, equal on every computer. | `fixus_misce(a, b, t)` |

### `hypogeum`

The plan of a dungeon floor under a castle, with no drawing and no
fighting in it. `bin/hypogeum -semen N` prints floors as text maps.

| Module | What it is for | Start with |
|---|---|---|
| `hypogeum` | Plans a floor from a seed: rooms, doorways, a locked gate, key and hoist, then where the creatures start. | `hypogeum_struere(semen, castellum_x, castellum_z, 1, &solum, &vitium)` |
| `hypogeum_castra` | Turns one ordinary room of a finished floor into a merchant's camp, sometimes, and says where its things stand. | `hypogeum_castra_ponere(&solum, 60)` |
| `hypogeum_constitutio` | The creature numbers in the settings table. | `hypogeum_constitutio_instituere(tabula, &mores, &causa)` |
| `hypogeum_partes` | What stands in one room and at which height: floor pieces, bridges, ledges, pillars, altar, chest. Rules and pictures both read it. | `hypogeum_partes(&solum, cubiculum, partes)` |

### `partes_hypogei`

Snap-together pieces for rooms under the ground: floors, water, walls,
openings, corners, pillars, stalagmites, platforms, solid rock, bridges,
water edges, mushrooms, rubble, barrels, a chest and a shrine, and glowing
crystals, bones, ferns, clay jars and water lilies. Every piece exists in
three themes, `PARTES_CAVERNA`, `PARTES_CELLA` and `PARTES_CISTERNA` (a
flooded cistern), with the same sizes and collision boxes. Sizes are whole quarters of a unit.
`bin/partes_specimen` (`tools/partes_specimen.c`) draws a sample room or
all pieces to a picture.

Origin: all pieces are made by this code for this game. No outside model,
texture or generator was used, so there is no licence to record.

| Module | What it is for | Start with |
|---|---|---|
| `partes_hypogei` | Builds one piece as a model, and gives its collision boxes. | `partes_hypogei_struere(piscina, PARTES_CAVERNA, &forma)` |
| `partes_forma` | The kinds, themes, sizes and shared measures. | `PartisForma`, `PARTES_QUARTA` |
| `partes_caverna` | How each piece looks in natural rock. | `partes_cavernam_struere(piscina, &forma)` |
| `partes_cella` | How each piece looks in cut stone. | `partes_cellam_struere(piscina, &forma)` |
| `partes_cisterna` | How each piece looks in the flooded cistern: brick arches, pale columns, water. | `partes_cisternam_struere(piscina, &forma)` |
| `partes_lapidea` | Stonework the cellar and the cistern share: rows of blocks, paving, the altar. | `partes_ordines(faber, color, corona, l, imum, summum, z, longa)` |
| `partes_ornatus` | Crystals, bones, ferns, jars and water lilies, the same in every theme. | `partes_crystallos(faber, varietas)` |
| `partes_faber` | Shapes all themes share: stones, turned shapes, candles, barrels. | `partes_saxum(faber, color, x, y, z, radius)` |

### `saltus`

Running and jumping seen from the side, with no drawing. Two games use it:
the platformer `saltator` and the platforming floors of the dungeon in
`harena`.

| Module | What it is for | Start with |
|---|---|---|
| `saltator_ludus` | The state of the game, advanced one fixed step at a time. | `saltator_ludus_gradi(&ludus, &voluntas, dimidium)` |
| `saltator_lusor` | The player's run and jump. | `saltator_lusor_gradi(&lusor, &mores, &voluntas, capsae, numerus, dt)` |
| `saltator_mores` | All numbers of movement and camera in one place. | `saltator_mores_ordinarii()` |
| `saltator_campus` | Reads a level from a text file. | `saltator_campus_legere(textus, piscina, &campus)` |
| `saltator_via` | Searches for a way to the goal, to prove a level can be finished. | `saltator_via_quaerere(&campus, &mores, piscina, acta, &status_visi)` |
| `saltator_acta` | Records and replays the player's input and the edits. | `saltator_acta_addere(acta, &voluntas)` |
| `saltator_oculus` | The camera that follows from the side. | `saltator_oculus_gradi(&oculus, &mores, &lusor, sinister, dexter, dimidium, dt)` |

### `scansio`

Climbing with hands and feet on real places. `bin/scansor` shows it alone;
in the walker it is the option `-scansio 1` (`ambulator_scansio`).

| Module | What it is for | Start with |
|---|---|---|
| `scansio` | A body that climbs, leaps, hangs and pulls itself up between holds. | `scansor_gradi(&s, &iussa, dt)` |
| `scansio_ansae` | Finds ledges and sills to hold in any model. | `scansio_facies_struere(statua, liberae, piscina)` |
| `scansor_figura` | Puts any of our characters on the climber, with sizes read from its own joints. | `scansor_figuram_legere(&f, statua, tituli, piscina)` |

### `superficies`

| Module | What it is for | Start with |
|---|---|---|
| `superficies` | Builds a texture by painting layers over each other. | `superficies_creare(piscina, latus)` |

### `textura_genita`

| Module | What it is for | Start with |
|---|---|---|
| `textura_genita` | Generated textures such as bark and stone, with relief and roughness. | `textura_genita_generare(&petitio, piscina, &textura)` |

## `ludus`

### `castella`

Ruined castles.

| Module | What it is for | Start with |
|---|---|---|
| `castella` | Plans one ruined castle: where it stands, its ground and its walls. | `castella_struere(piscina, &praecepta)` |
| `castella_herbae` | Turf, ferns, climbers and shrubs on the ruins. | `castella_herbae_struere(piscina, castellum, aetas, semen, &numeri)` |
| `castella_situs` | Decides where castles stand in endless ground. | `castella_situs_quaerere(&regio, &praecepta, cella_x, cella_z, &situs)` |
| `castella_loca` | Gives the castles around a spot from the seed, so cave and camp places never depend on which castles are loaded. | `castella_loca_regio(loca, x0, z0, x1, z1)` |
| `quaestio_operis` | Runs a whole search for a cave, a camp, a stone or a nest on a background thread while frames are drawn. The answer is the same as when it is searched step by step on the game's own thread. | `quaestio_operis_gradui(&q, opifices, loca, functio, &status, octeti, regio)` each frame until it says yes |
| `castella_terra` | Sets a castle into generated ground. | `castella_terra_ponere(piscina, &praecepta, &regio, x, z)` |
| `genitor_turris` | A generator for a single ruined tower. | `genitor_turris()` |

### `apparatus`

What stands around lived-in places and why: firewood by a door with a hearth, washing on the sunny side, a bench in the evening shade. The rules know no town and no shapes; a style draws the answers.

| Module | What it is for | Start with |
|---|---|---|
| `apparatus` | The rules: from walls, doors, lanes and sun to placements with a reason. | `apparatus_struere(piscina, &locus)` |
| `apparatus_italicus` | The Italian style: pots, benches, woodpiles, washing, ivy, capers, cypresses. | `apparatus_italicum_instituere(pictura, &datum, &stilus)` |

### `oppidum`

A small Italian hill town on a steep slope: a watchtower on top, rows of houses between lanes, and a closed row at the foot that is the town wall. Tuff walls, patches of old plaster, tiled roofs, stone lanes. Walk it with `bin/ambulator -oppidum 1`.

| Module | What it is for | Start with |
|---|---|---|
| `oppidum` | Plans the town from a seed and the real ground: lanes, stairs, houses, church, gates. No shapes. | `oppidum_struere(piscina, &praecepta, altitudo, datum)` |
| `oppidum_muri` | One house of the town as a wall of real stones (courses, corners, doors and windows). | `oppidum_domum_lapidare(piscina, oppidum, &house, 0.05, &out)` |
| `oppidum_apparatus` | Describes the town as a plain place (walls, doors, lanes, sun) and asks the household rules (`apparatus`) what stands where. | `oppidum_apparatum_struere(piscina, oppidum, rete, NIHIL)` |
| `oppidum_campana` | Where the bells hang: the two arches of the church front. | `oppidum_campanam_locare(oppidum, 0, &place)` |
| `oppidum_caminus` | Where the chimney of a house stands, for the model and for its smoke. | `oppidum_caminum_locare(house, &place)` |
| `oppidum_cedens` | Which houses fade while they stand between the camera and the player, and how far each has faded. | `oppidum_cedentes_curare(&c, &locus, &solum, camera, &body, height, seconds)` |
| `oppidum_clivus` | The test hill: a steady slope above a tuff cliff and a stream. | `oppidum_clivi_altitudo(&clivus, x, z)` |
| `oppidum_facies` | Where a house front has windows, so that walls, props and works agree. | `oppidum_fenestras_legere(oppidum, aedificium, superior, &facies)` |
| `oppidum_lumina` | Where the town shines at night, as data: lanterns at gates, well, stairs, arches and square, the tavern lamp, forge and oven, and which windows are lit until when. | `oppidum_lumina_legere(oppidum, munia, lumina, maxima)` |
| `oppidum_iudicium` | Counts faults in a plan: floating or buried houses, blocked lanes, doors nobody can reach. | `oppidum_iudicare(piscina, oppidum, &iudicium)` |
| `oppidum_locus` | Puts the town and its hill into generated ground. | `oppidum_locum_ponere(piscina, &praecepta, semen, &regio, &locus)` |
| `oppidum_materia` | Makes the town's textures: tuff courses, worn plaster, roof tiles, paving, wood. | `oppidum_materiam_generare(piscina, &petra, semen, &materia)` |
| `oppidum_munia` | Puts the well, the bakery and the smithy (`munia`) into the town: which house fronts are fit, what must stay free, and where people stand to work. | `oppidum_munia_struere(piscina, oppidum, rete, oppidum_munia_formae())` |
| `oppidum_munia_statua` | How those places look in this town: stone well, trough, brick oven, firewood, sacks, counter with awning and sign. On in the walker with -oppidum N; -munia 0 leaves them out. | `oppidum_munia_statuas_struere(piscina, munia, &materia, &rupes, &fixae, &vivae)` |
| `oppidum_conclave` | Turns a house of the town into the request for its room: door, windows, oven and counter sit where they are seen from the street. In the walker: -conclavia 1. | `oppidum_conclavia_legere(oppidum, rete, munia, domus, maximae)` |
| `oppidum_rete` | The walkways as a network: points, ways, doors and places to stand, for the people who live there. | `oppidum_rete_struere(piscina, oppidum)` |
| `oppidum_statua` | Builds the shapes, and a simpler set to walk on. Roofs, eaves and gate tops are walked on as drawn. | `oppidum_statuas_struere(piscina, oppidum, &materia, &rupes, gradus, partes)` |
| `oppidum_ripa` | Finds and draws the stepped way from the lower gate over the cliff to the water. | `oppidum_viam_ripae_ducere(piscina, oppidum, murus, aqua, datum)` |
| `oppidum_specula` | The lookout: one house of the lowest row becomes a terrace with a low wall and a bench, where the view over the river is best. Only for towns that ask for it. | `praecepta.specula = VERUM`, then `oppidum_struere` |
| `oppidum_substructio` | The supporting wall with piers and arches where the lowest houses stand over a cliff. | `oppidum_substruere(piscina, oppidum)` |
| `tools/oppidum` | The program: draws the plan from above and checks many seeds. | `bin/oppidum pingere -o plan.png -semen 1` |

### `conclave_italicum`

How the rooms of the hill town look. Another town would bring its own style and keep `conclave` as it is.

| Module | What it is for | Start with |
|---|---|---|
| `conclave_statua` | How rooms look in this town: plaster, terracotta floor, oven, table, shelves, bed; four color sets by house. | `conclave_statuas_struere(piscina, &c, &texturae, &statuae)` |
| `conclave_supellex` | The furniture of homes, smithy and tavern: hearth, loom, bookshelves, forge, anvil, bar and more. conclave_statua calls it for each thing in the plan. | `conclave_supellectilem_struere(&f, r, tectum)` |
| `conclave_tinctae` | The list of colors the two style files share. | `TINCTA_LIGNUM` |
| `tools/conclave` | The program: pictures of a room without the game. Houses 0-5 are homes, 6 the smithy, 7 the tavern. | `bin/conclave -domus 6 -semen 1 -hora vesper -exitus smithy.png` |
| `tools/lumen` | The program: the bakery with lamps, shadows and bounced light, as pictures, film frames or timings. | `bin/lumen -h` |

### `castra`

| Module | What it is for | Start with |
|---|---|---|
| `castra` | Where travelling merchants camp in a generated world, from the seed: under a castle, in front of a cave, on a lake shore, now and then in a meadow. Rules only. | `castra_indicem_curare(&index, &regio, x, z)` each frame, then `castra_proxima(&index, x, z)` |

### `stelae`

| Module | What it is for | Start with |
|---|---|---|
| `stelae` | Where carved stones stand in a generated world, from the seed: by water, on hilltops, at the edge of woods, near castles and caves, in meadows, and one beside every merchant's camp. Rules only. | `stelarum_indicem_curare(&index, &regio, &castra, x, z)` each frame, then `stela_proxima(&index, x, z)` |

### `ambulator`

The walker itself.

| Module | What it is for | Start with |
|---|---|---|
| `ambulator` | The `$world` pane of the desktop app as a program of its own. | `ambulator_pulsare(&ambulator)` |
| `ambulator_artes` | The skill tree in the open world: the world stands still under it; also shows the message about new skill points. | `ambulator_artes_aperire(&a, NIHIL, &notitia)`, then `ambulator_artes_agere(&a, &artes, ms)` |
| `ambulator_pernox` | Camping in the open world: finds level ground for the fire and a free view for the camera, seats the character and the pets around it, asks "Do you want to camp?". | `ambulator_pernoctis_locum_quaerere(&a, solum, x, y, z, facies)`, then `ambulator_pernoctem_rogare(&a, per_moderamen)` |
| `ambulator_rota` | The command wheel in the open world: D-pad left or Tab, sticks, mouse, arrows and number keys. The walker lists its commands in _iussa_rotae_ponere, one line each. | `ambulator_rotam_aperire(&a, per_moderamen)`, then `ambulator_rotam_agere(&a, ms)` each frame |
| `ambulator_antra` | The cave entrances near the walking player, ready to draw, and the one the player stands in front of. | `ambulator_antra_propinquum(&a, x, y, z)` |
| `ambulator_mundi` | The two islands a player can walk without naming a world, the old one and the new one, and the place where the character last stood on each. One line says which is the default. | `ambulator_mundus_datum(ambulator_mundus_petitus(insula))` |
| `ambulator_initium` | How the walker starts: the options this folder remembers (run it once with the usual options and -memora) and the worlds the start menu offers. Both are plain option words put in front of the typed ones, so typed options win. Only when a person plays. | `ambulator_initium_dilatare(&d, mundus, memoria, argc, argv, piscina)` |
| `ambulator_optiones` | What was typed on the command line, collected from all features, and what follows from it (a fixed time step, the usual island, the town, the renderer). A new feature is one line in the struct and one in `_partes`. | `ambulator_optiones_legere(argc, argv, &optiones, &causa)` |
| `ambulator_nexus_terrenum` | The land and island in the walker: its start options, the island under it, trees and grass of the season, the tiles around the character every frame, jumping to a place, and listing the land for the picture. | `ambulator_nexus_terrenum_curare(cursus)` |
| `ambulator_nexus_castella` | Castles in the walker: their start options, one castle or all sites of the land at the start, and the sites and walls near the character every frame. | `ambulator_nexus_castella_curare(cursus, x, z, other_x, other_z)` |
| `ambulator_nexus_aquae` | Water in the walker: rivers, waterfalls and their spray, the tuff streams, the sea level at the character, and the water of a test scene; fills the light once a frame. | `ambulator_nexus_aquae_in_lucem(cursus, &light)` |
| `ambulator_nexus_petrae` | Rock in the walker: granite, schist and tuff textures for the cliffs, tuff cones, granite blocks and boulders, and the schist and granite shapes of the island, near and far. | `ambulator_nexus_petrae_curare(cursus, x, z)` |
| `ambulator_nexus_antra` | Start options of one feature: cave mouths. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_antra_optiones(&options)` |
| `ambulator_nexus_castra` | Start options of one feature: camps. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_castra_optiones(&options)` |
| `ambulator_nexus_rota` | The command wheel of the walker: which entries it has and why one is refused, opening it, its keys and gamepad buttons. Carrying out a choice stays in tools/ambulator.c. | `ambulator_nexus_rota_aperire(cursus, per_moderamen)` |
| `ambulator_nexus_stelae` | Start options of one feature: carved stones, found words and letters. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_stelae_optiones(&options)` |
| `ambulator_nexus_oppidum` | Start options of one feature: the town, its people, smoke and lights. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_oppidum_optiones(&options)` |
| `ambulator_nexus_conclavia` | Start options of one feature: houses one can enter. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_conclavia_optiones(&options)` |
| `ambulator_nexus_viae` | Start options of one feature: roads and travelers. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_viae_optiones(&options)` |
| `ambulator_nexus_alites` | Start options of one feature: birds, crows, fireflies. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_alites_optiones(&options)` |
| `ambulator_nexus_oves` | Start options of one feature: sheep. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_oves_optiones(&options)` |
| `ambulator_nexus_pugna` | Start options of one feature: fighting. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_pugna_optiones(&options)` |
| `ambulator_nexus_aliger` | Start options of one feature: the flying machine. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_aliger_optiones(&options)` |
| `ambulator_nexus_scansio` | Start options of one feature: climbing. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_scansio_optiones(&options)` |
| `ambulator_nexus_tactus` | Connects the on-screen buttons to the walker: which set fits what the character does now, a tap on the command wheel, the phone's speed log. Option -tactus. | `ambulator_nexus_tactus_curare(cursus)`, `ambulator_nexus_tactus_eventum(cursus, &e)` |
| `ambulator_nexus_unda` | Start options of one feature: rings for the earth wave. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_unda_optiones(&options)` |
| `ambulator_nexus_charta` | Start options of one feature: the map. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_charta_optiones(&options)` |
| `ambulator_nexus_scidulae` | Word cards in the walker: the card that flies to you, the notice, learning the word (its English appears in talk from then on), and the binders. | `ambulator_nexus_scidulae_parare(cursus, program, seed)`; try it with `-additamentum additamenta/scidulae_crebrae.stml` |
| `ambulator_nexus_persona` | Start options of one feature: feet and loose cloth. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_persona_optiones(&options)` |
| `ambulator_nexus_electio` | Start options of one feature: the start menu and the character. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_electio_optiones(&options)` |
| `ambulator_nexus_servata` | Start options of one feature: the save file. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_servata_optiones(&options)` |
| `ambulator_nexus_officina` | Start options of one feature: the workshop of the generators. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_officina_optiones(&options)` |
| `ambulator_nexus_tempus` | Start options of one feature: hour, day length, season. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_tempus_optiones(&options)` |
| `ambulator_nexus_aura` | Start options of one feature: weather, wind, falling things, dust. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_aura_optiones(&options)` |
| `ambulator_nexus_sonus` | Start options of one feature: sound. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_sonus_optiones(&options)` |
| `ambulator_nexus_pictura` | Start options of one feature: renderer, quality, light, depth of field. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_pictura_optiones(&options)` |
| `ambulator_nexus_relatio` | Start options of one feature: logs, pictures written to files, frame times. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_relatio_optiones(&options)` |
| `ambulator_memoriale` | What the walker adds to a recorded session: it tells both sticks clicked together (a bookmark) from one stick clicked alone, and remembers the last step to notice jumps, hits and coins. | `ambulator_baculos_colare(&b, &notitia, ms)` |
| `ambulator_nexus_memoriale` | Recorded play sessions of the walker, from the moment a save loads. F6 or both sticks clicked together is the bookmark. They go to ~/.rhubarb/memorialia; `-memoriale DIR` changes that, `-memoriale -` turns it off. | `ambulator_nexus_memoriale_gradus(cursus, ms)` before a step, `ambulator_nexus_memoriale_curare(cursus, scene)` after it |
| `ambulator_nexus_rogationes` | Start options of one feature: the local port that answers questions. The feature's functions move here from tools/ambulator.c. | `ambulator_nexus_rogationes_optiones(&options)` |
| `ambulator_cursus` | The state of a running walker: the struct `Cursus` that every feature file reads, its constants, and the few functions all of them share. A feature declares its own state as a struct and adds it here as one member. | `ambulator_notare(cursus, "text")` |
| `ambulator_sedes` | Which castles, camps and caves may stand on the new island: spread evenly, best sites first, never where a rock shape or mountain bowl belongs. | `ambulator_sedes_parare(&sedes, piscina, orbis, &mores, &regio)` before anything looks for a place |
| `ambulator_viae` | The roads of the new island: where they go (towns, port, mines, castles), and putting them into the ground. | `ambulator_vias_parare(&viae, piscina, orbis, &regio, latus, VERUM)`, then `ambulator_vias_regioni_dare(&viae, &regio)` |
| `ambulator_viae_opera` | All bridges, fords and milestones of the island, built once; the ones near the player are handed to the ground tiles. A milestone's number is its true distance to the first town by cart road. | `ambulator_viae_opera_parare(&o, piscina, &viae, &regio, texturae)`, then `ambulator_viae_opera_curare(&o, x, z)` every frame |
| `ambulator_viatores` | Gives the travelers near the player a villager's body: they keep right, stop for the player, rest beside the road at night. | `ambulator_viatores_parare(&v, piscina, &viae, semen, 48)`, each frame `ambulator_viatores_gradui` and `ambulator_viatores_locare` |
| `ambulator_deversoria` | Finds free places by the square, the tavern and the well of a town where travelers can rest, and the way to each from the end of the island road. | `ambulator_deversoria_parare(&d, piscina, locus, munia, x, z, 16)` |
| `ambulator_viatores_sermones` | Lets the travelers near the player speak with the villagers' speech bubbles. | each frame `ambulator_viatores_sermoni_dare(&v, &sermones, VERUM)` before `ambulator_sermones_gradui` |
| `ambulator_schisti` | The schist fins and ridges near the walking player: set in the ground, built on worker threads, drawn and walked on. | `ambulator_schisti_curare(&s, x, z, quieta)` |
| `ambulator_graniti` | The big granite domes of the island: grown out of the real slope, built on one worker of their own, drawn and climbed. | `ambulator_graniti_incipere(&g, piscina, loca, n, &regio, radius, 1, dimissio, ctx)` |
| `ambulator_charta` | The filling-in map inside the walker, what each character has explored, and the time it costs the game thread. | `ambulator_chartam_curare(&a, piscina, opifices, &regio, orbis, x, z)` every frame |
| `charta_insulae` | The inked map of the island in square pieces that join exactly: what goes where (also roads, bridges, fords, the town and the port), what the traveller has seen, and one piece as a picture. | `charta_fundum_facere(piscina, &fons)`, then `charta_consilium_facere`, `charta_silvam_facere`, `charta_tesseram_facere` |
| `charta_visus` | The map on screen: opens over the game, drag and zoom by gamepad, keyboard and mouse, an arrow where you stand. | `charta_visum_aperire(&v)`, `charta_visum_agere(&v, viva, ms)`, `charta_visum_pingere(&v, viva, latitudo, altitudo)` |
| `charta_viva` | The same map filling in as you walk: all drawing in background jobs, one at a time, only the pieces that changed. | `charta_vivam_curare(v, x, z)` every frame |
| `ambulator_servata` | The list of saved characters: one file each, in one folder, the first being the file the walker always had. Nothing is deleted; a removed one is renamed. | `ambulator_servata_legere(&s, prima)` |
| `ambulator_signatura` | What goes into the checksum of a walker run: player, time, creatures, possessions (-signatura FILE with -passus, or -rogare signatura). | `ambulator_signaturam_addere(&s, &sources)` |
| `ambulator_electio` | The start menu: choose a saved character, create one (figure and name), put one away. Rules and text. | `ambulator_electio_aperire(&e, prima, NIHIL)`, then `ambulator_electio_curare(&e, &ligamina, tempus)` each step |
| `ambulator_electio_scaena` | The picture behind the start menu: the chosen character at a campfire in the woods with its seedlings around it. | `ambulator_electio_scaenam_pingere(s, sp, index, &q)` |
| `ambulator_castella` | The castles near the walking player. | `ambulator_castella_situs_parare(&c, &regio, x, z)` |
| `ambulator_asseclae` | The pets bought in the dungeon, following and fighting in the overworld: they wait ashore while you swim and leap back to you. | `ambulator_asseclas_gradui(&a, &peculium, &pugna, &mores, speed, licet, dt)` after each fight step |
| `ambulator_praeda` | Acorns from beaten creatures in the overworld: a few from slimes, many from the rare golem, with amounts in the settings panel. | `ambulator_praedam_gradui(&a, &mores, &gigas, &pugna, dt)` after each fight step |
| `ambulator_castra` | The merchant camps near the walking player: a tent of its own shape for each, the badger, fire and crate, three tables with wares to buy, and boxes that stop the walker. | `ambulator_castra_curare(&a, &regio, x, z)` each frame, then `ambulator_castra_locare(&a, index)` |
| `ambulator_campana` | The town's two bells in the walker: strokes, sound that gets softer and duller with distance, swinging. Settings `campana.*`. | `ambulator_campanam_gradui(&a, &mores, &listener, hour, day_seconds, dt)` |
| `ambulator_stelae` | The carved stones near the walking player: mossy or lit, solid, and the tracing game at one of them while the world stands still. | `ambulator_stelae_curare(&a, &regio, &castra, x, z)` and `ambulator_stelae_agere(&a, &notae, &eruditio, x, z, ms)` each frame |
| `ambulator_conclave` | The room while the game runs: prepared in small steps as you come near, entered, walked, drawn and left. | `ambulator_conclave_parare(a, domus, &petitio, &texturae)` |
| `ambulator_corvi` | A flock of crows over every dungeon entrance and nowhere else, up to 700 units away, so that an entrance is found by looking at the sky. | `ambulator_corvi_curare(&a, &regio, &antra.antra, x, z, puncta)`, `ambulator_corvi_gradui(&a, &mores, x, z, hora, secundae)`, then `ambulator_corvi_locare` |
| `ambulator_lampyrides` | The fireflies of the walker's outdoors: finds meadows, banks and forest edges on generated ground. `-lampyrides 0` turns them off. | `ambulator_lampyrides_in_lucem(&a, &regio, &caelum, &spectator, tempus, &lux)` each frame |
| `ambulator_aves` | Robins and blue jays around the walking player: feeds them the ground, the branches of the trees in the picture, the season, hour and rain, draws them and plays their calls from where they are. | `ambulator_aves_gradui(&a, &mores, &tempus, &regio, x, y, z, secundae)`, then `ambulator_aves_locare`; `ambulator_aves_arbores` with the trees of the frame |
| `ambulator_dies` | The time of day, season and day that each saved character keeps, and how fast days go by. | `ambulator_diem_scribere(&p.tempus, &dies)`, `ambulator_diem_legere(&p.tempus, &dies)` |
| `ambulator_hypogeum` | The whole dungeon game inside the walker: give it keys and time, draw it instead of the world, until it says the player is outside again. | `ambulator_hypogeum_intrare(h, os->semen, player)` |
| `ambulator_constitutio` | The walker's settings table, with its plugins and edits. | `ambulator_constitutionem_creare(&a, &optiones, piscina, &vitia)` |
| `ambulator_silva` | The walker's own list of tree species: sizes, seasons, where each one grows. | `ambulator_regio(semen, plaga)` |
| `ambulator_iussum` | The commands that a running walker accepts on its port. | `ambulator_iussum_legere(linea, &iussum)` |
| `ambulator_defectus` | The log of what the walker could not draw: which limit, when, where. | `ambulator_defectum_videre(&d, genus, petita, maximum, omissa)` |
| `ambulator_officina` | The generator workshop in the walker: panel, projects, favourites. | `ambulator_officina_curare(&o)` |
| `ambulator_gigas` | The rare mossy golem of the walker: which lonely rocky places have one, when it wakes and when it gives up. | `ambulator_gigas_quaerere(&g, &pugna, &locus)` |
| `ambulator_pugna` | Slimes and combat in the walker: who moves the character when, slime homes, hearts, getting up again. | `ambulator_pugna_curare(&a, &lusor, &quadrum)` |
| `ambulator_visor` | The ranged weapon under the open sky: taking it out, the camera over the shoulder, what the middle of the screen aims at, and shots that fly there. | `ambulator_visor_curare(&v, &mores, &lusor, &pugna, may, seconds)` each frame, `ambulator_visor_gradui(&v, &q, &pugna, PUGNA_DT)` in each fight step |
| `ambulator_visor_pictura` | Draws those shots, their sparks, the crosshair, the ammunition and the held weapon. | `ambulator_visor_signum_pingere(&v, md, x, y, w, h)` |
| `ambulator_aliger` | The flying machine in the walker: generated ground, the model, sounds. | `ambulator_aligerum_vocare(&a, &lusor)`, `ambulator_aligerum_agere(&a, &lusor)`, `ambulator_aligerum_curare(&a, &lusor, &mores, dt)` |
| `ambulator_unda` | Earth surfing in the walker: ground kind, dust, sounds, slimes thrown aside, B to get off. | `ambulator_undam_curare(&a, &lusor, &q)` |
| `ambulator_circuli` | Surfing rings in the walker: where the ground allows them, notes that climb with the combo, the score with the high score fading in beside it. | `ambulator_circulos_curare(&a, &q)`, `ambulator_circulos_pingere(&a, x, y, latitudo, altitudo)` |
| `ambulator_scansio` | The player climbs houses, castles and cliffs: jump, keep the button held, push towards the wall. | `ambulator_scansionem_curare(&s, &lusor, dt)`, `ambulator_scansionis_personam(&s, &lusor, ms, &l)` |
| `ambulator_pedes` | The player's feet on the walker's ground, slopes and stairs; never changes how the player moves. | `ambulator_pedes_aptare(p, &corpus, solum, tituli, ms, &l)` |
| `ambulator_vicani` | Puts villagers into the hill town of the walker (20 with -oppidum 1; -vicani 0 for none). | `ambulator_vicanos_parare(&v, piscina, &locus, munia, semen, 20)` |
| `ambulator_vallis` | Makes the big granite shapes of the test valley, several at once, and places them. | `ambulator_vallem_gignere(&locus, -1, piscina, NIHIL, NIHIL)` |
| `ambulator_sermones` | Lets the villagers of the walker speak: badgers Japanese, crows Latin. | `ambulator_sermones_parare(&a, vita, semen, argv[0], pictrix, piscina)` |
| `ambulator_tactus` | On-screen buttons for the walker on a phone. Which ones are there depends on what you are doing (walking, surfing, flying, climbing, wheel, map, menus); also the log it keeps there: frame rate, memory, heat. | `ambulator_tactum_modum_ponere(&t, &status)`, `ambulator_tactum_haurire(&t, now, &notice)` |
| `ambulator_fumaria` | Which chimney of the hill town smokes at which hour: bakery before dawn, smithy while working, homes toward evening (-fumaria 0 for none). | `ambulator_fumaria_curare(&f, hora, x, z, ventus, ms)` |
| `ambulator_lapides` | Real stones on the town houses nearest to the eye: built by a worker, given back when far. | `ambulator_lapides_curare(&a, opifices, sp, eye)`, then `ambulator_lapides_locare(&a, index)` |
| `ambulator_puteus` | The town well's bucket and rope: down, filled and up again in time with the hands of the villager who draws water. | `ambulator_puteum_gradui(&p, vita, seconds)`, then `ambulator_puteum_locare(&p, eye, index)` |
| `ambulator_oppidum` | Loads the town as the player walks up and gives its memory back afterwards; from afar a simple town without textures. | `ambulator_oppidum_curare(&a, workers, x, z)` each frame, then `ambulator_oppidum_opera` |
| `ambulator_lumina` | The hill town and the merchants' camps at night: lanterns, lit windows, forge and oven, and a halo for far lights. On by default (3); setting pictura.nox or -lumina-foris: 0 off, 1 glow, 2 light and shadow, 3 bounced light. The Potato picture never goes above 1. | `ambulator_lumina_locare(&a, elevatio, minuta, tempus, index)` |
| `ambulator_pugna_pictura` | Draws the slimes, swings, sparks and hearts, and poses the character while it fights. | `ambulator_pugna_pictura_creare(piscina, limax)` |
| `ambulator_pugna_sonus` | A sound for each combat event, through the walker's ambient sound. | `ambulator_pugna_sonum_gradui(&s, &ambiens, &pugna)` |
| `genitor_index` | The menu of projects in that workshop. | `genitor_index_addere(&index, textus)` |
| `genitor_tabella` | The panel of generator parameters in that workshop. | `genitor_tabella_initiare(&t, g, petitio)` |
| `tools/ambulator` | The program: its options, loop and drawing. | `bin/ambulator -h` |
| `tools/charta` | The program: draws the inked map of the island as a picture, whole or as known after a walk. | `bin/charta -imago map.png -iter 0,0,500,300` |
| `tools/servata_conferre` | The program: lists what differs between two saved characters. | `bin/servata_conferre a.volumen b.volumen` |
| `tools/servatum_adde` | The program: copies a character from a separate save into a free slot of the game's saves; the source and the full slots stay as they are. | `bin/servatum_adde separate.volumen possessiones.volumen` |

### `tiro`

The starter: a tiny complete game to copy. A figure gathers lights on a
plain floor against the clock. `./tools/ludum_novum.sh NAME` makes a new
game out of it; [new-game.md](new-game.md) goes on from there.

| Module | What it is for | Start with |
|---|---|---|
| `tiro_ludus` | The rules: where the lights are, what is caught, when a round ends. | `tiro_ludus_gradi(&ludus, x, z)` |
| `tiro_scaena` | The floor, the boxes, the lights and the figure. | `tiro_scaenam_struere(&scaena, "none", "", piscina)` |
| `tiro_servata` | What a saved game holds. | `tiro_servata_aperire(&servata, via, &progressus, &status)` |
| `tools/tiro` | The program: keys, sounds, menus and the loop. | `bin/tiro -usus` |

### `scaenae_heroum`

The test stage for a character. `tools/heros_theatrum.sh heroes/NAME.stml OUTDIR [ART...]` makes the test stage:
a page with all 33 situations playing next to the concept art, problems circled.
Problems the approved characters have too (`probationes/fixa/heros_theatrum.tsv`)
are not counted.

| Module | What it is for | Start with |
|---|---|---|
| `tools/heros_theatrum` | Draws the scenes as picture sheets and writes the page. | `tools/heros_theatrum.sh heroes/fox.stml OUTDIR` |
| `heros_scaenae` | Puts one character through every situation of the games (all moves, slope, stairs, cart, surfboard, bow) and lists what is broken. | `heros_scaenas_creare(statua, tituli, piscina)` |

### `saltator`

A complete second game: a side-on platformer that knows nothing of the
walker. Its rules of movement are in the family `saltus`.

| Module | What it is for | Start with |
|---|---|---|
| `saltator_constitutio` | The same numbers in the settings table. | `saltator_constitutio_instituere(tabula, &mores, &causa)` |
| `saltator_editio` | Edits the level while the game runs, with undo. | `saltator_editio_facere(&editio, "move tabula_a 42 3")` |
| `saltator_pictura` | Draws the level and the player. | `saltator_pictura_pingere(pictura, index, sp, &ludus, &prior, pars, latitudo, altitudo, &numeri)` |
| `saltator_sonus` | Sound effects and quiet background sound. | `saltator_sonum_aperire(&sonus, piscina, res, FALSUM, volumen)` |
| `saltator_servata` | Saved games: coins, checkpoint, wins. | `saltator_servata_aperire(&servata, via, via_campi, tabula, piscina, &notitia)` |
| `saltator_fenestra` | The window and which key does what. | `saltator_fenestra_aperire(&f, piscina, "Saltator", latitudo, altitudo, FALSUM, VERUM)` |
| `tools/saltator` | The program: its options and loop. | `bin/saltator -h` |

### `harena`

The fight room: one hand-made room, a fixed camera from above at an angle,
waves of slimes and sporelings, which turn from kind to dark. Seven
characters can fight there. With the option `-hypogeum` the room is replaced by floors from
`hypogeum`, which you explore and leave by the stairs down. There a second
player can join by pressing Start on another gamepad. Some of the floors are
played from the side, like `saltator`: the setting `harena.saltus.per` says
one in how many, and the option `-saltus` starts on one. Some of these are
minecart rides, where the cart rolls by itself and you jump: the setting
`harena.carrus.per` says one in how many, and `-carrus` starts on one. There the wheels throw sparks
and rumble on the rails, and the piece `fodina` from the song book plays
(`harena.musica` is the volume of all music in the dungeon; `harena.carrus.illisus` picks one of three landing sounds; `bin/auditio -carmen fodina` plays it alone).

The other places have their own pieces too. `harena_musica`
picks them: `cella`, `cisterna` or `caverna` by the look of the floor,
`gigas` or `truces` while a boss is awake, `bellum` on the warzone
floors, `saltus` on side-on floors, `vorago` until the hole closes, and
`circus` from the start signal of a kart race to the finish line. A change fades, slowly after a boss falls. The floor's piece then
goes on from the bar where the boss interrupted it. `bin/harena -gigas` and
`bin/harena -truces` play the boss pieces in the boss's room alone.

Once or twice in a ride the camera swings behind the cart and there are three
rails side by side: left and right change rails, rocks are jumped, beams are
ducked under (hold down, or the dodge button), and wagons have to be steered
around. Then it swings back. `-semitae` starts right before such a stretch.
After the first obstacles a stretch goes on with two or three of these, in an
order the level decides: the whole bed of rails bends left and right
(`-flexae`), rails break off and only one or two go on (`-fractae`), or the
rails part, each on its own fast curve, with signs that show how many acorns
and how much trouble each way holds (`-divisae`). Now and then a heart floats
at the top of a high jump or on the hardest way, more often when you are hurt.
Every
second one that is left is a kart race of three laps against five of the other
characters (`harena.circus.per`, `-circus`): A drives, X
brakes, B or a trigger hops and drifts, and a long drift gives a boost. On some
floors (`harena.vorago.per`) you are a hole instead: you
swallow the things on a table, then the whole room, then a hall with a
stone golem and the rubble over the stairs; `-vorago` starts there, `-alchemista` in the alchemist's lab with two trolls (floors 7 to 10, 19 to 22 and so on), `-ludicrum` in the courtyard of a wooden toy castle that two monsters have set up on their table (`harena.ludicrum.per`; it takes turns with the other holes). From floor 7 on, some floors
(`harena.bellum.per`) are a warzone: you cross a battlefield: an endless stream of enemies
walks down three lanes, friendly towers shoot at them, and halfway you defend
a crystal for 30 seconds before the way to the stairs opens; `-bellum` starts
there. From floor 10 on, after a plain battlefield, a deeper one can come
(`-bellum-altum` starts there). It asks for
something else: trolls and rock golems come down the lanes, and ten of them
must fall before the barrier drops. Alone you have an ally there: a character
you didn't pick, with ten skill points placed by chance under the rules of the
skill trees. On a swarm floor monsters
stream in from every side of an open field for five minutes. The fallen leave lights,
and each full bar offers three powers that last for this floor; then a giant
comes. `-turba` starts there; in an ordinary descent it can turn up from floor 2 on
(`harena.turba.per`), whatever the build, since the floor brings its own powers
(`harena.turba.puncta` can ask for skill points first). With `-gigas` you
fight one huge mossy golem instead; it also waits in the boss hall on every
third floor. A second player can join there too.

Which floor is which: floor 1 and every third floor (the bosses) are ordinary
ones, and minecarts are on floors 5, 11, 17 and so on. All other floors are drawn
with the seed (`harena_ordo`): never the same kind twice in a row, and a kind you
have not met for a while becomes more likely. Another `-semen` gives another
order. With one or two seedlings in your purse the stealing level comes on floor
2 or 4. A `per` setting of 0 removes a kind.

With `-insidiae` you start in a trap room, for one player: vanish (F, or Y
on a gamepad), place standing stones, barrels and tripwires (L or a trigger;
held while walking it lays a line; E or RB takes the next kind), then strike
one end. Every link hits harder than the one before, and a chain of five or
more ends in a wave that grows with its length. Pieces that hang together
glow, so a gap can be seen before it matters.

With `-furtum` you are the turnip, in a level about stealing. A crow has a rug
with pictures of three things; monsters own them. Take a thing (strike), drag it
to the rug, or drop it (strike again). Monsters only chase you when they see you
with a thing: whoever catches you carries it back home, and nothing else is
lost. Among the turnips in a garden bed you are just another turnip while you sit
still, and nobody looks under a table. A squeak (jump) lures them. With all three
things on the rug the crow pushes its bookshelf aside. A sprinkler, a kettle or a
music box (two of them in every room) can be turned on with a strike: the nearest
monster with nothing better to do has to walk over and turn it off again. Hold
dash to sing (up and down bends the note): every monster in the room slowly drifts
over, harmless and dreamy, for as long as you sing and four seconds longer.

Once you own a seedling, the dungeon can have this level too: with the
setting `harena.furtum.per` 18 it takes floors 14, 32 and 50 (0, the default: none;
one player only). You are one of your own seedlings there, and the crow pays ten
acorns for every thing. `-furtum` alone always starts the level by itself.

Trolls guard the hoist from floor 6: one on floor 6, two on 9, three on 12 and below
(`harena_hypogeum_trucum`). `-truces 1`, `-truces 2` and `-truces 3` start in a room with
them; `-hypogeum -solum 9 -cubiculum boss` starts in the hall of a floor.
Without `-cubiculum`, `-solum N` gives the floor you would find on the way
down, so `-solum 7` is the battlefield.

| Module | What it is for | Start with |
|---|---|---|
| `harena_conclave` | The room: its size and pillars. | `harena_conclave_incipere(&pugna, &mores, I, semen)` |
| `harena_pictura` | Draws the room, the figures, sparks and dust. | `harena_pictura_pingere(pictura, index, sp, &pugna, &prior, &mores, &visus, personae, pars, latitudo, altitudo)` |
| `harena_hypogeum` | The rules of walking a generated floor: rooms, key, gate, hoist, stairs, sleeping creatures, and what two players do together. | `harena_hypogeum_incipere(&h, &pugna, &mores, &incolarum, I, semen)` |
| `explosio` | Whom a blast reaches and how strongly; hurting them is a second call. | `explosio_tangere(&pugna, x, y, z, 3.5f, 1.0f, tacti)` |
| `harena_dolia` | The barrels of a floor as rigid bodies: fuse, chain, blast, and a pushed barrel that rolls. | `harena_dolia_creare(piscina)`, once; `harena_hypogeum_dolia_dare` hands it to the floors |
| `harena_fauces` | A player becomes a hole for ten seconds: creatures and barrels fall in; never near walls, never in a shrine. | `harena_fauces_creare(piscina)`, once; `harena_fauces_ante` and `harena_fauces_post` around each step |
| `harena_fauces_pictura` | Draws that hole: opens the floor, shows the shaft, hides the player. | `harena_fauces_pictura_creare(piscina)` |
| `harena_hypogeum_pictura` | Draws a generated floor; walls in front of the player sink. | `harena_picturam_locum_ponere(pictura, harena_hypogeum_locare, hp)` |
| `harena_saltus` | The rules of a platforming floor: hearts, lanterns to come back to, two players. | `harena_saltus_incipere(&saltus, &pugna, &mores, semen, profunditas, piscina)` |
| `harena_saltus_campus` | Makes such a floor from a seed and a depth, and proves that it can be finished. | `harena_saltus_campum_generare(semen, profunditas, 0, &campus)` |
| `harena_saltus_pictura` | Draws it: stones, planks, spikes, lanterns, and the camera from the side. | `harena_saltus_picturam_incipere(p, pictrix, &saltus)` |
| `harena_carrus` | The rules of a minecart floor: hearts, lanterns to come back to, acorns, two carts. | `harena_carrus_incipere(&carrus, &pugna, &mores, semen, profunditas, piscina)` |
| `harena_carrus_campus` | Makes the track from a seed and a depth, moves a cart on it, and proves that it can be finished. | `harena_carrus_campum_generare(semen, profunditas, 0, &campus)` |
| `harena_semitae` | The stretch seen from behind the cart: three rails, rocks to jump, beams to duck under, wagons to steer around, bends, broken rails and a parting of the ways, and a path that is always free. | `harena_semitas_generare(&sors, x, y, celeritas, difficultas, docet, &semitae)` |
| `harena_carrus_pictura` | Draws it: rails on trestles, carts, rocks, stalactites, acorns. | `harena_carrus_picturam_incipere(p, pictrix, &carrus)` |
| `harena_circus` | The rules of a race floor: start, three laps, places, five rivals, acorns, slimes on the road, coming back after a fall. Nobody can lose. | `harena_circus_incipere(&circus, &pugna, &mores, &vehiculi, semen, profunditas, piscina)` |
| `harena_circus_campus` | Makes the track of a race floor from a seed and a depth, with ramps, boost pads, acorns and slimes. | `harena_circus_campum_generare(&campus, semen, profunditas, piscina)` |
| `harena_circus_pictura` | Draws it: the road through a glowing cavern, karts with the other characters, sparks, and the camera behind the kart. | `harena_circus_picturam_incipere(p, pictrix, pictura, &circus)` |
| `harena_vorago` | The rules of a hole floor, phase by phase: table, room, golem hall, rubble, then your own character walks down the stairs. Cannot be lost. | `harena_vorago_incipere(&vorago, &pugna, &mores, semen, profunditas)` |
| `harena_vorago_scaena` | One set of things with its physics and its hole; what every phase shares. | `harena_scaena_agere(&scaena, &devoratio)` |
| `harena_vorago_aula` | The last hall: thrown boulders feed the hole until the golem fits; in the lab two trolls stand there instead. | `harena_aula_gradi(&aula, &pugna, &mores, NIHIL, x, z, &devoratio)` |
| `harena_ludicrum` | The toy castle on the table: loose wooden blocks, figures on stands, and the courtyard in which the hole starts. | `harena_ludicrum_instruere(res, semen)` |
| `harena_ludicrum_pictura` | The models of the toys: blocks painted like stone but bare wood underneath, trees, a die, painted grass. | `harena_ludicrum_fingere(&faber, genus, varietas)` |
| `harena_vorago_voces` | What the creatures say or think about the hole: short lines by cause, at most three at a time. | `harena_voces_gradi(&voces, &visa)` |
| `harena_vorago_sermones` | All the lines, one per row, by speaker, cause, room and thing; add yours here. | `harena_vorago_sermones(&numerus)` |
| `sermones` | Picks a line from any table and remembers what was heard, so nothing comes again soon. | `sermones_eligere(tabula, numerus, &memoria, &petitum, &sors)` |
| `harena_vorago_campus` | Lays the table and furnishes the room (dining room or alchemist's lab) from a seed; the solid shape of every thing. | `harena_vorago_mensam_instruere(res, camera, semen)` |
| `harena_vorago_pictura` | Draws it: cups, plates, potions, furniture, the shaft, and the camera that moves back from the table. | `harena_vorago_picturam_incipere(p, pictrix, &vorago)` |
| `harena_bellum` | The rules of a battlefield floor: cross to the crystal, defend it, get to the stairs; deeper: beat ten bosses beside an ally. | `harena_bellum_incipere(&bellum, &pugna, &mores, semen, profunditas)` |
| `harena_bellum_campus` | Its map from a seed: lanes, ridges, towers. | `harena_bellum_campum_generare(semen, profunditas, &campus)` |
| `harena_bellum_pictura` | Draws it: ground, towers and their shots, crystal, barrier, nests. | `harena_bellum_picturam_incipere(p, pictrix, &bellum)` |
| `harena_turba` | The rules of a swarm floor: hold out five minutes, collect lights, beat the giant. | `harena_turba_gradi(&turba, &pugna, &mores, voluntates)` |
| `harena_turba_pictura` | Draws it: the field, the lights, the blasts, the stairs. | `harena_turba_picturam_incipere(p, pictrix, &turba)` |
| `turba_auctus` | Which three power-ups a full bar offers, and which are already taken. | `turba_auctus_offerre(&aucta, habiti, telum, laesus, &sors, oblati)` |
| `insidiae` | The chain machine alone: standing stones that topple, barrels, tripwires, and which of them sets off which. Exact rules, no physics, so the forecast is always what happens. | `insidiam_ponere(&i, INSIDIA_SAXUM, x, z, 1.0f, 0.0f)`, `insidiam_agere`, then `insidiae_gradi` each step |
| `harena_insidiae` | The trap room: being unseen, placing pieces in lines, curious monsters, what a chain does to them and the wave at its end. | `harena_insidiae_gradi(&h, &pugna, &mores, voluntates, &struens)` in place of `pugna_gradi` |
| `harena_insidiae_pictura` | Draws and sounds it: hall, pieces, fire on the wire, thought bubbles, supplies, the count. | `harena_insidiarum_picturam_gradui(p, pictura, &pugna)` |
| `harena_furtum` | The stealing level: the turnip, three things, what monsters see and hear, the crow and its bookshelf. Cannot be lost. | `harena_furtum_gradi(&f, &pugna, &mores, &voluntas)` in place of `pugna_gradi` |
| `harena_furti_campus` | Its two maps, drawn in letters, and what they mean for walking, seeing and finding a way. Add a map there. | `furti_campum_facere(&campus, mappa, FALSUM)` |
| `harena_furti_pictura` | Draws and sounds it: garden beds, tables, the six things, crow, sight dots, speech bubbles. | `harena_furti_picturam_gradui(p, pictura, &pugna)` |
| `harena_lateris_formae` | Shapes that both kinds of side-scrolling floor use: lantern, stairs, tinted stone. | `harena_formam_lucernae(piscina, &forma, VERUM)` |
| `harena_lumen` | Experiment, off by default: everything that glows in the dungeon really lights the room. | `harena_lumen_accendere(l, pictura, h, index, locus, mundi, &lux)` |
| `harena_scriptura` | Writes over the picture: hearts, map, key, golem health, hints, the fade on the stairs. Knows no window. | `harena_scriptura_hypogeum(&s, &h, &pugna, &gigantis)` |
| `harena_apparatus` | Loads every model the fight games need and builds their pictures, for any game that opens a fight room or dungeon. | `harena_apparatum_struere(&a, piscina, &library, sp, HARENA_LOCUS_HYPOGEUM)` |
| `harena_descensus` | One visit to the dungeon: floors in order, falls, the way back out. Knows no window, so another game can run it. | `harena_descensus_gradi(&d, &pugna, &mores, voluntates, dimidium)` |
| `harena_descensus_pictura` | Picture and sound for that visit: decides which place is drawn now. | `harena_descensus_picturam_locare(&dp, &d)` |
| `harena_gigas_pictura` | The boss's mossy room, dust, shaking and camera; the golem itself is drawn by gigas_pictura. | `harena_gigas_pictura_creare(piscina, &gigas_glb, &saxum_glb)` |
| `harena_reditus` | Saves a dungeon run at the start of each floor and starts that same floor again. | `harena_reditus_agere(&saved, &descent, &fight, &rules)` |
| `harena_personae` | Keeps up to eight dungeon characters, each with its own figure, name, skills and run. The first one is the folder older versions already used. | `harena_personam_creare(&p, figure, "Hazel", &slot, piscina)` |
| `harena_electio` | The list of those characters: choose, create, put away, by touch, keys or gamepad. | `harena_electio_aperire(&e, "build/harena", piscina)`, then `harena_electio_curare(&e, &ligamina, piscina)` each step |
| `harena_sedes` | Decides which gamepad belongs to which player. | `harena_sedes_accipere(&sedes, &notitia, VERUM)` |
| `harena_tactus` | Which on-screen buttons the dungeon shows when, and its hints reworded for fingers. | `harena_tactus_bullae(HARENA_TACTUS_LUDUS, &count)` |
| `harena_tactus_descensus` | Which of those buttons the descent needs right now; the dungeon and the walker's caves share it. | `harena_tactus_descensus(&descent, &fight)` |
| `harena_merces` | Joins `merces` to the dungeon: buying, what is kept after a fall, the golem's reward, all numbers as settings. | `harena_merces_ante` before and `harena_merces_post` after `harena_hypogeum_gradi` |
| `harena_merces_pictura` | Draws the camp, the merchant, wares, acorns and pets, all built from code. | `harena_merces_locare(mp, &merces, &h, index, mundi)` |
| `harena_merces_scriptura` | Writes the acorn count, dash charges, prices and messages. | `harena_merces_scribere(&merces, &mores, &pugna, tabula, piscina, VERUM)` |
| `harena_artes` | Watches the fight for combinations of skills and elements and writes new ones into the notebook of `artes`. | after each step: `harena_artes_gradi(&h, &artes, &d->iactus.missilia, &d->elementa.leges)` |
| `harena_arbor` | Works the skill tree screen with the dungeon's keys and left stick, and writes the "New in your notebook" message. Also draws the XP bar and the level-up message. Used by the dungeon game and by the walker's caves. | `harena_arborem_aperire(&a, &ligamina, player)`, then every step `harena_arborem_curare(&a, &ligamina, &artes)`; after a fight step `harena_arbor_victos_curare(&visus, &artes, &mores, &merces, dt)` |
| `harena_iactus` | Joins the thrown acorn to the dungeon: throws in hand that come back one by one, the nearest enemy when nobody aims, barrels, the switches as settings. | put `d->iactus.voluntates[k]` (with `telum`), `modi[k]` and `arci[k]` before `harena_descensus_gradi` |
| `harena_elementa` | Joins the elements to the dungeon; with the setting `elementa.dolia` every barrel is a frost barrel, and a thrown acorn with `iactus.frigida`, `iactus.ignea` or `iactus.fulgens` brings its element to whoever it hits and to the floor. | `harena_elementa_gradi` last, after everything that hurts |
| `harena_elementa_pictura` | Draws frozen enemies' crystals, ice and fire on the floor, flames on burning enemies, lightning, what an acorn or sprout carries, and frosted barrels; throws shards, plays the sounds. It reads only the state of `pugna_elementa`, so frost from any source looks the same. | `harena_elementa_locare(p, &elementa, hypogeum, missilia, pugna, index, mundi, pars)` |
| `harena_iactus_pictura` | Draws acorns, turrets, the aimed path with its landing circle, and the throws left above the head. | `harena_iactus_locare(ip, &iactus, index, mundi)` |
| `harena_machinae` | Things on joints in the dungeon, in the same physics world as the barrels: double doors in ordinary doorways that swing when somebody walks through, a hit, an acorn or a blast moves them, and close by themselves; lanterns on chains at the pillars that fall and burn when hit again or hard; lifts beside high platforms that rise when a player stands on them and put a heart on the platform; mills on bridge crossings whose turning beam shoves players and creatures, can be jumped, and hurts creatures when a hit whirls it. The way to the stairs never needs any of them. The setting harena.machinae says how many of the places get a door, lift or mill, in percent; 0 removes all of them. | `harena_machinae_ante(m, partes, &h, &pugna)` before `harena_hypogeum_gradi`; after the acorns and before `harena_elementa_gradi`: `harena_machinae_post(...)`; `harena_descensus` does both |
| `harena_machinae_pictura` | Draws doors, lanterns, chains, brackets, lifts and mills, smoothly between two steps; throws sparks and plays the sounds. | `harena_machinae_locare(p, machinae, hypogeum, index, pars)` |
| `harena_ictus_pictura` | Draws what the melee skills do: flying blades, the whirlwind, the frost ring, the shaken ground, and swings in the colour of their element. The dungeon and the open world both use it. | `harena_ictus_locare(p, &ictus, &pugna, index, pars)` |
| `harena_mores` | Numbers of camera and effects, as settings. | `harena_mores_instituere(tabula, &mores, &causa)` |
| `harena_ordo` | Which kind of floor comes next in the dungeon. Boss floors and minecarts are fixed; every other floor is drawn with the seed from a table of kinds that this depth and this player allow, never the same kind twice in a row. A new kind is one line in the table. | `harena_ordo_locus(&o, &mores, floor)`, then `harena_ordo_notare(...)` |
| `harena_musica` | Which piece of music the place wants: one for each look of the floors, for each boss while it is awake, and for each special kind of floor. | `harena_musica_carmen(&d)` |
| `harena_sonus` | A sound for each event of the fight. | `harena_sonum_gradui(&sonus, &pugna)` |
| `harena_acta` | Records and replays the player's input. | `harena_acta_addere(&acta, voluntates)` |
| `harena_fenestra` | The window and which key does what. | `harena_fenestra_aperire(&f, piscina, "Harena", latitudo, altitudo, FALSUM, VERUM)` |
| `tools/harena` | The program: its options and loop. | `bin/harena -persona rabbit` |

### `vorago`

A small game about rigid bodies: a hole in the ground is steered under
things and grows with what falls in. It has seven levels (meadow, orchard,
sheepfold, market, quarry, tower, castle), chosen with keys, gamepad or a click, and
keeps the best times. The best run is shown as a ghost, and at the end
everything swallowed falls into a heap in a cavern. It cannot be lost.
Its sounds are made by the code; there are no sound files.

| Module | What it is for | Start with |
|---|---|---|
| `vorago_ludus` | The state of the game, advanced one fixed step at a time. | `vorago_ludus_gradi(&ludus, &voluntas, NIHIL)` |
| `vorago_mores` | All numbers of hole, growth, fall and camera in one place. | `vorago_mores_ordinarii()` |
| `vorago_campus` | A level: which things stand where, how fast the hole grows, the camera. Read from an STML file. | `vorago_campus_legere(textus, &campus, piscina)` |
| `vorago_campi` | The levels built into the program, in the order they are played. Generated from `campi/vorago/`. | `vorago_campi_textus(k)` |
| `vorago_formae` | The things a hole can swallow, by name: their solid shape and their model. | `vorago_formam_struere("saxum_3", &forma, piscina)` |
| `vorago_structurae` | The things that are more than one block: trees, baskets, carts. One table row each. | `vorago_structuram_struere("malus", &forma, piscina)` |
| `vorago_mensurae` | The smallest hole a shape fits through, and whether a level can always be finished. | `vorago_campum_iudicare(&ludus, &iudicium)` |
| `vorago_murus` | A wall or a round tower of the wall kit (`muri`) whose stones the hole can swallow. It says which stones lose their support when the hole passes under it. | `vorago_murum_struere(&praecepta, &murus, piscina)`, `vorago_murum_subruere(&murus, status, x, z, radius)` |
| `vorago_grex` | Sheep that graze, wander and run from the hole, and become ordinary tumbling bodies when the ground goes. | `vorago_grex_gradi(&grex, &campus, mundus, corpora, cibi, &fauces, dt)` |
| `vorago_regio` | What is around a level and never touched: ground, grass, trees, walls. One table row per look. | `vorago_regionem_struere(&campus, &regio, piscina)` |
| `vorago_dux` | A player that plays itself, to prove the level can be finished. | `vorago_dux_voluntas(&dux, &ludus)` |
| `vorago_acta` | Records and replays the player's steering and throws. | `vorago_acta_addere(&acta, &voluntas)` |
| `vorago_umbra` | The ghost: replays the recording of the best run in a game of its own and keeps only the path of the hole. Its rings shrink when they come near the player's own hole, so they never cover it. A recording of another level or version is recognised and never shown. | `vorago_umbra_parare(&umbra, gradus)` |
| `vorago_caverna` | The pile after a level: a second world into which everything swallowed falls, in the same order. | `vorago_caverna_creare(&caverna, &ludus, piscina)`, `vorago_caverna_gradi(&caverna, NIHIL)` |
| `vorago_caverna_pictura` | Draws the cavern and the pile. | `vorago_caverna_pingere(p, index, sp, &caverna, &prior, pars, latitudo, altitudo, NIHIL)` |
| `vorago_pictura` | Draws the level, the hole and its shaft, and the ghost. | `vorago_pictura_pingere(pictura, index, sp, &ludus, &prior, pars, &umbra, lapsus, latitudo, altitudo, NIHIL)` |
| `vorago_oculus` | The camera that looks at the level, falls through the hole and looks at the pile. | `vorago_oculus(&mores, x, z, distantia)` |
| `vorago_sagitta` | An arrow at the edge of the screen to the last things, when none is in view. | `vorago_sagittam_quaerere(&ludus, &oculus, latitudo, altitudo, &area, &sagitta)` |
| `vorago_fenestra` | The window, which key does what, and one-finger steering. | `vorago_fenestra_aperire(&f, piscina, "Vorago", latitudo, altitudo, FALSUM, VERUM)` |
| `vorago_tabella` | The large buttons for choosing a level, pausing, ghost, sound and going on: the same for a finger, the mouse, keys and gamepad. | `vorago_tabellam_electionis(&tabella, tituli, optima, numerus, campus)` |
| `vorago_tempora` | Best time per level, the recording of the best run, and the ghost and sound settings, kept in a saved game. | `vorago_tempora_addere(&tempora, campus, gradus, hora, acta, &servatum)` |
| `vorago_soni` | Which sounds a step of the game makes, how loud and from which side, and the sounds themselves, made from numbers. Opens no sound device. | `vorago_soni_ludi(&auris, &ludus, iussa)` |
| `vorago_sonus` | Plays them. Without a sound device the game goes on silently. | `vorago_sonum_aperire(&sonus, piscina, VORAGO_SONI_ORDINARIUM)` |
| `tools/vorago` | The program: its options and loop. | `bin/vorago -dux` |
| `tools/vorago_specimen` | Checks levels without a window: smallest holes, whether each can be finished, time per step, length and loudness of the sounds. | `bin/vorago_specimen campus pomarium` |

### `mundi_vestigia`

| Module | What it is for | Start with |
|---|---|---|
| `mundi_vestigia` | Hashes of the parts of a generated world, to compare two machines. | `mundi_vestigia_computare("terra", &auditor)` |
| `tools/mundi_vestigia` | The program: prints the hashes, one line for each part. | `bin/mundi_vestigia -sectio castella` |

## Credits and licences

Material by other people that lies in this repository and that these
modules use. Files in the separate asset library have their own list
(`bibliotheca_rerum_index`).

| What | Where | From | Licence |
|---|---|---|---|
| Stroke data for hiragana and katakana | `lib/ductus_tabula.c` | KanjiVG, (C) 2009-2011 Ulrich Apel, <http://kanjivg.tagaini.net>; adapted: curves turned into evenly spaced points | Creative Commons Attribution-Share Alike 3.0, <http://creativecommons.org/licenses/by-sa/3.0/>. That file stays under this licence, and a program that uses it has to name the author (`DUCTUS_AUCTOR`). |
| Japanese font for the walker | `linguae/iaponica/iaponica.otf` | Noto Sans JP, (C) 2014-2021 Adobe, cut to the characters in use | SIL Open Font License 1.1, `linguae/iaponica/OFL-iaponica.txt` |
| Fonts for the tests | `probationes/fixa/fusura` | Cardo and Noto, listed in `LEGE_ME.md` there | SIL Open Font License 1.1, texts beside the fonts |

`lib/ductus_tabula.c` can't be generated again from this repository,
because the KanjiVG files aren't in it. `./tools/ductus_generare.sh
-probare` checks its SHA-256, so that a change by hand shows.
