# communio_applicatio (the app-side half of communio, out of pictor) - Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.
> **House rule (Fran):** executed INLINE, one task per turn, Fran approves each before the next.

**Goal:** move the generic client-side sync logic now living in `lib/pictor_communio.c` (token file and revocation, device list and credits, sign-in, push registration, events, notification taps, the background-wake window) into a reusable communio library, so the next synced app (shopping list, widgets) gets it by supplying a few hooks instead of copying ~1 000 lines of timing code.

**Architecture:** a new library `communio_applicatio` owns one `CommunioCliens` plus everything around it, configured by a `CommunioApplicatioFormae` (topic, event key, notification texts, quiet window) and four app hooks (changed, items touched by own acts, foreign replicas shown, open items on tap). It is built and tested on its own first (T1-T3, with a fake app and no pictor), then `pictor_communio` is rewritten on top of it in one step (T4) with its public header unchanged, so the two existing pictor suites are the regression oracle.

**Tech Stack:** C89 in Latin (latina.h), `communio_cliens` (incl. `CommunioInscriptio`), `veredarius`, `reactor` timers, `volumen` praesentia, `json`, `pulsus_forma`, `testa_cursus.h` (`TestaAmbitus`), credo v2 suites, `silva.commissio`.

**Spec:** none separate - design agreed with Fran in conversation 2026-11-07 ("the seams seem clear ... we can write it up as a plan"); the design is recorded below under "Calls". Behavior authority = the current code and its suites: `lib/pictor_communio.c`, `lib/pictor_communio.worklog.md`, `probationes/probatio_pictor_communio.c`, `probationes/probatio_pictor_inscriptio.c`, and the specs they cite (communio-spec IX, pulsus-spec III.4, tergum-spec III.4).

## Calls made in this plan

- **C1 Files.** Create `include/communio_applicatio.h`, `lib/communio_applicatio.c`, `probationes/probatio_communio_applicatio.c`, `probationes/communio_orbis.h` (shared test fixture), `lib/communio_applicatio.worklog.md`. Type `CommunioApplicatio` (opaque), prefix `communio_applicatio_*`, open/close `communio_applicationem_aperire` / `communio_applicationem_claudere`. Name is a working name - Fran may rename before T1.
- **C2 Library first, pictor last.** T1-T3 build the library beside the untouched `pictor_communio.c` (temporary duplication); T4 switches pictor over in one commit. No hybrid state where half of pictor's client lives in each file. `include/pictor_communio.h` keeps every public function and signature; `apps/pictor/pictor.c` does not change.
- **C3 Unknown device seam = `replicae` hook.** The client's `CommunioAdvenerunt` gives only a count, so after each arrival the library asks the app for the foreign replicas whose data it shows (`replicae` hook) and refetches the device list if any is missing from the cached one (same single-flight + `index_iterum` rule as today). `communio_cliens` is not changed. Hook NIHIL = refetch only on start / wake.
- **C4 Formae are copied** at `aperire` into the struct (thema, clavis <= CXXVIII octets; unus, plures <= CCLVI - the pulsus C10 limits); longer -> `aperire` returns NIHIL. `mora_s` 0..MMMDC.
- **C5 Item ids.** The `res_actorum` hook returns the app's own ids (pictor: spatia); the library builds `"<own replica>:<id>"` (C per request at most, `PULSUS_RES_PER_PETITIONEM`) exactly as `_eventum_nuntiare` does now. `pulsum_statim(ca, id)` takes an app id too (NIHIL = no ids). Tap ids reach the app unchanged as `"<replica>:<id>"` (what `pictor_communia_gregem_ponere` already takes).
- **C6 Tap modes.** The library owns waiting; the app owns opening, through one hook called with a mode:
  `COMMUNIO_TACTUS_PRIMUS` (open only if every id is known, else FALSUM and nothing changed), `COMMUNIO_TACTUS_EXSPECTANS` (res NIHIL: show the summary with a loading line), `COMMUNIO_TACTUS_ITERUM` (after an arrival: as PRIMUS, and only if the summary is still showing), `COMMUNIO_TACTUS_ULTIMUS` (the wait is over: clear the loading line, open what is known, else the summary), `COMMUNIO_TACTUS_FINIS` (res NIHIL: the wait ended without ULTIMUS - success, new tap, close - clear the loading line). `plures` or no ids -> one call `(NIHIL, PRIMUS)` = open the summary. These map one-to-one onto today's `_gregem_temptare(..)` calls and `communia.onerans` writes.
