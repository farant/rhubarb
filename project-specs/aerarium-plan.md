# aerarium (the house vault, slice 1) and R2 provisioning - Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.
> **House rule (Fran):** executed INLINE, one task per turn, Fran approves each before the next.

**Status: PROPOSITUM 2026-12-08**, awaiting Fran's reading before Task 1. Worktree quarta. The name `aerarium` (treasury) is a working name: Fran may rename it before Task 1.

**Goal:** a powerful credential can sit on disk sealed under a phrase, and be handed to exactly one command per unlock without Claude or any file ever holding it in the clear; and its first consumer creates R2 buckets with their lock rules and reads the settings back.

**Architecture:** three layers. `aerarium` is the sealed store: one small file holds the store key wrapped under the phrase (Argon2id), and each secret is its own file sealed under a key derived from the store key. `bin/aerarium` reads the phrase from the terminal with echo off and runs one command with the secret on its standard input. `r2_gubernatio` is a pure core that builds and reads Cloudflare REST calls for buckets and lock rules, and `bin/r2_situla` drives it from a description file, taking its token from standard input.

**Tech Stack:** C89 in Latin; `aead`, `argon2id`, `sigillum` (HMAC-SHA256), `moneta` (randomness), `processus`, `pseudoterminale` (tests), `http` + `HttpVectura`, `json`, `stml`, `filum`; tests with `credo`.

**Spec:** none of its own. The design section below carries it, as agreed with Fran in conversation 2026-12-08. It is slice 1 of the vault scoped in `project-specs/villa-spec.md` section IX and `project-specs/villa-interview.md` round 2.

## Design

### What this slice is, and what it leaves

The vault in villa-spec IX has five parts: a private encrypted store, an ssh-agent style daemon, per-project manifests of required secrets, access scoped by process name, and "opaque use" (Claude wields a secret without seeing it).

This slice builds the **store** and **opaque use**. Fran, 2026-12-08, on the one-command unlock: "yes, i think that's a good design".

Left for later slices, and the format is chosen so they need no change to it:
- the daemon (it would hold the store key in memory and serve the same files);
- manifests and the "does this machine have what this project needs" check;
- scoping by process name;
- moving the existing `~/.rhubarb/**/*.clavis` files in, and teaching horreum and others to read from the store.

One change from villa-spec IX: it names Monocypher for the crypto. The house now has its own `aead` and `argon2id` (from arca), so no outside code is used.

### The store

```
~/.rhubarb/aerarium/            directory, mode 0700
    claustrum                   the store key, wrapped under the phrase
    <titulus>.secretum          one sealed secret per file, mode 0600
```

- The **phrase** is chosen by Fran and typed twice at `condere`. At least 12 characters. It is the only thing to remember; losing it loses the store, so every secret in it must be one that can be made again at its provider.
- The **store key** is 32 random bytes made at `condere`. Changing the phrase rewrites `claustrum` only.
- A **titulus** is 1 to 64 characters of `a-z 0-9 . _ -`, not starting with a dot or a hyphen (a leading hyphen would read as a flag of the tool; added in Task 2).
- A **secret** is 1 to 65536 bytes, stored and delivered byte for byte.

### File formats

Both files are a fixed header followed by sealed bytes and a 16-byte tag. The whole header is the AEAD's associated data, so no header field can be altered.

`claustrum` (96-byte header, then 32 sealed bytes, then the tag):

```
 0  VIII  "AERARIUM"
 8  IV    forma = 1
12  IV    genus = 1
16  XXXII sal
48  IV    m_cost_kib        written 65536
52  IV    t_cost            written 3
56  IV    lanae             written 1
60  XXXVI 0
```

Key = Argon2id(phrase, sal), 32 bytes; vector all zero (the salt is fresh for every write, so the pair is never reused). The reader refuses parameters outside `m_cost_kib` 8192..262144, `t_cost` 1..8, `lanae` 1..4 before allocating anything (the same reader bounds as `arca_phrasis.h`).

`<titulus>.secretum` (144-byte header, then the sealed secret, then the tag):

```
 0  VIII  "AERARIUM"
 8  IV    forma = 1
12  IV    genus = 2
16  XXXII sal
48  IV    mensura of the secret
52  IV    mensura of the titulus
56  LXIV  titulus, zero padded
120 XXIV  0
```

Key = HMAC-SHA256(store key, "aerarium/secretum/1:" + sal); vector all zero. Because the titulus is inside the authenticated header and the reader is told which titulus it expects, a file copied over another name does not open.

Numbers are big-endian. Readers are strict: exact length for the stated sizes, zero padding really zero, nothing after the tag.

### The tool

```
aerarium condere                      make the store (phrase typed twice)
aerarium ponere TITULUS [-ex-filo VIA] [-renovare]
aerarium enumerare                    names; needs no phrase
aerarium aperire TITULUS -- MANDATUM [ARGUMENTA...]
aerarium phrasim                      change the phrase
aerarium delere TITULUS
```

