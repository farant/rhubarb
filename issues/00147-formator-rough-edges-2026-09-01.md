<!-- issue 00147 | source: tabularium 01M1FMEKZGBD7K8NCQEMYBNFNC | written 2026-12-15 -->
# formator: rough edges of 2026-09-01 - work order: -scribere -intra <function>, line breaking, anchors in messages, a format commit for css/

slug: formator-rough-edges-2026-09-01
tabularium id: 01M1FMEKZGBD7K8NCQEMYBNFNC
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-01   last event: 2026-09-02
tags: formator, silva, instrumenta, ergonomia, asperitates, desideratum
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5.1

## Description

Debrief of the formator [the house C formatter] after a day of nine edits to shared files + III new ones (B7-B9, hook, header, codes 89/90). -delta already shipped (49d4722b, 01M1FM099W). REMAINING, in order of value:

I. '-scribere -intra <function>' (or a byte range): writing in a shared file with a large baseline ONLY inside the named function. Emulated today: a whole scratch copy, -scribere twice, then the new functions inserted from the copy into the real file (legatus.c, semantica.c) - it worked, full type context; the formator already knows function extents. Place: the binary (silva/instrumenta/principalia/formator.c), not the wrapper.

II. Line breaking (longitudo-lxxii [length-72] is never rewritten): LVI (56) by hand in css_selector, VIII (8) in canon, XXXVII (37) in legatus. WORSE: -scribere CREATES long lines (an aligned comparison chain -> CV (105) bytes in legatus.c; a right-aligned declaration -> LXXIII (73) in semantica.c). Common forms: call arguments, condition chains, long declarations; guard: alignment never beyond LXXII (72).

III. Anchors in alignment messages: 'right type column not aligned 24/25' gives the column (1-based), not the rule. The real rule (derived wrongly three times): the alphabetic part of the type aligns right to the longest alphabetic part, stars hang beyond, names at the end + II + max stars. '=' of a cluster: longest LHS + II in some places, + I in others (when, I do not know). Comparison chain: '=='/'!=' align among themselves, '<' lines outside the cluster AND with a single space ('operators 2/1'). Prototypes in definition form (type-on-its-own-line + one-parameter-per-line) - nobody said so before the flag. The message should name the anchor ('anchor: constans SilvaParsura*').

IV. Must be run twice: -scribere after -scribere changes again (code added after the first pass, alignments moved) - one pass should be idempotent.

V. Fran's decision: a format commit for css/ (small baselines, my files) -> zero, the tension 'imitating the neighbours adds' dissolves there; legatus.c (MCCLXXXI (1281)) / semantica.c (MMCLXV (2165)) a bigger question.

VI. the one-parameter-per-line found/expected fields = line numbers (not columns) - comparisons by position pollute; -delta avoids this by content.

Positives: nothing the formator wrote broke the build (all suites green after every -scribere); -machina TSV easy for scripts; a stable class vocabulary.

## Notes

- 2026-09-02: Item I SHIPPED (0545c1b0): -scribere -intra <function> in the ENGINE (formator_lint_intra/formator_scribere_intra, FormatorIntra) - names not lines, because the fixed-point pass reparses on every iteration. Extent = after the previous root node to the end of the definition (leading comment + the gaps above to the function below, as R13); root prototypes of the same title. Crossing it falls. Unknown = refusal by the engine + CLI name + exit 2 + RECUSATUM [refused] on stdout (CONFORMIS [conforming] used to lie after a refusal - fixed). Gates: a test section (planted defect, V red) + formator_intra_fumus.sh IV/IV. It formatted itself: VIII names, -delta +0/-64; legatus.c _transcribere_nul hunks 256-274 inside extent 254-276. Item IV RETIRED by measurement: -scribere three times over silva_formator.c, md5 the same after run I - the original note described an edit between passes. Remain: II line breaking (+ the LXXII guard), III anchors in messages, V Fran's css/ decision. New doors: a range smaller than a function (a section inside the test's main - the scratch copy remains).

- 2026-09-02: Item II SHIPPED (7c0825aa), the guard first. The hunt reproduced in scratch copies: -scribere CREATED long lines (legatus 0->19 via R7 + trailing comments; semantica 17->80 via R17 A three spaces + C alignment on lines with several branches). Cause: the guards measured the node's extent, not the line - a table of line lengths is in the scope now; the R7 cluster falls (one LINT row 'cluster not aligned'), R17 A is skipped, R17 C falls back to cb + I (collect/decide/emit, as R9). After: legatus 0->0, semantica 17->14 (residue: trailing comments, 'case X: return', identifier wider than the space). Breaking: longitudo-lxxii carries a fix (message 'frangibilis' [breakable] -> the hook warns); candidates from RAW tokens (macro-honest): after a comma / after '=' / before a binary operator by position; logical ones of least depth win, otherwise the rightmost that fits, if none fits the leftmost; indentation from the innermost statement (single-line ones recorded in scope->statements): first line ca+IV, continuation at its own level unless a candidate binds more tightly (+IV). Gates: XVII (17) fixtures, planted XX/IV/II red, differre all cosmetic. Remain: III anchors in messages, V the css/ decision. New doors: the ceiling under heavy indentation (a separate question), 'case X:' and '?:' as candidates, a range smaller than a function.

