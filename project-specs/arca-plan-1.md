# arca plan 1 (cipher, sealed object format, keyring, phrase) - Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.
> **House rule (Fran):** executed INLINE, one task per turn, Fran approves each before the next.

**Status: BUILT 2026-12-01** in quarta, Fran approving each task: T1 9d25875b5, T2 3dd0f5e81, T3 2415ac547, T4 4780f7b71, then one whole-branch review and its fix pass (worklog `lib/arca.worklog.md`). Not in main.

**Goal:** the pieces of `arca` that touch neither a volumen nor a bucket: a public ChaCha20-Poly1305 library, the keyring, the sealed object format, and the recovery phrase. After this plan the on-bucket format is fixed and proven by a committed golden object.

**Architecture:** four small pure libraries. `aead` wraps the vendored BearSSL primitives and TLS becomes its consumer. `arca_anulus` holds the keyring (masters, naming secret) and derives keys. `arca_forma` seals and opens one object chunk by chunk, with all randomness passed in so the format can be pinned byte for byte. `arca_phrasis` generates and reads the recovery phrase and seals the keyring under it. No network, no volumen, no reactor.

**Tech Stack:** C89 in Latin (latina.h), vendored BearSSL (`vendor/bearssl_amalgama.h`), `sigillum` (SHA-256, HMAC), `moneta` (`moneta_octeti_fortuiti`, `moneta_ulid`), `argon2id`, `piscina`, `chorda`, `credo`.

**Spec:** `project-specs/arca-spec.md` (APPROVED 2026-12-01): II.1 to II.4, III (aead, forma, anulus), IV.

## Calls made in this plan

- **C1 Files.** `include/aead.h` + `lib/aead.c`; `include/arca_anulus.h` + `lib/arca_anulus.c`; `include/arca_forma.h` + `lib/arca_forma.c`; `include/arca_phrasis.h` + `lib/arca_phrasis.c` + `lib/arca_verba.c` (the word list, a DATA file); tests `probationes/probatio_aead.c`, `_arca_anulus.c`, `_arca_forma.c`, `_arca_phrasis.c`; fixtures under `probationes/fixa/arca/`; one worklog `lib/arca.worklog.md`.
- **C2 Randomness is an argument in the core.** `arca_forma`'s sealing entry takes the 44 random bytes (object key 32, wrap vector 12) from the caller; a thin wrapper draws them from `moneta_octeti_fortuiti`. This is what lets a golden object be committed.
- **C3 The keyring is a plain struct**, at most LXIV masters, wiped with `arca_anulum_delere`. No heap.
- **C4 The keyring file is written raw** (open `O_EXCL | O_NOFOLLOW`, 0600, fsync, then rename over the old one), never through `filum`/`lectiones`, following `custodia_secretum_parare` (`lib/custodia.c:680-730`) including its per-site `<tolera>` marks for examen 96/97.
- **C5 Phrase check character** = Crockford symbol number `b & 31`, where `b` is the first byte of SHA-256 over `"arca/phrasis/1:"` + the seven characters + a space + the five words joined by single spaces.
- **C6 Phrase bits.** Ten random bytes: bytes 0-4 give the seven characters (the top 35 bits, 5 bits each), bytes 5-9 give the five words (one byte each, index into the list).
- **C7 Argon2id bounds on reading a kind-4 header:** `m_cost_kib` 8192..1048576, `t_cost` 1..16, `lanae` 1..4; outside these the header is refused before any memory is asked for. Written values: 65536, 3, 1. *(Tightened to 8192..262144 and 1..8 passes in the review fix pass, 2026-12-01: see worklog.)*
- **C8 RFC vectors are fetched, not typed.** RFC 8439 sections 2.8.2 and A.5 are taken from rfc-editor.org at task time into `probationes/fixa/arca/rfc8439.txt`, with the URL and date on its first line.

## Global Constraints

