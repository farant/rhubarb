<!-- issue 00114 | source: tabularium 01KZWF5NZZJKF2Y0J0V53SXT2X | written 2026-12-15 -->
# A pairing lint code: 'A called, B owed' (processus_incipere -> pulsare | metere | abrumpere)

slug: lint-paired-call-obligation-code
tabularium id: 01KZWF5NZZJKF2Y0J0V53SXT2X
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-13   last event: 2026-08-13
tags: (none recorded; see the record note below)
within: examen - lint (a region of the house)
blocked by / blocks / follows / relates to: none

Record note: the stored body ends with a stray `</corpus>` and a
`<parameter name="tags">` fragment holding
"processus,manus,codex,fluxus,annotatio,silva", and the tags field is
null: the tags were evidently swallowed into the body when the ticket
was filed.

## Description
ORIGIN: the manus plan (2026-08-13). manus_incipere [manus being the UI
testing library] spawns a process; processus_incipere gives pipes, and
a full pipe (64 KB) BLOCKS the writer. So whoever starts it MUST drain
it, or the application hangs and the symptom LIES ('the application
does not respond' when the test itself has choked it).

MEASURED (nexus.sh, not a guess):

    processus_incipere  15 USES in 4 files
    processus_pulsare   13 USES in 3 files
    forum.c 1/1, villa_agens.c 2/2, probatio_processus.c 11/10,
    processus_posix.c internally.

So ALL the callers already do it right: a code written today would
catch NOTHING. Its only value is as a BARRIER against the NEXT caller
(manus is the fourth).

THE PROPERTY CAN BE STATED EXACTLY: a file that calls
processus_incipere but NONE of {processus_pulsare, processus_metere,
processus_abrumpere}. metere waits-and-drains; abrumpere kills; both
pay the debt. Almost no false positives.

WHY NOT WRITE ITS OWN CODE: the shape is general, not singular:

    processus_incipere -> pulsare|metere|abrumpere
    credo_aperire      -> credo_imprimere_compendium
    tcp_connectere     -> tcp_claudere

ONE code over a declared table of PAIRS beats three codes of their own,
and this is what the annotation layer (STML in comments) should do, not
an ad-hoc hook.

NATURA IS SILENT: searched 'par' [pair], 'comes' [companion],
'obligatio' [obligation], 'clausura' [closure]; nothing names this
relationship. The concept is UNDERDEVELOPED, which is a sign of a
design question, not an afternoon's work.

IN MANUS ITSELF: nothing to do. The draining stays inside manus's
waiting loop; the test writer never sees processus_pulsare.
Encapsulation is the remedy, and better than a code because it cannot
forget.

## Notes
(none)

## Original (Latin)
titulus:

    Codex paris: 'A vocatum, B debitum' (processus_incipere -> pulsare|metere|abrumpere)

corpus (exactly as stored):

ORTUM: consilium manus (2026-08-13). manus_incipere processum generat; processus_incipere fistulas dat, et fistula plena (LXIV KB) scriptorem OBSTRUIT. Ergo qui incipit DEBET haurire - aliter applicatio haeret et symptoma MENTITUR ('applicatio non respondet' dum probatio ipsam suffocavit).

MENSURATUM (nexus.sh, non coniectura):
  processus_incipere  USUS 15 in 4 plagulis
  processus_pulsare   USUS 13 in 3 plagulis
  forum.c 1/1, villa_agens.c 2/2, probatio_processus.c 11/10,
  processus_posix.c interius.

Ergo VOCATORES OMNES iam recte parant - codex hodie scriptus NIHIL caperet. Valor eius solus est OBEX in vocatorem PROXIMUM. (manus quartus est.)

PROPRIETAS EXACTE DICIBILIS: plagula quae processus_incipere vocat sed NULLUM ex {processus_pulsare, processus_metere, processus_abrumpere}. metere obstat-et-haurit; abrumpere occidit - ambo debitum solvunt. Falsa positiva fere nulla.

CUR NON CODICEM PROPRIUM SCRIBERE: forma generalis est, non singularis -
  processus_incipere -> pulsare|metere|abrumpere
  credo_aperire      -> credo_imprimere_compendium
  tcp_connectere     -> tcp_claudere
Codex UNUS super tabulam PARIUM declaratam tres codices proprios vincit, et hoc est quod stratum annotationis (STML in commentariis) facere debet - non uncus ad horam scriptus.

NATURA TACET: quaesita 'par', 'comes', 'obligatio', 'clausura' - nihil hanc necessitudinem nominat. Conceptus IMMINUTUS est, quod signum est quaestionis consilii, non operis unius post meridiem.

IN MANU IPSA: nihil agendum. Haustus intra gyrum exspectationis manus manet; scriptor probationis processus_pulsare numquam videt. Inclusio remedium est, et melior codice quia oblivisci non potest.</corpus>
<parameter name="tags">processus,manus,codex,fluxus,annotatio,silva

## Audit (2026-12-15)
verdict: still valid (not built)
evidence: no lint code for paired calls found in silva or tools (grep
  for processus_pulsare/metere in silva finds nothing). Callers have
  grown well past four: processus_incipere is now called in lib/
  (manus.c, villa_agens.c, multiplexor.c, colloquia_visus.c,
  vicus_quaestio_porta.c), apps/forum/forum.c, tools/ (mensor.c,
  fabrica_sutura.c, uncinus_mensura.c) and many tests. A file-level
  rule as stated would misfire: lib/multiplexor.c:302 and :320 only
  pass the handle up to their callers (a wrapper), and a plain grep
  also catches the unrelated credo_processus_incipere in lib/credo.c.
  natura still names no pairing relation (obligatio.genera checked).
suggest: keep parked; when taken up, note the wrapper case (an
  obligation passed to the caller)
