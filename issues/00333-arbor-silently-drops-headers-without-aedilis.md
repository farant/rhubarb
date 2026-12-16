<!-- issue 00333 | source: tabularium 01M50EEQ0B9G25RKHJVCMNE28N | written 2026-12-15 -->
# In a worktree without bin/aedilis, arbor silently drops headers (popen with 2>/dev/null): documents lack their closure, with no warning

slug: arbor-silently-drops-headers-without-aedilis
tabularium id: 01M50EEQ0B9G25RKHJVCMNE28N
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: silva, arbor, aequivalentia, silentium
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
2026-10-15, worktree quinta (merge, equivalence gate): the baseline
was built in a FRESH worktree (git worktree add, bin/ absent).
silva/instrumenta/principalia/arbor.c, in _clausuram_petere [request
the closure, i.e. the set of included files], calls
'./bin/aedilis X --partes 2>/dev/null' through popen [bin/aedilis =
the build-graph tool]. With the binary absent, the count is 0, there
is no error, and the documents are produced from the one source file
alone (without headers). Comparison against the real tree:
'FRACTA' [broken] in almost every file (fons-princeps [main source]
0 vs 2) - the fault of the baseline, not of the parser.

Remedy: arbor should judge popen's exit (the pclose status) and report
'bin/aedilis absent - empty closure' on stderr (or exit 2 unless
-nudum [bare]); aequivalentia.sh [the equivalence script] should
require bin/aedilis for -basis [the baseline].

Class: a silent gate is a dead gate.

## Notes
(none)

## Original (Latin)
titulus: arbor sine bin/aedilis tacite capita omittit (popen
2>/dev/null) - documenta sine clausura, nullum monitum

corpus: 2026-10-15 quinta (fusio, porta aequivalentia): basis in
arbore operis RECENTI (git worktree add, bin/ absens) condita -
silva/instrumenta/principalia/arbor.c _clausuram_petere './bin/aedilis
X --partes 2>/dev/null' per popen vocat; binarium absens = numerus 0,
nullum erratum, documenta cum fonte uno (sine capitibus). Collatio
contra arborem veram: 'FRACTA' in omnibus fere plagulis (fons-princeps
0 vs 2) - culpa basis, non parsatoris. Remedium: arbor exitum popen
(pclose status) iudicet et 'bin/aedilis absens - clausura vacua' in
stderr nuntiet (aut exitus 2 sine -nudum); aequivalentia.sh -basis
bin/aedilis exigat. Classis: gate silens = gate mortua.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/instrumenta/principalia/arbor.c:106-139 still runs
  "./bin/aedilis '%s' --partes 2>/dev/null" through popen and calls
  `pclose(tubus);` (138) without looking at its status, returning the
  count (0 when the binary is absent). silva/aequivalentia.sh -basis
  (lines 54-60) does not check for bin/aedilis.
suggest: keep