- C89, house flags; Latin identifiers; `i32`/`i64` UNSIGNED, `s32`/`s64` signed; Roman numerals; `nomen`/`per`/`casus`/`magnitudo`/`interior` never identifiers; chorda not NUL-terminated.
- New C files via `./silva/scribe.sh`; `git add -N` each new file before `silva.commissio`; `./silva/examen.sh` on every touched file; new Latin words go into `oratio/glossarium.stml` (the lint blocks otherwise).
- No secret (master, naming secret, object key, phrase, derived key) in any error text, log line, test output or fixture. Fixtures use keys made of counting bytes.
- Every buffer that held a secret and that the code owns is zeroed before return.
- All integers in the format big-endian. The format constants are those of spec II.3; a change to any of them, or to the word list, needs a new `forma` number.
- Tests follow `probationes/probatio_sigillum.c` (credo sections). Commit with `silva.commissio`; Fran approves each task.

## Review Focus

1. An object cut exactly at a chunk boundary (the last chunk missing) opens without complaint if only tags are checked -> T3 "truncatio in limite" must refuse it.
2. One object key used twice (a retry, or two objects from one call) breaks the cipher -> T3 "claves numquam iteratae": two seals of the same plain text share no key, vector or body bytes; the core refuses a second `incipere` on a live stream.
3. A hostile kind-4 header asks Argon2id for gigabytes -> T4 "caput hostile": refused by C7 bounds with no allocation.
4. The keyring file is a symlink, has mode 0644, or a crash happened while a master was being added -> T2 "filum": refused; after a simulated crash the old file still reads.
5. A phrase typed in lower case, with `O` for `0`, extra spaces, or words cut to three letters -> T4 "indulgentia": the same key; one wrong character or word -> refused by the check before Argon2id runs.

---

### Task 1: `aead` - ChaCha20-Poly1305 as a library; TLS consumes it

**Files:**
- Create: `include/aead.h`, `lib/aead.c`, `probationes/probatio_aead.c`, `probationes/fixa/arca/rfc8439.txt`, `lib/arca.worklog.md`
- Modify: `lib/tls13_recordum.c` (ChaCha20 branch of `_aead`, lines 95-125), `ludus_tessera/compile_probationes.sh` (hand source list names `tls13_recordum`)

**Interfaces:**
- Produces:
  - `#define AEAD_CLAVIS XXXII`, `AEAD_VECTOR XII`, `AEAD_SIGNUM XVI`
  - `vacuum aead_sigillare(constans i8* clavis, constans i8* vector, constans i8* aad, i32 aad_n, i8* data, i32 n, i8* signum);` in place.
  - `b32 aead_aperire(constans i8* clavis, constans i8* vector, constans i8* aad, i32 aad_n, i8* data, i32 n, constans i8* signum);` in place; constant-time tag compare; on FALSUM `data` is zeroed.

- [ ] **Step 1:** fetch RFC 8439 2.8.2 and A.5 into the fixture (C8).
- [ ] **Step 2: failing tests** in `probatio_aead.c`:
  - "vector 2.8.2": seal gives the RFC's ciphertext and tag; open gives the plain text back.
  - "vector A.5": open succeeds and gives the RFC's plain text.
  - "mutatio": for the 2.8.2 vector, flipping one bit in each of ciphertext (first, middle, last byte), tag, aad, key, vector -> `aead_aperire` FALSUM and `data` all zero.
  - "vacua": n = 0 with aad, and aad_n = 0 with data, round trip.
- [ ] **Step 3:** `./compile_tests.sh aead` -> Expected: FAIL (no library).
- [ ] **Step 4:** implement over `br_poly1305_ctmul_run` + `br_chacha20_ct_run` (as `lib/tls13_recordum.c:112`).
- [ ] **Step 5:** `./compile_tests.sh aead` -> Expected: PASS.
- [ ] **Step 6:** `tls13_recordum.c`: the ChaCha20 branch calls `aead_sigillare` / `aead_aperire`; AES-GCM branch untouched. Add `lib/aead.c` wherever a hand source list names `tls13_recordum.c`.
- [ ] **Step 7:** `./compile_tests.sh tls13`, `./compile_tests.sh http`, `./ludus_tessera/compile_probationes.sh` -> Expected: all pass, counts as before.
- [ ] **Step 8:** worklog; commit.

