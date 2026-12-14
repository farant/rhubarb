# aerarium worklog

## 2026-12-08 — T1: the store key under a phrase

Plan: `project-specs/aerarium-plan.md` (slice 1 of the vault in
villa-spec IX). Fran: "yes, that plan looks good i think we can start
task 1".

- **Format** is in `include/aerarium.h`: 96-byte header, 32 sealed
  bytes, 16-byte tag; the whole header is the AEAD's associated data;
  vector all zero because the salt is new for every write.
- **Argon2id runs in its own arena**, made and destroyed inside
  `_clavem_derivare`, so no caller of this library needs an arena and
  the 64 MiB go back right after the derivation. The arena's memory is
  not wiped before it is freed (arca does not either); the derived key
  itself is copied out into a stack buffer that is wiped.
- **Wiping** goes through `_purgare` (a volatile pointer loop), since
  a plain `memset` on a buffer about to go out of scope may be removed
  by the compiler.
- **Golden bytes come from outside our code**:
  `probationes/fixa/aerarium/lector_independens.py` rebuilds the header
  and the sealing with a pure-Python ChaCha20-Poly1305 and compares
  with `CLAUSTRUM_AUREUM` in the test. It does not redo Argon2id: it
  takes the key from the pin `CLAVIS_PHRASIS`, which the test confirms
  against `argon2id_computare` (itself tested against RFC 9106). Run
  it by hand when the format is touched.
- **Rulings on the plan:**
  - The plan's "fines lectoris" step asked that "the test's piscina
    shows no large allocation". The functions take no arena, and a
    refused header gives the same FALSUM whether the bounds or the tag
    refused it. So the test seals headers with out-of-bounds
    parameters CORRECTLY (key from `argon2id_computare`, sealing with
    `aead`): 4096 KiB, 9 passes, 5 lanes. A reader without bounds
    would open them. The upper memory bound has no such test: sealing
    correctly above 256 MiB costs too much, so it is only covered by a
    patched header (512 MiB), which a boundless reader would also
    refuse, later and at a price.
  - **Do not test with absurd sizes.** My first version patched in a
    4 TiB request, expecting an unchecked reader to die in the arena.
    On macOS the allocation succeeds and the process grinds for
    minutes eating memory (plant P1 ran 10 minutes until killed).
    Removed; the comment in the test says why.
  - The header checks (magic, forma, genus, padding) are all inside the
    authenticated bytes, so flipping them in a sealed file fails on the
    tag anyway and proves nothing about the checks. The added section
    "caput alienum" seals a foreign header correctly with `aead`
    directly (pinned key) so only the strict reader can refuse it.
    Plants P8-P11 are what it answers.
  - Parameter `memoria_kib` renamed `memoria` (word lint: `kib`);
    `clavis_horrei` in the plan became `clavis_aerarii`.
- New library file: `./tools/compile_tests_fontes_generare.sh` after
  `git add -N`, or the test fails at link.
- **Plants** (`build/plantae_aerarium/plantae_t1.py`, `_t1b.py`): 15
  red. One green, P12: the zeroing of `exitus` when the derivation
  itself fails. That path is not reachable from a test (inside the
  bounds Argon2id only fails when memory cannot be had); the code
  stays.

## 2026-12-08 — T2: one sealed secret

- **Format** (in `include/aerarium.h`): 144-byte header (genus 2, salt,
  secret length, titulus length, titulus zero padded, 24 zero), sealed
  secret, 16-byte tag. Key = HMAC-SHA256(store key,
  "aerarium/secretum/1:" + salt); zero vector; whole header is aad.
- **Ruling: a titulus may not start with a hyphen** (the plan said only
  "not a dot"). `aerarium ponere -renovare` would otherwise be a name
  or a flag depending on the reader. Plan text updated. Cost if wrong:
  nobody can name a secret `-x`.
