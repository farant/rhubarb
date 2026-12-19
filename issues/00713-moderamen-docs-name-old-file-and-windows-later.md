<!-- issue 00713 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The pad library's spec and comments still say "no code exists", name a source file that was never made, and treat Windows as future

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: moderamen (the game-pad library) and project-specs/moderamen-spec.md
platforms: all (documentation only)
found by: X5-first-milestone.md, Facts lane 2, F1 and Lane 5
  (stale text found while confirming them)

## What is wrong

`moderamen` (the game-pad library) was built through units T1-T7
and given a Windows XInput body (W1-W4), all merged to main at
dd41b2c2e. Its spec and two comments were not brought along:

1. The spec's status line says it is a draft and that no code
   exists. Ten lib files, nine headers and nine tests exist.
2. The spec names the macOS source as `lib/moderamen_macos.m`
   (decision 5 and unit 5). The file is `lib/moderamen_fons_macos.m`
   (added in db10a64f4, "moderamen T5"); `moderamen_macos.m` has
   never existed.
3. `include/moderamen_fons_forma.h` (pure conversions every
   platform body calls) says it is called by the macOS body "and
   later Windows" ("postea Windows"). The Windows side already
   calls it: `lib/moderamen_fons_xinput.c` includes it and calls
   `moderamen_forma_bullae`.
4. `lib/moderamen_fons_posix.c` (the stub for platforms without a
   pad source) describes the aedilis variants as "(macos posix)"
   and names only the macOS body; `include/moderamen_fons.h` has
   the correct list (macos, posix, windows).

## Where

- `project-specs/moderamen-spec.md:8-9`
  `**Status: DRAFT, not approved.** No code exists. Section VII lists`
- `project-specs/moderamen-spec.md:64`
  ``dead zone, replay), `lib/moderamen_macos.m` (the source),``
- `project-specs/moderamen-spec.md:235`
  ``5. **The source on macOS** (`moderamen_macos.m`) behind the one``
- `include/moderamen_fons_forma.h:5`
  ` * (lib/moderamen_fons_macos.m; postea Windows): numeri fluitantes in`
- `lib/moderamen_fons_posix.c:5-6`
  ` * sine moderaminibus pergit, numquam fractum. Variantes aedilis`
  ` * (macos posix): lib/moderamen_fons_macos.m in macOS.`
- for comparison, correct: `include/moderamen_fons.h:8-20`
  (lists macOS, Windows `lib/moderamen_fons_windows.c`, and the rest).

## Why it matters

The pad library is lane 2 of the first milestone; the next work on
it (readings to intents, the square program) will start from this
spec. A reader told "no code exists" and pointed at a missing file
loses time, and may think the Windows body is still to be written.

## Suggested fix

- In the spec, replace the status line with the present state
  (built, T1-T7 and W1-W4 in main at dd41b2c2e), keeping the
  original date; correct both file names to
  `lib/moderamen_fons_macos.m`; under decision 4 add a dated note
  that the Windows XInput body exists (`lib/moderamen_fons_windows.c`,
  commits 91158bae4, 10b6d2c70). Section II ("What exists, checked
  against main 53ff2ab64") can stay as history with a dated pointer
  to the newer state.
- In `moderamen_fons_forma.h`, name both callers:
  `lib/moderamen_fons_macos.m` and `lib/moderamen_fons_xinput.c`.
- In `moderamen_fons_posix.c`, give the variant list as
  `moderamen_fons.h` does and name the Windows body.

## How to verify

`grep -rn 'moderamen_macos\|postea Windows\|No code exists' include
lib project-specs/moderamen-spec.md` returns nothing, and every file
name in the spec's sections III and V exists.
