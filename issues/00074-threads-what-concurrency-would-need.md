<!-- issue 00074 | source: tabularium 01KYB7TY5PEAQG2PS77S7ZYY7M | written 2026-12-15 -->
# Threads in the house: what must be added for concurrency to become possible (arenas almost suffice already)

slug: threads-what-concurrency-would-need
tabularium id: 01KYB7TY5PEAQG2PS77S7ZYY7M
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-24   last event: 2026-09-18
tags: visio, fundamentum, perf
within: Rhubarb libraries (regio)
blocked by / blocks / follows / relates to:
  - gave birth to: Lint for a census of statics: a gate that keeps the house AGNOSTIC (task VIII of parked ticket 01KYB7TY5P, never built) [wanted, apertum = open] (01M2S9JQ29R19Y7KW6BTX4WHX6)
other fields: {"signatura": "Opus 5"}

## Description

From a question of Fran's (2026-07-24, after villa V3): "we have not introduced threading yet because we have not been considering if any of the libraries are thread safe. it does seem like threading is something we will want at some point though?"

I. VILLA DOES NOT NEED THREADS. The questions must be separated: villa has already spawned a child process; it needs a NON-BLOCKING read of it (select() is already inside, only waitpid blocks). Introducing threads to heal villa would be a false remedy for a false disease.

II. THE DEEP CONSTRAINT: C89 HAS NO MEMORY MODEL. No atomics, no 'volatile' semantics across threads, no 'happens-before'. C11 added them. THEREFORE: lock-free code CANNOT BE EXPRESSED portably here - it would need either compiler intrinsics (__sync_*/__atomic_*) or a platform API. A GOOD CONSEQUENCE: our concurrency must be COARSE (lock + queue), not fine. That is a blessing, not a loss.
Also: threads are POSIX, not ISO C - so filum_posix.c would be a platform layer, EXACTLY like processus_posix.c and fenestra_macos.m. The C89 core stays untouched. The form is already at home.

III. ARENAS ARE A GIFT, NOT AN OBSTACLE. piscina [the arena allocator] is not thread-safe (its position changes) - but the remedy is NOT to lock it: it is AN ARENA PER THREAD. A library that takes a Piscina* and touches nothing else is agnostic on its own. So the real question is not "shall we add locks?" but "where do globals hide?".

IV. CENSUS DONE (2026-07-24): 38 file-scope mutable statics in 13 files out of ~131 libraries. The house is almost entirely agnostic already. Only four forms:
 (a) LAZILY INITIALISED TABLES - flatura (crc32, huffman), arbor2_glr_tabula (REACHABILITY_COMPUTED). Written once, read often: benign AFTER init, racing DURING. Remedy: eager init at startup.
 (b) ERROR POCKETS - filum.c (_filum_error_buffer + _filum_error_est), sectio.c the same. The errno form. TRULY hostile: two threads doing I/O erase each other's messages. Remedy: RETURN the error, don't store it.
 (c) GLOBAL SINGLETONS - lapifex_c89_grammatica (s_grammatica, s_tabula, s_intern), credo.
 (d) COUNTERS/RINGS - arbor2_glr g_gss_nodes, exemplar _caudae_buffer, thema palette_currens.

V. WHAT TRULY FORCES THREADS (not 'a fast UI'):
 - CPU-bound parallelism (compilation, drawing, images, a game engine) - the TASKS form
 - BLOCKING system calls that cannot be polled. getaddrinfo IS that one - and we have already hit it (villa spec: 'no DNS timeout, unbounded getaddrinfo'). Pipes, sockets, files can all be polled; DNS cannot.
 It does NOT force: 'a responsive UI' in general - that is mostly solved by incremental work per tick.