### Task 2: `arca_anulus` - keyring, derived keys, the 0600 file

**Files:**
- Create: `include/arca_anulus.h`, `lib/arca_anulus.c`, `probationes/probatio_arca_anulus.c`

**Interfaces:**
- Consumes: `moneta_octeti_fortuiti`, `moneta_ulid`, `sigillum_hmac`.
- Produces:
  - `#define ARCA_CLAVIS XXXII`, `ARCA_MAGISTRAE_MAXIMAE LXIV`, `ARCA_TITULUS_MASSAE_MENSURA LXV`
  - `nomen structura { character arca[MONETA_ULID_MENSURA]; i8 nomina[XXXII]; i32 numerus; i8 magistrae[ARCA_MAGISTRAE_MAXIMAE][XXXII]; } ArcaAnulus;` (masters are numbered 1..numerus)
  - `b32 arca_anulum_creare(ArcaAnulus* a);` - new id, naming secret, master 1.
  - `b32 arca_anulum_magistram_addere(ArcaAnulus* a);` - FALSUM if full or the random source fails (ring unchanged).
  - `chorda arca_anulum_scribere(constans ArcaAnulus* a, Piscina* p);` - the text of spec II.4, lower-case hex, `\n` line ends.
  - `b32 arca_anulum_legere(chorda textus, ArcaAnulus* a);` - strict: exact first line, masters in order 1..n with no gap, hex length exact, nothing after; on FALSUM `a` is wiped.
  - `b32 arca_anulum_clavem_involucri(constans ArcaAnulus* a, i32 numerus, i8* exitus);` - HMAC-SHA256(master, `"arca/involucrum/1"`); FALSUM if the number is not in the ring.
  - `vacuum arca_anulum_titulum_massae(constans ArcaAnulus* a, constans character* sigillum_hex, character* exitus);` - hex of HMAC-SHA256(naming secret, `"arca/massa/1:"` + the 64 hex characters).
  - `b32 arca_anulum_in_filum(constans ArcaAnulus* a, constans character* via);` (C4) and `b32 arca_anulum_ex_filo(constans character* via, ArcaAnulus* a);` - refuses a symlink, a non-regular file, any mode bit in 077.
  - `vacuum arca_anulum_delere(ArcaAnulus* a);`

- [ ] **Step 1: failing tests:**
  - "creare et iter": create, write, read back -> equal; two creations differ in id, naming secret and master.
  - "magistrae": add to II, III; text has them in order; adding at LXIV -> FALSUM, ring unchanged.
  - "lectio stricta": each of these refused and the struct left all zero: wrong first line, master 2 before 1, a gap (1 then 3), 63 hex characters, an upper-case hex digit, a trailing line, an empty text.
  - "claves derivatae": for a keyring of counting bytes, wrapping key and blob name equal values computed in the task with Python `hmac` (written into the test as constants, with the Python line in a comment); master 1 and 2 give different wrapping keys; number 0 and numerus + 1 -> FALSUM.
  - "filum" (Review Focus 4): write then read -> equal and `stat` mode is 0600; file chmod 0644 -> refused; a symlink to a good file -> refused; writing over an existing file replaces it; a leftover `<via>.novum` from a "crash" does not stop the next write and the old file reads until the rename.
- [ ] **Step 2:** `./compile_tests.sh arca_anulus` -> Expected: FAIL.
- [ ] **Step 3:** implement.
- [ ] **Step 4:** `./compile_tests.sh arca_anulus` -> Expected: PASS; `./silva/examen.sh lib/arca_anulus.c` -> ACCIPE.
- [ ] **Step 5:** worklog; commit.

### Task 3: `arca_forma` - the sealed object

**Files:**
- Create: `include/arca_forma.h`, `lib/arca_forma.c`, `probationes/probatio_arca_forma.c`, `probationes/fixa/arca/obiectum_aureum.bin`

