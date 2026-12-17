<!-- issue 00177 | source: tabularium 01M2KAM07C98KQ7RR9YHCR8HP3 | written 2026-12-15 -->
# oratio: 15 of Seneca's arcs (3 of the charters') vanish with the decider on, although a decision should change only ONE arc

slug: decider-arcs-vanish-beyond-one-change
tabularium id: 01M2KAM07C98KQ7RR9YHCR8HP3
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-09-15   last event: 2026-09-15
tags: oratio, decretor, arcus, oraculum, T38
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

Found 2026-09-15 in the review of the decretor [decider] (oraculum
-machina, our LIGATIO [binding]): with the decider ON, arcs [dependency
edges] 3288 -> 3273 (right 1711 -> 1733), charters test 5392 -> 5389
(right 2527 -> 2532).

The decider's law: a decision changes ONE arc, its own (_arcum_celaret
forbids both; the umbra changes hands only after a lost cell). Deltas
by relation: subject -97, verb object +32, head +27, object +23 — they
do not equal the sums of the orders the DECREE changed (subject -107
implied).

HYPOTHESIS: later laws (the umbra law / head law / case prior), after a
filling is revoked, reorder head readings and hide arcs in the demoted
reading — not proven. A tool is missing: an ARC row per word in the
oracle (dependent, our head, gold head) so the vanished arcs can be
named. Right arcs went up: the vanished ones were false; but the law
'changes one' is either true or it is not.

## Notes

(none)

## Original (Latin)

titulus: oratio: arcus XV Senecae (III chartarum) evanescunt decretore accenso quamvis decretum arcum UNUM mutet

corpus: Inventum 2026-09-15 in recensione decretoris (oraculum -machina, LIGATIO nostrae): decretore ON arcus 3288 -> 3273 (recti 1711 -> 1733), chartae test 5392 -> 5389 (recti 2527 -> 2532). Lex decretoris: decisio arcum UNUM mutat, suum (_arcum_celaret utrumque vetat; umbra manus mutat solum post cellulam perditam). Deltae per relationem: subiectum -97, obiectum-verbi +32, caput +27, obiectum +23 - summae ordinum DECRETUM mutatorum non aequant (subiectum -107 implicata). HYPOTHESIS: leges posteriores (lex umbrarum / lex capitis / prior casuum) post impletionem revocatam lectiones capitis reordinant et arcus in lectione demota celant - non probata. Instrumentum deest: ordo ARCUS per verbum in oraculo (dependens, caput nostrum, caput aureum) ut arcus evanidi nominentur. Arcus recti sursum: evanidi falsi erant; sed lex 'unum mutat' aut vera aut non est.

## Audit (2026-12-15)
verdict: cannot tell
evidence: no 'ARCUS' row in oratio/fontes/oratio_oraculum.c or
  oratio/instrumenta/*.c (grep), so the missing tool still seems
  missing. The arc counts were not re-run.
suggest: keep
