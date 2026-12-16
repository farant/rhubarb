<!-- issue 00634 | source: audit of 2026-12-15 | written 2026-12-15 -->
# First milestone: a coloured square on the television, moved by a pad, on Windows, rebuilt by a session

status: open
kind: work item
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: fenestra (window), moderamen (pad), ludus_fenestra / tempus (loop), tools/windows (build), mundus (world)
platforms: Windows (the PC by the television); macOS for the parts that can be built first
found by: X5-first-milestone.md, "Smallest pieces of work, in order", with F3-F10

## What is wanted

The plan's first milestone (SEQ 7.20-7.25 in the business plan):
on the Windows PC by the television, a program shows a coloured
square whole-screen, a game pad moves it, and a coding session can
rebuild it and see the result without Fran at the keyboard. After
the square, the world (mundus) takes its place.

## What already exists (at dd41b2c2e)

- Pad: `moderamen` (the game-pad library) is in main with a Windows
  XInput body, `lib/moderamen_fons_windows.c`, nine suites green
  under MSVC and two Windows recordings in
  `probationes/fixa/moderamen/windows/`. Nothing turns readings into
  intents yet.
- Clock: `fenestra_tempus` has a Windows body.
- Pixel table, text and fonts: portable, in `lib/fenestra_textus.c`
  behind `include/tabula_pixelorum.h`.
- Frame loop: `ludus_fenestra_currere` (`lib/ludus_fenestra.c`) and
  the frame timer `include/tempus.h`; both compile under MSVC.
- Screenshot without a screen: `ludus_fenestra_imaginem_scribere`
  writes the last presented frame as PNG through the house's own
  PNG writer, also from a headless table.
- Building one program on the PC: `tools/windows/moderamen_struere.sh`
  (closure from aedilis, `cl` per source, link, atomic `.novum`
  rename into `bin/`).
- Starting and watching a child process: `processus_incipere`,
  `_pulsare`, `_metere`, `_abrumpere` with a Windows body.
- Missing: any Windows window body (`lib/fenestra_windows.c`); about
  30 Windows tests wait on it to link (porta_windows.worklog.md:332).

## Work items, in order

Parallel unless a wait is named.

1. **Windows window body.** Waits on nothing.
   - New `lib/fenestra_windows.c`: all 38 functions of
     `include/fenestra.h` defined. Real work in `fenestra_creare`
     (plain window, or borderless over the whole monitor for
     `FENESTRA_PLENA_VISIO`), `fenestra_destruere`,
     `fenestra_debet_claudere`, `fenestra_perscrutari_eventus`
     (drain the message queue into the event ring, as the Mac body
     does through `impellere_eventum`), `fenestra_expectare_eventus`,
     `fenestra_obtinere_eventus`, `fenestra_obtinere_magnitudinem`,
     `fenestra_creare_tabulam_pixelorum`, `fenestra_praesentare_pixela`,
     `fenestra_occultare_cursorem` / `_ostendere_cursorem`,
     `fenestra_spatium_schirmi`. The rest (key and mouse injection,
     menu, `fenestra_fossas_ponere`, `fenestra_numerus_nativus`) may
     return FALSUM or do nothing; `ludus_fenestra_currere` tolerates
     `fenestra_fossas_ponere` failing.
   - Present: the table holds bytes R,G,B,A (`a<<24|b<<16|g<<8|r`,
     `lib/fenestra_textus.c:11`); a 32-bit GDI DIB reads B,G,R,x and
     is bottom-up unless given a negative height (general knowledge,
     verify). Copy with the red/blue swap into a top-down DIB
     section.
   - `#pragma comment(lib, "user32")` and `"gdi32"` in the body (the
     build script names no system libraries).
   - Keys, if wanted (Escape to leave): `claves_codex_ex_windows` in
     `include/claves_physicae.h` and `lib/claves_physicae.c`.
   - Add `fenestra_windows.c` wherever the house lists window bodies
     by hand (briar's list was one, porta_windows.worklog.md:146-147).
   - Fix the header comment while there (issue
     `fenestra-header-names-missing-platform-files`).
   - Proof: the `probationes/probatio_fenestra*.c` that do not inject
     Mac keys link on Windows; a window opens whole-screen on the TV;
     a test draws a red pixel and reads it back as red in the PNG.
2. **The square program.** Waits on 1 only for the window; the
   headless path, the pad and the PNG can be built and tested on
   the Mac now, replaying the Windows recordings.
   - New `tools/<name>.c` (working name open): opens the window
     whole-screen, opens `moderamen_fons`, each frame collects,
     applies `moderamen_zona_applicare`, moves a square by seat 0's
     left stick, changes colour on button A, presents.
   - `-fumus N`: N frames headless on `tabula_pixelorum_creare_nuda`,
     exit 0.
   - Writes a PNG of the frame when a request file appears
     (`ludus_fenestra_imaginem_scribere` or `imago_png_scribere`) and
     appends a log line to a known path (no logging unit exists;
     plain stdio).
   - New `tools/windows/<name>_struere.sh`, a copy of
     `moderamen_struere.sh`, and its Mac twin.
3. **Readings to intents, least form.** Waits on nothing.
   - A pure function from a `ModeramenLectio` (after the dead zone)
     to a direction (right, up) and a few named actions, under `lib/`
     with a test over the recordings in `probationes/fixa/moderamen/`.
     The square uses it; later `lib/mundus_latus.c` does (item 7).
4. **Check on the PC whether a window started over ssh shows.**
   Waits on 1. UNVERIFIED: the house reaches the PC over ssh today
   (commit 91158bae4, tree `D:\code\rhubarb-secunda`). By general
   knowledge, a process started by the Windows OpenSSH service runs
   outside the logged-on desktop, so a window it opens is not shown
   on the television; XInput reading pads over ssh says nothing about
   windows. Start any one-window program over ssh and look at the
   TV. The answer decides how item 5 starts the game: if it does not
   show, the keeper must run in Fran's logged-on session (started at
   logon) and an ssh session hands it builds only by writing files.
