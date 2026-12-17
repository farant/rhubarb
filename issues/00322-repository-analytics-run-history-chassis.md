<!-- issue 00322 | source: tabularium 01M4VKADKYC4EM32Q1SE6QB5SQ | written 2026-12-15 -->
# Repository analytics: every run of every script or task in one table (how often, how long, when last, which commit), a chassis on every script, lint at the end

slug: repository-analytics-run-history-chassis
tabularium id: 01M4VKADKYC4EM32Q1SE6QB5SQ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-13
tags: analytica, mensura, fabrica, conventiones, visio
other fields: natura = visio (nature: a vision)
within: "Conventions as declared data: credo, code generation, libraries
  vs applications, kind prefixes, implicit manifest, medicus [doctor]"
  (desideratum [wanted], apertum = open)

## Description
Fran 2026-10-13: a 'repository analytics' layer. Every script or
logical task (an entry point that does many things = a task with
steps) has a run history: count, duration, outcome, commit + time,
'when it last ran'. AT THE END: every script carries the chassis [a
standard wrapper], and a script without it = lint broken. Conventions
kept COMPREHENSIVELY allow what otherwise cannot be done (absence
becomes information: 'never ran', 'the hook silently stopped').

BUT adoption GRADUALLY: get the API right first (iterate), so that
everything does not have to change often. Plan (Claude's, approved in
conversation):
I. The API in a few truly varied tasks (an entry point with steps, a
   gate, a cold one, a hook); meanwhile a harness at the house's
   choke points (processus_exsequi, silva._curre, fabrica's actions)
   collects the data of ALL of them without adoption.
II. The chassis carries a VERSION in an annotation (e.g.
   `# <cursus titulus=... versio=I/>`, like `<porta>`): lint forces
   adopters to carry today's version - an API change names all the
   adopters (few); the title = a stable identity (against changed
   names).
III. With the API stable: a table of owing scripts without the chassis
   (a ratchet both ways, like tools/radices_manu.tsv), then the rule
   'every script has the chassis'.

Foundation: mensura [measurement] (lossless, nested through
MENSOR_SESSIO/PARENS, journal first - an instrument that slows things
down gets switched off); NOT a fifth register: build/portae/tempora.tsv,
fabrica's runs (build/fabrica.db), CREDO_VERDICTA and mensor_suitae
should flow into one (producers or views). One home for all the trees
(like ~/.rhubarb/annales) with a field 'arbor' [tree]. Fields: id,
parent, title, start, duration (monotonic), outcome, commit + dirty,
machine, caller (human/commit/hook/fabrica), rusage. Open questions:
first scope (everything through the choke points vs named tasks), main
consumer (human, table, agents).

## Notes
- 2026-10-13: Fran 2026-10-13: standard logs to be kept per run,
  exit codes, and ROTATION - logs readable for N days, afterwards
  compressed (gzip) or archived/deleted. Plan (Claude): today all logs
  are 'last run only' (build/test_logs/<sub>.log,
  build/fabrica/acta/<titulus>.log 7.7 MB, build/portae/*.acta -
  overwritten, earlier evidence lost). (1) every run has its logs by a
  relation in the run's row (measurement, outcome); bodies by HASH
  (like the store's blobs) - warm runs saying the same thing share one
  blob. (2) DOUBLE RETENTION: metadata always (lossless measurement);
  bodies by an age policy. (3) Policy as DATA: broken runs kept longer
  than healthy ones; the LAST log of each task always kept; logs named
  by the tabularium/worklog are FIXED (never expire). (4) cleaning = a
  task itself with the chassis, at a convenient time (once a day after
  the fold); `bin/mensor purgare [-siccum]` [clean, dry run] (modelled
  on `bin/fabrica purgare`); compression through flatura (the house's
  gzip, already exists). (5) disk use is a question too. CAUTION in
  v1: the chassis never writes the whole environment into the logs (a
  plain key in a transcript, 2026-09); redaction later. For
  conversation: ages, broken/healthy policy, fixed logs, the redaction
  rule.
- 2026-10-13: Fran 2026-10-13: the REDACTION layer is important but
  LATER - build the foundation first, then add cares on top of it. v1:
  only a SEAM (one function 'store the log body' between capture and
  the store; on day one just bytes; redaction later a filter inside it
  - neither the producers nor the schema change) + the rule 'never
  write the whole environment' (a convention, not a feature).
  Redaction is outside the scope of the v1 conversation.

## Original (Latin)
titulus: analytica repositorii: cursus omnis scripti/operis in una tabula (quoties, quam diu, ultimo quando, commissum) - chassis omnibus scriptis, lint ad finem

corpus: Franus 2026-10-13: strato 'analytica repositorii' - omne scriptum aut opus logicum (ianua multa faciens = opus cum gradibus) historiam cursuum habet: numerus, duratio, exitus, commissum + tempus, 'ultimo quando cucurrit'. AD FINEM: omne scriptum chassis fert, scriptum sine eo = lint fractum - conventiones COMPREHENSIVE servatae ea permittunt quae aliter nequeunt (absentia fit informatio: 'numquam cucurrit', 'uncus tacite cessavit'). SED adoptio GRADATIM: API prius recte (iterare), ne omnia saepe mutanda sint. Consilium (Claude, approbatum in colloquio): I. API in paucis operibus vere variis (ianua cum gradibus, porta, frigida, uncus); interim harness in angustiis domus (processus_exsequi, silva._curre, actiones fabricae) data OMNIUM colligit sine adoptione. II. chassis VERSIONEM fert in annotatione (e.g. '# <cursus titulus=... versio=I/>' ut <porta>): lint adoptores versionem hodiernam ferre cogit - mutatio API omnes adoptores nominat (paucos); titulus = identitas stabilis (contra nomina mutata). III. API stabili: tabula debitorum scriptorum sine chassis (ratchet utrimque ut tools/radices_manu.tsv), deinde 'omne scriptum chassis' regula. Fundamentum: mensura (sine iactura, nidificata per MENSOR_SESSIO/PARENS, ephemeris prius - instrumentum quod tardat exstinguitur); NON quintum registrum: build/portae/tempora.tsv, cursus fabricae (build/fabrica.db), CREDO_VERDICTA, mensor_suitae in unum confluant (producentes aut aspectus). Domus una pro arboribus (ut ~/.rhubarb/annales) cum campo 'arbor'. Campi: id, parens, titulus, initium, duratio (monotona), exitus, commissum + sordidum, machina, vocator (homo/commissio/uncus/fabrica), rusage. Quaestiones apertae: ambitus primus (omnia per angustias vs opera nominata), consumptor principalis (homo, tabula, agentes).

## Audit (2026-12-15)
verdict: partly done
evidence: stage I exists: the chassis annotation
  `# <cursus titulus="..." versio="I"/>` is in 13 shell scripts (e.g.
  silva/compile_probationes.sh:2, html/compile_probationes.sh:2) out of
  466 tracked .sh files; tools/mensor.c and tools/cursus.sh exist, and
  mensor has a retention rule and purging ('purgare (analytica T4 2c):
  regula retentionis ex STML', tools/mensor.c:3761, 3880), with the
  measurement store at ~/.rhubarb/mensurae.* (lib/fabrica.worklog.md).
  Not found: stage III's ratchet table of scripts owing the chassis,
  and a lint making the chassis compulsory. Read at dd41b2c2e, not run.
suggest: keep (rewrite to the remaining stages II-III and the
  redaction seam)
