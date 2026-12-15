# arca worklog

Spec `project-specs/arca-spec.md`, plan 1 `project-specs/arca-plan-1.md`.
One worklog for aead, arca_anulus, arca_forma, arca_phrasis.

## 2026-12-01 - T1: aead (ChaCha20-Poly1305 as a library)

- `include/aead.h` + `lib/aead.c`: two functions over
  `br_poly1305_ctmul_run` + `br_chacha20_ct_run`, the same primitives
  `tls13_recordum` used privately. `tls13_recordum.c` now calls them
  for its ChaCha20 suite; the AES-GCM branch is untouched.
- **BearSSL decrypts before the tag can be judged.** In open mode
  `br_poly1305_ctmul_run` computes the tag over the ciphertext and
  then decrypts in place, so the (unauthenticated) plain bytes are in
  the caller's buffer by the time we compare. `aead_aperire` therefore
  zeroes `data` on a mismatch. The old private TLS copy did not; TLS
  discards the record on failure, so nothing observable changed there.
- **Vectors are not typed by hand** (plan C8). The RFC text was
  fetched from rfc-editor.org and a script pulled the hex dumps of
  sections 2.8.2 and A.5 into `probationes/fixa/arca/rfc8439.txt` as
  `campus=hex` lines (it checks each dump line's offset, and steps
  over the RFC's page breaks). For 2.8.2 the nonce is the "32-bit
  fixed-common part" followed by the IV, as the RFC builds it.
- Hand source lists: only `ludus_tessera/compile_probationes.sh` names
  `tls13_recordum`; `aead` added before it.
- Tests: `probatio_aead` 4 sections, 86 checks. Suites that link the
  record layer, all green after the switch: tls13 6, http 10, horreum
  5, communio 5, ludus_tessera 8/8, tessera 15/15.
- Plants (silva.planta, file restored identical): no zeroing on
  failure -> red ("mutatio"); tag compared over 15 bytes -> red
  ("signum"). A third plant (ignore aad when opening) did not compile
  (unused parameter); the RFC vectors cover aad, since both carry it.

## 2026-12-01 - T2: arca_anulus (keyring, derived keys, the 0600 file)

- `include/arca_anulus.h` + `lib/arca_anulus.c`. The keyring is a
  plain struct (id, naming secret, up to 64 masters); no heap. The
  text form is the one in spec II.4; reading is strict (exact first
  line, masters 1..n in order, lower-case hex of exact length,
  nothing after the last line) and a refused read leaves the struct
  all zero.
- Wrapping key of master n = HMAC-SHA256(master, "arca/involucrum/1");
  blob name = hex(HMAC-SHA256(naming secret, "arca/massa/1:" + the
  blob's SHA-256 hex)). Expected values in the test were computed
  with Python's `hmac`/`hashlib`, not with our own code (the Python
  lines are in the test's header comment).
- **Ruling (deviates from the plan's signature):**
  `arca_anulum_titulum_massae` returns `b32`, not `vacuum`. It
  refuses anything that is not 64 lower-case hex characters, so a
  caller cannot turn a wrong string into a plausible bucket name.
  Cost if wrong: one ignored return value.
- The parameter could not be called `sigillum_hex`: that is the name
  of the function in `sigillum.h`, and the call inside failed to
  compile ("called object is not a function").
- **The file**: written as `<via>.novum` (O_EXCL | O_NOFOLLOW, 0600,
  fsync) and renamed over the old one, so the old keyring stays whole
  until the new one is entirely on disk. A leftover `.novum` from a
  crash is removed first. Reading refuses a symlink, a non-regular
  file, any mode bit in 077 and anything larger than the largest
  possible keyring. Raw open/read/write/rename with per-site
  `<tolera>` marks, as `custodia_secretum_parare` does: a secret must
  not pass through the read ledger.
- The id comes from `moneta_ulid_fortuita` (no monotonic counter: two
  keyrings made in the same millisecond must not differ in one
  character only).
- Tests: `probatio_arca_anulus` 5 sections, 176 checks; red before the
  library (link), green after. In tests, `stat`/`chmod` go through
  `filum_status`/`filum_modum_ponere` (examen refuses the raw calls);
  the symlink fixture carries a `<tolera>` like `probatio_filum`.
- Plants, all red, file restored identical: mode check only on
  "other" bits; read follows a symlink; a gap in master numbers
  accepted; leftover `.novum` not removed; a failed read not wiped;
  65 hex characters accepted.
- Lint: `abc` in a test constant was refused; renamed.

## 2026-12-01 - T3: arca_forma (the sealed object)

Layout (all integers big-endian), now pinned:

| Offset | Size | Field |
|---|---|---|
| 0 | 4 | "ARCA" |
| 4 | 1 | forma = 1 |
| 5 | 1 | genus: 1 segmentum, 2 imago, 3 massa, 4 anulus |
| 6 | 2 | 0 |
| 8 | 4 | master number (genus 4: 0) |
| 12 | 4 | plain chunk size = 1048576 |
| 16 | 12 | wrap vector (genera 1-3) |
| 28 | 32 | wrapped object key |
| 60 | 16 | wrap tag |

Body: chunks of plain bytes + 16-byte tag. Chunk vector = 7 zero
bytes, chunk index (4), last flag (1). Chunk aad = the 76 header
bytes. Wrap aad = header bytes 0..15 + the object's bucket name.

- **How the format is pinned** (three independent ways):
  1. `probationes/fixa/arca/obiectum_aureum.bin` (192 bytes: a
     100-byte plain text as genus 3, name `a/massae/x`, counting-byte
     keyring and randomness). Written once with
     `ARCA_AUREUM_SCRIBERE=1 ./compile_tests.sh arca_forma`.
  2. The test rebuilds that object, and the first and last chunk of a
     three-chunk one, by hand from `aead_sigillare` and the table
     above, without calling `arca_forma`.
  3. `probationes/fixa/arca/lector_independens.py`: ChaCha20-Poly1305
     in pure Python written from the RFC, sharing no code with ours.
     It passes the RFC vectors, opens the golden object, and with
     `-tria` rebuilds the 2.6 MB three-chunk object and gets the
     SHA-256 pinned in the test (`SIGILLUM_TRIUM`). Not a gate; run by
     hand when the format is touched.
- **Ruling (deviates from the plan):** the golden file is the small
  object, and the three-chunk object is pinned by its SHA-256, not
  committed (2.6 MB of binary in git for no extra evidence). Cost if
  wrong: none for correctness; a reader wanting a multi-chunk sample
  must generate it.
- **Ruling:** a genus-4 header must carry master number 0 and genera
  1-3 a non-zero one; `arca_caput_inspicere` refuses the mix. (My
  first test had genus 4 with master 1 and was wrong.)
- A stream must be zeroed before first use (`arca_rivum_delere`);
  `incipere` refuses a live one. After the last chunk or any refusal
  the stream is dead and its key wiped.
- An exact multiple of the chunk size is sealed with the last full
  chunk marked last; the opener also accepts a trailing empty last
  chunk (a streaming sealer that learns of the end late).
- `arca_aperire_totum` opens in place inside one buffer the size of
  the body; each chunk's tag is overwritten by the next chunk.
- **TDD lapse:** I wrote the library straight after the test file and
  did not run the failing step first. The red I did observe: the
  golden file absent, the wrong genus-4 test input, and the unfilled
  hash pin. The hand-built comparisons passed on the first run.
- Tests: `probatio_arca_forma` 11 sections, 267 checks.
- Plants (13; file restored identical). Red: last flag out of the
  vector; index out of the vector; name out of the wrap aad; short
  non-last chunk accepted when sealing; `incipere` on a live stream;
  reserved byte ignored; chunk-size field ignored; chunk aad not the
  whole header; key not wiped after the last chunk. One did not
  compile (tautological compare) and was rewritten. **One was green
  and found a gap:** nothing tested that the opener refuses a short
  chunk that is not the last; a test now builds such a chunk by hand
  with a valid tag, and the plant is red. One stays green and is an
  equivalent change: `aperire_incipere` refusing genus 4 explicitly
  is unreachable, because genus 4 has master 0 and no master 0 is in
  a keyring.

## 2026-12-01 - T4: arca_phrasis (the phrase; the keyring under it)

- `lib/arca_verba.c`: the 256 words. Fran read the list and approved
  it on 2026-12-01 ("i think that list looks good"). It is part of the
  format.
- Phrase: 10 random bytes. Bytes 0-4 as one 40-bit number; its top 35
  bits give characters 1-7 (the low 5 bits of byte 4 are unused);
  bytes 5-9 index the word list. Character 8 = Crockford symbol
  number (first byte of SHA-256("arca/phrasis/1:" + 7 characters +
  " " + words) & 31). 75 random bits.
- Canonical form `1109NF60 arca furca miles remus virga`; display
  form `1109-NF60 arca ...`. Expected values in the test come from a
  Python computation (in the test's header comment), not from our
  code.
- **Reading rules as built:** in the code part, spaces, tabs, line
  ends and `-` are skipped, case ignored, O read as 0, I and L as 1.
  After the eighth character everything is words: separated by white
  space only, letters only, case ignored. A word is accepted if it is
  at least three letters and a prefix of exactly one list word (the
  list guarantees uniqueness at three). `arcam` or `virgax` are
  refused: a typed word must be a prefix of the real one, not merely
  share three letters. Input over 256 bytes is refused.
- **Keyring object (genus 4):** header bytes 16-47 salt, 48
  `m_cost_kib`, 52 `t_cost`, 56 lanes, 60-75 zero. Key =
  Argon2id(canonical phrase, salt), 32 bytes. Written: 65536 KiB, 3
  passes, 1 lane. Read bounds: 8192..1048576 KiB, 1..16 passes, 1..4
  lanes, checked before anything is allocated. The whole suite,
  including one derivation at the written parameters, runs in 0.7 s
  on this Mac; not timed on the server.
- Order in `arca_anulum_aperire`: header and bounds, then the phrase
  and its check character, then Argon2id. A mistyped phrase costs no
  derivation (the test measures the arena: under 1 KiB used).
- `arca_anulum_sigillare_cum` takes the Argon2id parameters so tests
  can use 8 MiB and 1 pass; `arca_anulum_sigillare` writes the
  defaults. The salt is an argument (the tool will draw it).
- `ARCA_ANULUS_TEXTUS_MAXIMUS` moved into `arca_anulus.h` (the opener
  needs the bound for its stack buffer).
- The red step was run this time: undefined symbols before the
  library existed.
- Tests: `probatio_arca_phrasis` 9 sections, 168 checks.
- Plants (10; file restored identical). Red: check character not
  verified; O not read as 0; no upper bound on passes; phrase checked
  after an allocation; a wrong tail of a word accepted; salt not in
  the key. **Green, found a weak test:** a two-letter word was
  refused only because the check character happened to fail (`ar`
  resolved to `ara`); the test now uses `mi`, which can only mean
  `miles`, and the plant is red. **Green, equivalent:** (a) the
  "sixth word" guard: a sixth word is refused at the end anyway, the
  guard only stops the canonical buffer from overflowing; (b) the
  check that header bytes 60-75 are zero: the whole header is
  authenticated by the chunk, so a changed byte fails the tag
  regardless.
- Lint: `phrasim`, `phrasi`, `phrases` added as forms of the existing
  glossary entry `phrasis`; `ARCA_ARGON_*` renamed `ARCA_ARGON2ID_*`
  (`argon2id` is a permitted word, `argon` and `kib` are not);
  two test and local names renamed.

## 2026-12-01 - whole-branch review and fix pass

A fresh reviewer (most capable model, read-only) reviewed
0d26b6b92..4780f7b71. No critical finding; four important; minors.
It ran the suites, the Python reader, and its own scratch programs.

**Fixed (each with a test that failed first):**

- **I1 - a cut at a chunk boundary was invisible to a streaming
  caller.** The opener trusts the caller's "last" flag; a caller that
  takes it from a short read gets every remaining chunk of a cut
  object with no error. New `arca_aperire_finire`: VERUM only if the
  last chunk was opened, and it wipes the stream. `arca_aperire_totum`
  and `arca_anulum_aperire` now call it. Test: "finire" steps in
  `probatio_arca_forma` (the reviewer's scenario, a whole object, a
  refused stream, a zeroed stream, a sealing stream live and
  finished). Red first: the function did not exist.
- **I2 - the keyring object (kind 4) was pinned by nothing.** Now:
  `probationes/fixa/arca/anulus_aureus.bin` (362 bytes, default
  parameters, fixed phrase and salt); the test rebuilds it by hand
  from `argon2id_computare` and `aead_sigillare`; the derived key is
  pinned (`CLAVIS_AUREA`); `lector_independens.py -anulus` opens the
  golden file with that key and checks the text. Limit, stated in the
  script: no Argon2id outside the house was available (no `argon2`
  tool or module on this machine), so the derivation itself rests on
  the house library, which is tested against the RFC 9106 vector; the
  Python reader witnesses the composition, not the derivation.
- **I3 - the keyring sealer took its salt from the caller.** For kind
  4 the salt is all that keeps (key, vector) unique; the reviewer
  showed two rings under one phrase and salt leak their XOR. Now
  `arca_anulum_sigillare(anulus, canonica, piscina)` draws the salt;
  the `_cum` variant keeps the argument and is marked "tests and
  golden files only", as are `arca_sigillare_incipere` and
  `arca_sigillare_totum_cum`. Test: "sal fortuitum". Red first: the
  three-argument call did not compile.
- **I4 - my ruling on the "sixth word" guard was wrong.** I called
  its removal an equivalent change. It is the only thing bounding
  writes into the 64-byte canonical buffer; the reviewer got a stack
  overflow with 25 words under a sanitizer. The shipped code was
  right; the test was missing. Two 25-word cases added to
  "recusatio"; with the guard removed the suite now dies (exit 134).
- **M1, re-graded important - a hostile header inside the old bounds
  could kill a restore.** `piscina_allocare` ends the process when
  memory runs out, so 1 GiB and 16 passes (17 s and a 1 GiB arena,
  measured by the reviewer) is a killed restore on a 1 GB server, not
  a refusal. Read bounds are now 8192..262144 KiB and 1..8 passes.
  Reader policy, not format. Test asserts the ceilings.
- M6 (test only): an empty last chunk after a full one opens; added.
- M5 (spec only): hyphens are skipped among the eight characters, not
  between words; the spec said "ignored". Spec amended to the code.

Plants on the fixes, all red: sixth-word guard removed; salt fixed in
the sealer; `finire` true without a last chunk; `finire` accepting a
finished sealing stream (this one was green until an assertion was
added).

Suites after the pass: aead 4 sections; arca_anulus 5; arca_forma 11
(294 checks); arca_phrasis 10. `lector_independens.py` in all three
modes agrees.

**Deferred minors (not fixed; Fran decides):**

- M2 secret residue: `_signum_probationis` leaves an unsalted SHA-256
  of the phrase (without its check character) on the stack, and
  `verbum` is not wiped: two one-line wipes in `arca_phrasis.c`, not
  testable. `sigillum_hmac` leaves the key in its stack blocks, and
  `moneta_octeti_fortuiti` reads through buffered stdio; both are
  older shared libraries.
- M3 `arca_sigillare_totum_cum` overflows for a plain text within
  1 MiB of 4 GiB (it is for small objects; a stated cap would do).
- M4 no fsync of the directory after the keyring rename; and
  `arca_anulum_in_filum` replaces an existing keyring silently.
- M8 `arca_anulum_ex_filo` can block on a FIFO and does not check the
  owner; `arca_aperire_totum` writes `*genus` before the body is
  verified.
- The "dead" `si (!capsa)` checks after `piscina_allocare`.

**Open decision for Fran (format, cheap now, impossible later):**
M7 - a keyring object is bound to neither its name nor its version.
`claves/1` copied over `claves/9` opens under the same phrase and
lacks the newer masters. Needs bucket write access; costs
availability only.

**Carried to plan 2:**
- restore must call `arca_aperire_finire` and take "last" from the
  object's length; verify must not infer plain size from object size;
- `init` must refuse to overwrite a keyring file, and upload
  `claves/<n>` before the first object uses a new master;
- fresh randomness on every retried upload;
- cut multipart parts by bytes of the sealed stream, not by chunk
  count (the 76-byte header makes "eight chunks" parts unequal; the
  reviewer recalls R2 wanting equal parts - not verified);
- the tool's wording must not suggest that changing the phrase
  revokes an old kit.

## 2026-12-01 - the keyring object carries its version (review M7)

Fran: "i think putting the version number in makes sense". Header
bytes 60-63 of a kind-4 object now hold `versio` (big-endian, >= 1),
the `n` of `claves/<n>`; bytes 64-75 stay zero. Still `forma` 1:
nothing has been sealed outside tests.

- `arca_anulum_sigillare(anulus, canonica, versio, piscina)` and the
  `_cum` variant take the version; 0 is refused.
- `arca_anulum_aperire(obiectum, scripta, versio, anulus, piscina)`
  takes the EXPECTED version (from the object's name) and refuses a
  mismatch before the phrase is parsed or Argon2id runs.
- `arca_anuli_versionem_legere(obiectum)` reads the number without
  the phrase, for listing; it is not authenticated until the object
  opens.
- The number is authenticated because the whole header is the chunk's
  associated data: changing byte 63 of a version-1 object and asking
  for version 9 passes the comparison and then fails the tag (tested).
- Golden file regenerated (version 3); the pinned derived key did not
  change, since the version is not an input to the derivation. The
  Python reader checks the version field.
- Tests: new section "versio"; `probatio_arca_phrasis` 11 sections,
  208 checks. Red first: the calls did not compile.
- Plants, all red: expected version not compared; version not
  written; version 0 sealed.
- Carried to plan 2: restore lists `claves/`, takes the highest `n`,
  and passes that `n` to the opener.

# Plan 2 (`project-specs/arca-plan-2.md`)

## 2026-12-01 - P2 T1: arca_segmentum (the plain text of a segment)

- `include/arca_segmentum.h` + `lib/arca_segmentum.c`, pure: no
  volumen, no bucket. One JSON line for the header, one per act, one
  for the blob list; keys in a fixed order; every number a decimal
  string.
- **Own writer and reader, not `json.h`.** The text must be byte for
  byte the same for the same acts, and an act's `datum` can hold any
  bytes (a NUL, invalid UTF-8). One escaping rule: `"` and `\` with a
  backslash, bytes below 0x20 and 0x7f as `\u00xx` in lower-case hex,
  every other byte as itself. The reader refuses every other escape,
  including `\n` and `A`, so a text has exactly one spelling.
- Ranges: acts `ab..ad` inclusive (`ad = ab - 1` for none); blobs of
  table order above `massae_ab` up to `massae_ad` inclusive. An act
  without a basis has `basis_hora` "0".
- The writer and the measuring function run the same code path (a
  sink that either appends or only counts), so the measure cannot
  drift from what is written.
- The writer refuses a header that disagrees with the acts (count,
  first number, a skipped number), `k` 0, an act with clock 0 or an
  empty kind, and a blob hash that is not 64 lower-case hex.
- The reader caps a segment at 10000 acts but not at 8 MiB: one act
  larger than that must still form a segment.
- Tests: `probatio_arca_segmentum` 7 sections, 89 checks. "forma
  fixa" compares against a text written out by hand in the test. Red
  first (link), green after.
- Plants (11; file restored identical), all red: reader not checking
  act numbers; 0x7f not escaped; reader accepting an escape of an
  ordinary byte (first attempt did not compile, rewritten); leading
  zero accepted; trailing text accepted; dangling comma in the blob
  list; writer not checking act numbers; clock 0 accepted; act count
  not checked; measure one byte short.
- `project-specs/communio-spec.md`: the two changed rulings recorded
  under D8 and D8b, pointing at arca-spec, as that spec promised.

## 2026-12-01 - P2 T2: arca_volumen, reading side

- `include/arca_volumen.h` + `lib/arca_volumen.c`: the incarnation
  id, acts after a number with limits, blobs after a table position,
  and both current ends.
- **Table knowledge this file relies on** (pinned by the test "acta
  post", which compares every column against `volumen_acta_legere`):
  `acta` columns in the order of `ACTA_COLUMNAE` in `lib/volumen.c`,
  with `seq_originis` NULL for own acts read as `seq`; `massae` with
  its implicit `rowid`, which only grows because blobs are never
  deleted.
- **Ruling (the plan asked for something impossible):** the plan's
  test "works on a volumen whose file is mode 0400" cannot hold.
  `scrinium` opens every file read-write and volumen has no
  read-only open, and WAL mode needs write access to its side files.
  What is tested instead: the readers leave act and blob counts
  unchanged, write no `praesentia` key, and leave no transaction
  open (a writer continues afterwards). The sealer will open the live
  volumen the ordinary way and call only these readers. Cost if
  wrong: a future sealer bug could write; nothing here prevents it at
  the file level.
- **Two facts found by the failing fixture, both matter for restore
  (T4):**
  1. A new volumen already holds one act, `volumen-creatum`
     (`lib/volumen.c:364`). A volumen made for restore must start
     with an EMPTY act table or the first restored act collides.
  2. volumen refuses an act with empty content (`NOT NULL`, and an
     empty chorda binds as NULL). So no act with an empty `datum`
     exists; the segment format allows one anyway.
- The byte limit never stops the first act: one act larger than the
  limit still comes back alone, so it can form its own segment.
- Order of reading for the sealer (noted here because it follows from
  how the server writes): acts first, then blobs. The server stores a
  blob before the act that names it, so blobs read after the acts
  always include every blob those acts refer to.
- `arca_volumen_terminos` joins the caller's transaction if one is
  open; otherwise it opens a deferred one (no write lock) and closes
  it.
- Tests: `probatio_arca_volumen` 5 sections, 108 checks; red first
  (link). The acts read here also go through `arca_segmentum` and
  back unchanged. `./compile_tests.sh volumen` still passes.
- Plants (12; file restored identical), all red: `seq_originis` not
  defaulted; acts out of order; inclusive start; two columns
  swapped; byte limit one too loose; first act subject to the limit;
  blob limit ignored; blob position not advanced; blob size wrong;
  incarnation never read; transaction left open; last blob position
  off by one.

## 2026-12-01 - P2 T3: arca_volumen, the snapshot

- `arca_volumen_imaginem_scribere(volumen, via, &seq, &massa_ordo)`
  and `arca_volumen_causa()` (the reason for the last refusal).
- **How it is built.** A second database connection is opened on the
  NEW file and the source file is attached to it as `fons`. Every
  definition in `fons.sqlite_master` then runs verbatim in the new
  file: no schema prefix has to be spliced into anybody's `CREATE`
  text. Tables first (rows copied with `INSERT ... SELECT *`), then
  the AUTOINCREMENT counters, then indexes, views and triggers, so no
  trigger fires during the copy. All inside one transaction, so the
  source is read at one consistent state and never written.
- The blob table is the one special case: `rowid` and hash are
  copied, the content is `zeroblob(0)`. A 2 MB blob leaves a snapshot
  under 1 MB.
- `_migrationes` (how `scrinium_migrare` remembers what ran) is an
  ordinary table and comes across, so opening the snapshot as a
  volumen runs no migration and writes no `volumen-creatum` act.
- `sqlite_sequence` is copied explicitly: a table whose last rows
  were deleted keeps its counter (tested: next id is 5 in both).
- Foreign keys are switched off on the new connection for the copy
  (tables are copied in creation order, which need not be dependency
  order).
- NULL columns stay NULL (`seq_originis` of own acts, `basis_hora`):
  the copy is row for row, not through `VolumenActum`.
- **Not promised:** implicit `rowid`s of app tables (only the blob
  table's are kept). Nothing in the house reads them.
- **Deviation from the plan's test wording.** The plan said "with the
  snapshot's read transaction open, the test appends acts". The
  snapshot is one call, so the test does the nearest thing a single
  process can: a second connection holds an OPEN write transaction
  with an uncommitted act while the snapshot is taken. The snapshot
  succeeds, holds only committed acts, and the writer then commits.
- A virtual table is refused by name ("tabula virtualis: <name>") and
  no file is left. fts5 is available in this build, so that case ran.
- Tests: `probatio_arca_volumen` now 10 sections, 198 checks; the
  five new sections were red first (link).
- Plants (9; file restored identical). Red: blob contents copied;
  counters not copied; indexes/views/triggers skipped; existing
  target not refused; file left after a failure; returned `seq` off
  by one; last table not copied; blob order not kept. **One was
  green and showed a weak assertion:** without the explicit
  virtual-table refusal the copy still failed later (on fts5's shadow
  tables) with a reason that happened to contain the table's name.
  The test now requires the exact reason, and the plant is red.
- Plant runs that abort mid-test leave `/tmp/arca_*.volumen` files;
  removed by hand afterwards.

## 2026-12-01 - P2 T4: arca_volumen, restore side

- `arca_volumen_condere` (an empty volumen with a given replica id),
  `arca_volumen_massam_vacuam_ponere`, `arca_volumen_actum_restituere`,
  `arca_volumen_massam_supplere`, `arca_volumen_massae_vacuae`.
- **`condere`**: volumen creates a file with a `volumen-creatum` act
  and a fresh replica id. So: create it the ordinary way, empty the
  act table and its counter, write the wanted replica id into
  `praesentia`, close, reopen. The reopened volumen reads the replica
  id and adds no act (the creation act is only written when the file
  did not exist).
- **`actum_restituere`** writes one act with its own number, which
  must be the next one. It writes NULL where volumen itself writes
  NULL: `seq_originis` of an own act in its own numbering, and the
  three basis columns when there is no basis. Then the file effect,
  as the original volumen applied it: `plagula-condita` upserts the
  manifest row, `plagula-remota` deletes it; an own act at its path,
  a foreign one under `aliena/<replica>/`. "Own" means the act's
  replica equals this volumen's, which is why restore keeps the
  replica id. The manifest row's time is the act's time.
- The whole act (row + manifest change) is one transaction, joining
  the caller's if one is open, so a restore can batch.
- **`massam_supplere`** fills a row whose content is empty: sets a
  zero blob of the file's size, streams the file in 64 KiB pieces
  while hashing, and rolls back to a savepoint if the SHA-256 is not
  the row's hash. A row already full is left alone and the file is
  not read. A 20 MiB blob is tested.
- The empty-string blob has truly empty content, so it is "full" by
  definition and is not counted by `massae_vacuae`.
- **The key equality test** ("ex imagine"): snapshot at act 9; the
  source goes on (a file created, the same path overwritten, another
  removed, a bare blob, a plain act); the snapshot + the later acts
  written back + blobs filled equals the source in acts (every
  column and number), manifest, blob table positions and contents.
- Tests: `probatio_arca_volumen` now 15 sections, 352 checks; the
  five new sections were red first (link) and green on the first run
  of the implementation.
- Plants (17 attempts; file restored identical). Red: foreign path
  not prefixed; next number not checked; own `seq_originis` not NULL;
  removal not applied; overwrite not applied (after I added an
  overwrite to the test); hash not compared; no rollback after a bad
  file; act table not emptied; counter not reset; empty-string blob
  counted; full row rewritten; transaction never committed.
  **Green, weak test:** "basis absent stored as 0 instead of NULL"
  passed because one query lumped three columns together; now one
  check per column, plus a check that the fixture has both kinds.
  **Green, equivalent:** skipping the hash-format check on a
  `plagula-condita` (the blob-row lookup refuses it anyway). Two of
  my first plants were bad (one did not compile, one did not change
  behaviour) and were rewritten.
- `volumen` and `communio` suites still pass.

## 2026-12-01 - plan 2 T5: `arca_situla` (the bucket layer)

New: `include/arca_situla.h`, `lib/arca_situla.c`, the test rig
`probationes/arca_orbis.h` (fixed keyring with counting bytes, the S3
fake, a horreum over it with a fake clock and no sleeping, a work
directory), `probationes/probatio_arca_situla.c` (11 sections, 505
checks).

What it does: object names and their strict parsers; paged listings
(end of a stream, all segments, snapshots, incarnations); sealed
objects up and down, through memory and through files; "is it
there"; the keyring objects `claves/<n>`; the local record.

**Rulings (deviations from the plan's wording), for Fran's reading:**

1. `ArcaSitula` has a field `arca` (the arca id). A reader with no
   keyring (status) still needs the top of every name. With a
   keyring, the two must agree or sealing and opening are refused.
2. `arca_situla_finem_rivi` takes an optional known point (from the
   local record). With it, only the block of 1000 names holding that
   `k` is listed (the listing prefix is the first five digits of
   `k`), then the next block only if this one is full. The known name
   must be there with the same `M` and `B`, else the whole stream is
   listed and the listing wins (C6). Cost of a sealing run: one
   listing request, not one per thousand segments ever sealed. What
   it gives up: a gap BEFORE the known point is not seen by this
   call; `arca_situla_segmenta` (the whole walk, for verify) sees it.
   Tested both ways.
3. Names that do not parse are ignored in listings, not errors. A
   locked bucket cannot delete a stray object, so a stray object must
   not be able to stop a stream or a restore. A gap, a repeated `k`,
   or `M`/`B` going down are errors and name the `k`.
4. `arca_situla_adest` returns three things: failed (FALSUM), there,
   not there. A failed HEAD must never read as "absent".
5. Keyring `init` (`arca_claves_condere`): the plan said "refuses if
   `claves/` is not empty". With a fresh arca id that listing is
   always empty, so the check means nothing; what it refuses on is
   the keyring FILE existing. Several arcae may share a bucket
   (spec II.4a), so a second arca is not an error in itself.
6. `arca_claves_aperire` tries versions from the highest DOWN until
   one opens with the phrase, and reports both the version opened and
   the highest present. The plan said "picks the highest". Reasons:
   (a) a phrase change with no master rotation leaves the old kit
   fully valid, and the likeliest human failure is "the new kit was
   never printed"; (b) a crash between uploading the new keyring
   object and showing the new phrase would otherwise leave a highest
   version nobody can open; (c) junk under a higher number cannot
   block a restore. The per-object version check (review M7) stands:
   each object still opens only as its own number. When the two
   numbers differ the ring may lack newer masters; the tool must say
   so. A NETWORK failure on a higher version never falls through to
   an older one - only "this phrase does not open it" does.
7. Rotation (`arca_claves_magistram_addere`) needs the current
   phrase: the new keyring object must be sealed under it, and the
   server does not keep it. The phrase must open the HIGHEST version
   and that ring must agree with the file. A phrase change
   (`arca_claves_phrasim_mutare`) needs no old phrase (the file is
   the authority) and does not touch the file.
8. A rotation that died after the upload and before the file write
   is completed by the next rotation: if the bucket's ring is the
   file's ring plus masters, the file is brought up to it and no
   further master is added.
9. For keyring objects "already there" is a refusal, not success
   (someone else wrote that number). For every other kind it is
   success (C3).
10. The rig has no volumen yet; that part is added in T6 where it is
    first used.

**How the two carried rules are kept.** Reading a sealed file takes
"last chunk" from the object's length (remaining bytes after the
header: more than one full sealed chunk means not last; otherwise
last), never from a short read, and requires `arca_aperire_finire`.
Every sealing draws fresh randomness (`_fortuito` / `sigillare_totum`
/ `arca_anulum_sigillare`); no `_cum` call in the library.

**Create-only.** Sealed size at or under 16 MiB: one PUT with
`solum_si_abest`. Larger: HEAD, then multipart. horreum's own "412
after a lost response, same hash" case reports the object as ours,
so `iam_aderat` stays FALSUM there. The library never sets
`periculum_accipere`; R2's row has the condition probed. The rig
calls `horreum_omnia_permittere` because the fake uses the `generic`
provider, which has nothing probed.

**Memory and temp files.** Every call works in its own short arena
and writes only the reason and the plain result into the caller's.
A listing page is parsed in a per-page arena. The spool file is
`<opus>/<random>.arca` and is removed on every path; a failed
download-to-file leaves neither the spool nor the target. The plain
target is made 0600 and must not exist beforehand. Keyring work
takes a 72 MiB arena per Argon2id run and frees it.

**TDD note.** The tests were written first and failed at link. The
implementation then passed all 11 sections on its first run, so the
plants carry the proof. Four tests were added after the code
(condere with a failed upload; a keyring object of another arca
copied under ours; file ring differing from the bucket ring three
ways; a cut five bytes into a chunk) - each is covered by a plant.

**Plants** (46 attempts; file restored identical each time). Red:
36 distinct faults, among them: `k` in 7 digits; `k` = 0 parsed;
identities with `/`; gap, repeated `k`, falling `M` not seen; known
point not compared; next block of 1000 not asked; first page only;
"already there" not success; no create-only (memory, small file);
no HEAD before multipart; oversize plain accepted; kind never
checked (memory and file); damaged target left behind; existing
target overwritten; mode not set; spool left behind; HEAD error read
as absent; network failure falling to an older keyring; foreign
arca's keyring accepted; rotation without checking the phrase; file
written although the upload failed (rotate and init); interrupted
rotation not completed; ring comparison without names or masters;
phrase change not raising the version; init over an existing file;
leading zero accepted; text after the record's end; versions in
rising order; an incarnation listed twice; incarnations from
segments only; arca id not compared.
**Green, equivalent (5):** each of the two kind checks alone (the
other one refuses), `arca_aperire_finire` not required and "chunk
shorter than a tag" not refused (under the by-length rule the last
chunk is always marked last, so the AEAD refuses first - the two
checks stay as the stated contract of plan 1), and "file ring longer
than the bucket's" (the master comparison refuses it).
**Bad plants (2)** rewritten and red: one did not compile, one
neutered only half of a two-part condition.
**A flaky test found by a plant run:** "mistyped phrase makes no
request" changed the first character; one time in 32 the check
character still matched. It now changes the check character itself.

**Not tested (no way to produce it offline):** a plain file growing
while it is sealed (the code refuses); a provider that says
"truncated" with no continuation token (refused, never taken as the
end); two writers racing for the same keyring number (create-only).

Lint: `millenarius`, `vk`, `paginata` renamed. `horreum` suites and
the six arca suites pass.

## 2026-12-02 - plan 2 T6: sealing a volumen (`arca.h`)

New: `include/arca.h`, `lib/arca.c`, `probationes/probatio_arca.c`
(9 sections, 718 checks). The rig `probationes/arca_orbis.h` gained
a transport wrapper that counts writes and reads, can call a hook
before a chosen write, and can "kill" the run at a chosen write
(every later request fails, as if the process died; optionally the
write itself is applied by the bucket and only the answer is lost),
plus a volume builder.

`arca_volumen_sigillare`: (1) end of the stream - the local record
is only a starting point for the listing, never trusted alone; (2)
empty stream with no snapshot: snapshot first; (3) until nothing is
new: acts after `M` (at most 10000 and 7 MiB), then blobs after `B`
(at most 5000), each new blob up unless a HEAD shows it, then the
segment, then the record. `arca_volumen_imaginem_sigillare` takes a
snapshot now.

**Rulings:**

1. **Every incarnation's stream starts at act 1.** A volume sealed
   after a restore re-seals all its acts under the new incarnation;
   blobs cost one HEAD each and are not uploaded again. So a stream
   is complete by itself: a restore never needs an older incarnation,
   and the acts-only drill works for every incarnation. The other
   choice (start the new stream at the restore point) saves one
   re-seal of the acts after a rare event and makes every later
   restore depend on one snapshot object.
2. **Acts are read first, blobs second**, not in one transaction as
   the spec's step 3 says. Blobs are never deleted, so a blob named
   by an act already read is in the table when the blobs are read:
   it lands in the same segment or an earlier one, never a later
   one. A blob may arrive one segment before its act; restore makes
   empty rows first, so that is harmless. This needs no long read
   transaction on a live server volume. NOT covered by a test: the
   rig can only interleave at bucket writes, not between the two
   reads.
3. **The volume went backwards** (an old file put back by hand, same
   incarnation): the bucket's `M` or `B` is beyond the volume's. The
   run refuses and says a new incarnation is needed. Not in the plan;
   without it such a run would report "nothing new" for ever.
4. A failed write of the local record fails the run (the segment is
   in the bucket; the next run finds it by listing).
5. Acts take at most 7 MiB of a segment so the blob list always fits
   under the 8 MiB limit and the sealed object under 16 MiB.
6. One writer per volume is assumed (stated in the header). Two
   sealers at once could each put a segment with the same `k` under
   different names; listings then report it as an error. A lock
   belongs to the tool (T10).

**Memory.** Each segment, each blob and the snapshot work in their
own short arena; the caller's arena receives only the reason. With a
40 MiB blob the caller's arena peaks under 1 MiB and the largest
request body seen by the fake is one 16 MiB part. A blob goes
volume -> plain temp file -> sealed spool file -> bucket, so the work
directory needs about twice the largest blob for a moment (C2 said
once).

**Tests.** Written first, red at link; the implementation passed all
sections on its first run, so the plants carry the proof.
- "ruina in quoque gradu": one volume (25 acts, 3 small blobs, one
  17 MiB blob that goes multipart), 9 bucket writes in a clean run.
  For each write index and for both kinds of death (before the write
  is applied / after it is applied): a fresh bucket, a run that dies
  there, a second run, then: same object names as the clean run, no
  object that existed after the death has changed bytes, the stream
  has no gap, and a third run writes nothing. 18 worlds.
- "scriptor vivus": 2 acts and a blob appended just before write 1
  (snapshot upload), 2 (first blob) and 5 (segment). Before 1 they
  are in the first segment (read after the snapshot file was made);
  before 2 and 5 they are in the second segment and in no other.
- "nihil novi": no write at all and exactly one read (one listing).
- Others: record deleted / behind / ahead / of another incarnation;
  25000 acts in three segments; a blob with no act; a blob already
  in the bucket; snapshot repeated; new incarnation; record
  unwritable; volume gone backwards; source file and its WAL
  byte-identical after sealing and snapshotting.

**Plants** (24; file restored identical). Red 23: `k` + 2; record of
another incarnation believed; record never rewritten (two ways);
backwards volume not seen; snapshots listed on every run; snapshot
always attempted; blob uploaded with no HEAD; five counters; plain
blob file and snapshot file left in the work directory; no act
limit; `massae_ab` from zero; `ad` wrong with no acts; "already
there" snapshot reported as put; segment and snapshot named under
the replica instead of the incarnation; end not advanced (the run
never ends; killed by the runner after 70 minutes - the suite has no
shorter guard for this); blobs skipped when acts are present.
**Green, equivalent (1):** not failing at once when the record
cannot be written - the check at the end of the run reports it.

Lint: `scriptiones` renamed `scripturae`.

## 2026-12-02 - plan 2 T7: restore (`arca_volumen_restituere`)

In `include/arca.h` / `lib/arca.c`; tests in `probatio_arca.c` (now
13 sections, 983 checks).

Order: incarnation (given, or the newest of the replica) -> its
segments (full checked listing) and snapshots -> the snapshot, or an
empty volume with the replica id -> segments beyond the snapshot ->
blobs -> new incarnation id -> close -> rename. Built at
`<target>.restituens`; a leftover one is deleted first. The bucket is
never written (asserted: zero writes).

**Rulings:**

1. **Which snapshot:** the newest one whose `M` and `B` are not
   beyond the stream's end. A snapshot may be ahead of the last
   segment (taken between sealing runs); what it holds beyond the
   stream's end has no promise behind it - its blobs may not be
   uploaded yet. Such a snapshot is passed over and the restore gives
   the state of the last sealing run. Tested ("imago ultra finem
   rivi"). With no segments at all, the newest snapshot is used.
2. **A damaged snapshot is a refusal**, not a silent fall back to
   segments only (as the plan says). The operator can see the name
   and decide.
3. **Each applied segment is checked three ways:** its header
   against its name (`k`, `M`, `B`, replica, incarnation), against
   the segment before it (`ab` = previous `M` + 1, blob range starts
   at previous `B`), and the count of listed blobs against the blob
   range. After applying, the volume's last act number and last blob
   row must equal the name's. Blob rows are created in listed order
   before the acts, so row numbers come out as in the source.
4. **Blobs:** every row with empty content (except the empty-string
   blob) is fetched to a temp file, its SHA-256 checked by
   `arca_volumen_massam_supplere`, filled. At the end no empty row
   may remain.
5. A segment is applied in one transaction (volumen's own), so a
   25000-act restore is three transactions, not 25000.
6. After closing, a non-empty `-wal` beside the built file is a
   refusal (a rename would leave acts behind). Not reachable in the
   tests.

**Tests.** The world (`_mundus`): own acts (one with a basis), an
imported foreign act with a file, files created, overwritten and
removed, a bare blob, an empty-content file, an app table with an
index; sealed three times with a snapshot in the middle that was
ahead of the stream when taken, so the third segment straddles it.
- "restitutio tota": from the middle snapshot + segment 3; equal to
  the source in every act column, manifest, file table, NULL
  columns, blob rows in order with contents; replica same,
  incarnation new; the app table as of that snapshot; the next act
  gets the next number; mode 0600; nothing left in the work
  directory. Then with the snapshots removed from a copy of the
  bucket: equal again from three segments, no app table. The two
  restores equal each other.
- "incarnatio nominata": the restored volume gets two acts and is
  sealed: its own stream from act 1, a snapshot, no blob uploaded
  (two writes). Default restore = the new incarnation; the first one
  by name = the original state. Unknown incarnation / replica refused.
- "situla laesa" (Review Focus 3), ten damages on a bucket copy, each
  refused with the object named and nothing left at the target: a
  middle segment gone (names `k`); a segment byte flipped; a blob
  gone; a blob byte flipped; the snapshot byte flipped; a blob
  replaced by a properly sealed object with other content (only the
  blob's hash can tell); a segment replaced by another segment's
  text properly sealed under its name; a segment whose header says
  another `k`; another keyring; the snapshot download failing.
- Existing target refused before any request and left untouched; a
  stale `.restituens` replaced; the snapshot-ahead case.

**TDD note.** Red at link first. The implementation passed 12 of 13
sections on its first run; the one failure was my test (it compared
against a volume I had appended an act to).

**Plants** (24 attempts; file restored identical). Red 18: snapshot
ahead chosen; oldest snapshot instead of newest fit; first
incarnation instead of newest; blob rows not created; snapshot's acts
applied again; blobs not filled; blob hash failure ignored;
incarnation not renewed; existing target accepted; act count; `prior`
not advanced; transaction not committed; empty volume not 0600;
stale file not removed; no cleanup after failure; plain blob file
left; every segment applied under a snapshot; header not compared
with the name (red only after I added the "header says another k"
case - before that it was green).
**Green, equivalent (3):** the numbers-after-segment check (the
header checks refuse first); the final "no empty row" check (each
fill is already checked); fetching the empty-string blob too (it is
in the bucket; only wasteful).
**Bad plants (2)** rewritten and red: one did not compile, one
changed half of a two-part condition.

House note: `/tmp` is a symlink on this machine; `find /tmp
-maxdepth 1` matches nothing. Clean with `find /private/tmp ...`.

## 2026-12-02 - plan 2 T8: verify, act comparison, status

`arca_volumen_verificare`, `arca_volumen_acta_comparare`,
`arca_volumen_status` in `lib/arca.c`; three listing helpers in
`arca_situla` (`arca_situla_segmenta_cruda`, `arca_situla_massae`,
`arca_claves_versio_summa`). `probatio_arca`: 18 sections, 1309
checks. None of the three ever writes the bucket (asserted) and
nothing is left in the work directory (asserted after every case).

**Finding versus failure.** A defect of the bucket (or a difference
from the live volume) is a FINDING: the function returns VERUM and
lists `ArcaVitium { titulus, vitium }`. FALSUM means the check itself
could not run (a listing failed, no keyring, no incarnation). The
caller must look at both. Findings are capped at
`ARCA_VITIA_MAXIMA` (100); one more entry says "plura" and the check
stops.

**Rulings (deviations from the plan's wording).**
1. *Extra out-parameters.* `verificare` takes an `ArcaInspectio*`
   (incarnation checked, segments opened and sound, blobs present,
   snapshots listed, objects sampled, stream end) and `acta_comparare`
   takes `s64* comparata`. Why: "no findings" after checking nothing
   and after checking everything must not look the same in the tool's
   result line. Cost if wrong: two parameters to drop.
2. *Three functions added to `arca_situla`* although the plan said
   "the same three files". Verify must name every gap, so it needs
   the listing without the order check that turns the first gap into
   a refusal; blob presence is one paged listing of
   `<arca>/massae/` into a hash set instead of one HEAD per blob
   (1000 times fewer requests); status needs the highest keyring
   version without a keyring.
3. *The listing check opens every segment* (download, AEAD, strict
   parse, header against its name and against the previous segment).
   The spec asks that "every blob named by its snapshot and segments
   has an object", and blob names are only known from inside the
   segments. So an altered segment is always found; an altered blob
   or snapshot only when the sample covers it.
4. *The snapshot is not downloaded for the listing check.* Every
   incarnation's stream starts at act 1 and blob 1 (T6), so the
   segments name every blob the stream promises; a snapshot ahead of
   the stream promises nothing restore relies on (T7).
5. *The sample is drawn from blobs present and snapshots* (segments
   are all opened already), without repetition (partial
   Fisher-Yates, 4 bytes of `moneta_octeti_fortuiti` per draw;
   modulo bias ignored). A blob is re-hashed against the hash in its
   segment; a snapshot is opened as a volume and checked against its
   name, as restore does. `specimen` at or above the population
   means everything.
6. *A missing segment's name* is the directory plus the 8 digits of
   `k`: its `M` and `B` cannot be known.
7. *`acta_comparare` follows the live volume's incarnation*, not the
   newest in the bucket, and really rebuilds the acts (empty volume
   with the replica id, each segment applied by the same
   `_segmentum_applicare` restore uses) in
   `<opus>/<random>.comparatio`. So it is also a dry run of the act
   half of a restore, with no blob downloaded. A segment that cannot
   be applied is one finding naming it, and nothing is compared. A
   gap in the stream is FALSUM here (verify names it).
8. *Comparison is by `seq`, every column, up to the stream's `M`.*
   A live act that differs: "actum N ... differt". A live act that is
   gone: "actum N in volumine vivo abest" (each one, up to the cap).
   Live acts beyond `M` are not looked at. It cannot say which side
   is wrong.
9. *Status refuses on a gap* (it uses the checked listing) and names
   `k`. The snapshot time is that of the snapshot with the highest
   (M, B). Times are the bucket's; the age is the caller's
   subtraction.
10. *Dropped:* a size check next to the blob hash (the hash already
    decides it; a plant showed it never fired alone).

**What verify cannot see** (written into the header): the LAST
segment deleted (the stream just looks shorter; the next sealing run
uploads it again because the listing wins over the local record); a
blob or snapshot altered outside the sample; a deleted snapshot.

**Not done / for later.** No repair. A blob missing from the bucket
while the live volume still has it could be uploaded again (the name
is free, so create-only allows it), but the sealer will not do it:
its stream is past that blob. That would be a small "repair" verb in
the tool; not in the plan. Verify downloads every segment on every
run; for a long stream a cheaper daily mode (listing only) may be
wanted. Not tested: a real provider's `LastModified`; a listing of
`massae/` with many thousands of names (paging itself is tested in
T5).

**Refactor.** `_caput_congruit`, `_imaginem_aperire` and
`_incarnatio_novissima` were lifted out of restore and are shared
with verify, compare and status; T7's sections still pass.

**Tests added.** "verificatio sana" (listing only, full sample,
partial sample of exactly 3, the newest incarnation after a restore
and seal, comparison following the live incarnation, refusals);
"obiectum absens et lacuna" (blob gone; middle segment gone; two
gone; blob and segment; `M` going down; `k` twice); "obiectum
mutatum" (blob byte; blob replaced by a sealed object of the SAME
length; snapshot byte; another snapshot sealed under the name;
segment byte; segment with its first act dropped, which only the
previous segment's name can show; header `k`; another segment's
text; everything damaged with a sample one short of the population:
exactly that many findings, all different); "acta comparata" (equal;
live acts past the end; `datum` changed at 7; `momentum` at 30; live
shorter; damaged segment; no stream, gap, no keyring; 250 differing
acts hit the cap); "status" (segment and snapshot times an hour
apart from the simulacrum's clock; keyring version 12 among 1, 3, 12
and a junk name; no keyring; empty bucket and unknown replica with a
plain reason; snapshot only; gap).

**TDD note.** Red at link first. On the first real run all five new
sections passed; the one crash before that was a 128-byte name
buffer in my test.

**Plants** (32 single-line faults; files restored identical). All 32
red in the end: 29 at once; 2 did not compile and were rewritten
(both red); 1 was GREEN and showed a real gap: nothing compared a
volume whose incarnation differs from its replica id, so "use the
replica id as the incarnation" passed. A comparison on a restored
and re-sealed volume was added and the plant is red. Four cases were
sharpened before the run because I expected their plants to be
equivalent (same-length fake blob, first act dropped, snapshot under
another name, exact finding counts).

## 2026-12-02 - plan 2 T9: the server says its incarnation; devices resync after a restore

Code change: two lines in `lib/communio_servus.c` (see its worklog).
Tests: "servus nominatur" in `probatio_communio_servus` gained a step
(after `arca_volumen_incarnationem_novare` both answers carry the new
id and not the replica id); `probatio_arca` gained "restitutio per
orbem" (Review Focus 5), now 19 sections, 1362 checks. It includes
`communio_orbis.h` next to `arca_orbis.h`: a real server in process,
two real clients over HTTP on the loopback, and the fake bucket.

**What "restitutio per orbem" does.** Devices A and B each make a
file (act + blob) and plain acts and sync. The server volume is
sealed. A makes one more act and syncs: the server and B have it.
The server is torn down, its volume closed, and a restore from the
bucket is opened in its place on the same port. Checked before any
device runs: same replica id, new incarnation, A's late act is NOT
there. Then both devices run: A's late act is on the server again;
neither device imported anything twice (their last `seq` is
unchanged); no error, not refused; each device's count of acts
accepted by the server grew by at least all its own acts (the
cursors went back to zero); A's blob is on the server with its
contents; the restored server then seals its own stream with a
snapshot and uploads no blob.

**Rulings.**
1. The first test lives in `probatio_communio_servus.c`, not in
   `probatio_arca.c` as the plan's file list says: that suite already
   has the HTTP helpers and the existing "servus" assertions. Cost if
   wrong: move twenty lines.
2. `arca_orbis.h` was not changed; the plan listed it. The two rigs
   compose as they are.
3. The devices in the test are plain `CommunioCliens` with acts and
   files, not pictor documents. The plan says "pictures drawn"; what
   is under test is the cursor reset and the re-push, which is below
   pictor. `./compile_tests.sh pictor` (27 suites) still passes.

**A limit this test made visible (for Fran).** The server's registry
tables are not acts. They come back as of the snapshot the restore
used. Sealing runs between snapshots carry acts and blobs only. So
after a restore, anything registered since the last snapshot (a new
device, a new member, a push token) is gone and must be redone;
acts are complete up to the last segment. In the test the devices
were registered before the first sealing run, whose snapshot holds
them. Options, none built: take a snapshot whenever the registry
changes; take one in every sealing run when the registry tables
changed since the last one; or accept it and say so in the tool's
restore output. Not decided here.

**Not tested.** A device that registered after the snapshot (it would
get 401 from the restored server: the client then stops for good,
"recusata"). A restore while a device is in the middle of a request.

**TDD.** Both tests red first for the right reason: the server step
answered the replica id; in the rig the late act never came back and
nothing was re-sent (3 of 53 checks failed).

**Plants.** Each of the two answers set back to the replica id, each
run against both suites: all four runs red. With only the bind
answer wrong the clients never settle (the two answers disagree, so
the cursors reset on every pull).

## 2026-12-02 - plan 2 T10: `bin/arca` and the smoke script

Full notes in `tools/arca.worklog.md`. In short: the commands live in
a new module, `include/arca_instrumentum.h` + `lib/arca_instrumentum.c`
(profile, result lines, the eight commands), tested in
`probationes/probatio_arca_instrumentum.c` against the fake bucket;
`tools/arca.c` is arguments, the horreum profile, standard input and
output. `tools/arca_fumus.sh` is written and has NOT been run.


## 2026-12-02 — whole-branch review of plan 2 and the fix pass

Reviewer: one fresh agent on Fable 5.2 over 9014e26ae..84f70f162, given
the spec, the plan (Review Focus), and these worklogs. It confirmed
three Criticals with probes against the fake bucket and listed five
Importants and seventeen Minors. Its "agree" list covers every ruling
not named below.

### Fixed (each test written first and seen red against the old code)

- **C1 — more than 5000 new blobs in one sealing window.** The act page
  (10000) and the blob page (5000) were read independently, so an act
  could land one segment BEFORE the blob it names; restore then refused
  the segment. T6 ruling 2 was only true when the blob page was not
  full. Fix: a full blob page is sealed as a blobs-only segment and the
  acts go with the first page that is not full. Test: section "massae
  ultra limitem segmenti" (5200 files in one transaction; default
  restore, segments-only restore, acta_comparare).
- **C2 — a volume whose history differs from the stream** (an older
  file put back, then grown past the bucket's M). The "went backwards"
  check only refused while the volume was behind. Fix: `_cauda_congruit`
  downloads the last segment on every run with a non-empty stream and
  compares its last act (all columns) and last blob with the volume;
  a blobs-only tail walks back to the last segment that has acts.
  Test: "volumen a rivo discedens".
- **C3 — "greatest incarnation = newest" trusted the clock at restore
  time.** Fix: restore lists the replica's incarnations and the new id
  must sort above all of them (`arca_volumen_incarnationem_novare_supra`:
  when the clock's ULID is not above, the time field of the greatest is
  taken and incremented; refuses past the end of ULID time or when the
  floor is not 26 Crockford signs). The sealer refuses to START a stream
  under an incarnation older than one the bucket already holds for the
  replica. Tests: "incarnatio supra omnes"; unit steps in
  probatio_arca_volumen "incarnatio".
- **I1 (b, c)** — blob content is hashed while it is spooled and a blob
  that does not match its `sigillum` stops the run before anything of
  it is uploaded; `arca_volumen_restituere_sine_imagine` and
  `restore ... -sine-imagine` rebuild from segments alone, and a
  refusal caused by a snapshot says so. Tests: "fons vitiosus",
  "restitutio sine imagine", tool suite.
- **I2** — the warning after a keyring walk-down now names
  `<arca>/claves/<n>` and says "newer phrase, or the object is damaged".
- **I3** — `verify` over the profile's volumes compares the live
  volume's incarnation with the one inspected; a difference is a
  finding (exit 1).
- **I4 (the silent part)** — a gap in `massae.rowid` made the sealer
  write a segment restore refuses; the sealer now applies restore's own
  count check and refuses.

Plants on the fixes: 15, all red in the end. One (time field not
incremented) was green at first: the test's floor had a random part
that the fresh ULID beat by luck; the floor is now `...ZZZ` and the
increment, the carry, the end of ULID time and an invalid floor have
unit steps. That plant also showed that only the incremented signs of
the floor were validated; now all 26 are.

### Rulings made in the fix pass

1. **C2 by download, not by a fingerprint in `<volumen>.arca`.** The
   reviewer suggested storing the last act's identity in the local
   record and downloading only when it is absent. I download the tail
   segment every run: the local record stays "a known point, never
   trusted", and the file format does not change. Cost: one GET per
   sealing run (the "nothing new" run is now one listing and one GET).
   If that cost matters, the fingerprint can be added later without
   changing the bucket.
2. **A tail segment that cannot be fetched or read now stops sealing.**
   Before, the sealer appended after it. Appending after a damaged
   segment only lengthens a stream restore refuses.
3. **C3 in the sealer only when the stream is empty.** A non-empty
   stream with a newer incarnation elsewhere is reported by `verify`
   (I3), not refused: refusing would stop the live server's backups
   because someone sealed a restore drill.
4. **I1 (a) not done**: opening the snapshot before upload has no test
   that can fail without fault injection inside the snapshot writer,
   and the writer is one transaction (T3). `-sine-imagine` is the way
   out if a snapshot is ever bad. Deferred.
5. **I4 narrowed.** A gap in `acta.seq`, `hora <= 0`, an empty `genus`
   and a single act over 16 MiB make every sealing run fail loudly with
   the same message; nothing wrong reaches the bucket. A pre-flight
   that names the offending row is deferred.
6. **I5 (kit, spec II.4) not built.** It was already an open question
   for Fran (where the kit copies live); `init` prints the arca id and
   the phrase only.
7. **Segments-only restore is not column-equal** (M4: `basis_replica`
   NULL comes back as `''`; M5: manifest time of imported acts). Known
   and stated in arca.h; `-sine-imagine` is the emergency path.

### Deferred minors (reviewer's numbering)

M1 temp-file modes before chmod; `opus` not required 0700. M2 no sweep
of leftovers after a real kill. M3 phrase copy in the keyring arena and
stdio buffers not wiped. M4, M5 as above. M6 restore stricter than
volumen on a corrupt file act. M7 four identity validators with three
rules, duplicated helpers, VIA_MAXIMA 512 vs 1024. M8 provider error
text verbatim in result lines. M9 `arca_situla_capere` without a size
cap. M10 a stray object under a far-future incarnation prefix becomes
"newest". M11 `phrasim_mutare` publishes the file's ring without
checking it contains the bucket's. M12 `volumen_aperire` migrates on
open, so a newer `bin/arca` would migrate the live file. M13 no
directory fsync after the final rename. M14 seal and snapshot share a
non-waiting lock. M15 smoke script never seals under master 2. M16 the
ruin test never restores from its 18 worlds; paging tested for
segments only. M17 `/tmp/arca_opus_*` left by aborted test runs.
Also: restore's "segmentum applicari nequit" does not name the missing
blob; a deleted LAST blob row would let SQLite reuse its rowid (nothing
deletes blobs today).

## 2026-12-08 — a locked bucket answers 409, not 412 (found in documentation, not yet probed)

Cloudflare's bucket-lock page says the lock check runs BEFORE
`If-None-Match`: a create-only PUT of an object that already exists
in a locked bucket fails with 409 `ObjectLockedByBucketPolicy`, not
412. Today `lib/horreum.c` maps only 412/`PreconditionFailed` to
`HORREUM_CONDITIO` (409 falls to `HORREUM_MALUM`), and
`lib/arca_situla.c` (lines 1154, 1325) accepts only `HORREUM_CONDITIO`
as "already there". So on the real (locked) bucket, re-putting a small
blob or keyring object that exists - a crash between blob and segment,
or the same blob in two volumina - would fail the sealing run for good.
The simulacrum has no lock, so no test sees it. For plan 3: probe it on
the 1-day-lock test bucket, then either map that 409 to "already
there" or HEAD before every create-only PUT. Also from that page: a
locked bucket refuses "completing uploads that started earlier" after a
rule change, and lifecycle deletes are blocked by the lock.