- The phrase is always read from `/dev/tty` with echo off, never from standard input. No terminal means refusal.
- `ponere` reads the secret from `/dev/tty` with echo off (one line, the newline dropped), or from a file with `-ex-filo` (refused if it is a symlink or wider than 0600). An existing titulus is refused without `-renovare`. At the prompt the terminal itself hands over at most 1023 bytes in a line (beyond that it delivers nothing and the tool seems to hang), so a longer secret goes in with `-ex-filo`; so does anything pasted, since a paste at an echo-off prompt proved fragile (2026-12-12).
- `aperire` opens the secret and runs the command with **the secret as the whole of its standard input**. The command's output and error go straight to the caller's. The secret is never in an argument, the environment or a file.
- **No verb prints a secret.** `aperire T -- cat` would, and that is accepted: the tool protects the secret at rest and makes every use an act of Fran's, it does not police the command Fran chooses to run.
- Exit codes: 0 done, 1 failed, 2 misuse. For `aperire`: the command's own exit code if it ran; **125** if aerarium failed before starting it (wrong phrase, damaged file, command not found).
- `-radix DIR` overrides the store directory (tests; default `~/.rhubarb/aerarium`).

How Claude uses it: Claude writes the command, Fran runs `aerarium aperire ... -- command` in a terminal and types the phrase, Claude reads the command's output. The `!` prefix in Claude Code gives no terminal (tried 2026-12-09: the tool refuses), so Fran runs it in another pane with `| tee <file>`; the prompt goes to `/dev/tty`, so piping the output works.

### R2 provisioning

A description file, holding no secret, kept outside the repository (`~/.rhubarb/r2/<titulus>.stml`):

```
<r2 rationarium="ACCOUNT ID">
  <situla titulus="arca-proba" iurisdictio="default" locus="enam">
    <sera dies="1"/>
  </situla>
  <situla titulus="domus-arca" iurisdictio="default" locus="enam">
    <sera perpetua="verum"/>
  </situla>
</r2>
```

```
r2_situla condere VIA      token on standard input; create what is missing
r2_situla inspicere VIA    token on standard input; read and compare only
```

- `condere`, per bucket: read it; create it if absent (storage class Standard); if it has no lock rule, set the described one; then read the bucket and its rules back and print one line per bucket.
- **It never deletes a bucket and never removes, shortens or replaces a lock rule.** A bucket whose rules differ from the description is reported and left alone (exit 1). Cloudflare's call replaces the whole rule list, so the tool sends it only when the list read back is empty.
- `inspicere` makes no change: it prints the same lines and exits 1 on any difference.
- The token is read from standard input to its end, surrounding white space dropped. It appears in the `Authorization` header and nowhere else.

