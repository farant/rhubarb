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