- 2026-09-02: A defect found after shipping II when Fran asked for 'before/after': the prototype at semantica.c:4861 with an EMPTY LINE between parameters - R8 and the breaker inserted a newline at the same place in the same iteration (ADJACENT hunks, not overlapping - the applier applies both). Fix: the breaker yields to any rule inserting a newline on the same line; the line is judged again on the next iteration. Fixture 's' pinned, plant red. A PROCESS LESSON (dear): the first fix missed its anchor inside a long script (a silent assertion), the generator painted the pin from the UNFIXED binary, the test green - a pin born from the implementation proves nothing until the implementation has made it red. 'set -e' for long scripts; regenerated pins checked by eye.

- 2026-09-02: Item III SHIPPED: alignment messages name the anchor and the rule - R7 "(ancora 'constans SilvaNodus' l.72: widest type)" / "+ I + stars N", R9 "(ancora 'c.mensura' l.61 + II)" or "+ I (equal width)" or ", minimum (LXXII)", R17 C "+ I", R11 "(ancora 'fructus' l.4 + IV)". The scope carries the source + line starts (_textus_lineae, _nuntius_ancorae). A message is never a key (-delta, the hook) - a safe change. Gate: a test section, plant IV red. REMAINS: V Fran's decision (a format commit for css/) + the deep-ceiling question (01M1FRR1NC) separately. Item IV retired by measurement, I/II/III shipped - the wanted item can be closed after V.

## Original (Latin)

### titulus

formator: asperitates 2026-09-01 - ordo operis: -scribere -intra <functio>, fractio linearum, ancorae in nuntiis, commissio formae css/

### corpus

Debrief formatoris post diem novem editionum plagularum communium + III novarum (B7-B9, uncus, caput, codices 89/90). -delta iam navatum (49d4722b, 01M1FM099W). RESTANT, ordine pretii:

I. '-scribere -intra <functio>' (aut ambitus octetorum): scriptura in plagula communi baseline magno SOLUM intra functionem nominatam. Hodie emulatum: copia scratch tota -scribere bis, deinde functiones novae ex copia in plagulam veram insertae (legatus.c, semantica.c) - functum est, contextus typorum plenus; formator extenta functionum iam novit. Sedes: binarium (silva/instrumenta/principalia/formator.c), non involucrum.

II. Fractio linearum (longitudo-lxxii numquam rescribitur): LVI manu in css_selector, VIII in canon, XXXVII in legatus. PEIUS: -scribere lineas longas CREAT (catena comparatio alignata -> CV octeti in legatus.c; declaratio dextra alignata -> LXXIII in semantica.c). Formae communes: argumenta vocationis, catenae condicionum, declarationes longae; custos: alignatio numquam ultra LXXII.

III. Ancorae in nuntiis alignationis: 'columna typorum dextra non ordinata 24/25' columnam dat (1-basatam), regulam non. Regula vera (ter male derivata): pars alphabetica typi ad partem alphabeticam longissimam dextra ordinatur, stellae ultra pendent, nomina ad finem + II + stellae maximae. '=' glomeris: LHS longissimum + II in aliquibus locis, + I in aliis (quando, nescio). Catena comparationum: '=='/'!=' ordinantur inter se, lineae '<' extra glomus ET spatio unico ('operatores 2/1'). Prototypa in forma definitionis (typus-in-linea-sua + parametra-singula) - nemo dixit ante vexillum. Nuntius ancoram nominet ('ancora: constans SilvaParsura*').

IV. Bis currendum: -scribere post -scribere iterum mutat (codex post primum passum additus, alignationes motae) - passus unus idempotens sit.

V. Decisio Frani: commissio formae css/ (baselines parvae, plagulae meae) -> zephyrum, tensio 'imitatio vicinorum addit' ibi dissolvitur; legatus.c (MCCLXXXI) / semantica.c (MMCLXV) maior quaestio.

VI. parametra-singula campi inventum/exspectatum = numeri linearum (non columnae) - comparationes per positionem polluunt; -delta id per contentum vitat.

Positiva: nihil quod formator scripsit aedificationem fregit (omnes suites virides post omnem -scribere); -machina TSV scriptis facile; vocabularium classium stabile.

## Audit (2026-12-15)

verdict: partly done
evidence: by the ticket's own notes, I, II and III shipped and IV was
  retired by measurement. The code agrees: the breaker
  (_fracturas_censere, silva/instrumenta/silva_formator.c:3633, called
  at 4558) and anchor-naming messages are in place; the formatter
  worklog (silva/instrumenta/principalia/formator.worklog.md) records
  them. Only V (Fran's call on a format commit for css/) remains; I
  could not tell from git whether that commit was made (the history of
  css/fontes shows only two commits, 2026-10-08 and 2026-10-15, both
  for other work).
suggest: close if Fran has made the css/ format decision; otherwise
  rewrite to item V alone (a question for Fran)