- **C7 What stays in pictor (T4):** the `PULSUS_*` constants (as formae), `pictor_spatia_actorum` (res hook), distinct replicas of `pictor_documenta_aliena_enumerare` (replicae hook), `_gregem_temptare` + `communia.onerans` (tactus hook), the montatio refresh of `_nuntiare` (mutata hook), `pictor_communionem_ligare` and its `_*_ligatum` adapters, and thin wrappers for the rest of the header. Expected size: ~400 lines.
- **C8 Constants move unchanged:** index GET timeout XXX s; own device missing from index -> retry after M ms, V times; tap wait XV s; wake window deadline XX s, IV windows at most, inspection every C ms; restored mora = set mora, else `COMMUNIO_MORA_ORDINARIA` (never bare 0 - see pictor_communio worklog 2026-11-05).
- **C9 testa dependency.** The library includes `testa_cursus.h` for `TestaAmbitus` and its hook types, as pictor does today; a client without push passes nothing to `pulsum_parare`.
- **C10 Fixture.** The in-process server world (`Orbis`, `VeredariusNotans`, `hospitium_aperire`, `apparatum_dare`, `orbem_parare`, `orbem_purgare`, `agere`) moves verbatim into `probationes/communio_orbis.h` as `interior` functions (the `pictor_commune.h` pattern), with one added parameter: `orbem_parare(Orbis* o, constans character* praefixum)` for temp volume / token file names. `probatio_pictor_communio.c` includes it (fixture removal is its only change).
- **C11 Fake app in the library suite.** Data = `volumen_actum_appendere(v, "x/actum", "{\"id\":\"<id>\"}")` (genus already synced in `probatio_communio.c`); `res_actorum` returns each act's `id`; `replicae` returns distinct foreign replicas of `volumen_acta_legere`; `tactus` records (res, mode) and answers PRIMUS/ITERUM with "are all ids among the foreign acts' `<replica>:<id>`".

## Global Constraints

- C89, house flags; Latin identifiers; `i32`/`i64` UNSIGNED, `s64` signed; Roman numerals; `nomen`/`casus`/`magnitudo`/`interior`/`per` never identifiers; chorda not NUL-terminated; new C files via `./silva/scribe.sh`; examen 97 (raw IO only via `filum_*`/`lectiones_*`); Latin lint blocks new words (rename or glossary entry).
- Secrets: the session token lives in memory and in its 0600 file only - never logged, never in an error, wiped on close/revoke (as now); device push tokens never printed (causa only).
- No behavior change for pictor: the two pictor suites pass in T4 without edits beyond the C10 fixture move. Any deviation is a ledger Ruling.
- No static/global state in the library (two instances in one process must work - the suites already run two).
- Fran approves each task.

## Review Focus

1. The device is revoked (401) while a tap is waiting or a wake window is open: the window finishes DEFECTUS, the loading line is cleared (FINIS), no hook fires after -> T3 "revocatus in fenestra".
2. A hook closes the library from inside itself (mutata or tactus calls `communio_applicationem_claudere`, e.g. the app tearing down on sign-out): no timer or hook fires afterwards, nothing touches freed scratch -> T2 "claudere in unco".
3. An app with no push hooks (a sync-only client: res_actorum, replicae, tactus all NIHIL, `pulsum_parare` never called): sync, credits and sign-in work; acts accepted queue no event; nothing dereferences a NIHIL hook -> T2 "sine uncis".
4. Formae passed from a temporary buffer the app overwrites right after `aperire`: events still carry the original topic and texts -> T2 "formae copiatae".
5. A device the app has never seen sends data while a device-list request is already in flight: exactly one more request after it, then credits resolve -> T1 "apparatus novus in itinere".