**Interfaces:**
- Consumes: T1, T2.
- Produces:
  - `#define ARCA_CAPUT_MENSURA LXXVI`, `ARCA_FRUSTUM 1048576` (as a product of Roman numerals), `ARCA_FORTUITA_MENSURA XLIV`
  - `nomen enumeratio { ARCA_SEGMENTUM = I, ARCA_IMAGO, ARCA_MASSA, ARCA_ANULUS } ArcaGenus;`
  - `nomen structura { i8 clavis[XXXII]; i8 caput[ARCA_CAPUT_MENSURA]; i32 index; b32 vivus; b32 finitus; } ArcaRivus;`
  - `b32 arca_sigillare_incipere(ArcaRivus* r, constans ArcaAnulus* a, ArcaGenus genus, chorda titulus, constans i8* fortuita, i8* caput);` - kinds 1-3 only; uses the highest master; writes the 76 header bytes; FALSUM if `r` is live.
  - `b32 arca_sigillare_incipere_fortuito(ArcaRivus* r, constans ArcaAnulus* a, ArcaGenus genus, chorda titulus, i8* caput);` - draws the 44 bytes itself.
  - `i32 arca_sigillare_frustum(ArcaRivus* r, i8* data, i32 n, b32 ultimum);` - in place, `data` has room for n + XVI; n must be `ARCA_FRUSTUM` unless `ultimum`; returns n + XVI, or 0 on misuse (stream then dead).
  - `b32 arca_aperire_incipere(ArcaRivus* r, constans ArcaAnulus* a, chorda titulus, constans i8* caput, ArcaGenus* genus);`
  - `s32 arca_aperire_frustum(ArcaRivus* r, i8* data, i32 n, b32 ultimum);` - in place; returns the plain length or -1 (stream dead, `data` zeroed).
  - `b32 arca_caput_inspicere(constans i8* caput, ArcaGenus* genus, i32* magistra);` - no key needed.
  - `b32 arca_rivum_clave_parare(ArcaRivus* r, constans i8* clavis, constans i8* caput);` - a stream over a given key and header (kind 4, T4).
  - `vacuum arca_rivum_delere(ArcaRivus* r);`
  - `chorda arca_sigillare_totum(constans ArcaAnulus* a, ArcaGenus genus, chorda titulus, chorda planum, Piscina* p);` and `b32 arca_aperire_totum(constans ArcaAnulus* a, chorda titulus, chorda obiectum, Piscina* p, chorda* planum, ArcaGenus* genus);`

- [ ] **Step 1: failing tests:**
  - "iter": `totum` round trip at 0, 1, `ARCA_FRUSTUM` - 1, `ARCA_FRUSTUM`, `ARCA_FRUSTUM` + 1 and 3 * `ARCA_FRUSTUM` + 5 bytes; sealed size = 76 + n + 16 * chunks (one chunk when n = 0).
  - "rivus": the same sizes through `incipere` / `frustum` equal `totum` byte for byte when given the same 44 bytes.
  - "aureum": sealing a fixed 2.5 MiB pattern as `ARCA_MASSA` under a keyring of counting bytes, name `"a/massae/x"`, fixed 44 bytes, equals `obiectum_aureum.bin`; the test also rebuilds the first chunk by hand from `aead_sigillare` and the spec's layout and compares.
  - "truncatio in limite" (Review Focus 1): the 3-chunk object cut after chunk 2 -> the opener told `ultimum` on chunk 2 returns -1.
  - "ordo": chunks swapped, a chunk repeated, a chunk dropped -> -1.
  - "mutatio": one bit flipped in each header field and in a body byte -> refused at `incipere` or at the first chunk.
  - "titulus alius": opened under another name -> `incipere` FALSUM.
  - "magistra": sealed under master 2 opens with a ring holding 1 and 2; with a ring holding only 1 -> FALSUM; the header says 2.
  - "caput malum": wrong magic, `forma` 2, kind 0 and 5, chunk size not 1048576, non-zero reserved bytes -> FALSUM.
  - "claves numquam iteratae" (Review Focus 2): two `incipere_fortuito` of the same plain text share no 16-byte run in header bytes 16..75 or in the body; a second `incipere` on a live stream -> FALSUM; `frustum` after the last chunk -> 0 / -1.
  - "usus malus": a non-last chunk shorter than `ARCA_FRUSTUM` -> 0; kind `ARCA_ANULUS` through `arca_sigillare_incipere` -> FALSUM.