VI. API DESIGN (Eskil's point: get the interface right first):
 - Make libraries NOT 'thread-safe' but AGNOSTIC: no globals, all state through parameters. A lock inside a library = a decision taken away from the caller.
 - ONE CONCURRENCY SURFACE: a work queue (textrina?) with N workers, each owning ITS OWN arena. Owned work is sent, an owned result is returned. No shared mutable memory.
 - Name: 'filum' already means file I/O. Candidates: stamen (warp thread), netum, licium. TEXTRINA (weaving workshop) for the queue + STAMINA for the threads = a whole metaphor.
 - Ownership documented per TYPE, not per function - the annotation layer (STML in comments, TOLERA already shipped) is the natural seat.

VII. THE HARD CASE: INTERNING. String interning is by nature a shared MUTABLE table, and ITS WHOLE value is identity comparable by pointer. Per-thread interners BREAK comparison across threads. One locked table serialises everything. Likely solution: IMMUTABLE-AFTER-BUILD (build the table on one thread, then READ-ONLY sharing is free). The deeper principle: the cheapest concurrency is where nothing changes.

VIII. WHAT TO DO NOW (cheap, today): do NOT build threads. Add the census of statics as a LINT (censor/examen are already the substrate), so the house STAYS agnostic as it grows. Cost today ~zero; cost if deferred: when threads come in three years, the census will be archaeology across 131 libraries rather than a gate already green. House doctrine: a gate at the start.

## Notes

- 2026-09-18: REVISITED 2026-09-17, when Fran asked about migrating step II into C. THIS PLAN STANDS WHOLE - nothing in it was found to need changing, and it was better than what I would have devised on the spot.

  WHAT THE REVISIT CONFIRMED:
  - 'the house has no threads' is still true and DELIBERATE: processus.h:122 carries it as doctrine; the only pthread in the tree is vendor/sqlite3.c.
  - processus_posix.c = pipes x 3 + fork + execvp + a select() loop, so our concurrency is by processes, as paragraph II predicted ('filum_posix.c would be a platform layer, EXACTLY like processus_posix.c').
  - The case we wanted today (step II over 239 files) is the very case 'whole files, embarrassingly parallel' (performance spec paragraph 20), which processes ALREADY handle.

  WHAT THE REVISIT ADDED: processus.h carries a full ASYNCHRONOUS path that I had overlooked - processus_incipere [start] (returns at once) + processus_pulsare [poll] (select with zero timeout, NEVER blocks) + processus_metere/_abrumpere/_effusio_hactenus [reap / abort / output so far]. So a worker pool is a loop over a series of handles. CAUTION: processus_incipere spawns an EXTERNAL binary through execvp, it does not fork itself - so IN-PROCESS work is not parallelised through it unless the tool re-executes itself over a part of the list.

  DECISION THAT FOLLOWED: 01M2S9GR5WA4F0SV849HXBK68Y - the migration is deferred; if it happens, PROCESSES, not threads. Which agrees with this parked ticket, does not contradict it.

  TASK VIII OF THIS PARKED TICKET WAS NEVER DONE (the lint for a census of statics) and the census itself is stale. It now has its own ticket: 01M2S9JQ29R19Y7KW6BTX4WHX6.

## Original (Latin)

titulus: Fila in domo: quid addendum sit ut concurrentia possibilis fiat (arenae iam paene sufficiunt)

corpus:

Ex quaestione Franis (2026-07-24, post villam V3): "we have not introduced threading yet because we have not been considering if any of the libraries are thread safe. it does seem like threading is something we will want at some point though?"

I. VILLA FILA NON POSTULAT. Quaestiones separandae sunt: villa processum filium iam generavit; ei opus est lectione NON-OBSTANTE eius (select() iam intus est, solum waitpid obstat). Fila introducere ut villam sanemus esset remedium falsum morbo falso.

II. CONSTRICTIO PROFUNDA: C89 MODELUM MEMORIAE NON HABET. Nulla atomica, nulla semantica 'volatilis' trans fila, nullum 'ante-accidit'. C11 ea addidit. ERGO: codex sine seris (lock-free) portabiliter EXPRIMI NON POTEST hic - opus esset aut aedificatoris intrinsecis (__sync_*/__atomic_*) aut API platformae. CONSEQUENTIA BONA: concurrentia nostra CRASSA esse debet (sera + statio), non subtilis. Id est benedictio, non damnum.
Item: fila sunt POSIX, non ISO C - ergo filum_posix.c stratum platformae est, EXACTE ut processus_posix.c et fenestra_macos.m. Nucleus C89 intactus manet. Forma iam domi est.

III. ARENAE DONUM SUNT, NON IMPEDIMENTUM. piscina non est tuta inter fila (positus mutatur) - sed remedium NON est eam serare: est ARENA PER FILUM. Bibliotheca quae Piscina* accipit et nihil aliud tangit SPONTE agnostica est. Ergo quaestio vera non est "seras addamus?" sed "ubi latent globalia?".

IV. CENSUS FACTUS (2026-07-24): XXXVIII statica mutabilia scopi-plagulae in XIII plagulis ex ~CXXXI bibliothecis. Domus fere tota iam agnostica est. Quattuor formae solae:
 (a) TABULAE PIGRE INITIATAE - flatura (crc32, huffman), arbor2_glr_tabula (REACHABILITY_COMPUTED). Semel scriptae, saepe lectae: benignae POST initium, certantes DURANTE. Remedium: initium avidum in ortu.
 (b) SACCULI ERRORUM - filum.c (_filum_error_buffer + _filum_error_est), sectio.c idem. Forma errno. VERE hostilis: duo fila I/O facientia nuntios alterius delent. Remedium: errorem REDDERE, non condere.
 (c) SINGULARIA GLOBALIA - lapifex_c89_grammatica (s_grammatica, s_tabula, s_intern), credo.
 (d) NUMERATORES/ANULI - arbor2_glr g_gss_nodes, exemplar _caudae_buffer, thema palette_currens.

V. QUID VERE FILA COGIT (non 'facies velox'):
 - parallelismus CPU-vinctus (compilatio, pictura, imagines, machina ludi) - forma OPERUM
 - vocationes systematis OBSTANTES quae anquiri non possunt. getaddrinfo EST illa - et iam eam offendimus (spec villae: 'no DNS timeout, unbounded getaddrinfo'). Fossae, socketi, plagulae omnes anquiri possunt; DNS non.
 NON cogit: 'facies responsiva' in genere - id plerumque opus incrementale in tictu solvit.

VI. CONSILIUM API (punctum Eskil: interfaciem primo recte):
 - Bibliothecas NON 'tutas inter fila' facere sed AGNOSTICAS: nulla globalia, omnis status per parametros. Sera intra bibliothecam = decretum vocatori ereptum.
 - SUPERFICIES CONCURRENTIAE UNA: statio operum (textrina?) cum N operariis, quisque arenam SUAM possidens. Opus possessum mittitur, fructus possessus redditur. Nulla memoria communis mutabilis.
 - Nomen: 'filum' iam I/O plagularum occupat. Candidati: stamen (filum telae), netum, licium. TEXTRINA (officina textoria) pro statione + STAMINA pro filis = metaphora integra.
 - Possessio per TYPUM documenta, non per functionem - stratum annotationum (STML in commentariis, TOLERA iam navatum) sedes naturalis est.

VII. CASUS DURUS: INTERNAMENTUM. Internatio chordarum est tabula communis MUTABILIS per naturam, et TOTUM eius pretium est identitas per monstratorem comparabilis. Interpretes per filum comparationem trans fila FRANGUNT. Tabula una serata omnia serializat. Solutio verisimilis: IMMUTABILE-POST-AEDIFICATIONEM (tabulam uno filo aedificare, deinde communicatio SOLIUS-LECTIONIS gratuita est). Principium profundius: concurrentia vilissima est ea ubi nihil mutatur.

VIII. QUOD NUNC FACIENDUM (vile, hodie): fila NON aedificare. Censum staticorum ut LINTEM addere (censor/examen substratum iam sunt), ut domus agnostica MANEAT dum crescit. Pretium hodie ~zephyrum; pretium si differtur: cum fila post triennium venerint, census erit archaeologia per CXXXI bibliothecas potius quam porta iam viridis. Doctrina domus: porta in ortu.

## Audit (2026-12-15)

verdict: still valid
evidence: the house still has no threads: include/processus.h:214
  "domus filis CARET (nullum pthread in lib/" (the note's :122 has
  moved). One detail is no longer exact: lib/memoria_exsecutabilis_
  macos.c:24 now includes <pthread.h> for pthread_jit_write_protect_np
  and pthread_atfork (JIT memory, not threading), so vendor/sqlite3.c
  is no longer the only pthread in the tree. Decision 01M2S9GR5W
  (2026-09-18: processes, not threads) agrees with the ticket. The
  statics-census lint (part VIII) has its own open ticket 01M2S9JQ29;
  no such lint found in tools/ or silva/instrumenta/.
suggest: keep