---

### Task 1: core - client lifecycle, revocation, device list, sign-in

**Files:**
- Create: `include/communio_applicatio.h`, `lib/communio_applicatio.c`, `probationes/probatio_communio_applicatio.c`, `probationes/communio_orbis.h`, `lib/communio_applicatio.worklog.md`
- Modify: `probationes/probatio_pictor_communio.c` (fixture moved to `communio_orbis.h`, nothing else)

**Interfaces:**
- Consumes: `communio_cliens.h` (client, `CommunioInscriptio`, `communio_tesseram_legere`), `veredarius.h`, `reactor.h`, `volumen.h`, `json.h`.
- Produces (all in `include/communio_applicatio.h`; header carries `/* <aedilis corpus="lib/communio_applicatio.c"/> */`):
  - `nomen vacuum (*CommunioApplicatioMutata)(vacuum* ctx);` - signed in/out, device list, arrivals, sign-in step.
  - `nomen Xar* (*CommunioApplicatioRes)(vacuum* ctx, constans VolumenActum* acta, i32 numerus, Piscina* p);` (Xar of chorda; used from T2)
  - `nomen Xar* (*CommunioApplicatioReplicae)(vacuum* ctx, Piscina* p);` (Xar of chorda)
  - `nomen enumeratio { COMMUNIO_TACTUS_PRIMUS = 0, COMMUNIO_TACTUS_EXSPECTANS, COMMUNIO_TACTUS_ITERUM, COMMUNIO_TACTUS_ULTIMUS, COMMUNIO_TACTUS_FINIS } CommunioTactusModus;` and `nomen b32 (*CommunioApplicatioTactus)(vacuum* ctx, constans Xar* res, CommunioTactusModus modus);` (declared now, used from T2)
  - `nomen structura { constans character* thema; constans character* clavis; constans character* unus; constans character* plures; i32 mora_s; CommunioApplicatioMutata mutata; CommunioApplicatioRes res_actorum; CommunioApplicatioReplicae replicae; CommunioApplicatioTactus tactus; vacuum* ctx; } CommunioApplicatioFormae;`
  - `CommunioApplicatio* communio_applicationem_aperire(Piscina* piscina, Reactor* reactor, Veredarius* veredarius, Volumen* volumen, constans character* via_tesserae, constans character* basis, constans CommunioApplicatioFormae* formae);` - NIHIL if any pointer NIHIL or a C4 limit is exceeded; requests nothing until `incipere`.
  - `b32 communio_applicatio_inscripta(constans CommunioApplicatio* ca);`
  - `vacuum communio_applicatio_incipere(CommunioApplicatio* ca);`
  - `vacuum communio_applicatio_excitare(CommunioApplicatio* ca);`
  - `chorda communio_applicatio_auctor(constans CommunioApplicatio* ca, chorda replica, Piscina* p);` ("Persona · Titulus"; "" unknown) and `chorda communio_applicatio_persona(constans CommunioApplicatio* ca, Piscina* p);`
  - `vacuum communio_applicatio_moram_ponere(CommunioApplicatio* ca, i32 secundae);`
  - `CommunioStatus communio_applicatio_status(constans CommunioApplicatio* ca);`
  - `vacuum communio_applicationem_claudere(CommunioApplicatio* ca);` - pending sign-in is LEFT (resumable), as pictor.
  - Sign-in: `b32 communio_applicatio_inscriptionem_incipere(CommunioApplicatio* ca, chorda epistula, constans character* titulus);`, `b32 communio_applicatio_codicem_dare(CommunioApplicatio* ca, chorda codex);`, `s32 communio_applicatio_inscriptionis_gradus(constans CommunioApplicatio* ca);` (-1 none), `chorda communio_applicatio_epistula_missa(constans CommunioApplicatio* ca, Piscina* p);`, `vacuum communio_applicatio_inscriptionem_abicere(CommunioApplicatio* ca);`, `b32 communio_applicatio_inscriptionem_resumere(CommunioApplicatio* ca);`, `vacuum communio_applicatio_inscriptionis_ponere(CommunioApplicatio* ca, i32 mora_ms, i32 vita_ms);`
  - Fixture (`probationes/communio_orbis.h`): C10 functions, `orbem_parare(Orbis* o, constans character* praefixum)`.

