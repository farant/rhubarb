<!-- issue 00278 | source: tabularium 01M4CKDZ9HMQSSQG8GCX5ESQM6 | written 2026-12-15 -->
# optchat + vates: an endless conversation (Taelin's OptChat) in C89 on metered API credits

slug: optchat-vates-endless-conversation-c89
tabularium id: 01M4CKDZ9HMQSSQG8GCX5ESQM6
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: vates, optchat, llm, api, visio
within: (none)
blocked by / blocks / follows / relates to:
- follows this (sequitur, side b): Arca: a household secrets daemon (encrypted at rest, a lock like ssh-agent) (parcatum, parked)
- within this (intra, side b): herbarium/vates: a common error schema (erratum) - judge non-200 responses against the envelope shape, do not press them all (parcatum, parked)

## Description
Born 2026-10-07 (Fran). Source:
gist.github.com/VictorTaelin/91837951a5ce5b38f341ec1ba1df6449 (OptChat:
one perpetual conversation; memory = a binary tree of summaries of
~512 bytes built by a compactor; a view of ~128 KB covering the whole
history, incremental folding (append + the most-owed pair is merged,
never split) so the prefix stays cached; a fresh call per turn; zoom
into the message itself). Reason: metered Max API credits ($100/$200,
expiring per cycle) cover the API key, not interactive Claude Code - a
fresh-call-per-turn harness is exactly what they pay for. FRAN'S
DECISIONS (AskUserQuestion): v1 = memory only (zoom + date tools); path
A = a VATES library [vates = seer; a provider-neutral LLM library:
neutral blocks with OPAQUE for thinking signatures, blocking
vates_mittere [send], a usage + cost ledger per purpose, a fake
provider for tests, the key GIVEN BY THE CALLER] in ../rhubarb-quarta;
the memory core starts in ../optchat and is promoted into rhubarb when
it has settled; the rhubarb app consumes it through silex; data in a
separate repository ../optchat-acta, jsonl form MATCHING THE
SPECIFICATION (English fields) + additive provenance (model, effort,
prompt hash); no streaming in v1; master Opus 5.5, compactor Sonnet 5.5,
all changeable by configuration; v1 key in ~/.rhubarb/anthropic.clavis
0600, later arca (…MMF58F). ORDER: Q0 the quarta tree (DONE 636b1e05),
Q1 TLS smoke test (GET /v1/models, free), Q2 vates.h for Fran to
review, Q3 anthropic provider, Q4 live smoke + cache, merge; then O0-O5
in ../optchat. Specifications: project-specs/vates-spec.md (quarta) +
../optchat/SPEC.md.

## Notes
- 2026-10-08: HERBARIUM [herbarium = specimen collection] (Fran
  2026-10-07, now its OWN library - chosen by AskUserQuestion): capture
  of unexpected responses by KIND (key = status + JSON skeleton or a
  consumer function; vates: status + error.type + masked message) +
  NOVELTY pressed by vates (unknown block / stop_reason / field, even
  HTTP 200) + replay for tests; deliberate promotion into
  probationes/fixa/vates/herbarium/; the specimen test demands a NAMED
  outcome. Structural consequence: the transport seam goes in http
  (HttpVectura + read access HttpPetitio), not in vates - herbarium
  does not depend on vates. Specifications: 4076ee93 (vates, optchat,
  gist example), e18da910 (herbarium + vates amended), branch
  rhubarb-quarta. Finding: http_exsequi ignores the caller's timeout
  under https (lib/http.c:801, default 30 s) - fix in Q3.
