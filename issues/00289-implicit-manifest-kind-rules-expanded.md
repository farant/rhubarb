<!-- issue 00289 | source: tabularium 01M4ENBTAJK874KCPA8CPX1F89 | written 2026-12-15 -->
# Implicit manifest: kind rules expanded into explicit fabrica actions (like familia, probationes_c) + 'bin/fabrica cur VIA'

slug: implicit-manifest-kind-rules-expanded
tabularium id: 01M4ENBTAJK874KCPA8CPX1F89
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: fabrica, conventiones, praefixa, generatio
within: fabrica - makefile replacement (area)
blocked by / blocks / follows / relates to:
- born of (natum-de): Conventions as declared data: credo, code generation, libraries vs applications, kind prefixes, implicit manifest, medicus (apertum, open)
- follows (sequitur): Libraries vs applications: different shapes; flat apps/APP/SECTIO/ with kind prefixes 'genus__nomen' and an STML kind registry (apertum, open)

## Description
From the conversation of 2026-10-08 (vision …R43654; Fran: 'light
implicit manifest structure'). IMPLICIT IN THE WRITING, EXPLICIT WHEN
EXPANDED: the kind registry carries a rule ('every forma__*.stml ->
action render form -> generata__*.c'); fabrica, while reading the
declarations, expands it into ordinary actions - a third source of
expansion after <familia> and the probationes_c pattern; then keys,
reuse, the generata gate, staleness and smoke tests treat them as if
hand-written. AGAINST MAGIC (Rails = a warning; Go names, Next.js
routing = good examples): (1) every expanded action names its rule by
location; 'bin/fabrica cur forma__tabula.stml' [cur = why] -> 'kind
forma (registry line 12) -> action forma/tabula -> generata__tabula.c';
(2) loud unknowns - an unregistered prefix = a lint defect; (3) a rare
escape hatch: an explicit declaration beats the convention and the
expansion REPORTS it; (4) the registry = documentation for agents (one
CLAUDE.md line). Agrees with parked item 01KZYN4VPZ (an annotation
declares artifact + recipe).

## Notes
(none)

## Original (Latin)
titulus: Manifestum implicitum: regulae generum in actiones fabricae explicitas expansae (ut familia, probationes_c) + 'bin/fabrica cur VIA'

corpus: Ex colloquio 2026-10-08 (visio …R43654; Frani: 'light implicit manifest structure'). IMPLICITUM SCRIBENDO, EXPLICITUM EXPANSUM: registrum generum regulam fert ('omnis forma__*.stml -> actio formam reddere -> generata__*.c'); fabrica in lectione declarationum expandit in actiones ordinarias - tertius fons expansionis post <familia> et probationes_c exemplar; deinde claves, reusus, porta generata, staleness, fumus eas ut manu scriptas tractant. CONTRA MAGIAM (Rails = cautio; Go nomina, Next.js routing = exempla bona): (1) omnis actio expansa regulam suam per sedes nominat; 'bin/fabrica cur forma__tabula.stml' -> 'genus forma (registrum linea XII) -> actio forma/tabula -> generata__tabula.c'; (2) ignota sonora - praefixum non inscriptum = vitium lint; (3) effugium rarum: declaratio explicita conventionem vincit et expansio id NUNTIAT; (4) registrum = documentatio agentibus (CLAUDE.md linea una). Congruit cum parco 01KZYN4VPZ (annotatio declaret artificium + recipe).

## Audit (2026-12-15)
verdict: still valid
evidence: tools/fabrica.c usage (lines 1-30) has no 'cur' command and
  no kind-rule expansion; the nearest is `bin/fabrica quid VIA` (what
  a file is, with causes), which is not the same thing.
suggest: keep
