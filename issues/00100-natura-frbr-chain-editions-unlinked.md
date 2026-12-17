<!-- issue 00100 | source: tabularium 01KZA41A2FJV9DH8FSQGVAADEA | written 2026-12-15 -->
# natura: the FRBR chain is declared but unused; editions do not carry 'editio_de'

slug: natura-frbr-chain-editions-unlinked
tabularium id: 01KZA41A2FJV9DH8FSQGVAADEA
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-05   last event: 2026-08-05
tags: natura, semantica, frbr, vocabularium
within: none
blocked by / blocks / follows / relates to: none

## Description
FOUND by rule XVIII (naming warnings) on 2026-08-05, not by direct
reading.

FACT: in natura/opus_scriptum.stml the relations of the FRBR chain
[work / expression / manifestation / item] are DECLARED: the genus
expressio [expression] carries 'expressio_de' to opus_scriptum, and the
genus editio [edition] carries 'editio_de' to an expression. The
expressions USE them: abusus_linguae_anglice -> abusus_linguae, and
also translata_ex -> abusus_linguae_germanice. But ALL THREE editions
(moby_dick_londinensis_1851, moby_dick_novi_eboraci_1851,
systema_naturae_editio_decima) declare NOTHING. So Moby-Dick JUMPS
from work to edition, lacking the expression in between.

WHY IT MATTERS: the work / expression / edition / copy distinction is a
borrowing that RATIO.md names among the seven cross-pollinations
('FRBR bent our versio pattern into something better'). It is
declared, and UNUSED at the very level it was made for.

THE QUESTION THAT NEEDS JUDGEMENT (hence not fixed): should a
one-language work get a TRIVIAL expression? If we create
moby_dick_anglice only so the chain is filled, we place a fictitious
node for the sake of form, which Pieper forbids. If we do not, the
chain has a gap and 'editio_de' pointing to an expression can never be
filled for one-language works. Perhaps a THIRD WAY: editio_de to an
expression OR a work (ad='*' is not allowed, but a second relation
can be added).

ON METHOD: a naming heuristic that knows NOTHING about FRBR found
this. An argument for noisy advisory rules.

See natura.worklog.md round XLIII item 202.

## Notes
(none)

## Original (Latin)
titulus:

    natura: catena FRBR declarata sed inadhibita - editiones 'editio_de' non ferunt

corpus (exactly as stored):

INVENTUM a regula XVIII (monita nominalia) 2026-08-05, non a lectione directa.

FACTUM: in natura/opus_scriptum.stml relationes catenae FRBR DECLARATAE sunt - genus expressio fert 'expressio_de' ad opus_scriptum, genus editio fert 'editio_de' ad expressionem. Expressiones eis UTUNTUR: abusus_linguae_anglice -> abusus_linguae, et insuper translata_ex -> abusus_linguae_germanice. Sed OMNES TRES editiones (moby_dick_londinensis_1851, moby_dick_novi_eboraci_1851, systema_naturae_editio_decima) NIHIL declarant. Ergo Moby-Dick ab opere ad editionem SALTAT, expressione media carens.

CUR MOMENTI: distinctio opus/expressio/editio/codex mutuum est quod RATIO.md inter septem cross-pollinationes nominat ('FRBR bent our versio pattern into something better'). Declarata est et in ipso gradu cui nata est INADHIBITA.

QUAESTIO QUAE IUDICIUM POSCIT (ideo non sanatum): opus unilingue expressionem TRIVIALEM accipiat? Si moby_dick_anglice creamus solum ut catena impleatur, nodum ficticium propter formam ponimus - quod Pieper vetat. Si non creamus, catena hiat et 'editio_de' ad expressionem monstrans impleri numquam potest pro operibus unilinguibus. TERTIA VIA fortasse: editio_de ad expressionem AUT opus (ad='*' non licet, sed relatio altera adiungi potest).

NOTANDUM DE METHODO: euristica nominalis quae de FRBR NIHIL scit hoc invenit. Argumentum pro regulis advisoriis strepentibus.

Vide natura.worklog.md rotam XLIII item 202.

## Audit (2026-12-15)
verdict: still valid
evidence: natura/opus_scriptum.genera: editio_de is still declared ad="expressio" (:339, now multiplex), and the three editions moby_dick_londinensis_1851, moby_dick_novi_eboraci_1851, systema_naturae_editio_decima (:360-387) still declare no editio_de. The question for Fran (a trivial expression or not) has no recorded answer that I found.
suggest: keep
