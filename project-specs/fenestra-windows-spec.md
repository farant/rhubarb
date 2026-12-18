# FENESTRA WINDOWS — corpus fenestrae in Windows

*Born 2026-12-17, from Fran's goal for the Windows machine ("get to a
point where we can start working on windowing stuff for windows") and
issue 00634 (a coloured square on the television, moved by a pad).*

**Status: APPROVED by Fran 2026-12-17** ("that plan looks good to me").
Step 1 BUILT 2026-12-17 (lib/fenestra_windows.worklog.md); typing by
hand into `auscultator` is still to be tried by Fran.
Section VIII lists what is not verified.

## I. Intent

Programs written against `include/fenestra.h` open a real window on
Windows, with no change to the programs. The header stays as it is
apart from comments. One new file does it: `lib/fenestra_windows.c`,
the sibling of `lib/fenestra_macos.m`, in plain C89 against the
system's own libraries (user32, gdi32). No framework, no download.

Not in this work: the web view (`vitrea`, so forum, villa, mensor and
briar's viewer), sound, a terminal inside a window, and drawing by
the graphics card.

## II. What exists (read at 4f4543549)

- `fenestra.h` already fits. It hands the system a finished table of
  pixels (`fenestra_praesentare_pixela`) and takes events back from a
  queue. Nothing in it is Mac-only except key injection, which names
  Mac key codes.
- The event queue (`eventus_cauda`), the event types, text drawing,
  the frame loop (`ludus_fenestra_currere`) and the clock are portable
  and already build on Windows.
- `ludus_fenestra_currere` already copes with a system that cannot
  wait on sockets: it wakes every 16 ms instead.
- Every file that pictor, scriba and terminale need compiles under
  MSVC, per the pinned list of known failures. What each still lacks:

| Program | Missing on Windows |
|---|---|
| `tools/auscultator`, `tools/conformitas` | window |
| `apps/terminale` | window, and a pseudo-terminal body |
| `apps/pictor`, `apps/scriba` | window, clipboard |
| `apps/vicus` (with `$world`) | window, clipboard, `specula` (file watching), `energia`, `auditus` (sound) |

- Tests waiting on the window: 30. Of these 19 need only the window
  (11 run by themselves, 8 are demos a person closes), 6 vicus tests
  also need `specula`, 3 need `vitrea`, 2 need the clipboard.

## III. Decisions proposed

1. **Draw with GDI, not the graphics card.** Swap red and blue into a
   copy, then `StretchDIBits`. Measured on this PC into memory,
   median of 60:

   | Method | 960x540 to 4K | 1920x1080 to 4K |
   |---|---|---|
   | swap, then `StretchDIBits` | 6.1 ms | 7.3 ms |
   | `BI_BITFIELDS` (no swap; asked in 00634) | 17.8 ms | 114 ms |
   | our own whole-number scaling | 6.0 ms | 21.5 ms |

   A frame at 60 Hz is 16.7 ms. `BI_BITFIELDS` gives right colours but
   is slower. If a game needs the time back, the graphics card can go
   behind the same function later.

2. **One window unit is a whole number of real pixels.** The Mac
   counts in points, and apps ask for sizes in them. This screen is
   3840x2160 at 225 %. Following 2.25 exactly, pictor's pixel (two
   points) would be 4.5 real pixels, so columns would alternate
   between 4 and 5 wide. Instead: scaling rounded down, at least 1.
   Here 2, so pictor's 640x480 opens at 2560x1920 and each of its
   pixels is exactly 4x4. Things look slightly smaller than in other
   programs; nothing is blurred. The program declares itself
   DPI-aware, or Windows would blur it.

3. **Full screen is a borderless window over the monitor**, not a
   change of screen mode. Alt+Tab keeps working.

4. **Keys: position from the scan code, meaning from the layout.**
   Same split as the Mac body (`codex` and `clavis`/`runa`). Typed
   text comes from `WM_CHAR`. AltGr, which Windows reports as
   Ctrl+Alt, must still type text.

5. **The translation is a separate, pure file.** As with `moderamen`:
   numbers in (message, its two parameters, modifier state), `Eventus`
   out, with no Windows header. Its tests run on the Mac, Linux and
   Windows. The window body stays thin.