- [ ] **Step 2:** `./compile_tests.sh arca_forma` -> Expected: FAIL.
- [ ] **Step 3:** implement; generate the golden file once with the test's own fixed inputs and commit it.
- [ ] **Step 4:** `./compile_tests.sh arca_forma` -> Expected: PASS.
- [ ] **Step 5:** worklog (the layout table, and how the golden file was made); commit.

### Task 4: `arca_phrasis` - the phrase, and the keyring sealed under it

**Files:**
- Create: `include/arca_phrasis.h`, `lib/arca_phrasis.c`, `lib/arca_verba.c`, `probationes/probatio_arca_phrasis.c`

**Interfaces:**
- Consumes: T2, T3, `argon2id_computare`, `sigillum_computare`.
- Produces:
  - `#define ARCA_PHRASIS_MENSURA LXIV` (canonical form with its terminator), `ARCA_VERBA_NUMERUS CCLVI`
  - `externus constans character* constans ARCA_VERBA[ARCA_VERBA_NUMERUS];` - lower-case a-z, three to eight letters, 256 different first three letters, sorted.
  - `vacuum arca_phrasim_ex_octetis(constans i8* decem, character* exitus);` - C5, C6; canonical form `XXXXXXXX verbum verbum verbum verbum verbum`.
  - `b32 arca_phrasim_generare(character* exitus);`
  - `b32 arca_phrasim_normare(chorda scripta, character* exitus);` - forgiving input of spec II.4; FALSUM if the shape is wrong, a word is unknown, or the check character fails.
  - `chorda arca_phrasim_monstrare(constans character* canonica, Piscina* p);` - the display form `XXXX-XXXX verbum ...`.
  - `chorda arca_anulum_sigillare(constans ArcaAnulus* a, constans character* canonica, constans i8* sal, Piscina* p);` - a kind-4 object (salt 32 bytes, C7 written values).
  - `b32 arca_anulum_aperire(chorda obiectum, chorda scripta, ArcaAnulus* a, Piscina* p);`

- [ ] **Step 1:** draft the 256 words and **show the list to Fran before anything depends on it**.
- [ ] **Step 2: failing tests:**
  - "verba": 256 entries, sorted, each a-z of length 3..8, 256 distinct first three letters.
  - "ex octetis": ten zero bytes and ten 0xFF bytes give the expected characters and the first and last word; the check character matches C5 computed in the task with Python `hashlib` (constant in the test).
  - "generare": 200 generated phrases all pass `normare` unchanged and are pairwise different.
  - "indulgentia" (Review Focus 5): for one fixed phrase, each of these normalises to the same canonical text: lower case; `XXXX-XXXX`; `O` for `0`, `I` and `L` for `1`; tabs and double spaces; every word cut to its first three letters; words in upper case.
  - "recusatio": one character changed, one word swapped for another list word, four words, six words, a ninth character, a word not in the list -> FALSUM.
  - "anulus sub phrasi": seal then open with the phrase in a forgiving spelling -> equal ring; a different valid phrase -> FALSUM and the ring all zero; the old phrase does not open a ring re-sealed under a new one; the object's header says kind 4 and master 0.
  - "caput hostile" (Review Focus 3): `m_cost_kib` 4194304, `t_cost` 0, `lanae` 9 -> FALSUM, and the test piscina's use shows no allocation was made.
  - "sine secreto": the sealed object contains none of: the phrase text, any master, the naming secret (substring search).
- [ ] **Step 3:** `./compile_tests.sh arca_phrasis` -> Expected: FAIL.
- [ ] **Step 4:** implement.
- [ ] **Step 5:** `./compile_tests.sh arca` -> Expected: the three arca suites pass; `./compile_tests.sh aead` passes.
- [ ] **Step 6:** worklog; commit.

---

## After the last task

Whole-branch review by a fresh reviewer (most capable model), one fix pass, then the report to Fran with rulings and deferred minors. Merging into main waits for Fran's word; plan 2 (`arca-plan-2.md`) is written after this plan's format is in main.
