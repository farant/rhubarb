<!-- issue 00006 | source: tabularium 01KXJ2KJWXZK5BDK50TN7VK17V | written 2026-12-15 -->
# Nanosecond mtimes, to close the same-second window in new-header discovery

slug: nanosecond-mtimes-header-discovery
tabularium id: 01KXJ2KJWXZK5BDK50TN7VK17V
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: officina, legatus, messis-2026-07
within: legati - lsp (the legatus code-intelligence / LSP region);
  formerly also within C89 development stack (that link is released,
  status solutum)
blocked by / blocks / follows / relates to: none
anchored to: officina/instrumenta/praeparator.c

## Description
There is a same-second window in the discovery of new headers (the
praeparator [preprocessor] directory scan; it compares strictly newer
(>) against contemporaneous-but-recent). Nanosecond mtimes would close
it; parked until it bites.

## Notes
(none)

## Original (Latin)
Mtimes nanosecundorum

Fenestra eiusdem-secundi in inventione capitum novorum (praeparator
directoria; strictum > coaevum-recens). Mtimes nanosecundis eam
claudunt; parcum donec mordet.

## Audit (2026-12-15)
verdict: partly done
evidence: decision "Vigilia una bibliotheca; invarians manifesti"
  (2026-07-16) says mtimes are now in nanoseconds and "the parked
  item Mtimes nanosecundorum is solved at this scale"; lib/vigilia.c
  44-77 reads st_mtim / st_mtimespec tv_nsec. But the file this
  ticket is anchored to still uses whole seconds:
  officina/instrumenta/praeparator.c:72 `redde
  (longus)indicium.st_mtime;` (praeparator_tempus_plagulae), compared
  at praeparator.c ~589 for caput_stalum.
suggest: rewrite: either close by the decision, or narrow to
  "praeparator.c still compares second-resolution mtimes"