6. **Positions keep the Mac's origin** (bottom left) for
   `FenestraConfiguratio`, as the header promises. The Windows body
   converts.

7. **Each function works or says no.** `fenestra_fossas_ponere`
   accepts an empty list and returns FALSUM for a real one (the loop
   handles it). `fenestra_menu_addere` returns FALSUM: there is no
   application menu. Key injection by Mac code returns FALSUM;
   injection by name (`"Enter"`) works.

## IV. Differences a person will notice

- While a title bar or border is being dragged, Windows runs its own
  loop and the program's frames stop. The last picture stays, scaled.
  The Mac does much the same today. A timer can fix it later.
- With a console build, starting a program by double click also opens
  a console window. Fine while developing.

## V. Steps

Each one ends with something to look at, and a stop for Fran.

1. **A window.** Open, draw, close, resize, full screen, keys, mouse,
   wheel. Proof: the pure tests on three systems; a test that draws
   red and reads red back from the window; `auscultator` on this PC,
   printing events as Fran types.
2. **The waiting tests.** The 11 that run by themselves go green; the
   8 demos build, and the Windows runner skips them, as they wait for
   a person. (With step 1: 10 of the 11 are green and the runner skips
   the demos. `terminale` also needs a pseudo-terminal, which this plan
   had missed. Of the 14 demos, 8 build and
   draw here; combinado and dithering followed with the clipboard
   in step 4; three vitrea demos and capsula_caudae do not apply.)
3. **The square** (00634, items 2 and 3): full screen, moved by the
   pad, which `moderamen` already reads here. BUILT 2026-12-17:
   `bin/quadratum` (lib/quadratum.worklog.md).
4. **pictor.** Needs the clipboard and question 1 below. The first
   real program, and it exercises mouse, keys and files. BUILT
   2026-12-17 (lib/clipboard_platform.worklog.md): `bin/pictor`, by
   `tools/windows/instrumentum_struere.sh pictor`.
5. Then, in whatever order Fran wants: scriba, terminale, vicus and
   `$world`. `$world` BUILT 2026-12-17 as its own program,
   `bin/ambulator` (lib/ambulator.worklog.md).

## VI. Risks

- Opening windows takes the keyboard from whoever is typing. Tests
  use `FENESTRA_RETRO`, which must really not take focus.
- A window started over ssh probably does not appear on the desktop
  (00634, item 4). Not a problem for work on this PC; it matters for
  the television.

## VII. Questions for Fran

1. **What is Cmd on Windows?** Ten-odd files test for Cmd itself
   (undo, paste, vicus's Cmd+H / Cmd+L). The Windows key cannot stand
   in: Windows keeps Win+L, Win+V and others. Proposed: Ctrl in
   ordinary programs, through one shared function the apps ask;
   Ctrl+Shift in terminale and vicus, where Ctrl belongs to the
   program inside. Not needed until step 4. ANSWERED by Fran
   2026-12-17: "can use ctrl as cmd". The function is
   `clavis_brevitatis_tenta`; pictor and schirmata ask it. Schirmata's
   own uses of Ctrl, the prefix Ctrl+A and Ctrl+Shift+arrows for pages,
   do not clash with them. In vicus and the terminal Cmd becomes
   Ctrl+Shift (Fran, same day: "ctrl-shift makes sense for those cases
   when we need it"). Left for step 5, where Ctrl is taken:

   | Program | Cmd today | Ctrl already means |
   |---|---|---|
   | vicus | 0-9, [ ], H, L, T, F, host shortcuts | O, I (history) |
   | a terminal pane | copy and paste | every key, for the shell |
   | negotia pages | J, K (revisions) | - |
   | scriba | - | R (redo), [ (Esc), Shift+arrows (page) |
2. **After the square: pictor, or straight to `$world`?** pictor is
   closer. `$world` needs a small standalone program first, since it
   has only ever run inside vicus (00634, item 7).

## VIII. Not verified

- Frame time with a real window on screen; the figures above are
  drawing into memory only.
- That the apps link: the table in II comes from the build closures,
  not from a link.
- Touchpad scrolling, pen, touch, a second monitor with another
  scaling, and input methods for other scripts.
- That a window started over ssh stays invisible.