Cloudflare calls used (read in Cloudflare's documentation 2026-12-08):
- `POST /client/v4/accounts/<id>/r2/buckets`, body `{"name","locationHint","storageClass"}`, header `cf-r2-jurisdiction`.
- `GET /client/v4/accounts/<id>/r2/buckets/<name>`.
- `PUT /client/v4/accounts/<id>/r2/buckets/<name>/lock`, body `{"rules":[{"id","enabled","prefix","condition":{"type":"Age","maxAgeSeconds":N}}]}` or `{"type":"Indefinite"}`.
- `GET /client/v4/accounts/<id>/r2/buckets/<name>/lock`.
- Token needed: R2 "Admin Read & Write" (permission group "Workers R2 Storage Write").

## Calls made in this plan

- **C1 Files.** `include/aerarium.h` + `lib/aerarium.c`; `tools/aerarium.c`, `tools/aerarium_struere.sh`; `include/r2_gubernatio.h` + `lib/r2_gubernatio.c`; `tools/r2_situla.c`, `tools/r2_situla_struere.sh`; tests `probationes/probatio_aerarium.c`, `probatio_aerarium_instrumentum.c`, `probatio_r2_gubernatio.c`; worklogs `lib/aerarium.worklog.md`, `lib/r2_gubernatio.worklog.md`; two `actio` entries in `aedificatio.stml` modelled on `arca` (line 194).
- **C2 A store key between phrase and secrets**, instead of sealing each secret under the phrase. One Argon2id per unlock, a phrase change that touches one file, and one key for a future daemon to hold.
- **C3 The secret travels on standard input.** `processus` gains two options: `introitus` (bytes written to the child's standard input, which is then closed) and `effusio_hereditata` (the child keeps the parent's output and error; nothing is captured).
- **C4 Raw file access for sealed files**, as `arca_anulum_in_filum` does it: `<via>.novum` with `O_EXCL | O_NOFOLLOW`, mode 0600, `fsync`, then `rename` (or `link` where an existing file must not be replaced: `condere`, and `ponere` without `-renovare`). Never through `filum` or `lectiones` (examen 96 `tolera` with cause).
- **C5 Memory.** Phrase, store key, derived keys and the opened secret live in fixed buffers that are zeroed before return; Argon2id runs in its own short-lived piscina. The tool sets `RLIMIT_CORE` to 0 first.
- **C6 `_cum` variants** (caller-given salt and Argon2id parameters) exist for tests and golden bytes only; production code calls the entry points that draw their own randomness. Tests use 8192 KiB and 1 pass to stay fast.
- **C7 One phrase attempt per run.** A wrong phrase is exit 1 (125 for `aperire`).
- **C8 `r2_gubernatio` is pure**: it builds an `HttpPetitio` and reads an `HttpResponsum`; the tool executes through an `HttpVectura`, so tests run against a scripted vectura with no network.

## Global Constraints

- C89, house flags, Latin identifiers with no abbreviations (run `./oratio/compile_probationes.sh vocabula` before every commit; a new word gets a glossary entry or another name); `i32`/`i64` UNSIGNED; chorda not NUL-terminated; new C files via `./silva/scribe.sh`; `git add -N` before `silva.commissio`; `./silva/examen.sh` on every touched file.
- **Run each new test and watch it fail before writing the code it tests.**
- No secret (phrase, store key, derived key, secret, token) in any error, log line, result line, argument, environment variable, temporary file or fixture. Fixtures use counting-byte keys and invented tokens.
- No dependency from `aerarium` on any `arca_*` file, and none the other way.
- All tests offline. The live Cloudflare run is Task 8 and happens only on Fran's word.
- Commit with `silva.commissio`; plants with `silva.planta` on each task; Fran approves each task.

## Review Focus

1. A wrong phrase, a file cut short, one flipped byte anywhere, or a secret file copied over another name -> refusal with a fixed sentence that names neither file nor titulus (as built: naming nothing is the safer message; the plan first said "names the file"), no bytes of plain text returned, and for `aperire` the command is never started -> T1 "claustrum laesum", T2 "secretum laesum", T5 "mandatum non incipit".
2. The secret leaking sideways: into the child's arguments or environment, an error line, a leftover file in the store or the temporary directory -> none -> T5 "nihil effluit" (the child prints its arguments and environment; every output and every file in the store directory is searched for the secret's bytes).
3. A crash while writing (`ponere -renovare`, `phrasim`) -> the old file opens with the old phrase, a stale `.novum` is cleaned on the next write -> T3 "scriptura interrupta".
4. A command that never reads its input, or exits before the secret is written -> aerarium is not killed by `SIGPIPE` and returns the command's exit code -> T4 "infans non legit", T5 "codex infantis".
5. A bucket that already exists with other lock rules, or a Cloudflare answer that is an error, not JSON, or missing a field -> nothing is changed, the difference or the error is named, and the token is in no message -> T6 "responsa mala", T7 "sera numquam laxatur".

---

### Task 1: `aerarium` - the store key under a phrase

