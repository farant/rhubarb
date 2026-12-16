<!-- issue 00173 | source: tabularium 01M2GZPZQBQ0T037YZ6Z5N8XPF | written 2026-12-15 -->
# oratio: the 'sequente' rule (verb + following nominative) gave no orders in a sentence with an interposed 'et' — cause UNKNOWN; the pattern machine really does skip non-matching siblings (proven)

slug: sequente-rule-fails-across-et
tabularium id: 01M2GZPZQBQ0T037YZ6Z5N8XPF
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-09-14   last event: 2026-09-14
tags: oratio, stml, exemplar, machina-exemplarium, gradus-laxus, census
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

Found 2026-09-14 while the T34 fixture was being written; a
correction of a false note in the T34 worklog and oratio's CLAUDE.md.

OBSERVATION: an inline two-stage program over 'Puella currit et miles
pugnat' — the stage-1 rule ('umbra-subiectum-sequente' [subject umbra,
following], pattern: a word with an analysis-verbi carrying a subject
umbra relation 3 case 0 number $num, THEN a word with a reading of
case 0 number $num; sibling course, search all) gave ZERO orders
(per-rule census), so the umbra of the verb 'currit' stayed empty. The
same rule in the sentence WITHOUT 'et' ('Puella currit miles pugnat')
gave an order.

FIRST CONJECTURE FALSE: that 'fratrum' [sibling course] demands
adjacency. PROVEN AGAINST THE MACHINE ITSELF (stml expandere, outside
oratio): the document's own example (docs/stml-reference.md par. 19.1)
12+23; an interposed <x/> is skipped (12); a sibling of the SAME TAG
whose attribute fails is skipped (12); a sibling of the same tag whose
nested child fails is skipped (13); a middle sibling that matches the
SECOND child matches (12+23). So the machine skips non-matching
siblings as the document says, even in oratio's form.

TRUE CAUSE UNKNOWN. Note: 'et' carries five readings (classes
'coniunctio-coordinans substantivum' per verba.sh), so perhaps it
matches as $w and the order is LATER rejected (but census rejected =
0), or the capture $b binds to the first reading and does not retract
(a known law: a capture binds to the FIRST reading and never
retracts), or the $num agreement fails.

IMPORTANCE: 23 grammar rules use 'fratrum' (the whole loose stage); if
orders silently vanish where an interposed word carries a reading of
the same form, the loose stage is narrower than its name promises,
which touches the pinned measures.

NEXT (a few minutes): a small test applying the sequente rule to both
sentences and comparing per-rule census + rejected + orders; then the
same pattern through stml expandere over the STML projection of the
REAL sentence (arbor.sh -partes), to separate the machine from oratio.

## Notes

(none)

## Original (Latin)

titulus: oratio: regula 'sequente' (verbum + nominativus sequens) nullos ordines dedit in sententia cum 'et' interposito - causa IGNOTA; machina exemplarium fratres non-congruentes REVERA saltat (probatum)

corpus: Inventum 2026-09-14 dum fixtura T34 scribitur; correctio notae falsae in worklog T34 et CLAUDE.md orationis. OBSERVATIO: programma inline duorum graduum super 'Puella currit et miles pugnat' - regula gradus I ('umbra-subiectum-sequente', exemplar: vocabulum cum analysis-verbi ferente umbram subiecti relatio 3 casus 0 numerus $num, DEINDE vocabulum cum lectione casus 0 numerus $num; cursus fratrum, quaesitio omnes) ZERO ordines dedit (census per_regulam), ergo umbra verbi 'currit' vacua mansit. Eadem regula in sententia SINE 'et' ('Puella currit miles pugnat') ordinem dedit. CONIECTURA PRIMA FALSA: 'fratrum' adiacentiam poscere. PROBATUM CONTRA MACHINAM IPSAM (stml expandere, extra orationem): exemplum ipsius documenti (docs/stml-reference.md par. 19.1) 12+23; <x/> interpositum saltatur (12); frater EIUSDEM TAGI cuius attributum fallit saltatur (12); frater eiusdem tagi cuius liber nidificatus fallit saltatur (13); frater medius qui libero SECUNDO congruit congruit (12+23). Ergo machina fratres non-congruentes saltat ut documentum dicit, etiam in forma orationis. CAUSA VERA IGNOTA. Nota: 'et' quinque lectiones fert (classes 'coniunctio-coordinans substantivum' per verba.sh), ergo fortasse ut $w congruit et ordo POSTEA reicitur (sed census recusatae = 0), aut captura $b lectioni primae ligatur nec retractat (lex nota: captura lectioni PRIMAE ligatur nec umquam retractat), aut concordantia $num fallit. MOMENTUM: XXIII regulae grammaticae 'fratrum' adhibent (gradus laxus totus); si ordines tacite pereunt ubi vocabulum interpositum lectionem eiusdem formae fert, gradus laxus angustior est quam nomen promittit, quod mensuras pinnatas tangit. PROXIMUM (minuta pauca): probatio parva quae regulam sequente super ambas sententias applicat et census per_regulam + recusatae + ordines comparat; deinde exemplar idem per stml expandere super proiectionem STML sententiae VERAE (arbor.sh -partes) currere, ut machina et oratio separentur.

## Audit (2026-12-15)
verdict: cannot tell
evidence: the rule still exists (oratio/partes/resolutio.stml:1037
  'umbra-subiectum-sequente', gradus 3), and a strict copy
  '-proximo' now runs at stage 2 (line 659). The probe the ticket asks
  for was not run.
suggest: keep; run the two-sentence probe