- **Open decrypts in the caller's buffer.** The sealed bytes are copied
  into `exitus` and opened in place, so no second copy of the secret
  exists in this library. On any refusal the whole `capacitas` is zero
  and `*n` is 0. `aead_aperire` checks the tag before it decrypts.
- **Not wiped:** whatever `sigillum_hmac` leaves on its own stack (the
  returned struct is wiped). Same class as Argon2id's working memory
  in T1, which goes back with its arena.
- **Test helpers**: `_caput_secreti` builds a correct header that the
  test then alters, and `_secretum_claudere` seals under ANY header
  with `sigillum_hmac` + `aead`, outside the library. That is what
  makes the strict header checks testable: a flipped byte fails on the
  tag whatever the reader checks, a correctly sealed foreign header
  does not.
- **Independent witness**: `lector_independens.py` now also rebuilds
  the 165-byte secret file ("abcde" as "alpha") with Python's own HMAC
  and its own ChaCha20-Poly1305, and compares with `SECRETUM_AUREUM`.
  Unlike the claustrum, nothing here is taken from our code.
- **Plants** (`build/plantae_aerarium/plantae_t2.py`, `_t2b.py`): 26
  red. Green and kept: wiping `exitus` after a bad tag (the buffer was
  zeroed on entry and `aead_aperire` zeroes its own data, so this is a
  second belt); the "file shorter than a header" guard (it prevents a
  read past the end, and the length equality refuses the same files).
  One redundancy removed after the plants showed it: the minimum
  length used to include one body byte and the tag, which made the
  `mensura < 1` check unreachable.

## 2026-12-09 — T3: the store on disk

- **What is on disk**: directory 0700, `claustrum` and
  `<titulus>.secretum` 0600. The reader refuses (`AERARIUM_MODUS`) a
  directory or file with any group/other bit, one owned by another
  user, a symlink, or a non-regular file. It never repairs modes: a
  wrong mode is something Fran should see.
- **Why raw file calls** (examen `tolera` at each site, with cause):
  the mode and type checks must be made on the SAME descriptor that is
  read (`open` with `O_NOFOLLOW`, then `fstat`), and writes need
  `O_EXCL | O_NOFOLLOW` with 0600 from birth. `filum` offers neither.
  One `lstat` site (`_status_ipsius`); everything else goes through it.
- **The `.novum` rule**: every write goes to `<via>.novum`, is
  fsynced, then moved. A leftover `.novum` from a crash is removed by
  the next write of the same file; the old file is whole meanwhile.
  `enumerare` never lists a `.novum`.
- **Create-only writes use `link`, not `rename`** (condere, and ponere
  without renovare): `link` fails with EEXIST if the name exists, so
  the kernel decides and there is no check-then-write window. I first
  wrote an `lstat` check before sealing plus `link`; the plants showed
  the two covered each other (swapping `link` for `rename` stayed
  green), so the early check went and `link` is the only judge. Cost:
  a refused `condere` runs Argon2id once before saying "already there".
- **examen lexicon**: `link` added to `silva/fontes/systema_posix.h`
  (unistd section, genus scriptura) - it was unknown, so its `tolera`
  absorbed nothing. `ELOOP`/`ENOTDIR`/`fchmod` are also unknown there;
  I wrote around them instead (a symlink is recognised by `lstat`
  after `open` fails; no `fchmod`, since `open(..., 0600)` under a
  umask can only be narrower).
- **Rulings (enum)**: two values the plan did not have:
  `AERARIUM_PHRASIS_BREVIS` (new phrase under 12 characters) and
  `AERARIUM_MENSURA` (secret empty or over 65536, or the caller's
  buffer smaller than the secret). Without them those cases had to
  borrow a misleading name. Plan updated.
- **Ruling: wrong phrase and damaged claustrum body are one answer**
  (`AERARIUM_PHRASIS`): the tag cannot tell them apart. A claustrum of
  the wrong length is `LAESUM`.
