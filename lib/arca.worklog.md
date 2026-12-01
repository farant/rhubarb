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
