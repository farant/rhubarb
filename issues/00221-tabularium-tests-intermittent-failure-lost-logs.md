<!-- issue 00221 | source: tabularium 01M39Y5D7GDSTPV3XESBHGWJNC | written 2026-12-15 -->
# gesta 'tabularium' tests: an intermittent failure (9 assertions, 1 in ~20 runs) whose logs were not kept

slug: tabularium-tests-intermittent-failure-lost-logs
tabularium id: 01M39Y5D7GDSTPV3XESBHGWJNC
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-24   last event: 2026-09-24
tags: probationes, intermittens, gesta
within: storage layer (region)
blocked by / blocks / follows / relates to: none

## Description
2026-09-24, expeditio [campaign] T4: ./gesta/compile_probationes.sh
tabularium once reported 'Fracti: 9' [broken: 9] + '1/2 praeteritae'
[1 of 2 skipped/failed] (which of probatio_tabularium /
probatio_tabulariumd is unknown), right after a formatting-only edit to
the test source. Then 19 consecutive runs were green, including 4
forced rebuilds - not reproducible, and the failing run's runner log
and singulae [per-test] logs were overwritten by the next run before
being read.

HYPOTHESIS (unproven): the runner's post-success excubitor/nexus
renovation [the watcher / include-graph refresh] (or another build/
writer) running in the background while the next run reads a live
build/ file (probatio_tabularium configures nexus/identity paths) - the
'a shared fixed path is a concurrency bug' class.

What would settle it: (1) the runner should COPY a failing run's logs to
a place that is not overwritten (e.g. build/test_logs/fracta/<ts>/);
(2) grep probatio_tabularium's cfg for live build/ paths and point them
at fixtures. Until then: if it recurs, save gesta/build logs BEFORE
rerunning, and 'gerere ictus' [record a hit] here.

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: gesta 'tabularium' probationes: fractura INTERMITTENS (IX assertiones, 1 ex ~XX cursibus) - acta non servata

corpus: 2026-09-24, expeditio T4: ./gesta/compile_probationes.sh tabularium once reported 'Fracti: 9' + '1/2 praeteritae' (which of probatio_tabularium / probatio_tabulariumd is unknown), right after a formatting-only edit to the test source. Then 19 consecutive runs green, including 4 forced rebuilds - not reproducible, and the failing run's runner log and singulae logs were overwritten by the next run before being read. HYPOTHESIS (unproven): the runner's post-success excubitor/nexus renovation (or another build/ writer) running in the background while the next run reads a live build/ file (probatio_tabularium configures nexus/identity paths) - the 'shared fixed path is a concurrency bug' class. What would settle it: (1) the runner should COPY a failing run's logs to a non-overwritten place (e.g. build/test_logs/fracta/<ts>/); (2) grep probatio_tabularium's cfg for live build/ paths and point them at fixtures. Until then: if it recurs, save gesta/build logs BEFORE rerunning, and 'gerere ictus' here.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/compile_probationes.sh:3-10 still tees every run into
  the single file build/test_logs/gesta.log, so a failing run's log is
  overwritten by the next; no copy to a 'fracta/<ts>' folder was found
  in gesta/ or tools/. The cfg paths of probatio_tabularium (point 2)
  were not checked.
suggest: keep
