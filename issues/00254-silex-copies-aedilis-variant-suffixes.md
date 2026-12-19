<!-- issue 00254 | source: tabularium 01M3YF6PGA2V31C4DDZEB6V2ET | written 2026-12-15 -->
# silex: its list of implementation suffixes (_macos.m/_macos.c/_posix.c/_impl.c) COPIES aedilis's variant rule - it should read it from aedilis.stml

slug: silex-copies-aedilis-variant-suffixes
tabularium id: 01M3YF6PGA2V31C4DDZEB6V2ET
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-02   last event: 2026-10-02
tags: silex, briar, aedilis, variantes, duae-sedes
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
2026-10-02: the merge of secunda [the second worktree] brought
fenestra_tempus_macos.c; lib/silex.c (header -> implementation file)
tried fixed suffixes without '_macos.c' -> briar's vitrea programs
linked without it (briar-fumus [smoke test] 10: fenestra_dormire
undefined). The root linked because aedilis [the build tool] resolves
variants through `<variantes praelatio="macos posix"/>` [variants,
preference order]. Fixed by adding '_macos.c' (imitating the preference
order). But two seats of truth for 'which file fills a header' remain -
silex's own comment deplores this (2026-08-13: 7 headers matched no
pattern; tcp_posix and processus_posix bit twice). True remedy: silex
should take the variant rule (and the corpus= annotations) from
aedilis.stml / aedilis itself, not carry a copy of the suffixes.

## Notes
(none)

## Original (Latin)
titulus: silex: suffixa implementationum (_macos.m/_macos.c/_posix.c/_impl.c) COPIA regulae variantium aedilis - ex aedilis.stml legere

corpus: 2026-10-02: fusio secundae fenestra_tempus_macos.c attulit; lib/silex.c (caput -> plagula implementationis) suffixa fixa tentabat sine '_macos.c' -> programmata vitrea briar sine eo nectebant (briar-fumus X: fenestra_dormire indefinitum). Radix nectebat quia aedilis variantes per <variantes praelatio="macos posix"/> solvit. Emendatum addendo '_macos.c' (ordo praelationis imitatus). Sed duae sedes veritatis 'quae plagula caput implet' manent - commentarium silicis ipsum id deplorat (2026-08-13: capita VII nulli formae congruebant; tcp_posix et processus_posix bis momorderunt). Remedium verum: silex regulam variantium (et annotationes corpus=) ex aedilis.stml / aedilis ipso sumat, non copiam suffixorum ferat.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/silex.c:929-941 still carries the fixed suffix list "_macos.m", "_macos.c", "_posix.c", "_impl.c" in imitation of aedilis.stml's preference order.
suggest: keep
