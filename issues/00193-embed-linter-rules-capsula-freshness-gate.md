<!-- issue 00193 | source: tabularium 01M2TZW7Q4MD66CD78PKV98QAX | written 2026-12-15 -->
# Linter rules embedded in the binary through a capsula, with a freshness gate

slug: embed-linter-rules-capsula-freshness-gate
tabularium id: 01M2TZW7Q4MD66CD78PKV98QAX
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-18   last event: 2026-09-18
tags: crusta, capsula, lintrum, diagnostica, porta
within: none
blocked by / blocks / follows / relates to: none

## Description
FRAN'S DESIGN (2026-09-18, after task V of the templates plan).

THE FEAR IT AVOIDS: adding rules in crusta/lintrum/ [the shell linter's
rules folder], assuming they run, while the run is over a STALE VERSION
of the rules. The fear is NOT hypothetical: there are already seven
capsulae [embedded-file bundles] in the house and NONE has a freshness
gate, and MEMORY.md already records a live instance ('silex's bundled
canon stale until silex_struere').

THE SHAPE THAT capsula ALREADY GIVES: capsula_aperire(&embed, piscina)
and capsula_aperire_e_disco(radix, piscina) are the same handle,
differing only in source. capsula.h itself states the doctrine: the
development mode and the shipped thing should differ in ONE way only -
WHICH FILES EXIST - not seven (port, origin, transport, cwd, server).
Vitrea already runs this way.

THE DESIGN (approved by Fran):
- RUN: the EMBEDDED capsula only. Deterministic, without cwd, running in
  the shipped thing.
- BUILD: a test REBUILDS the capsula from crusta/lintrum/*.stml and
  compares it BYTE FOR BYTE with the embedded one; divergence = red at
  commit, with the first diverging line NAMED. The same idiom that
  *_coctum.c already uses (materia_registrum_recens) - the house already
  trusts it.
- DEVELOPMENT: the environment variable CRUSTA_LINTRUM ->
  capsula_aperire_e_disco. Change a rule, run, without regeneration.

WHY A BUILD GATE, NOT A RUN WARNING: a run warning would fire on every
run while you edit a rule (the ORDINARY case), people would learn to
ignore it, and the gate would become DEAD by the house's own law. A
build gate turns 'silently stale' into 'red at commit', where something
can be done.

ALREADY DONE (8d1ccb28 + the next): the CRUSTA_LINTRUM environment
variable exists and both wrappers set it ABSOLUTE - that is both the fix
for the cwd regression and the development seam this design asks for.
So not a patch but the first part of this work.

REMAINING: the capsula itself, the generator, the freshness gate, and
removing iter_directoria/via [directory walking/paths] from the
diagnostics link (an embedded capsula does not read a directory).

TRIGGER: crusta's rule 2 (or another client getting its own linter).
Before that there is ONE rule and the difference gate already covers
it.

## Notes
- 2026-09-18: DEFERRED 2026-09-18 with a NAMED TRIGGER, and the reason
  for deferring is a finding the first conversation did not have.

  THE STALENESS WE FEAR DOES NOT EXIST TODAY. crusta_regulae_legere
  OPENS AND PARSES the directory on every run of the tool: edit a rule,
  run, the edit is LIVE. No build step lies between a rule and its use,
  so nothing can go stale.

  Embedding would INTRODUCE that class of staleness, and the freshness
  gate would then exist to contain a problem the embedding itself
  created. A sign of it is seen in briar: its capsula carries a
  time-based guard PLUS a grep of the path - which is exactly what the
  house law forbids ('generated artefact stale? compare the OUTPUT,
  never timestamps').

  WHAT EMBEDDING WOULD REALLY BUY, and it is true: LSP. It is in C, it
  would link crusta, and it runs from whatever cwd the editor gives it.
  CRUSTA_LINTRUM solves that ONLY if the editor sets the environment -
  which we do not control. An embedded copy has no such dependency.

  TRIGGER: 01M2RJGTB2 (LSP publishes .sh/.css diagnostics). Until then
  the environment variable is enough.

  MECHANICS ALREADY KNOWN (so a future session does not rediscover
  them): the model is tools/briar_icon_capsula.sh - write the TOML
  ('x_files = [...]', 'x_compress'), make sure of bin/capsula_generare
  through ./compile_tools.sh, run, move capsula_x.{c,h}. Three build
  scripts would need a new step in the RIGHT ORDER:
  crusta/compile_probationes.sh, crusta/facies.sh,
  tools/diagnostica.sh.

  TWO MODELS, if it is ever built: (A) a generated file COMMITTED + a
  gate that rebuilds it and compares BYTE FOR BYTE (like *_coctum.c;
  what Fran approved); (B) regeneration at build time in build/ (like
  briar), where staleness is impossible but the binary needs the source
  tree. (B) is simpler and needs no gate; (A) alone gives a truly
  standalone binary. The choice depends on the cause that carries the
  trigger.

## Original (Latin)
titulus: Regulae lintri in binarium per capsulam infixae, cum porta recentiae

corpus:
```
CONSILIUM FRANI (2026-09-18, post opus V plani exemplariorum).

TIMOR QUEM VITAT: regulas in crusta/lintrum/ addere, praesumere eas currere, dum cursus super VERSIONE STALA regularum fit. Timor NON hypotheticus: septem capsulae in domo iam sunt et NULLA portam recentiae habet, et MEMORY.md instantiam vivam iam notat ('silex's bundled canon stale until silex_struere').

FORMA QUAM CAPSULA IAM DAT: capsula_aperire(&embed, piscina) et capsula_aperire_e_disco(radix, piscina) eadem ansa sunt, fonte solo differentes. capsula.h ipsa doctrinam dicit: modus evolutionis et res vecta UNO SOLO modo differant - QUAE PLAGULAE EXSTENT - non septem (portus, origo, transportus, cwd, servitor). Vitrea ita iam currit.

CONSILIUM (Frano probatum):
- CURSUS: capsula INFIXA sola. Deterministica, sine cwd, in re vecta currens.
- AEDIFICATIO: probatio capsulam ex crusta/lintrum/*.stml DENUO reddit et cum infixa OCTETIM comparat; divergentia = rubrum ad commissionem, linea prima divergens NOMINATA. Idem idioma quo *_coctum.c iam utitur (materia_registrum_recens) - domus id iam credit.
- EVOLUTIO: ambitus CRUSTA_LINTRUM -> capsula_aperire_e_disco. Regulam muta, curre, sine regeneratione.

CUR PORTA AEDIFICATIONIS, NON MONITUM CURSUS: monitum cursus in omni cursu flagraret dum regulam emendas (casus ORDINARIUS), homines id neglegere discerent, et porta MORTUA fieret lege domus ipsius. Porta aedificationis 'tacite stalum' in 'rubrum ad commissionem' mutat, ubi agi potest.

IAM FACTUM (8d1ccb28 + sequens): ambitus CRUSTA_LINTRUM exsistit et utrumque involucrum eum ABSOLUTE ponit - id est et emendatio regressionis cwd et seam evolutionis quam hoc consilium poscit. Ergo non emplastrum sed pars prior huius operis.

RESTAT: capsula ipsa, generator, porta recentiae, et deletio iter_directoria/via ex nexu diagnosticorum (capsula infixa directorium non legit).

TRIGGERUM: regula II crustae (aut cliens alter lintrum suum accipiens). Ante id regula UNA est et porta differentiae eam iam tegit.
```

## Audit (2026-12-15)
verdict: still valid (deferred; its named trigger is still open)
evidence: rules are still read from disk on every run -
  crusta/fontes/crusta_facies.c:143 `crusta_regulae_legere`, used at
  line 313; crusta/effectus.sh:40, crusta/facies.sh:30 and
  tools/diagnostica.sh:69 export CRUSTA_LINTRUM. No capsula for
  crusta/lintrum was found in any .sh, .c or .toml. The deferral note
  moved the trigger to 01M2RJGTB2 (LSP publishes .sh/.css diagnostics),
  which is still open: officina/instrumenta/legatus.c has no materia
  diagnostics. The original trigger (crusta rule 2) has passed:
  crusta/lintrum/ now has two rules plus three under effectus/.
suggest: keep (or merge with "The legatus LSP server should publish
  materia clients' diagnostics for .sh and .css", whose need it is)
