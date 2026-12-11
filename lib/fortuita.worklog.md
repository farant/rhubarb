# fortuita worklog

## 2026-12-10 - born: one house source of system randomness

Why: three private readers of /dev/urandom existed, each with its own
fallback - `moneta_octeti_fortuiti` (fails closed), the ULID filler in
moneta.c (falls back to a time mix; fine, a ULID only needs to be
unique) and `uuid.c` (arc4random on Apple, else /dev/urandom, else
UNSEEDED `rand()`). On Windows none of them had a source: moneta
refused, and uuid silently returned the same "random" ids on every
run.

Looked for an existing home first: `sors` is deliberately seedable and
deterministic (replay, fuzzing), the opposite contract. So a new
module with one function, `fortuita_systematis(effusio, mensura)`.

Decisions:
- No fallback, ever. A caller that can live with weaker bytes
  (moneta_ulid) carries and names its own fallback.
- POSIX: /dev/urandom through `lectiones_fopen`, exactly what moneta
  did. uuid on macOS moved from arc4random_buf to this; keeping one
  POSIX path was judged worth more than arc4random's "cannot fail"
  (the source for key material on the main platform did not change).
- Windows: BCryptGenRandom with BCRYPT_USE_SYSTEM_PREFERRED_RNG.
  `<bcrypt.h>` lives in lib/systema_windows.h (system includes must,
  see its header); the link request is a `#pragma comment(lib,
  "bcrypt")` in fortuita.c so no build script has to name the library.
- `uuidv7_creare` can now return the empty chorda when the source
  fails (uuid.h already documented "chorda vacuum si fractura").
- `mensura` is i32, which is UNSIGNED in this house: "-1" is 4 GB. The
  first draft of the test passed -I and overran an 8-byte buffer. The
  guard is `== 0`, and the header says so.

Cost of a new lib file that old libs now include (as the memory note
on hand lists warns): five generated source lists went stale
(compile_tests_, gesta x3, silva/identitates_ - heal with
`bin/fabrica sanare <names>`), and three hand lists needed the file:
briar/compile_probationes.sh, ludus_tessera/compile_probationes.sh,
and the old compile_lector/library/sputnik.sh. examen's own tool list
is among the generated ones, so examen-corpus fails to LINK until
they are healed.
