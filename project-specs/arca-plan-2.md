# arca plan 2 (segments, snapshot, sealer, restore, verify, tool) - Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.
> **House rule (Fran):** executed INLINE, one task per turn, Fran approves each before the next.

**Status: PROPOSITUM 2026-12-01**, written after plan 1 reached main (ff 9014e26ae); awaiting Fran's reading before Task 1.

**Goal:** a volumen can be sealed into a bucket and rebuilt from it: segments of acts, blobs once each, a snapshot, the keyring objects, restore as a new incarnation, verify, and one tool. After this plan the only steps left are the live ones (R2 run, timer on the server).

**Architecture:** four layers, each testable without the one above. `arca_segmentum` is the pure text form of a segment. `arca_volumen` is everything that touches the SQLite file (incarnation id, reading acts and blobs in order, the snapshot, writing acts back verbatim). `arca_situla` is everything that touches the bucket through `horreum_cliens` (object names, listings, uploads and downloads of sealed objects, the keyring objects, the local record). `arca` composes them into seal, snapshot, restore, verify and status. Sealed objects are spooled to a temporary file and handed to `horreum_ponere_ex_filo` / `horreum_capere_in_filum`, which already own multipart, retries and equal part sizes.

**Tech Stack:** C89 in Latin; plan 1's `arca_forma`, `arca_anulus`, `arca_phrasis`; `volumen` + `scrinium`; `horreum` + `horreum_cliens`; `json`; `filum`; `moneta`; `sigillum`; tests with `credo`, `probationes/horreum_simulacrum.h`, `probationes/communio_orbis.h`.

**Spec:** `project-specs/arca-spec.md` (APPROVED 2026-12-01): II.5 to II.11, III, IV; and `lib/arca.worklog.md` "Carried to plan 2".

## Calls made in this plan

