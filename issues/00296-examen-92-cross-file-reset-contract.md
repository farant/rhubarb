<!-- issue 00296 | source: tabularium 01M4KAF3Q7VWFYRR3XF6JSV0E9 | written 2026-12-15 -->
# examen 92: resets in ANOTHER file are invisible - a <reponit> contract on the helper (mundi_ficta_reponere)

slug: examen-92-cross-file-reset-contract
tabularium id: 01M4KAF3Q7VWFYRR3XF6JSV0E9
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-10   last event: 2026-10-10
tags: silva, examen, credo, contractus, parcum
within: (none)

## Description
credo II T7: code 92 [an examen rule about state a test section must
reset] walks the call closure WITHIN a file (examen sees one translation
unit). fabrica's fake world (fabrica_mundus_fictus.c) has external
variables that suites change; resetting them through a shared helper
(mundi_ficta_reponere [reset fake worlds], initial values in one place)
would be better than assignments in each suite
(probatio_fabrica_genera/iudicium now duplicate them) - but 92 does not
see the writes of a helper in a foreign translation unit and would
fire. Remedy: an annotation on the header prototype, modelled on
<contractus modus="accumulat">: e.g. /* <reponit var="mundi_ambitus_ficti
mundi_via_alia_ficta ..."/> */ [reponit = resets] - 92 reads a call to
it as a write of the named variables; the contract is stale if the body
does not write them (as with 78). Also: v1 does not judge state set by
PARARE [prepare] (should purgare [cleanup] reset it?) nor excuse
'written before every read' (order-free).

## Notes
(none)

## Original (Latin)
titulus: examen 92: repositiones in plagula ALIA invisibiles - contractus &lt;reponit&gt; in adiutore (mundi_ficta_reponere)

corpus: credo II T7: codex 92 clausuram vocationum INTRA plagulam ambulat (examen TU unam videt). Mundus fictus fabricae (fabrica_mundus_fictus.c) variabiles externas habet quas suitae mutant; reponere eas per adiutorem communem (mundi_ficta_reponere, valores initiales una sede) melius esset quam assignationes in quaque suita (probatio_fabrica_genera/iudicium nunc eas duplicant) - sed 92 scriptiones adiutoris alienae TU non videt et flagraret. Remedium: annotatio in prototypo capitis, exemplar &lt;contractus modus="accumulat"&gt;: e.g. /* &lt;reponit var="mundi_ambitus_ficti mundi_via_alia_ficta ..."/&gt; */ - 92 vocationem eius ut scriptionem nominatarum legit; contractus stalus si corpus eas non scribit (ut 78). Etiam: v1 statum a PARARE positum non iudicat (purgare eum reponere debet?) nec 'scriptum ante omnem lectionem' (ordine-liberum) excusat.

## Audit (2026-12-15)
verdict: still valid
evidence: No `<reponit>` contract in examen or any header; no
  mundi_ficta_reponere helper;
  probationes/probatio_fabrica_genera.c:1398-1400 still assigns
  `mundi_ambitus_ficti[...]` directly.
suggest: keep