**Files:** Create `include/aerarium.h`, `lib/aerarium.c`, `probationes/probatio_aerarium.c`, `lib/aerarium.worklog.md`. Modify `project-specs/villa-spec.md` section IX (two lines: slice 1 is this plan; crypto is the house's own).

**Interfaces:**
- Consumes: `aead_sigillare` / `aead_aperire` (`include/aead.h`), `argon2id_computare` (`include/argon2id.h`), `moneta_octeti_fortuiti` (`include/moneta.h:51`).
- Produces:
  - `#define AERARIUM_CLAVIS XXXII`, `AERARIUM_SAL XXXII`, `AERARIUM_CLAUSTRUM_MENSURA CXLIV` (96 + 32 + 16), `AERARIUM_PHRASIS_MINIMA XII`, the Argon2id written values and reader bounds from the design.
  - `b32 aerarium_claustrum_sigillare(constans i8* clavis_aerarii, constans i8* phrasis, i32 phrasis_n, i8* exitus);` - draws its own salt; writes `AERARIUM_CLAUSTRUM_MENSURA` bytes; FALSUM (exitus zeroed) if the phrase is shorter than the minimum or randomness fails.
  - `b32 aerarium_claustrum_sigillare_cum(constans i8* clavis_aerarii, constans i8* phrasis, i32 phrasis_n, constans i8* sal, i32 memoria, i32 transitus, i8* exitus);` - tests only.
  - `b32 aerarium_claustrum_aperire(constans i8* claustrum, i32 n, constans i8* phrasis, i32 phrasis_n, i8* clavis_aerarii);` - FALSUM leaves `clavis_aerarii` zeroed.

- [ ] **Step 1: failing tests:** "iter" (seal with `_cum`, open, the key equals); "forma fixa" (counting-byte key, phrase "phrasis probationis", counting salt, 8192 KiB, 1 pass -> the 144 bytes equal a hex block written in the test; header fields at the stated offsets); "sal novus" (two calls of the plain entry give different bytes and both open); "phrasis falsa" (one changed character -> FALSUM, key all zero); "claustrum laesum" (each refused, key zero: every single byte flipped in turn; length 143 and 145; magic, forma 2, genus 2; non-zero padding); "fines lectoris" (m_cost 4096, m_cost 524288, t_cost 0, t_cost 9, lanae 5 -> refused before any Argon2id work: the test's piscina shows no large allocation); "phrasis brevis" (11 characters -> FALSUM).
- [ ] **Step 2:** `git add -N` the new files; `./compile_tests.sh 'probatio_aerarium.c'` -> Expected: FAIL (link).
- [ ] **Step 3:** implement.
- [ ] **Step 4:** `./compile_tests.sh 'probatio_aerarium.c'` -> Expected: PASS. Word lint and examen clean.
- [ ] **Step 5:** villa-spec note; worklog; commit.

### Task 2: `aerarium` - one sealed secret

**Files:** Modify `include/aerarium.h`, `lib/aerarium.c`, `probationes/probatio_aerarium.c`.

**Interfaces:**
- Consumes: Task 1's constants; `sigillum_hmac` (`include/sigillum.h`).
- Produces:
  - `#define AERARIUM_SECRETUM_MAXIMUM 65536`, `AERARIUM_TITULUS_MAXIMUS LXIV`, `AERARIUM_SECRETI_CAPUT CXLIV`.
  - `b32 aerarium_titulus_validus(chorda titulus);`
  - `chorda aerarium_secretum_sigillare(constans i8* clavis_aerarii, chorda titulus, constans i8* secretum, i32 n, Piscina* p);` - header + sealed bytes + tag; empty chorda on a bad titulus, `n` of 0 or over the maximum, or failed randomness.
  - `chorda aerarium_secretum_sigillare_cum(constans i8* clavis_aerarii, chorda titulus, constans i8* secretum, i32 n, constans i8* sal, Piscina* p);` - tests only.
  - `b32 aerarium_secretum_aperire(constans i8* clavis_aerarii, chorda titulus_exspectatus, chorda sigillatum, i8* exitus, i32 capacitas, i32* n);` - FALSUM zeroes `exitus` for its whole `capacitas`.

- [ ] **Step 1: failing tests:** "iter" (1 byte; 300 bytes with NUL, newline and 0xFF; exactly 65536 bytes); "forma fixa" (golden hex for a 5-byte secret under the counting key and salt); "titulus ligatus" (sealed as "alpha", opened expecting "beta" -> FALSUM; and a file whose header titulus was edited to "beta" -> FALSUM); "secretum laesum" (every header byte and three body bytes flipped in turn; cut by one byte; one byte appended; `mensura` in the header raised and lowered -> each FALSUM, `exitus` zero); "clavis aliena" (another store key -> FALSUM); "tituli" (accepted: `a`, `cloudflare-admin`, `x.y_z-9`, 64 characters; refused: empty, 65 characters, `.x`, `A`, `a b`, `a/b`, `é`); "capacitas" (buffer smaller than the secret -> FALSUM, nothing written beyond it).
- [ ] **Step 2:** `./compile_tests.sh 'probatio_aerarium.c'` -> Expected: FAIL (link).
- [ ] **Step 3:** implement.
- [ ] **Step 4:** -> Expected: PASS.
- [ ] **Step 5:** worklog; commit.

### Task 3: `aerarium` - the store on disk

**Files:** Modify `include/aerarium.h`, `lib/aerarium.c`, `probationes/probatio_aerarium.c`.

**Interfaces:**
- Consumes: Tasks 1 and 2; the write pattern of `arca_anulum_in_filum` (`lib/arca_anulus.c`).
- Produces:
  - `nomen enumeratio { AERARIUM_BENE = 0, AERARIUM_ABEST, AERARIUM_IAM_ADEST, AERARIUM_PHRASIS, AERARIUM_PHRASIS_BREVIS, AERARIUM_LAESUM, AERARIUM_MODUS, AERARIUM_TITULUS, AERARIUM_MENSURA, AERARIUM_SYSTEMA } AerariumExitus;` (`PHRASIS_BREVIS` and `MENSURA` added in Task 3.)
  - `constans character* aerarium_exitus_nomen(AerariumExitus e);` - a fixed Latin sentence per value, no path and no secret.
  - `AerariumExitus aerarium_condere(constans character* radix, constans i8* phrasis, i32 phrasis_n);` - makes the directory 0700 and `claustrum`; `IAM_ADEST` if `claustrum` exists.
  - `AerariumExitus aerarium_reserare(constans character* radix, constans i8* phrasis, i32 phrasis_n, i8* clavis_aerarii);`
  - `AerariumExitus aerarium_ponere(constans character* radix, constans i8* clavis_aerarii, chorda titulus, constans i8* secretum, i32 n, b32 renovare);`
  - `AerariumExitus aerarium_capere(constans character* radix, constans i8* clavis_aerarii, chorda titulus, i8* exitus, i32 capacitas, i32* n);`
  - `AerariumExitus aerarium_enumerare(constans character* radix, Xar** tituli, Piscina* p);` - Xar of `chorda`, sorted; needs no key.
  - `AerariumExitus aerarium_delere(constans character* radix, chorda titulus);`
  - `AerariumExitus aerarium_phrasim_mutare(constans character* radix, constans i8* vetus, i32 vetus_n, constans i8* nova, i32 nova_n);`

- [ ] **Step 1: failing tests:** "condere" (directory 0700, `claustrum` 0600; a second `condere` -> `IAM_ADEST`, file unchanged); "ponere et capere" (three secrets back byte for byte; `enumerare` lists them sorted and skips `claustrum` and stray files); "renovare" (existing titulus refused without it, replaced with it); "delere" (gone from the list; deleting an absent one -> `ABEST`); "phrasis mutata" (old phrase now `PHRASIS`, new one opens, every secret still opens, secret files byte-identical before and after); "recusationes" (`claustrum` or a secret file with mode 0644 -> `MODUS`; a symlink in place of either -> `MODUS`; store directory 0755 -> `MODUS`; no store -> `ABEST`); "scriptura interrupta" (a `.novum` file left beside `claustrum` and beside a secret, holding garbage: the originals still open, and the next write succeeds and leaves no `.novum`); "nihil planum in disco" (after all of the above, no file under the store directory contains the bytes of any secret or of the phrase).
- [ ] **Step 2:** FAIL. **Step 3:** implement. **Step 4:** PASS; examen on `lib/aerarium.c` shows only the tolerated raw-file sites, each with its cause.
- [ ] **Step 5:** worklog (why raw writes; the `.novum` rule); commit.

### Task 4: `processus` - feeding a child and leaving its output alone

**Files:** Modify `include/processus.h`, `lib/processus_posix.c`, `probationes/probatio_processus.c`.

**Interfaces:**
- Produces, as two new fields at the END of `ProcessusOptiones` (existing callers `memset` the struct, so they are unaffected):
  - `chorda introitus;` - when `datum` is not NIHIL: the child's standard input is a pipe, these bytes are written to it and it is closed. At most 1 MiB, `PROCESSUS_INTROITUS_MAXIMUS` (larger -> `PROCESSUS_ERROR_ARGUMENTA`, nothing started). The plan first said 65536; raised in Task 4 because 64 KiB always fits an empty pipe in one write, so the tests could not reach the partial-write and reader-gone paths. A child that closes its input early is not an error, and the parent is not killed by `SIGPIPE`.
  - `b32 effusio_hereditata;` - the child keeps the parent's standard output and error; `effusio` and `erratum` in the result are empty.

- [ ] **Step 1: failing tests:** "introitus" (`cat` with 3 bytes, with 65536 bytes containing NULs -> `effusio` equals the input); "introitus vacuus" (a zero-length chorda with non-NIHIL `datum` -> the child sees end of input at once); "infans non legit" (`true`, and `sh -c 'exit 7'`, each given 65536 bytes -> the run returns, `codex_exitus` 0 and 7, the test process is alive); "nimis magnum" (65537 bytes -> refused, nothing started); "effusio hereditata" (the test redirects its own standard output to a file around the call; the child's text lands in that file and `effusio` is empty); "sine optionibus" (existing behaviour unchanged: the child still inherits the parent's input when `introitus.datum` is NIHIL).
- [ ] **Step 2:** `./compile_tests.sh processus` -> Expected: FAIL (compile: no such field).
- [ ] **Step 3:** implement in the child-setup and the shared loop; no second loop.
- [ ] **Step 4:** `./compile_tests.sh processus` -> Expected: PASS; and the suites that lean on processus still pass (`./compile_tests.sh fabrica`, `credo`).
- [ ] **Step 5:** worklog entry in `lib/processus.worklog.md`; commit.

### Task 5: `bin/aerarium` - the tool

> **As built (2026-12-09):** the tool's logic is in `include/aerarium_instrumentum.h` + `lib/aerarium_instrumentum.c` (`aerarium_instrumentum_currere`, and the terminal reader), and `tools/aerarium.c` is only `principale`. The test runs itself as the tool on a pseudo-terminal instead of running `bin/aerarium`, so it cannot pass against a stale binary. `enumerare` prints names only (no dates).

**Files:** Create `tools/aerarium.c`, `tools/aerarium_struere.sh`, `probationes/probatio_aerarium_instrumentum.c`. Modify `aedificatio.stml` (actio `aerarium`), `include/aerarium.h` + `lib/aerarium.c` (the terminal reader).

**Interfaces:**
- Consumes: Task 3's store functions; Task 4's options; `pseudoterminale_posix_creare` (`include/pseudoterminale.h:124`) in tests.
- Produces:
  - `b32 aerarium_ex_terminali_legere(constans character* via_terminalis, constans character* monitum, i8* exitus, i32 capacitas, i32* n);` - opens the given terminal path (the tool passes `/dev/tty`), prints the prompt there, turns echo off, reads one line, restores the terminal settings on every path including a signal, drops the line end. FALSUM if it is not a terminal.
  - The six verbs and exit codes of the design section; usage on a bad invocation (exit 2).

- [ ] **Step 1: failing tests** (each runs the built tool on a pseudoterminal with `-radix` in a scratch directory): "condere" (two matching phrases -> exit 0; mismatch -> exit 1, no store; 11 characters -> exit 1); "phrasis non resonat" (the bytes typed never come back on the pseudoterminal); "ponere et aperire" (`ponere t`, then `aperire t -- cat` -> the output is the secret, exit 0); "ex filo" (`-ex-filo` with a 0600 file works; 0644 or a symlink refused); "codex infantis" (`aperire t -- sh -c 'exit 7'` -> 7); "mandatum non incipit" (wrong phrase, damaged secret file, unknown titulus, command not found -> exit 125 each, and a marker file the command would have created does not exist); "nihil effluit" (the command is `sh -c 'echo "$@"; env' x`: neither its output, nor the tool's error output, nor any file under the scratch directory holds the secret, except the command's standard input which the test reads separately); "sine terminali" (run with no controlling terminal -> exit 1 naming the cause, even when the phrase is offered on standard input); "enumerare" (no phrase prompt appears); "phrasim" and "delere" (end to end); "usus" (no verb, unknown verb, `aperire` without `--` -> exit 2).
- [ ] **Step 2:** `./compile_tests.sh aerarium_instrumentum` -> Expected: FAIL (no binary).
- [ ] **Step 3:** implement; `./tools/aerarium_struere.sh`.
- [ ] **Step 4:** -> Expected: PASS. `bin/fabrica iudicare` knows the new action.
- [ ] **Step 5:** worklog (how Fran and Claude use it together; the `!` prefix question once Fran has tried it); commit.

### Task 6: `r2_gubernatio` - Cloudflare calls for buckets and lock rules

> **As built (2026-12-09):** a fourth rule kind `R2_SERA_ALIA` for a rule read back that the tool does not describe (`Date`, an unknown type, an `Age` that is not whole days in 1..36500): reading it succeeds and it never matches. `R2SitulaStatus` also carries `titulus`, `R2Regula` also carries `identitas`. Two validators are public: `r2_rationarium_validum`, `r2_titulus_validus` (3..63, no hyphen first or last). The four request builders return NIHIL on a bad account id, bucket name, jurisdiction, location or token (the token must be 1..4096 bytes of 0x21..0x7E). `iurisdictio` is required in the description. Stripping the token from a JSON error message that echoed it is left to `r2_condere` (Task 7), which has the token.

**Files:** Create `include/r2_gubernatio.h`, `lib/r2_gubernatio.c`, `probationes/probatio_r2_gubernatio.c`, `lib/r2_gubernatio.worklog.md`.

**Interfaces:**
- Consumes: `http_petitio_creare`, `http_petitio_caput_addere`, `http_petitio_corpus_ponere_chorda`, `http_petitio_visus` (`include/http.h`); `json.h`.
- Produces:
  - `nomen enumeratio { R2_SERA_NULLA = 0, R2_SERA_DIES, R2_SERA_PERPETUA } R2SeraGenus;`
  - `nomen structura { R2SeraGenus genus; i32 dies; } R2Sera;`
  - `nomen structura { chorda titulus; chorda iurisdictio; chorda locus; R2Sera sera; } R2Situla;`
  - `nomen structura { chorda rationarium; Xar* situlae; } R2Descriptio;`
  - `b32 r2_descriptionem_legere(chorda stml, R2Descriptio* d, chorda* causa, Piscina* p);` - strict: account id 32 hex; bucket names 3..63 of `a-z 0-9 -`; `iurisdictio` one of `default`, `eu`, `us`; `locus` one of Cloudflare's six hints or absent; exactly one `<sera>` per bucket, with `dies` 1..36500 or `perpetua="verum"`; unknown attributes or elements refused by name.
  - `HttpPetitio* r2_petitio_situlam_legere(chorda rationarium, constans R2Situla* s, chorda signum, Piscina* p);`
  - `HttpPetitio* r2_petitio_situlam_creare(...same...);`
  - `HttpPetitio* r2_petitio_seram_legere(...same...);`
  - `HttpPetitio* r2_petitio_seram_ponere(...same...);` - one rule, id `aerarium-sera`, enabled, empty prefix, `Age` with `maxAgeSeconds = dies * 86400` or `Indefinite`.
  - `nomen structura { b32 adest; chorda locus; chorda iurisdictio; chorda classis; } R2SitulaStatus;`
  - `b32 r2_responsum_situlae(constans HttpResponsum* r, R2SitulaStatus* status, chorda* causa, Piscina* p);` - 404 is `adest` FALSUM with VERUM returned; any other failure FALSUM with Cloudflare's error code and message in `causa`.
  - `b32 r2_responsum_serae(constans HttpResponsum* r, Xar** regulae, chorda* causa, Piscina* p);` - Xar of `nomen structura { chorda prefixum; b32 activa; R2Sera sera; } R2Regula`.
  - `b32 r2_sera_congruit(constans Xar* regulae, constans R2Sera* petita);` - VERUM only for exactly one enabled rule with an empty prefix and the same condition.

- [ ] **Step 1: failing tests:** "petitiones" (for each of the four: method, host `api.cloudflare.com`, path, the `Authorization: Bearer <signum>` header, the jurisdiction header, and the body compared with JSON written in the test); "descriptio" (the design's example reads; each refusal above is refused and named); "responsa bona" (bodies in the shape of Cloudflare's documentation for a bucket, an empty rule list, an `Age` rule, an `Indefinite` rule); "responsa mala" (Review Focus 5: 403 with an error list, 500 with HTML, 200 with `success:false`, 200 with the `result` missing, truncated JSON -> FALSUM, `causa` names status and Cloudflare's message, and never contains the token); "congruentia" (same rule -> VERUM; other age, a prefix, disabled, two rules, none -> FALSUM).
- [ ] **Step 2:** `./compile_tests.sh r2_gubernatio` -> Expected: FAIL (link).
- [ ] **Step 3:** implement.
- [ ] **Step 4:** -> Expected: PASS.
- [ ] **Step 5:** worklog (the calls, and which response fields were read in documentation and not yet seen live); commit.

### Task 7: `bin/r2_situla` - the tool

> **As built (2026-12-09):** as for `bin/aerarium`, the tool's logic is in a library file (`include/r2_instrumentum.h` + `lib/r2_instrumentum.c`, `r2_instrumentum_currere`, which takes the token's descriptor and the transport) and `tools/r2_situla.c` is only `principale`; the test runs it in-process against a scripted Cloudflare. A failure stops the run; a difference does not. After a change the bucket and its rules are read again and the line shows what was read. An absent bucket under `inspicere` prints `abest locus - iurisdictio - sera nulla`. Exit 2 is misuse or a bad token; an unreadable or bad description is exit 1; neither sends a request. Every output line passes a filter that replaces the token with `[signum]`.

**Files:** Create `tools/r2_situla.c`, `tools/r2_situla_struere.sh`. Modify `include/r2_gubernatio.h`, `lib/r2_gubernatio.c`, `probationes/probatio_r2_gubernatio.c`, `aedificatio.stml`.

**Interfaces:**
- Consumes: Task 6; `HttpVectura` / `http_vectura_exsequi` (`include/http.h:352`).
- Produces:
  - `i32 r2_condere(constans R2Descriptio* d, chorda signum, HttpVectura vectura, b32 solum_inspicere, ChordaAedificator* lineae, ChordaAedificator* monita, Piscina* p);` - returns 0 or 1; the whole behaviour of both verbs, so tests drive it with a scripted vectura.
  - Result line per bucket: `r2 <titulus>: <creata|iam aderat|abest> locus <l> iurisdictio <i> sera <dies N|perpetua|nulla|ALIA>`.

- [ ] **Step 1: failing tests** (a scripted vectura that keeps buckets and rules in memory and records every request): "omnia nova" (two buckets absent -> each created, rule set, read back; lines as specified; exit 0); "iterum" (the same run again -> no POST and no PUT at all, lines say `iam aderat`, exit 0); "sera numquam laxatur" (Review Focus 5: a bucket that exists with a longer rule, a shorter rule, a prefixed rule, two rules -> no PUT is sent, the line says `ALIA`, a warning shows described and found, exit 1); "situla sine sera" (exists with no rule -> the rule is set); "inspicere" (absent bucket and differing rule reported, exit 1; the recorded requests are all GET); "defectus in medio" (the create of the second bucket answers 403 -> the first bucket's line is printed, the error is named, exit 1, no token in any output); "numquam delet" (across every test above, no recorded request has method DELETE).
- [ ] **Step 2:** FAIL (link). **Step 3:** implement the function, then the thin tool (reads standard input, refuses an empty token or one over 4096 bytes, exit 2 on misuse).
- [ ] **Step 4:** PASS; `./tools/r2_situla_struere.sh`; `printf '' | bin/r2_situla inspicere /dev/null` exits 2 or 1 with a clear line and makes no network call.
- [ ] **Step 5:** worklog; commit.

### Task 8: live, on Fran's word only

No code unless the live answers differ from the documentation.

> **As run (2026-12-12):** steps 1 to 3 done on the test bucket `arca-proba` (1-day lock): `inspicere` said `abest`, `condere` said `creata locus enam iurisdictio default sera dies 1`, `inspicere` again said `iam aderat ... sera dies 1`, exit 0. The live answers matched the documentation; no reader changed. Two findings came before any request and were fixed with tests (`8ce5c4e8d`): `aerarium` printed its usage when the command exited 2, and the token refusal did not say why. Pasting a secret or a long command into the terminal proved fragile: the token goes in through `ponere -ex-filo`, and the two commands live in `~/.rhubarb/r2/inspicere.sh` and `condere.sh`. Step 5 (the real bucket) waits for Fran's separate word.

- [ ] **Step 1 (Fran):** in the Cloudflare dashboard, make an R2 "Admin Read & Write" API token with an expiry date; `bin/aerarium condere`; `bin/aerarium ponere cloudflare-r2-admin` and paste the token; write `~/.rhubarb/r2/arca.stml` with the test bucket only.
- [ ] **Step 2 (Fran runs, Claude reads the output):** `bin/aerarium aperire cloudflare-r2-admin -- bin/r2_situla inspicere ~/.rhubarb/r2/arca.stml` -> Expected: `abest`, exit 1, nothing created.
- [ ] **Step 3:** the same with `condere` -> Expected: `creata ... sera dies 1`, exit 0; then `inspicere` again -> exit 0.
- [ ] **Step 4:** if a response field differed from the documentation: a failing test with the real shape, the fix, and the suites green.
- [ ] **Step 5:** add the real bucket to the description and run `condere` again, on Fran's separate word. Worklog: what was seen live. Commit.

### After the last task

Whole-branch review by a fresh reviewer, one fix pass, a report with rulings and deferred minors; then gates and ff main on Fran's word. arca plan 3 starts from the buckets this made.

## Whole-branch review (2026-12-12)

A fresh reviewer read `fb5dca97b..HEAD`. No critical finding; two important ones, both fixed with tests seen failing first:

1. **A missing `rules` field was read as an empty rule list**, and `condere` then sent the lock PUT, which replaces the whole list. Now only `"rules":[]` is empty; a missing field or a non-list is refused with a cause and nothing is sent.
2. **Part of the token could reach the output** when a long error message that echoed it was cut before the token filter ran. The token is now stripped from the response body before any reader sees it.

Wording fixed: the 1023-byte limit of the terminal prompt (help text and design section); Review Focus 1 ("names the file").

Deferred minors (reviewer's numbers): 3 `fsync` without `F_FULLFSYNC` on macOS; 4 a small signal window in the phrase prompt, and an ignored SIGINT becoming active during it; 6 Ctrl-C during `aperire` ends aerarium while a command that traps it runs on; 7 the independent Python format check is run by hand only; 9 T5 "nihil effluit" searches the store directory but not the temporary directory; 10 any 404 on the bucket read means absent, whatever the body; 11 a real write error to the child is treated as "reader gone"; 12 timing assertions in the new processus sections depend on load.

Settled live the same day: a second throwaway bucket (`arca-proba-2`) was created by the stricter tool, so a bucket with no rules answers `"rules":[]`.

## AUDIENDA (not verified while writing)

- The path and response shape of `GET .../r2/buckets/<name>` and `GET .../lock` were inferred from the documented `POST` and `PUT`; the pages read did not show them. Read again 2026-12-09: the API reference shows both paths as assumed, and a third condition type `Date`. Still not seen live (Task 8): the case of `location` in the answer, and what a bucket with no lock rules answers.
- Whether a lock rule's JSON carries other required fields than `id`, `enabled`, `prefix`, `condition`.
- Whether the `!` prefix in Claude Code gives the command a terminal for the phrase prompt. Answered 2026-12-09: it does not; the tool refuses and Fran runs it in another pane.
- Argon2id at 64 MiB and 3 passes was timed for arca, not for this tool; it should be about a second on the Mac.
- That `api.cloudflare.com` verifies under the house trust store on macOS (R2's S3 host does; this host was not tried).

## Not in this plan

The daemon; manifests; scoping by process; moving existing `.clavis` files or the iOS and APNs keys into the store; minting scoped tokens by API (Fran makes the four arca tokens by hand); lifecycle rules; any delete.
