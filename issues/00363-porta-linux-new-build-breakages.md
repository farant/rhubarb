<!-- issue 00363 | source: tabularium 01M56FNM8SV6SAN62SMA8JWP9A | written 2026-12-15 -->
# porta_linux.sh is red: eleven or twelve new breakages since August (include roots, *_macos files, format-overflow)

slug: porta-linux-new-build-breakages
tabularium id: 01M56FNM8SV6SAN62SMA8JWP9A
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: linux, porta, portabilitas
within: none
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
Run of 2026-10-17 (in quarta [apparently a rhubarb worktree,
named as given]; hospitium v3 T9): the porta [the Linux
portability gate] passes 305/319 under glibc and 304/319 under musl.
Breakages not caused by T9:
- lib/portae.c (materia_annotationes.h - the porta has only -Iinclude
  as its include roots, not those of bin/aedilis --radices [the build
  tool's list of include roots]);
- lib/pseudoterminale_posix.c (util.h is macOS - on Linux forkpty is
  in pty.h);
- lib/diurna.c, three -Wformat-overflow warnings (%ld under gcc -O2);
- lib/thesaurus.c, seven;
- cyclotomia, stml_macros, quaestio, aedilis_silva,
  fabrica_declarationes, admonitiones_volantes (musl);
- and the *_macos.c files (fenestra_tempus_macos, clonatio_macos),
  which the porta should NOT compile under Linux (they are variants).
porta_linux.sh has not been touched since 2026-08-03. T9 only removed
the EMPTY feather [stub] processus_posix.c (select -> poll).
Fix: take the porta's include roots from aedilis, exclude *_macos, and
fix each breakage at its source.

## Notes
(none)

## Original (Latin)
titulus: porta_linux.sh rubet: XI-XII fracturae novae post Augustum (radices, *_macos, format-overflow)

corpus: Cursus 2026-10-17 (quarta, hospitium v3 T9): porta glibc 305/319, musl 304/319. Fracturae non a T9: lib/portae.c (materia_annotationes.h - porta radices -Iinclude solas habet, non bin/aedilis --radices), lib/pseudoterminale_posix.c (util.h macOS - forkpty Linux in pty.h), lib/diurna.c III x -Wformat-overflow (%ld sub gcc -O2), lib/thesaurus.c VII, cyclotomia, stml_macros, quaestio, aedilis_silva, fabrica_declarationes, admonitiones_volantes (musl), et *_macos.c (fenestra_tempus_macos, clonatio_macos) quae porta sub Linux compilare NON deberet (variantes). porta_linux.sh ab 2026-08-03 non tactum. T9 solum pinnam VANAM processus_posix.c (select -> poll) removit. Remedium: porta radices ex aedilis, *_macos excludere, singulas fracturas ad fontem.

## Audit (2026-12-15)
verdict: already done
evidence: commits 289aa64fa (2026-12-09, "porta linux: percursus sub
  gcc 13 (WSL) viridis - CDXCIII/CDXCIX, VI pinnae") and ec5f547cc
  (2026-12-10, gcc 13 -O2 warnings fixed in 20 lib files). The include
  roots in tools/linux/percursus.sh:19 now cover -Iinclude
  -Igesta/fontes -Isilva/amalgama -Ixml/fontes -Imateria/fontes and
  more; the *_macos.c files (clonatio_macos, fenestra_tempus_macos and
  others) are pinned as expected failures in
  tools/linux/exspectata_glibc.txt rather than excluded. Not run here.
suggest: close