- [ ] **Step 1: move the fixture** - cut C10's functions into `probationes/communio_orbis.h`; `probatio_pictor_communio.c` includes it and calls `orbem_parare(&o, "probatio_pictor_communio")`. Run `./compile_tests.sh pictor_communio` -> Expected: all sections pass (fixture move only).
- [ ] **Step 2: failing tests** in `probationes/probatio_communio_applicatio.c` (C11 fake app, `_mutata` counter as in the pictor suite), sections mirroring the pictor ones:
  - "advenit, auctor, index servatus": B appends `x/actum` -> A's mutata > 0; `auctor(A, replica_b)` == `"Amanda \xC2\xB7 iPhone"`; `persona(A)` == `"Franciscus"`; unknown replica -> length 0; after `claudere`, server gone, reopen -> auctor still `"Amanda \xC2\xB7 iPhone"`.
  - "sine tessera, sine veredario": missing token file -> `inscripta` FALSUM and no request after `incipere`/`excitare`/300 ms; veredarius NIHIL -> `aperire` NIHIL; `thema` of CXXIX octets -> NIHIL.
  - "resumptio", "somnus", "revocatus": the same steps and assertions as the pictor sections of those names, through the library (revoked: one 401, client stops, token file deleted, `inscripta` FALSUM, `incipere` after a fresh token file -> new client).
  - "inscriptio": `inscriptionem_incipere(ca, "fran@example.org", "Mac")` -> gradus `INSCRIPTIO_PETIT`/`EXSPECTAT`, `epistula_missa` == `"fran@example.org"`; after `abicere` -> gradus -1, `epistula_missa` "".
  - "apparatus novus in itinere" (Review Focus 5): a third device C (added to the fixture world in the test) appends while A's device-list GET is held (VeredariusNotans counting) -> after the reply exactly one more `/communio/apparatus` GET, then `auctor(A, replica_c)` non-empty.
- [ ] **Step 3:** `./compile_tests.sh communio_applicatio` -> Expected: FAIL (header missing).
- [ ] **Step 4:** implement by porting the core of `lib/pictor_communio.c` (struct fields lines 36-75 minus montatio/push/tap/wake, `_recusatam_tractare`, the index functions, `inscripta`, `incipere`, `excitare`, `auctor`, `persona`, `moram_ponere`, `claudere`, the sign-in block) with `_nuntiare` = `formae.mutata` only, and the C3 `replicae` check replacing `pictor_documenta_aliena_enumerare` in `_advenerunt`.
- [ ] **Step 5:** `./compile_tests.sh communio_applicatio` and `./compile_tests.sh pictor_communio` -> Expected: both pass; `./tools/compile_tests_fontes_generare.sh` then `git status` shows the regenerated index.
- [ ] **Step 6:** worklog entry (what moved, C3); commit via `silva.commissio` (this plan goes in this commit).

### Task 2: push - registration, events, Notify now, taps

**Files:**
- Modify: `include/communio_applicatio.h`, `lib/communio_applicatio.c`, `probationes/probatio_communio_applicatio.c`, `lib/communio_applicatio.worklog.md`

