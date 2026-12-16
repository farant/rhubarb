<!-- issue 00290 | source: tabularium 01M4ENBVX028ZNT882J38X63VE | written 2026-12-15 -->
# medicus: a health status for the whole repository - declared conventions with judges, fabrica actions, findings accepted with a reason, what is new at session start

slug: medicus-repository-health-status
tabularium id: 01M4ENBVX028ZNT882J38X63VE
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: medicus, conventiones, lint, hamus, fabrica
within: C89 development stack (area)
blocked by / blocks / follows / relates to:
- born of (natum-de): Conventions as declared data: credo, code generation, libraries vs applications, kind prefixes, implicit manifest, medicus (apertum, open)

## Description
From the conversation of 2026-10-08 (vision …R43654; Fran: 'doctor
status of the whole repo'). Judgments today are scattered in time
(after an edit: examen, the Latin lint; at commit: gates, debts,
generata; on request: fabrica iudicare/census, frigida_probare, the
VIGILIA CAUTION [watch warning]) - there is no one place for 'how
healthy now?' like brew/flutter doctor. SHAPE: (1) an STML registry of
conventions: id, what/where, cost, severity, the REMEDY COMMAND, WHY
(a decision / memory note) - conventions with no judge are reported
too; (2) judgments = fabrica judgment actions (keyed by inputs, only
changed ones rerun), medicus = a composite with VERDICT N/M and named
breaks; (3) a finding is NEW and loud, or ACCEPTED with a reason + id
(like examen exclusions), optional expiry, an accepted finding whose
defect has vanished is reported; (4) proactive: a SessionStart hook
shows only new/changed (a fresh agent every session = the biggest
gain), resident + warm + statusline, full before merges; (5) a judge
never seen red = a warning (the silva.planta plant receipt). It WOULD
HAVE CAUGHT (this week): bin/fabrica stale after the head, gesta to be
pre-built, leaked /tmp volumes, a tree behind main, MEMORY.md pointing
at missing things, the glossary naming a missing file
(tools/fabrica_memoria.c), orphaned step areas (9 ORPHANUM today), a
slower gate (tempora.tsv), a flaky test. Starts small with the existing
judges, grows with each convention.

## Notes
(none)

## Original (Latin)
titulus: medicus: status sanitatis totius repositorii - conventiones declaratae cum iudicibus, actiones fabricae, inventa accepta cum causa, nova in initio sessionis

corpus: Ex colloquio 2026-10-08 (visio …R43654; Frani: 'doctor status of the whole repo'). Iudicia hodie sparsa per tempus (post editionem: examen, lint Latinum; ad commissionem: portae, debitae, generata; rogatu: fabrica iudicare/census, frigida_probare, CAUTIO VIGILIAE) - deest locus unus 'quam sanum nunc?' ut brew/flutter doctor. FORMA: (1) registrum STML conventionum: id, quid/ubi, sumptus, gravitas, MANDATUM MEDENDI, CUR (decretum/nota memoriae) - conventiones sine iudice quoque nuntiantur; (2) iudicia = actiones iudicii fabricae (clavis per inputa, solum mutata recurrunt), medicus = compositum cum VERDICTUM N/M et fracturis nominatis; (3) inventum NOVUM sonorum aut ACCEPTUM cum causa + id (ut exclusiones examinis), expiratio optionalis, acceptum cuius vitium evanuit nuntiatur; (4) proactivum: hamus SessionStart solum nova/mutata (agens recens omni sessione = lucrum maximum), residens calidum + statusline, plenum ante fusiones; (5) iudex numquam rubens visus = monitio (receptum plantae silva.planta). CAPERET (hebdomade hac): bin/fabrica stalum post caput, gesta praestruenda, volumina /tmp effusa, arbor post main, MEMORY.md ad res absentes, glossarium plagulam absentem nominans (tools/fabrica_memoria.c), areae graduum orphanae (ORPHANUM IX hodie), porta tardior (tempora.tsv), probatio instabilis. Incipit parvus cum iudicibus exstantibus, crescit cum conventione quaque.

## Audit (2026-12-15)
verdict: still valid
evidence: No 'medicus' in any source, script or STML file (only an
  unrelated fixture probationes/fixa/sondae_auditus/runae_simplex.c).
suggest: keep
