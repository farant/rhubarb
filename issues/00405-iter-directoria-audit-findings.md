<!-- issue 00405 | source: tabularium 01M5AJKCKR2XE7ZXFQ1JGG1WK8 | written 2026-12-15 -->
# iter_directoria: five medium findings (library audit of 2026-10-18)

slug: iter-directoria-audit-findings
tabularium id: 01M5AJKCKR2XE7ZXFQ1JGG1WK8
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, iter_directoria, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
iter_directoria is the directory-walking library.

MEDIUM (5):
- profunditas_max [maximum depth] = -1 (documented as 'sine
  recursione', 'without recursion') makes directorium_ambulare [walk a
  directory] visit nothing, not even the top level.
  (lib/iter_directoria.c:464-467)
- directorium_filtrum_omnia (documented 'quod omnia acceptat', 'which
  accepts everything') excludes hidden entries and does not descend
  into hidden directories, unlike a NIHIL filter.
  (lib/iter_directoria.c:235)
- directorium_ambulare returns the callback's non-zero value unchanged,
  not only 0 or -1, so a callback returning -1 looks the same as an
  error. (lib/iter_directoria.c:499-503, 522-526)
- INTROITUS_ALIUS [entry: other] is documented as covering symlinks,
  but stat() follows links, so a symlink is never ALIUS (a link to a
  file is FILUM, to a directory is DIRECTORIUM, a broken one is
  IGNOTUS [unknown]). (lib/iter_directoria.c:187)
- DirectoriumIntroitus.mensura [size] is documented '0 pro directoriis'
  ('0 for directories') but holds st_size for directories.
  (lib/iter_directoria.c:191-192)

Probes [sondae]: build/sonda/iter_directoria_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: iter_directoria: 5 media (audit 2026-10-18)

corpus: MEDIA (5):
- profunditas_max = -1 (documented 'sine recursione') makes directorium_ambulare visit nothing, not even the top level (lib/iter_directoria.c:464-467)
- directorium_filtrum_omnia ('quod omnia acceptat') excludes hidden entries and does not descend into hidden dirs, unlike a NIHIL filter (lib/iter_directoria.c:235)
- directorium_ambulare returns the callback's non-zero value unchanged, not only 0 or -1, so a callback returning -1 looks the same as an error (lib/iter_directoria.c:499-503, 522-526)
- INTROITUS_ALIUS is documented as covering symlinks, but stat() follows links, so a symlink is never ALIUS (a link to a file is FILUM, to a dir is DIRECTORIUM, a broken one is IGNOTUS) (lib/iter_directoria.c:187)
- DirectoriumIntroitus.mensura is documented '0 pro directoriis' but holds st_size for directories (lib/iter_directoria.c:191-192)

Sondae: build/sonda/iter_directoria_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: lib/iter_directoria.c has 9 commits since (getattrlistbulk
  enumeration, skip-subtree walker, Windows). Items 4 and 5 are now
  documented: include/iter_directoria.h:56-62 says genus and mensura
  follow stat (a broken link is IGNOTUS) and "mensura st_size est,
  ETIAM directoriorum" [even for directories] - though the enum comment
  at :46 still says ALIUS covers symlinks. Still present: profunditas_max
  == -1 returns 0 at once (:834-836, "Sine recursione") before any
  visit; directorium_filtrum_omnia (:573-583) still sets
  includere_occultos = FALSUM. The callback-return item was not
  re-checked. Line numbers are out of date. Not run.
suggest: rewrite (drop item 5; reduce item 4 to the stale comment at
  include/iter_directoria.h:46; keep items 1-3)