**Interfaces:**
- Consumes: T1; `pulsus_forma.h` (`PulsusEventus`, `pulsus_tactum_legere`, `PULSUS_TESSERA_MAXIMA`, `PULSUS_RES_PER_PETITIONEM`), `communio_cliens_pulsum_inscribere`, `communio_cliens_pulsum_nuntiare`, `communio_cliens_missa_ponere`, `TestaAmbitus` (`pulsum_petere`, `pulsus_ctx`, `pulsus_ambitus`).
- Produces:
  - `vacuum communio_applicatio_pulsum_parare(CommunioApplicatio* ca, constans TestaAmbitus* a);` - permission asked now if signed in, else right after sign-in; once per process; token -> register with `formae.thema` and ambitus (default `"productio"`), again with every new client. `a` NIHIL or `a->pulsum_petere` NIHIL -> nothing.
  - `b32 communio_applicatio_pulsum_statim(CommunioApplicatio* ca, constans character* id);` - FALSUM if not signed in or no client.
  - `vacuum communio_applicatio_tactus_moram_ponere(CommunioApplicatio* ca, i32 ms);` (0 = XV s)

- [ ] **Step 1: failing tests:**
  - "pulsus eventus": port the pictor section of that name - registration carries token, `"sandbox"`, `formae.thema`; acts accepted for ids `a`, `b` -> one queued event, res `"<replica>:a"`, `"<replica>:b"`, key/texts/mora from formae; `statim(ca, "a")` -> one statim event with one id; `statim(ca, NIHIL)` -> statim event, no ids; not signed in -> `pulsum_petere` never called, `statim` FALSUM.
  - "tactus": port "grex: tactus" against the fake app's recorded calls - unknown id -> `(NIHIL, EXSPECTANS)` then, after B appends it, `(res, ITERUM)` returning VERUM then `(NIHIL, FINIS)`; known id -> one `(res, PRIMUS)` VERUM; `plures` -> `(NIHIL, PRIMUS)` only; never-arriving id with `tactus_moram_ponere(ca, CC)` -> `(res, ULTIMUS)` after ~200 ms, no FINIS after it; body with another key -> no call.
  - "formae copiatae" (Review Focus 4): formae strings in a char buffer overwritten with `'x'` after `aperire` -> the queued event's thema/unus are the originals.
  - "sine uncis" (Review Focus 3): formae with all hooks NIHIL except mutata -> sync and credits as in T1, acts accepted queue no event, a tap body passed to the captured handler is ignored, no crash.
  - "claudere in unco" (Review Focus 2): mutata hook calls `communio_applicationem_claudere` on the second call; a pending tap wait is armed -> after 500 ms of polling no further hook call (counter frozen), no crash.
- [ ] **Step 2:** `./compile_tests.sh communio_applicatio` -> Expected: FAIL on the new sections.
- [ ] **Step 3:** implement by porting `_eventum_nuntiare`, `_missa` (ids from `formae.res_actorum`), `_pulsum_inscribere`, `_pulsus_signum`, `_pulsum_petere`, `pulsum_parare` (without the wake registration - T3), `pulsum_statim`, and the tap block (`_tactum_finire`, `_tactum_iterare`, `_tactus_hora`, `_pulsus_tactus`) with every `_gregem_temptare` / `onerans` site replaced per C6. Every hook call is guarded by `clausa` before and after.
- [ ] **Step 4:** `./compile_tests.sh communio_applicatio` and `./compile_tests.sh pictor_communio` -> Expected: both pass.
- [ ] **Step 5:** worklog (C6 mapping table); commit.

### Task 3: background-wake window (tergum)

**Files:**
- Modify: `include/communio_applicatio.h`, `lib/communio_applicatio.c`, `probationes/probatio_communio_applicatio.c`, `lib/communio_applicatio.worklog.md`

**Interfaces:**
- Consumes: T1, T2; `TestaAmbitus.excitationem_ponere`, `TestaExcitatioFinire`, `TestaExcitatioExitus` (`NOVA`/`NIHIL`/`DEFECTUS`), `communio_cliens_status` (`recepta`, `tractiones_vacuae`, `recusata`).
- Produces:
  - `pulsum_parare` also registers the wake handler when `a->excitationem_ponere` is set.
  - `vacuum communio_applicatio_excitationis_terminum_ponere(CommunioApplicatio* ca, i32 ms);` (0 = XX s)

