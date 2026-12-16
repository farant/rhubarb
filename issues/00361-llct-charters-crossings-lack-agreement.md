<!-- issue 00361 | source: tabularium 01M566825ARZ4464GP8PV3QKWX | written 2026-12-15 -->
# D130: why do the Latin charters (LLCT) cross without agreement?

slug: llct-charters-crossings-lack-agreement
tabularium id: 01M566825ARZ4464GP8PV3QKWX
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-19
tags: knotapel, oratio, D130
within: "knotapel research" (a regio [region/area], no status)
blocked by / blocks / follows / relates to: born of (natum-de) "knotapel
  N9: Latin dependency trees as tangles" (wanted; impletum, fulfilled)
signature: Opus 5.5

## Description
In D130 every literary Latin treebank shows hyperbaton-as-agreement
(non-projective arcs agree in Case/Gender/Number 1.80x-3.29x baseline,
amod+det over-represented), but LLCT (charters, Tuscany 774-897) does
not: agreement x0.93, amod+det 10.7% of non-projective arcs vs 17.3% of
all; its non-projective arcs are obl 26.7%, advmod 11.2%, obj 9.2%,
advcl 8.2%. Registered P2 falls on LLCT alone. Formulaic legal word
order is a guess; sub-relations, lemmas and document position were not
examined. KC 57.5.2.1; knotapel/demo_130_latin_tangles/findings.md.

(The ticket was written in English in the store.)

## Notes
- 2026-10-19: Correction after the T4 review (15e6df92): the body's
  "Registered P2 falls on LLCT alone" is no longer true. The figures in
  the body (x0.93; amod+det 10.7% vs 17.3%) are the AMENDED per-arc
  operand, under which LLCT alone fails. Under the REGISTERED operand
  (arcs in a crossing, root arc included), P2 fails in LLCT, PROIEL,
  ITTB and UDante, and only CIRCSE and Perseus pass. The question
  itself stands: LLCT's displaced arcs carry agreement less often than
  its arcs at large, robustly (bootstrap [0.81, 1.06]). It is now
  thread 12 of knotapel/brainstorm-skeleton-settling.md section XIII.

## Original (Latin)
titulus: D130: why do the Latin charters (LLCT) cross without agreement?

corpus: In D130 every literary Latin treebank shows hyperbaton-as-agreement (non-projective arcs agree in Case/Gender/Number 1.80x-3.29x baseline, amod+det over-represented), but LLCT (charters, Tuscany 774-897) does not: agreement x0.93, amod+det 10.7% of non-projective arcs vs 17.3% of all; its non-projective arcs are obl 26.7%, advmod 11.2%, obj 9.2%, advcl 8.2%. Registered P2 falls on LLCT alone. Formulaic legal word order is a guess; sub-relations, lemmas and document position were not examined. KC 57.5.2.1; knotapel/demo_130_latin_tangles/findings.md.

## Audit (2026-12-15)
verdict: still valid
evidence: knotapel/demo_130_latin_tangles/findings.md exists;
  knotapel/brainstorm-skeleton-settling.md:447-448 still lists it as
  thread 12, "open question ...V3QKWX; section XIII". Found no answer
  to it in that file.
suggest: keep (rewrite the description so it does not repeat "P2
  falls on LLCT alone", which the 2026-10-19 note withdrew)