- **C1 Files.** `include/arca_segmentum.h` + `lib/arca_segmentum.c`; `include/arca_volumen.h` + `lib/arca_volumen.c`; `include/arca_situla.h` + `lib/arca_situla.c`; `include/arca.h` + `lib/arca.c`; `tools/arca.c`, `tools/arca_struere.sh`, `tools/arca_fumus.sh` (live R2, Fran's word only); tests `probationes/probatio_arca_segmentum.c`, `_arca_volumen.c`, `_arca_situla.c`, `_arca.c`; test rig `probationes/arca_orbis.h` (a keyring, a simulacrum, a horreum over it, a volumen with acts and blobs); the same worklog `lib/arca.worklog.md`.
- **C2 Spool, then upload.** A sealed object larger than memory is written chunk by chunk to `<opus>/<random>.arca`, uploaded with `horreum_ponere_ex_filo`, then deleted; a download goes through `horreum_capere_in_filum` and is opened chunk by chunk. Temporary disk = the largest sealed object. Segments, snapshots under 8 MiB and keyrings may go through memory.
- **C3 Create-only.** horreum refuses conditions on multipart (`lib/horreum.c:1437`). So: an object at or under `HORREUM_PARS_ORDINARIA` is one PUT with `solum_si_abest`; a larger one is preceded by `horreum_inspicere` and skipped if present. "Already there" (412, or the HEAD) is success. Nothing here ever calls `horreum_delere`.
- **C4 Numbers in names** are decimal, zero-padded: `k` to 8 digits, `M` and `B` to 16. `B` is the SQLite `rowid` of the blob table (monotonic: blobs are never deleted).
- **C5 Segment limits:** at most 10000 acts and at most 8 MiB of plain text; whichever comes first closes the segment. A run seals as many segments as the backlog needs.
- **C6 The stream's end is the bucket's listing.** `<volumen>.arca` (text: `arca-memoria 1`, incarnation, `k`, `M`, `B`) is trusted only when the listing's last name equals it; otherwise the listing wins and the file is rewritten. A gap in `k` is an error, never repaired.
- **C7 A blob's object name** comes from `arca_anulum_titulum_massae`; a blob is uploaded before the segment that lists it.
- **C8 The snapshot is built by copying**, inside one read transaction on the source: `ATTACH` a new file, create every table from `sqlite_master.sql`, copy rows (the blob table with `zeroblob(0)` content), then indexes, views and triggers. Virtual tables are refused by name (none exist today). The incarnation and replica ids travel in `praesentia` as ordinary rows.
- **C9 Restore order:** keyring, incarnation, snapshot (or an empty volumen made with the stream's replica id), segments in `k` order, blobs, new incarnation id, rename into place. Every opened object ends with `arca_aperire_finire`; "last chunk" is derived from the file's length.
- **C10 Keyring objects.** `init`: refuses if the keyring file exists or `claves/` is not empty; uploads `claves/1` create-only, then writes the file. `rotate` and `phrase`: read the highest `n`, upload `claves/<n+1>` create-only, then write the file. The bucket is written first so a crash never leaves a master in use that the bucket does not hold.
- **C11 Tool profile** `~/.rhubarb/arca/<titulus>.stml`: `<arca horreum="<profile of tools/horreum>" situla="..." anulus="<path>" opus="<dir>"> <volumen via="..."/> ... </arca>`. Secrets stay in the horreum profile and the keyring file; the arca profile holds none.

## Global Constraints

- C89, house flags, Latin identifiers with no abbreviations (run `./oratio/compile_probationes.sh vocabula` before every commit); `i32`/`i64` UNSIGNED; chorda not NUL-terminated; new C files via `./silva/scribe.sh`; `git add -N` before `silva.commissio`; `./silva/examen.sh` on every touched file.
- **Run each new test and watch it fail before writing the code it tests.**
- This code never overwrites or deletes a bucket object. The sealer opens the volumen for reading only (`arca_volumen` write functions are for restore and take a volumen nobody else has open).
- No secret in any error, log line, object name, URL, result line or fixture. Production code calls only the entry points that draw their own randomness; `_cum` variants appear in tests only.
- Same acts in, same segment plain text out.
- All tests offline against the simulacrum. The simulacrum holds objects in memory, takes at most 16 multipart parts, and its network form caps a request at 32 MiB: large-object tests stay under 64 MiB.
- Commit with `silva.commissio`; plants with `silva.planta` on each task; Fran approves each task.

## Review Focus

1. A kill between any two bucket operations of a sealing run (blob up, segment not; segment up, record not; snapshot half way) -> the next run finishes with no gap, no duplicate and nothing overwritten -> T6 "ruina in quoque gradu" injects a fault at every operation index in turn.
2. Acts and blobs arriving while a run is in progress (the server keeps writing) -> each appears in exactly one segment -> T6 "scriptor vivus"; T3 "imago iuxta scriptorem".
3. A bucket that is missing, cut or altered in one object (a segment in the middle, a blob, the snapshot, the newest keyring) -> restore refuses, names the object, and leaves no file at the target -> T7 "situla laesa".
4. More than 1000 objects under one prefix (S3 pages its listings) -> the stream's end is still found -> T5 "enumeratio paginata" with 2500 segment names.
5. Restore as the devices see it: after a restore the server answers with a new incarnation and the same replica id; a device resyncs from zero and an act it pushed after the last seal is on the server again -> T9 "restitutio per orbem".

---

### Task 1: `arca_segmentum` - the plain text of a segment

**Files:** Create `include/arca_segmentum.h`, `lib/arca_segmentum.c`, `probationes/probatio_arca_segmentum.c`. Modify `project-specs/communio-spec.md` (record the two changed rulings: D8 "acts of this volumen in its own order", D8b "wrapped key in every object's header", both pointing at arca-spec).

**Interfaces:**
- Consumes: `VolumenActum` (`include/volumen.h:318`).
- Produces:
  - `nomen structura { chorda replica; chorda incarnatio; i32 k; s64 ab; s64 ad; s64 massae_ab; s64 massae_ad; } ArcaSegmentiCaput;`
  - `nomen structura { chorda sigillum; i64 mensura; } ArcaMassaNota;`
  - `chorda arca_segmentum_scribere(constans ArcaSegmentiCaput* caput, constans Xar* acta, constans Xar* massae, Piscina* p);` - spec II.6: one JSON line for the header, one per act, one for the blob list; keys in the spec's order; every number a decimal string; `\n` after each line; strings escaped by one fixed rule (`"`, `\`, control bytes as `\u00XX`, everything else byte for byte).
  - `b32 arca_segmentum_legere(chorda textus, ArcaSegmentiCaput* caput, Xar** acta, Xar** massae, Piscina* p);` - strict: exact keys in exact order, `forma` "1", acts with `seq` rising by one from `ab` to `ad`, blob list last, nothing after.
  - `#define ARCA_SEGMENTI_ACTA_MAXIMA 10000`, `ARCA_SEGMENTI_OCTETI_MAXIMI (VIII * MXXIV * MXXIV)`
  - `i32 arca_segmentum_actum_metiri(constans VolumenActum* a);` - the bytes this act's line will take (for C5).

- [ ] **Step 1: failing tests:** "iter" (3 acts with a basis, without one, with an empty `datum`; 2 blobs -> write, read, equal field by field); "forma fixa" (a small segment equals a text written out in the test by hand); "octeti difficiles" (`datum` holding quotes, backslashes, newlines, a NUL, UTF-8, 0xFF -> round trip byte for byte); "determinismus" (two writes of the same input are identical); "vacua" (no acts, blobs only: `ad` = `ab` - 1; and acts with no blobs); "lectio stricta" (each refused: a key out of order, an unknown key, `seq` skipping, `ad` not matching the last act, a second blob line, trailing text, `forma` "2", a number with a sign or a leading zero); "metiri" (the measure equals the written line's length for each act of "iter").
- [ ] **Step 2:** `./compile_tests.sh arca_segmentum` -> Expected: FAIL (link).
- [ ] **Step 3:** implement.
- [ ] **Step 4:** `./compile_tests.sh arca_segmentum` -> Expected: PASS.
- [ ] **Step 5:** communio-spec amendment; worklog; commit.

### Task 2: `arca_volumen` (reading) - incarnation, acts and blobs in order

**Files:** Create `include/arca_volumen.h`, `lib/arca_volumen.c`, `probationes/probatio_arca_volumen.c`.

**Interfaces:**
- Consumes: `volumen_scrinium`, `volumen_praesens_legere` / `_ponere`, `volumen_replica`, `volumen_massam_aperire`.
- Produces:
  - `chorda arca_volumen_incarnatio(Volumen* v, Piscina* p);` - `praesentia` key `volumen/incarnatio`; absent -> the replica id.
  - `b32 arca_volumen_incarnationem_novare(Volumen* v);` - writes a fresh ULID (`moneta_ulid_fortuita`).
  - `Xar* arca_volumen_acta_post(Volumen* v, s64 post_seq, i32 limes, i32 octeti_maximi, Piscina* p);` - acts with `seq` > `post_seq` in order, stopping at C5's limits (always at least one act if any exists); Xar of `VolumenActum` with every column.
  - `Xar* arca_volumen_massae_post(Volumen* v, s64 post_ordine, i32 limes, s64* ad_ordinem, Piscina* p);` - Xar of `ArcaMassaNota` in `rowid` order.
  - `b32 arca_volumen_terminos(Volumen* v, s64* seq_ultimum, s64* massa_ultima);` - both read in ONE read transaction.

- [ ] **Step 1: failing tests:** "incarnatio" (a new volumen answers its replica id; after `novare` a different valid ULID that survives reopening; the replica id unchanged); "acta post" (own acts, an imported foreign act, an act with a basis: every field equals what `volumen_acta_legere` gives; limits cut where expected; `post_seq` beyond the end -> empty); "massae post" (3 blobs stored in a known order come back in that order with sizes; a duplicate store adds nothing; cursor beyond the end -> empty); "termini" (agree with `volumen_seq_ultimum` and the last blob); "lector solus" (after all of these the file's modification of acts and blobs is nil: counts unchanged, and the functions work on a volumen whose file is mode 0400).
- [ ] **Step 2:** FAIL. **Step 3:** implement. **Step 4:** PASS, and `./compile_tests.sh volumen` still passes.
- [ ] **Step 5:** worklog (the columns relied on, pinned by "acta post"); commit.

### Task 3: `arca_volumen` (snapshot)

**Files:** Modify `include/arca_volumen.h`, `lib/arca_volumen.c`, `probationes/probatio_arca_volumen.c`.

**Interfaces:**
- Produces: `b32 arca_volumen_imaginem_scribere(Volumen* v, constans character* via_exitus, s64* seq, s64* massa_ordo);` - C8; `via_exitus` must not exist; on FALSUM no file is left.

- [ ] **Step 1: failing tests:** "imago tota" (source with acts, blobs, files in the manifest, `praesentia` rows, and an app table with an index made through the scrinium: the snapshot opens as a volumen; acts equal row for row with the same `seq`; the app table and its index are there with the same rows; `praesentia` equal; the manifest equal); "massae vacuae" (every blob hash present with zero-length content; the snapshot file is smaller than the source by about the blob bytes); "termini" (returned `seq` and blob order equal the source's at the time); "imago iuxta scriptorem" (Review Focus 2: with the snapshot's read transaction open, the test appends acts through a second connection; the snapshot holds exactly the acts at or below its returned `seq`); "numeri servati" (appending one act to the opened snapshot gives `seq` + 1: the autoincrement counter came across); "recusationes" (existing target; a virtual table in the source -> FALSUM naming it, no file left).
- [ ] **Step 2:** FAIL. **Step 3:** implement. **Step 4:** PASS.
- [ ] **Step 5:** worklog; commit.

### Task 4: `arca_volumen` (restore side) - acts back verbatim, blobs filled in

**Files:** Modify the same three files.

**Interfaces:**
- Produces:
  - `Volumen* arca_volumen_condere(Piscina* p, constans character* via, chorda replica);` - a new empty volumen whose replica id is the given one.
  - `b32 arca_volumen_massam_vacuam_ponere(Volumen* v, chorda sigillum);` - a blob row with empty content if none exists.
  - `b32 arca_volumen_actum_restituere(Volumen* v, constans VolumenActum* a);` - spec II.7: `a->seq` must be the next number; every column written as given; the file effect of `plagula-condita` / `plagula-remota` applied as the original did (own replica at its path, foreign under `aliena/<replica>/`).
  - `b32 arca_volumen_massam_supplere(Volumen* v, chorda sigillum, constans character* via_fili);` - SHA-256 of the file must equal the hash; fills only a row whose content is empty; streams.
  - `i32 arca_volumen_massae_vacuae(Volumen* v);` - how many blob rows still have empty content where the hash is not that of the empty string.

- [ ] **Step 1: failing tests:** "iter per acta" (a source with own and foreign acts, file creations and removals: read with T2, written into `condere` with `actum_restituere` -> acts equal in every column and `seq`; `volumen_plicam_ad(0)` equal; `volumen_replica` equal); "ordo strictus" (an act out of sequence, a repeated act, an act whose blob row is missing -> FALSUM, nothing written); "supplere" (right file fills; wrong bytes refused and row still empty; a second fill is a no-op VERUM; a 20 MiB blob streams); "massae vacuae" (counts down to 0; the empty-string blob is not counted); "ex imagine" (T3's snapshot + the acts after it + fills = the source, by the same comparisons).
- [ ] **Step 2:** FAIL. **Step 3:** implement. **Step 4:** PASS; `./compile_tests.sh volumen` and `communio` still pass.
- [ ] **Step 5:** worklog; commit.

### Task 5: `arca_situla` - names, listings, sealed objects up and down, keyring objects, the local record

**Files:** Create `include/arca_situla.h`, `lib/arca_situla.c`, `probationes/probatio_arca_situla.c`, `probationes/arca_orbis.h`.

**Interfaces:**
- Consumes: plan 1; `horreum_ponere`, `horreum_ponere_ex_filo`, `horreum_capere`, `horreum_capere_in_filum`, `horreum_inspicere`, `horreum_enumerare`.
- Produces:
  - `nomen structura { Horreum* horreum; chorda situla; constans ArcaAnulus* anulus; constans character* opus; } ArcaSitula;` (`anulus` NIHIL for read-only status)
  - Names (pure): `chorda arca_titulus_segmenti(...)`, `_imaginis(...)`, `_massae(...)`, `_clavium(...)`, and `b32 arca_titulum_segmenti_legere(chorda titulus, i32* k, s64* m, s64* b)` / `_imaginis_legere`; C4.
  - `nomen structura { i32 k; s64 m; s64 b; } ArcaTerminus;`
  - `b32 arca_situla_finem_rivi(ArcaSitula* s, chorda replica, chorda incarnatio, ArcaTerminus* finis, chorda* causa, Piscina* p);` - pages through the listing; `k` = 0 for an empty stream; a gap is FALSUM with `causa` naming the missing `k`.
  - `Xar* arca_situla_segmenta(...)`, `Xar* arca_situla_imagines(...)`, `Xar* arca_situla_incarnationes(...)` (sorted).
  - `b32 arca_situla_ponere(ArcaSitula* s, ArcaGenus genus, chorda titulus, chorda planum, b32* iam_aderat, chorda* causa, Piscina* p);` and `..._ponere_ex_filo(..., constans character* via_plana, ...)` - seal with drawn randomness, C2, C3.
  - `b32 arca_situla_capere(ArcaSitula* s, chorda titulus, ArcaGenus genus_speratus, chorda* planum, chorda* causa, Piscina* p);` and `..._capere_in_filum(..., constans character* via_plana, ...)` - C9's rule on the last chunk and `finire`; a wrong kind is refused.
  - `b32 arca_situla_adest(ArcaSitula* s, chorda titulus, i64* mensura, Piscina* p);`
  - Keyring objects (C10): `b32 arca_claves_condere(Horreum*, chorda situla, constans character* via_anuli, character* phrasis_exitus, chorda* causa, Piscina*)`, `arca_claves_aperire(..., chorda phrasis_scripta, ArcaAnulus*, i32* versio, ...)`, `arca_claves_magistram_addere(...)`, `arca_claves_phrasim_mutare(...)`.
  - Local record: `b32 arca_memoria_legere(constans character* via, chorda* incarnatio, ArcaTerminus*, Piscina*)`, `arca_memoria_scribere(...)`.

- [ ] **Step 1: failing tests:** "tituli" (each name equals the string written out in the test; parse round trips; a name with a short number, a sign, extra text is refused); "enumeratio paginata" (Review Focus 4: 2500 segment names put straight into the simulacrum -> the end is 2500; remove name 1700 -> FALSUM naming 1700); "ponere et capere" (a 3 MiB object through memory and a 40 MiB one through files round trip; the object in the simulacrum opens with `arca_forma` under its name and not under another; a second `ponere` of the same name reports `iam_aderat` and the stored bytes are unchanged); "genus alienum" (a blob fetched as a segment -> refused); "obiectum laesum" (one byte flipped, cut at a chunk boundary, cut mid-chunk -> refused, no output file left); "vitia transitoria" (a 503 then success -> success, one object); "claves" (C10: `condere` leaves `claves/1` and a 0600 file that agree; a second `condere` refused both ways; `magistram_addere` leaves `claves/2` holding both masters and the file likewise; `phrasim_mutare` leaves `claves/3` that the new phrase opens and the old does not; a fault injected on the upload leaves the file untouched; `aperire` picks the highest `n`); "memoria" (round trip; a damaged file is treated as absent).
- [x] **Step 2:** FAIL. **Step 3:** implement. **Step 4:** PASS; `./compile_tests.sh horreum` still passes.
- [x] **Step 5:** worklog; commit.

**As built (2026-12-01):** ten rulings changed this task's wording; they are listed in `lib/arca.worklog.md` under "plan 2 T5". The ones later tasks rely on: `ArcaSitula` has an `arca` field; `arca_situla_finem_rivi(s, replica, incarnatio, notus, finis, causa, p)` takes an optional known point; listings return `Xar` of `ArcaInscriptio { ArcaTerminus terminus; i64 mensura; MomentumSec mutatum; }`; `arca_situla_adest(s, titulus, &adest, &mensura, causa, p)`; `arca_claves_aperire(h, situla, arca, phrasis, anulus, &versio, &versio_summa, causa, p)` walks versions downward; `arca_claves_magistram_addere` takes the current phrase; the rig's volumen is added in T6.

### Task 6: `arca` - sealing a volumen

**Files:** Create `include/arca.h`, `lib/arca.c`, `probationes/probatio_arca.c`.

**Interfaces:**
- Produces:
  - `nomen structura { i32 segmenta; s64 acta; i32 massae; i32 massae_iam; i64 octeti; b32 imago; ArcaTerminus finis; } ArcaRelatio;`
  - `b32 arca_volumen_sigillare(ArcaSitula* s, Volumen* v, constans character* via_memoriae, ArcaRelatio* relatio, chorda* causa, Piscina* p);` - spec II.8: stream end (C6); snapshot first if the incarnation has none; then, until nothing is new: blobs after `B` (C7), one segment, the record.
  - `b32 arca_volumen_imaginem_sigillare(ArcaSitula* s, Volumen* v, ArcaRelatio* relatio, chorda* causa, Piscina* p);`

- [ ] **Step 1: failing tests:** "prima sigillatio" (a volumen with 25 acts and 3 blobs -> one snapshot, the blobs, segments whose `k` run from 1 and whose `M` ends at 25; every name equals the expected string); "nihil novi" (a second run makes no bucket write at all: the simulacrum's request log shows listings and HEADs only); "sine memoria" (delete the record, run: no new object, the record is back; then new acts -> the next segment is `k` + 1 and its plain text equals what T1 gives for those acts); "limites" (25000 acts -> three segments cut at 10000); "massa sine acto" (a blob stored with no new act is sealed in a segment with `ad` = `ab` - 1); "ruina in quoque gradu" (Review Focus 1: for i in 1..N, a fresh world where the i-th bucket write fails hard and the run returns FALSUM; then an unfaulted run; then the bucket holds exactly what an uninterrupted run gives: same names, no gap, and no object whose bytes changed between the two runs); "scriptor vivus" (Review Focus 2: a hook between the read and the upload appends 2 acts and a blob; they are in the next segment and in no other); "memoria finita" (a 40 MiB blob: the arena's peak stays under 2 * `HORREUM_PARS_ORDINARIA` + 4 MiB); "volumen solum lectum" (the source file's bytes are identical before and after a run).
- [x] **Step 2:** FAIL. **Step 3:** implement. **Step 4:** PASS.
- [x] **Step 5:** worklog; commit.

**As built (2026-12-02):** rulings in `lib/arca.worklog.md` under "plan 2 T6". For T7: every incarnation's stream starts at act 1 (a restore needs only the chosen incarnation); acts are read before blobs, so a blob may be listed one segment before the act that names it; the rig (`arca_orbis.h`) has `arca_orbis_volumen(p, acta, massae)` and a transport wrapper with `ruina_ad` / `ruina_post` / `uncus`.

### Task 7: `arca` - restore

**Files:** Modify `include/arca.h`, `lib/arca.c`, `probationes/probatio_arca.c`.

**Interfaces:**
- Produces: `b32 arca_volumen_restituere(ArcaSitula* s, chorda replica, chorda incarnatio, constans character* via_exitus, ArcaRelatio* relatio, chorda* causa, Piscina* p);` - C9; `incarnatio` empty = the newest; `via_exitus` must not exist; built as `<via_exitus>.restituens` and renamed.

- [ ] **Step 1: failing tests:** "restitutio tota" (the world of T6 after several runs -> the restored volumen equals the source: acts in every column and `seq`, the manifest, every blob by hash, the app table as of the snapshot; the replica id equal and the incarnation different; no blob row left empty); "sine imagine" (segments only, the snapshot object absent from a copy of the bucket -> acts, manifest and blobs equal; the app table empty); "imago et segmenta = segmenta sola" (the two restores agree on acts, manifest and blobs); "bis" (two restores give two different incarnations); "incarnatio nominata" (after restore + new acts + seal there are two incarnations; each restores to its own state; the default is the newer); "situla laesa" (Review Focus 3: for each of: a middle segment removed, a segment with one byte flipped, a blob removed, a blob altered, the snapshot altered -> FALSUM, `causa` holds the object's name, no file at the target or at `.restituens`); "meta existens" (target exists -> refused, untouched); "sigillare post restitutionem" (sealing the restored volumen starts its own stream with a snapshot and uploads no blob again).
- [x] **Step 2:** FAIL. **Step 3:** implement. **Step 4:** PASS.
- [x] **Step 5:** worklog; commit.

**As built (2026-12-02):** rulings in `lib/arca.worklog.md` under "plan 2 T7". For T8: restore picks the newest snapshot not beyond the stream's end; the test world is `_mundus` in `probatio_arca.c` (three segments, a middle snapshot, an app table).

### Task 8: `arca` - verify and status

**Files:** Modify the same three files.

**Interfaces:**
- Produces:
  - `nomen structura { chorda titulus; chorda vitium; } ArcaVitium;`
  - `b32 arca_volumen_verificare(ArcaSitula* s, chorda replica, i32 specimen, Xar** vitia, chorda* causa, Piscina* p);` - listing check always; `specimen` > 0 also downloads that many objects chosen at random and opens them (blobs re-hashed).
  - `b32 arca_volumen_acta_comparare(ArcaSitula* s, Volumen* vivum, Xar** vitia, chorda* causa, Piscina* p);` - acts-only restore into the work directory, compared with the live volumen up to the stream's `M`.
  - `nomen structura { chorda incarnatio; ArcaTerminus finis; MomentumSec segmentum_novissimum; MomentumSec imago_novissima; i32 claves_versio; } ArcaStatus;` and `b32 arca_volumen_status(ArcaSitula* s, chorda replica, ArcaStatus* status, chorda* causa, Piscina* p);` - works with `anulus` NIHIL.

- [ ] **Step 1: failing tests:** "sana" (no finding); "obiectum absens" (a blob, a middle segment: each reported by name); "obiectum mutatum" (found only with `specimen` covering it; reported by name); "lacuna" (a gap in `k` reported with the missing number); "acta comparata" (equal -> none; one act's `datum` changed in the live copy -> reported with its `seq`); "status" (ages from the simulacrum's clock; the highest keyring version; works with no keyring; an empty bucket -> FALSUM with a plain reason).
- [x] **Step 2:** FAIL. **Step 3:** implement. **Step 4:** PASS.
- [x] **Step 5:** worklog; commit.

**As built (2026-12-02):** rulings in `lib/arca.worklog.md` under "plan 2 T8". For T10: `arca_volumen_verificare(s, replica, specimen, &inspectio, &vitia, causa, p)` and `arca_volumen_acta_comparare(s, vivum, &comparata, &vitia, causa, p)` return VERUM with findings listed (FALSUM = the check could not run), so the tool exits 1 on either; `ArcaInspectio { incarnatio; segmenta; massae; imagines; specimen; finis; }` feeds the result line; status gives times, the tool subtracts; `arca_claves_versio_summa` exists for the "opened version below the highest" warning.

### Task 9: the server says its incarnation; a device resyncs after a restore

**Files:** Modify `lib/communio_servus.c` (the two `"servus"` answers, lines 871 and 1310), `lib/communio_servus.worklog.md`, `probationes/probatio_arca.c`, `probationes/arca_orbis.h`.

**Interfaces:**
- Consumes: `arca_volumen_incarnatio` (T2), T6, T7, `probationes/communio_orbis.h`.

- [ ] **Step 1: failing tests:** "servus incarnationem dicit" (a server volumen with no incarnation recorded answers its replica id as today; after `incarnationem_novare` the answer is the new id); "restitutio per orbem" (Review Focus 5: two devices and a server in the sync rig; pictures drawn and synced; the server volumen sealed; one more act pushed by device A after the seal; the server volumen replaced by a restore; both devices run: each resets its two positions, binds again without error, and afterwards the server holds A's late act and both devices hold the same acts as before).
- [x] **Step 2:** FAIL (the answer is still the replica id). **Step 3:** change the two answers. **Step 4:** PASS; `./compile_tests.sh 'communio|pictor'` green.
- [x] **Step 5:** worklogs; commit.

**As built (2026-12-02):** rulings in `lib/arca.worklog.md` under "plan 2 T9" ("servus incarnationem dicit" is a step of "servus nominatur" in `probatio_communio_servus.c`; `arca_orbis.h` untouched). For T10 and the report: the server's registry tables (devices, members, push tokens) come back as of the snapshot used, not the last segment.

### Task 10: `bin/arca` and the live smoke script

**Files:** Create `tools/arca.c`, `tools/arca_struere.sh`, `tools/arca_fumus.sh`, `tools/arca.worklog.md`; a test of the tool's argument and profile handling in `probationes/probatio_arca.c` through small functions kept in `lib/arca.c` (`arca_profilum_legere`, `arca_relationem_formare`).

**Interfaces:**
- Produces: `arca -profilum P init | seal | snapshot | restore REPLICA VIA [-incarnatio I] | verify [-specimen N] [-acta] | status | rotate | phrase` (C11); exit 0 / 1 / 2; one result line per volumen, e.g. `arca seal <replica>: segmenta 2 acta 137 massae 4 (iam 1) octeti 5242880 finis 00000012-...`; the phrase is printed once by `init` and `phrase` to standard output and nowhere else, and read from standard input by `restore` when no keyring file is given.

- [ ] **Step 1: failing tests:** "profilum" (a good profile; missing attributes, a keyring path that is not 0600, an unknown element -> refused with the attribute named); "relatio" (the result lines for seal, verify and status equal fixed strings; a failure line holds the reason and no path under `~/.rhubarb`).
- [ ] **Step 2:** FAIL. **Step 3:** implement the two functions and the tool. **Step 4:** PASS; `./tools/arca_struere.sh` builds `bin/arca` in the worktree (never installed from a worktree); `bin/arca` with no arguments exits 2 with usage.
- [ ] **Step 5:** `tools/arca_fumus.sh <profile>`: `init`, seal a scratch volumen, `status`, `verify -specimen 5`, restore into a temporary directory and compare, all under a prefix `arca-fumus/<random>/`; it prints what it left in the bucket (nothing is deleted). **Not run** until Fran says so. Worklog; commit.

**As built (2026-12-02):** done; `tools/arca_fumus.sh` written and NOT run. Rulings in `tools/arca.worklog.md`: the commands are in a new module `arca_instrumentum` (not two functions in `lib/arca.c`) with its own test file; profile attribute `arca` and optional `anulus`; `status` and `verify` take an optional REPLICA; `snapshot` seals first; `restore` from the phrase writes the keyring file; the smoke script uses a new arca's id as its prefix and takes the horreum profile and the bucket name.

---

## After the last task

Whole-branch review by a fresh reviewer (most capable model), one fix pass, the report to Fran with rulings and deferred minors, then the gates and the merge on Fran's word. Live steps after that, each on Fran's go: the R2 smoke run; `init` for the household and the timer on the server.


## After the last task: done 2026-12-02

Whole-branch review (one fresh reviewer, Fable 5.2) and one fix pass:
three Criticals (blob page overflow, forked volume, incarnation order
under a clock that is behind) and four Importants fixed test-first;
rulings and deferred minors in `lib/arca.worklog.md`, entry 2026-12-02.