- [ ] **Step 1: failing tests** - "excitatio (tergum)": port the pictor section step for step (A on its own reactor + veredarius, the "sleeping" model from the pictor worklog 2026-11-05), with all nine of its steps: nova; emendatio; nihil novi; duae excitationes; rete semel fractum; terminus -> DEFECTUS and mora XXV; mora posita stays 0; bad body or another key -> NIHIL at once; no client -> DEFECTUS, no request. Plus "revocatus in fenestra" (Review Focus 1): window open and a tap waiting, server answers 401 -> window finishes DEFECTUS, tactus hook gets `(NIHIL, FINIS)`, then no hook call for 500 ms.
- [ ] **Step 2:** `./compile_tests.sh communio_applicatio` -> Expected: FAIL on the new sections.
- [ ] **Step 3:** implement by porting the tergum block (`_excitationem_finire`, `_inspectionem_armare`, `_excitationem_inspicere`, `_excitationis_terminus`, `_excitatio`) keyed on `formae.clavis`; revocation (`_recusatam_tractare`) and `claudere` end both the window (DEFECTUS) and a tap wait (FINIS).
- [ ] **Step 4:** `./compile_tests.sh communio_applicatio` and `./compile_tests.sh pictor_communio` -> Expected: both pass.
- [ ] **Step 5:** worklog; commit.

### Task 4: pictor on top of the library

**Files:**
- Modify: `lib/pictor_communio.c` (rewrite), `include/pictor_communio.h` (comments only: say it wraps `communio_applicatio`), `lib/pictor_communio.worklog.md`

**Interfaces:**
- Consumes: T1-T3.
- Produces: no new API. `PictorCommunio` holds a `CommunioApplicatio*` plus the montatio binding; every public function of `pictor_communio.h` is kept with its signature and delegates; C7 is what remains.

- [ ] **Step 1: the oracle is already red-capable** - no new test; the guard is `probatio_pictor_communio` (8 sections) and `probatio_pictor_inscriptio`, unedited since T1 step 1. Run both now -> Expected: pass (baseline before the rewrite).
- [ ] **Step 2:** rewrite `lib/pictor_communio.c` per C7: `aperire` builds formae from `PULSUS_THEMA`, `PULSUS_CLAVIS`, `PULSUS_UNUS`, `PULSUS_PLURES`, `PULSUS_MORA` and the four hooks; delete every moved function and struct field.
- [ ] **Step 3:** `./compile_tests.sh pictor_communio`, `./compile_tests.sh pictor_inscriptio`, `./compile_tests.sh communio_applicatio` -> Expected: all pass with no test edits. Then `./compile_tests.sh pictor` and `./compile_tests.sh communio` -> Expected: every matched suite passes.
- [ ] **Step 4:** builds - `./bin/aedilis apps/pictor/pictor.c && bash build/aedilis/pictor/struere.sh` (Mac) and `./tools/ios/app.sh apps/pictor/pictor.c -simulator` -> Expected: both exit 0. `wc -l lib/pictor_communio.c` -> roughly 400 (record the number in the worklog).
- [ ] **Step 5:** worklog entry in both worklogs; commit.

### Task 5: final review and close

- [ ] **Step 1:** `review-package` over the plan's range; fresh reviewer on the most capable model with this plan, its Review Focus and the ledger rulings.
- [ ] **Step 2:** Critical/Important -> one fix pass, each RED->GREEN with the suites green; minors -> a tabularium nota.
- [ ] **Step 3:** ledger: nota with rulings; memory pointer (communio project) updated. Merge to main only on Fran's word (fusio_probare, ff); no deploy is involved (client-only change) - the next TestFlight carries it, on Fran's go.
