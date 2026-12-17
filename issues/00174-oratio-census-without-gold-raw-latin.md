<!-- issue 00174 | source: tabularium 01M2H23T9RE4MCXQ1D8RF8MKYH | written 2026-12-15 -->
# oratio: a census without gold — raw Latin texts through sentence ambiguity signatures; forced cells as free gold

slug: oratio-census-without-gold-raw-latin
tabularium id: 01M2H23T9RE4MCXQ1D8RF8MKYH
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-14   last event: 2026-09-14
tags: oratio, census, partitio, textus-crudus, futurum
within: (none)
blocked by / blocks / follows / relates to: blocked by (impeditur-a)
  "oratio: a partition-grid tool (the knotapel scrutiny form) over
  census rows — which feature (or combination of features) refines the
  gold partition" (wanted, impletum = fulfilled)

## Description

Fran's proposal (2026-09-14, in the design of the partition-grid
tool): take Latin texts WITHOUT treebanks (the Gutenberg mirror,
Lapide) and look per sentence at the SUM of each word's lexical
analyses — to see whether patterns appear. It does not change the
design of the partitio library; it feeds it the same forms.

THREE USEFUL FORMS (Claude):
(1) COUNTING per sentence: how many words can be nominative, how many
finite verbs, how many accusative — a sudoku 'hidden single' at
sentence scale (cf. clause law I refuted by the census in T20c: small
reach, but at sentence scale perhaps something).
(2) FORCED CELLS AS FREE GOLD: words with only one reading (a forced
case) give gold without a treebank; rows = forced words, columns =
context (the verb's number, other nominatives, text type...), gold =
the forced value, lots = works or authors. The partitio library serves
UNCHANGED; a new producer of rows with a COLUMN order.
(3) TEXT TYPE is GIVEN in raw text: the T6b form layer (verse | prose
per paragraph) is missing in the treebanks (sentences without layout)
— a type column that is unmeasurable in the treebanks (CIRCSE alone is
verse) can be measured here.

CAUTIONS: forced words are NOT a fair sample (morphology -ibus vs -a):
a condition found in forced words may not carry over to ambiguous
ones; dictionary artefacts (WORDS overgenerates: A noun, de noun) give
false forms. So each form = a HYPOTHESIS, to be verified against
treebank gold before it feeds a rule or a weight (the oracle never
feeds the code; predict then verify).

LITERATURE (from memory, NOT verified — hypotheses): Kupiec 1992
'ambiguity classes' (words with the same set of possible categories =
a signature) — closest to the proposal; Merialdo 1994: EM over raw
text can corrupt a good start; Brill 1995: disambiguation rules learned
without gold from UNAMBIGUOUS contexts (= form 2).

DEPENDS ON: the partitio library + COLUMN orders (wish 01M24V1387).
Order: after the grid tool and its first use over LIS.

## Notes

(none)

## Original (Latin)

titulus: oratio: census sine auro - textus Latini crudi per signaturas ambiguitatis sententiarum; cellae coactae ut aurum gratuitum

corpus: Propositum Frani (2026-09-14, in consilio instrumenti reticuli partitionum): textus Latinos SINE arboribus (speculum Gutenberg, Lapide) sumere et per sententiam SUMMAM analysium lexicalium cuiusque vocabuli spectare - quaerere num formae (patterns) appareant. Non mutat consilium bibliothecae partitio; eam iisdem formis alit.

TRES FORMAE UTILES (Claude):
(1) NUMERATIO per sententiam: quot vocabula nominativa esse possunt, quot verba finita, quot accusativa - 'hidden single' sudoku in scala sententiae (cf. lex I clausulae censu refutata T20c: reach parvus, sed in scala sententiae aliquid).
(2) CELLAE COACTAE UT AURUM GRATUITUM: vocabula quorum lectio una est (casus coactus) dant aurum sine arbore; ordines = vocabula coacta, columnae = contextus (numerus verbi, nominativi alii, genus textus...), aurum = valor coactus, sortes = opera aut auctores. Bibliotheca partitio IMMUTATA servit; producens ordinum novus cum ordine COLUMNAE.
(3) GENUS TEXTUS in textu crudo DATUR: stratum formae T6b (versus | prosa per paragraphum) in arboribus deest (sententiae sine dispositione) - columna generis quae in thesauris inaestimabilis est (CIRCSE solus versus) hic mensurari potest.

CAUTIONES: vocabula coacta specimen NON aequum sunt (morphologia -ibus contra -a): condicio in coactis inventa in ambiguis fortasse non transfertur; artefacta dictionarii (WORDS supergenerat: A nomen, de substantivum) formas falsas dant. Ergo forma quaeque = HYPOTHESIS, contra aurum thesaurorum verificanda antequam regulam aut pondus alat (oraculum numquam codicem alit; praedicere deinde verificare).

LITTERAE (ex memoria, NON verificatae - hypotheses): Kupiec 1992 'classes ambiguitatis' (vocabula eadem copia categoriarum possibilium = signatura) - propinquissimum proposito; Merialdo 1994: EM super textum crudum initium bonum corrumpere potest; Brill 1995: regulae disambiguationis sine auro ex contextibus INAMBIGUIS discuntur (= forma 2).

PENDET EX: bibliotheca partitio + ordines COLUMNAE (desideratum 01M24V1387). Ordo: post instrumentum reticuli et primum usum super LIS.

## Audit (2026-12-15)
verdict: still valid
evidence: its blocker, the partition-grid tool, is fulfilled
  (oratio/census/reticulum_recensio.py and reticulum.sh exist). No
  raw-text (treebank-free) census or forced-cell row producer was found
  in oratio/census/ (file names and grep for 'coact'), though not
  every script was read.
suggest: keep — now unblocked
