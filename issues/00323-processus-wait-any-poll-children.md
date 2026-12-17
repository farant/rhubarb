<!-- issue 00323 | source: tabularium 01M4VYJ5AJEQZW2R8KMKBHK441 | written 2026-12-15 -->
# processus: wait-for-any (poll over the children's pipes) instead of the 20 ms loops in fabrica and mensor

slug: processus-wait-any-poll-children
tabularium id: 01M4VYJ5AJEQZW2R8KMKBHK441
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-14   last event: 2026-10-14
tags: processus, fabrica, mensor, analytica, perficientia
within: (none)

## Description
Fran (2026-10-13) asked whether fabrica [the build system] could use a
reactor. Finding: two parallel loops in tools/fabrica_sutura.c
(_agere_simul ~line 904, suturae_currere_simul ~line 1047) and the
'mensor cursus currere' [measurer, run a run] wrapper (analytica T2)
poll their children with processus_pulsare and sleep usleep(20 ms) if
none has finished.

Costs: (1) a finished child's slot sits idle for up to 20 ms (radix
[the root gate] 276 members, about 2.8 slot-seconds / threads); (2) a
child that pours out more than a full pipe (16-64 KB) per 20 ms is
blocked -> about 1-3 MB/s - serious for mensor [the measurer] (it wraps
whole scripts; an instrument that slows a chatty script will get
switched off).

The right shape for BATCH loops is not a reactor (callbacks invert the
loop and buy nothing; the opaque Processus does not expose an fd) but
`processus_exspectare(processus[], n, mora_ms)` [wait for processes,
with a timeout] in lib/processus: poll() over the pipes of all of them,
return at the first ready one, timeout = the nearest deadline. The
reactor = the fabrica resident (…SMJNC: sockets + children + file
events + timers). MEASURE FIRST: a script pouring out 50 MB bare vs
under the chassis; radix -vis with/without. Not measured.

## Notes
(none)

## Original (Latin)
titulus: processus: exspectatio cuiuslibet (poll super fistulas filiorum) pro ansis 20 ms in fabrica et mensor

corpus: Fran 2026-10-13 rogavit an fabrica reactore uti possit. Inventum: duae ansae parallelae tools/fabrica_sutura.c (_agere_simul ~l.904, suturae_currere_simul ~l.1047) et involucrum 'mensor cursus currere' (analytica T2) filios processus_pulsare pulsant et usleep(20 ms) dormiunt si nemo finivit. Sumptus: (1) locus filii perfecti usque ad 20 ms vacat (radix CCLXXVI membra ~2.8 s-locorum / fila); (2) filius plus quam fistulam plenam (16-64 KB) per 20 ms effundens obstruitur -> ~1-3 MB/s - pro mensor graviter (scripta tota involvit; instrumentum quod scriptum garrulum tardat exstinguetur). Forma recta pro ansis FASCIUM non est reactor (callbacks ansam invertunt, nihil emunt; Processus opacus fd non praebet) sed 'processus_exspectare(processus[], n, mora_ms)' in lib/processus: poll() super fistulas omnium, reditus primo parato, mora = terminus proximus. Reactor = residens fabricae (…SMJNC: sockets + filii + eventa plagularum + timers). PRIUS METIRI: scriptum L MB effundens nudum vs sub chassis; radix -vis cum/sine. Non mensuratum.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/fabrica_sutura.c:922 and :1065 still sleep
  `usleep(XX * M)` (20 ms) when no child has finished; tools/mensor.c:639
  sleeps with nanosleep. include/processus.h has processus_pulsare
  (line 272) but no processus_exspectare. Not measured. Read at
  dd41b2c2e, not run.
suggest: keep
