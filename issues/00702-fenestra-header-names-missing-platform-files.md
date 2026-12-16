<!-- issue 00702 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The window header names fenestra.m and fenestra_linux.c, and neither file exists

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: fenestra (the window unit: include/fenestra.h)
platforms: all (documentation only)
found by: X5-first-milestone.md, Facts lane 1 and F3 (stale name
  found while confirming them)

## What is wrong

The head comment of `include/fenestra.h` (fenestra is the house's
window interface) says the per-platform body is `fenestra.m` on
Darwin and, formerly ("olim"), `fenestra_linux.c`. Neither file is
in the tree, and no commit has ever added `lib/fenestra_linux.c`.
The only body is `lib/fenestra_macos.m`; the variant rule in
`aedilis.stml` (the build tool's configuration) looks for
`lib/fenestra_<variant>`, so the Windows body to be written will be
`lib/fenestra_windows.c`. The comment points a reader at the wrong
names and says nothing of how a body is chosen.

## Where

- `include/fenestra.h:5-6`
  `/* <sutura/> interfacies fenestrarum portabilis - implementatio`
  ` * per-platformam (fenestra.m Darwin; olim fenestra_linux.c) */`
- `lib/` holds `fenestra_macos.m`, `fenestra_textus.c` and the three
  `fenestra_tempus_*.c`; no `fenestra.m`, no `fenestra_linux.c`
  (`git log --all -- lib/fenestra_linux.c` is empty).
- `aedilis.stml:69`
  `<variantes praelatio="macos posix" linux="posix" windows="windows"/>`

## Why it matters

The window body for Windows is the first piece of work for the
first milestone (see `first-milestone-coloured-square-on-windows`).
Whoever writes it starts at this header; it should name the real
Mac body as the pattern and the file name the variant rule expects.

## Suggested fix

Rewrite the comment to name `lib/fenestra_macos.m` (Cocoa) as the
only body today, say that aedilis chooses `lib/fenestra_<variant>`
by the `variantes` rule, and that `lib/fenestra_windows.c` is the
expected name of the Windows body. Drop `fenestra_linux.c`, or say
plainly that no Linux body exists.

## How to verify

`grep -n 'fenestra\.m\|fenestra_linux' include/` returns nothing,
and every file the head comment names exists under `lib/`.

## Further instances

- From I-R08 (R08-lib-d-l.md F4): the header's usage example is not
  C89. `include/fenestra.h:33-38` `FenestraConfiguratio config = {`
  then `.titulus = "Salve Munde",` `.x = C, .y = C,` ... - C99
  designated initializers, which house C89 code cannot copy. Rewrite
  the example as plain assignments. Checked at dd41b2c2e.
