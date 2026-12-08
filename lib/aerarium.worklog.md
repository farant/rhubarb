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