- **Not testable here, kept**: the owner check (`st_uid`), the
  directory fsync after a move, `O_EXCL | O_NOFOLLOW` on the `.novum`
  itself (the stale one is removed first; the flags matter only in a
  race), and the sort in `enumerare` (APFS happens to return names in
  order; Linux does not promise it - plant green).
- **Plants** (`plantae_t3.py`, `_t3b.py`): 34 red, 1 green (the sort).
- The test takes about 5 s now: every store is made with the real
  Argon2id parameters (64 MiB, 3 passes), on purpose. A failing
  section leaves its `/tmp/aerarium_probatio_*` directory behind.

## 2026-12-09 — T5: the tool (`bin/aerarium`)

- **Ruling: the tool lives in a library** (`lib/aerarium_instrumentum.c`,
  `include/aerarium_instrumentum.h`); `tools/aerarium.c` is only
  `principale`. The plan had the logic in `tools/aerarium.c` and the
  tests running the built binary. A test that depends on `bin/` can
  pass against a stale binary; here the test binary runs ITSELF as the
  tool (`probatio -instrumentum ARGS`) on a pseudo-terminal, so it
  always tests the code just compiled. `-sine-terminali` does the same
  after `setsid()` (no controlling terminal). The test's own path goes
  to the sections through credo's suite fixture (`cx->suita`): examen
  94 refuses a static that sections touch.
- **The terminal reader** (`aerarium_ex_terminali_legere`, here and
  not in `lib/aerarium.c`, to keep termios out of the store library):
  opens `/dev/tty`, echo off with TCSAFLUSH, reads byte by byte to the
  newline, prints the newline itself, restores. SIGINT / SIGTERM /
  SIGHUP / SIGQUIT are caught WITHOUT SA_RESTART so the read returns;
  the settings are restored, the buffer wiped, and the signal is sent
  again so the process dies as it would have. Tested through
  `sh -c 'trap : INT; tool ...; echo codex=$?; stty -a'` with a ^C on
  the pseudo-terminal: exit 130 and echo back on.
- **Limits**: a phrase or a typed secret is at most 1024 bytes (the
  canonical-mode line limit on macOS is the same number, so the "line
  too long" branch cannot be reached from a real terminal; kept).
  Longer secrets go through `-ex-filo`, which is byte for byte - a
  trailing newline in the file IS part of the secret.
- **`ponere` asks for the phrase first**, then says "iam adest" before
  asking for the secret (a 1-byte `capere` probe); the real judge is
  still `aerarium_ponere`'s `link`.
- **`aperire`**: phrase -> `reserare` -> `capere` -> key wiped -> the
  command runs with the secret as its whole stdin and the caller's
  stdout/stderr (`processus` T4), no timeout. Exit: the command's
  code, 128 + signal, or 125 if anything failed before it started.
  `RLIMIT_CORE` is set to 0 at the start of every run and the command
  inherits it (test: `ulimit -c` in the command prints 0).
- **Not done from the plan**: `enumerare` prints names only, no dates
  (the store call returns names; a date needs an mtime call).
- **How Fran and Claude use it**: Claude writes the command; Fran runs
  `aerarium aperire TITULUS -- command` in a terminal and types the
  phrase; Claude reads the command's output. The prompt goes to
  `/dev/tty`, so `| tee file` on the tool works. ANSWERED 2026-12-09
  (Fran tried `condere`): the `!` prefix in Claude Code gives NO
  controlling terminal - the tool refuses there, as designed. It must
  be run in a separate terminal pane.
- examen lexicon: `ECHO`, `struct rlimit`, `RLIMIT_CORE`, `setrlimit`
  added to `silva/fontes/systema_posix.h`, certified by
  `officina/auspex_posix.sh` (CONSENTIT).
- **Plants** (`plantae_t5.py`, `_t5b.py`): 17 red. One (skipping the
  isatty/tcgetattr check) did not compile as written and was not
  re-run: the two checks cover each other and `open` fails first when
  there is no terminal.
