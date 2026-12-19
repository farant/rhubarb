<!-- issue 00096 | source: tabularium 01KZ3RDX8BWKWYFAQB51WJ90EJ | written 2026-12-15 -->
# examen: portabile / sutura / vernaculum annotations, a platform boundary in the include graph

slug: portable-seam-native-include-annotations
tabularium id: 01KZ3RDX8BWKWYFAQB51WJ90EJ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-03   last event: 2026-08-03
tags: silva, examen, annotationes, posix, visio
within: none
relates to (cognatum, kin): "examen: macro guard for the feature-test
  macros (glibc) + first fixer" (impletum, fulfilled)
governed by (gubernat): decision "POSIX requirements: one prologue
  header (postulata_posix.h, a seam), not definitions per file"
signature: Fable 5

## Description
From a conversation with Fran, 2026-08-03 (the Linux arc): a PORTABLE
comment in a file, plus a convention that a file does not include
Objective-C except through a seam. Three-way form:
- portabile [portable]: the file promises to compile under POSIX;
- sutura [seam]: a header whose interface is portable and whose
  implementation is per-platform (which fenestra.h / vitrea.h ALREADY
  are);
- vernaculum [native]: native code (.m, Darwin).

Invariant: the quoted includes of a portable file are all portable or
seams, never native, never framework headers. Composes with the macro
guard 01KYTGNA36: portable = clean closure + symbols within the
ISO+POSIX sections + the macro prologue. V1 WITHOUT #ifdef awareness
(on purpose: seams at FILE granularity, not line granularity).

Yield: (a) a decomposition explorer: forum.c marked portable, its
violations = the plan for splitting out a headless core; (b) declared
seams would give aedilis [the build tool] its framework flags (would
heal 01KYMC7Y), and the resolution fenestra.h -> fenestra_linux.c
later by the same mechanism. Gradual: files with no annotation = no
judgement; census can infer the frontier and candidates.

OPEN: the names themselves (portabile/sutura/vernaculum are liked but
are Fran's call), v1 severity, the exact STML form (beware the
scanner-trigger rule).

## Notes
- 2026-08-03: Investigation 2026-08-03 (silva capabilities, with Fran):
  (1) NAMES APPROVED by Fran: portabile/sutura/vernaculum. (2) The
  whole corpus has ONE platform conditional: lib/uuid.c #ifdef
  __APPLE__, so the file-granular seam culture has already won. (3)
  MEASURED: under the bare lexer silva treats an unknown macro as 0
  (as cpp does), so the evaluated path of uuid.c is the #else (LINUX)
  arm, and examen HAS ALREADY caught a real bug in that never-compiled
  Linux arm (uuid.c:44 comment: 'silva's typing found'). silva's
  ordinary view = the portable view, a fact, not a proposal. (4) So v1
  of the code needs NO new conditional machinery: omitted arms
  (Obj-C behind #ifdef __APPLE__) are invisible from the evaluated
  path by themselves; an UNGUARDED native include is visible and
  fires. Surface ready: SilvaInclusioVista + SilvaRamusVista (flat
  table conditio_id, silva.h:672-710) + the c89 tree branches. (5)
  NOT built: named configuration presets ('macos', 'c89-nudum';
  silva_contextus.h:11 asks for config-query); when they exist the
  closure could be judged under BOTH configurations; v1 does not need
  them.
- 2026-08-03: The symbolic half SHIPPED 2026-08-03 as code 86
  (7ba8d84): native symbols marked by grade in systema_posix.h, use
  flagged, #ifdef arms omitted go quiet by themselves (proven in
  calibration: the convention Fran wanted comes FREE from the
  evaluated path). Census: ONE native symbol in the whole corpus
  (SO_NOSIGPIPE). LEFT of this wish: file annotations
  (portabile/sutura/vernaculum in the file comment) + the include-graph
  invariant + the decomposition explorer (forum.c) + framework flags
  for aedilis. The foundation is now firmer: the grade mechanism
  generalises.
- 2026-08-03: V1 SHIPPED 2026-08-03 (e0b121a): code 88
  PORTABILE_VIOLATUM. File declarations in the comment:
  portabile/sutura/vernaculum (bare STML tags). LENIENT v1 rule: a
  portable file must not include a file declared native; with no
  declaration it PASSES (gradual adoption; strict mode + census + a
  declaration fixer = gates named in the phase log). Test 52/52 with
  two-way calibration. First declarations: fenestra.h + vitrea.h
  seam; portable on 5 glibc-tested files. Mechanism: declarations
  parsed from the trivia of ALL sources of a single parse (systema not
  required; the simple analysis path judges too). LEFT of this wish:
  the forum split explorer (mark the forum core portable, violations =
  the split plan; next run of the VPS arc), framework flags for aedilis
  from seams (01KYMC7Y), the resolution fenestra.h -> fenestra_linux.c.

## Original (Latin)
titulus:

    examen: annotationes portabile/sutura/vernaculum - limes platformae in grapho inclusionum

corpus (exactly as stored):

Ex colloquio Franis 2026-08-03 (arcus Linux): commentarium PORTABLE in plagula + conventio ne plagula obiectiva-C includatur nisi per suturam. Forma triplex: portabile (plagula compilationem POSIX promittit), sutura (caput cuius interfacies portabilis, implementatio per-platformam - quod fenestra.h/vitrea.h IAM sunt), vernaculum (codex nativus, .m, Darwin). Invariantum: inclusiones citatae plagulae portabilis omnes portabiles aut suturales sint - numquam vernaculae, numquam capita frameworkorum. Componitur cum custode macronum 01KYTGNA36: portabile = clausura munda + symboli per ISO+POSIX sectiones + prologus macronum. V1 SINE ifdef-conscientia (consulto: suturae in granularitate PLAGULAE, non lineae). Fructus: (a) explorator decompositionis - forum.c portabile signatum violationes = consilium scissionis nuclei headless; (b) suturae declaratae vexilla frameworkorum aedili darent (01KYMC7Y sanaret) et resolutio fenestra.h -> fenestra_linux.c postea eodem mechanismo. Gradualis: plagulae sine annotatione = sine iudicio; census frontem + candidatos inferre potest. APERTA: nomina ipsa (portabile/sutura/vernaculum placent sed Franis sunt), severitas v1, forma STML exacta (lex scanner-triggeris cavenda).

## Audit (2026-12-15)
verdict: partly done
evidence: v1 shipped as the notes say: EXAMEN_CODEX_PORTABILE_VIOLATUM in silva/fontes/silva_c89_semantica.h. What the notes list as left is not found: no lib/fenestra_linux.c (only lib/fenestra_macos.m and fenestra_tempus_*.c); no portabile/sutura/vernaculum declaration in apps/forum/forum.c (the forum split explorer); lib/aedilis.c uses 'sutura' only for its extractor seam, not for framework flags.
suggest: rewrite: retitle to the three remaining pieces (forum split explorer, framework flags from seams, fenestra.h -> fenestra_linux.c)