- 2026-10-08: vates-plan-1 T1 DONE (67068cb8, rhubarb-quarta):
  tools/rete_fumus against the real network. TLS 1.2 handled; bad
  certificates 4/4 refused; BUT TLS 1.0/1.1 ACCEPTED and 3DES offered
  (howsmyssl 'Bad') -> T1b (tls_macos.m: min TLS 1.2 + list of modern
  ciphers) by Fran's decision, before T2; 3 s timeout ignored under
  https (gap already noted in http.worklog, now seen) -> T2; Anthropic
  GET /v1/models 200, 14 models, key from ~/.rhubarb/anthropic.clavis
  nowhere in the output (Fran's grep: 0). INCIDENT: the first commit
  attempt imported silva.py from the MAIN TREE (cwd changed by a
  parallel call) - the oratio gate ran in the live main tree while
  another session was working there; nothing was committed to main.
  New rule in the worktree-quarta memory (absolute path + assertion).
- 2026-10-08: vates-plan-1 DONE (rhubarb-quarta, not merged): T1
  67068cb8 rete_fumus; T1b fd096878 TLS hardening (TLS 1.2 minimum +
  ECDHE/AEAD cipher list; 1.0/1.1 refused, 3DES removed, howsmyssl
  Improvable - TLS 1.3 missing); T2 62e525ae http (caller timeout under
  https, HttpVectura, http_petitio_visus; gates radix/generata/
  silex-semen/briar/villa healthy); T3 7b5ca52b headers herbarium.h +
  vates.h APPROVED by Fran with an amendment: principle - the
  configuration speaks the provider's language, the code none
  (vates_aperire by name, escape hatches signed by provider, OPAQUE
  values carry their provider of origin). Next: vates-plan-2
  (implementation) to be written. Minor items deferred: _durare
  allocates in the caller's pool per connection; rete_fumus holds the
  key in the pool until exit (vates should zero it).
- 2026-10-08: MERGE INTO MAIN 2026-10-08 (Fran allowed it): main
  (3c261bde, fabrica-6) merged into rhubarb-quarta without conflicts
  (673d8111; source index FRESH against regeneration); frigida_probare
  [cold test] -ref HEAD: 14/15 green, root red ONLY in
  probatio_natura_canones/glossae/quaesitor - THE SAME in frigida -ref
  main (3c261bde): pre-existing (agenda A5), not ours. main
  fast-forwarded -> 673d8111. Now in main: http (https timeout,
  HttpVectura, visus), hardened tls, filum_appendere_firmiter,
  herbarium, vates (+ live smoke), norma + fictio + norma_gignere,
  rete_fumus, vates_fumus, specifications and plans. CAUTION for the
  main session: lib/filum.c, http.c, tls_macos.m are linked by house
  tools - bin/fabrica, aedilis, compilator in main (and ~/.bin briar/
  silex/stml) will go stale; the next commit will show 'judge not
  fresh' -> fabrica_struere, aedilis_struere, compilator_struere (and
  heal the installed ones in main, not in the tree). Next:
  optchat-plan-1.

## Original (Latin)
titulus: optchat + vates: colloquium sine fine (OptChat Taelinis) in C89 super creditis API mensuris

corpus: Natum 2026-10-07 (Franus). Fons: gist.github.com/VictorTaelin/91837951a5ce5b38f341ec1ba1df6449 (OptChat: colloquium unum perpetuum; memoria = arbor binaria summariorum ~512 octetorum a compactore aedificata; visus ~128 KB totam historiam tegens, plicatura incrementalis (append + par maxime debitum mergitur, numquam finditur) ut praefixum cache maneat; vocatio recens per vicem; zoom ad nuntium ipsum). Causa: credita API mensura Max ($100/$200, per cyclum pereuntia) clavem API tegunt, non Claude Code interactivum - harness vocationis recentis per vicem exacte est quod solvunt. DECRETA FRANI (AskUserQuestion): v1 = memoria sola (instrumenta zoom+date); via A = bibliotheca VATES (provisor LLM neutralis: blocci neutri cum OPACO pro signaturis cogitationis, vates_mittere obstruens, rationarium usus+pretii per propositum, provisor fictus pro probationibus, clavis A VOCANTE data) in ../rhubarb-quarta; nucleus memoriae in ../optchat incipit, in rhubarb promovetur cum consederit; app rhubarb per silex consumit; data in repositorio separato ../optchat-acta, forma jsonl SPECIFICATIONI CONGRUENS (campi Anglici) + provenientia additiva (model, effort, prompt hash); sine fluxu in v1; magister Opus 5.5, compactor Sonnet 5.5, omnia per configurationem mutabilia; clavis v1 ~/.rhubarb/anthropic.clavis 0600, deinde arca (…MMF58F). ORDO: Q0 arbor quarta (FACTUM 636b1e05), Q1 fumus TLS (GET /v1/models gratis), Q2 vates.h Frano recensendum, Q3 provisor anthropic, Q4 fumus vivus + cache, fusio; deinde O0-O5 in ../optchat. Specificationes: project-specs/vates-spec.md (quarta) + ../optchat/SPEC.md.

## Audit (2026-12-15)
verdict: still valid
evidence: Parked as intended. The vates/herbarium work the notes
  describe is in the tree: lib/vates.c, lib/herbarium.c,
  include/vates.h, project-specs/vates-plan-2.md, project-
  specs/optchat-spec.md. No optchat app under apps/; ../optchat and
  ../optchat-acta are not in this checkout, so their state cannot be
  seen.
suggest: keep