5. **The keeper.** Waits on 2 (something to keep) and 4 (how it is
   started).
   - A small program run at Fran's logon on the PC: starts the game,
     restarts it when it exits or when a new exe lands in a drop
     folder, keeps new, good and previous builds, promotes a build
     after N seconds alive, falls back and says so on screen and in
     the log.
   - Built on `processus_incipere` / `_metere` / `_abrumpere`
     (`include/processus.h`, `lib/processus_windows.c`).
   - A running exe on Windows cannot be overwritten (general
     knowledge): stop the game first, or run it from a copy. The
     `.novum` rename in `moderamen_struere.sh:79` is already the
     right shape for a build landing whole or not at all.
6. **The push command.** Waits on 2 and 5.
   - One script a session runs (from the laptop over ssh, or on the
     PC): fetch, build with the script of item 2, drop the exe where
     the keeper looks, wait for the log line and PNG of item 2, bring
     them back.
7. **The world in place of the square.** In order, each with its
   reason:
   1. A standalone world program on the Mac (console-world brief
      unit 1), because the world has never run outside vicus
      (`lib/vicus_applicatio.c`); `bin/mundus` is an offline tool.
   2. The intent seam in `lib/mundus_latus.c`: `intentum_ponere`
      (now `interior`, reading four key flags, :576-592) takes
      (right, up) from its caller, fed by item 3. Decide whether
      walking speed follows the stick; mundus ignores intent length
      today (`include/mundus.h:53-54`).
   3. The same program built on Windows, which first needs sqlite,
      statua and dithering linked under MSVC (they compile; linking
      is unchecked), and the frame time measured at television size
      (only pane sizes are measured: 3.5-26.7 ms,
      `lib/mundus_pictura.worklog.md:53-59`).

## Open questions

- Item 4 (does a window started over ssh appear?) is unverified and
  decides items 5 and 6.
- Whether `vendor/sqlite` compiles under MSVC was not checked.
- Whether BI_BITFIELDS with StretchDIBits honours 32-bit masks (an
  alternative to the per-frame swap) was not checked.
- Pixel size on the television (the `altitudo_fixa` the square
  uses) is Fran's choice; the mechanism exists.

## How to verify

The milestone is met when: on the PC, the square shows whole-screen
on the television; seat 0's stick moves it and A changes its colour;
a session runs the push command, a new build replaces the running
one, and the session receives the log line and a PNG of the frame
showing the change.
