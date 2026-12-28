# stereometria worklog

## 2026-11-09 - T1 of project-specs/simulacra-plan.md

- **The name.** Planned and approved as `spatium`. That word is
  taken: `spatium` is the component tree's namespace (componens.h
  `spatium`, `componens_ponere_spatium`) and `probationes/
  probatio_spatium.c` is its suite. Writing the new test through
  `silva/scribe.sh` overwrote that tracked file (scribe always
  writes); restored with `git checkout HEAD --`, both suites green
  after. Renamed to `stereometria` (solid measure). Lesson, again:
  `git ls-files | grep <name>` before choosing a file name - the
  check on `include/` for a `spatium_` prefix was not enough.
- **A new lib or probatio is not seen by `./compile_tests.sh`** until
  `./tools/compile_tests_fontes_generare.sh` regenerates
  `compile_tests_fontes_generata.sh` (the first run failed at link
  with every symbol undefined).
- **C89:** `f().e[k]` on a returned struct is "subscripting non-lvalue
  array" under -pedantic. Take the matrix into a local first. Member
  access `f().x` is fine.
- `stereometria_in_trs` was added to the header beyond the plan's
  sketch: the GLB reader needs it for nodes written as `matrix`.
  Mirrors (negative determinant) negate scale x; shear is dropped.
- Conventions are in the header (right-handed, column-major, column
  vectors, radians, quaternion x y z w). Proved by a plant: the
  product written transposed turns section "multiplicare" red.
- Matrices pass by value (64 bytes). Revisit only if the renderer's
  measurement (T4) says so.

## 2026-12-28 - groundwork for rigid bodies: quaternion algebra, 3x3, pinned bits

- Added quaternion product, conjugate, rotate and rotate back, from
  axis and angle, advance by an angular velocity; type
  `StereometriaTernaria` (3x3) with product, transpose, times vector,
  from quaternion, symmetric inverse. Nothing existing was changed.
- **The formulas are not new.** `_componere`, `_circa_axem` in
  `lib/plastica.c` and `lib/plastica_motus.c`, and `_coniugatus`,
  `_vertere` in `lib/plastica_motus.c`, already did product, axis-angle
  (in degrees), conjugate and rotate, privately. The new product and
  rotate keep their exact term order, so those files can switch over
  later with the same bits. Not switched here. Their `_circa_axem`
  computes the half angle in f32 from degrees, so
  `stereometria_quaternio_ex_axe` is NOT a bit-equal replacement.
- **Singular inverse = zero matrix**, not identity: an all-zero inverse
  mass moves nothing, which is the safe answer in a solver. The matrix
  is first divided by its largest element, so a pebble (1e-9) and a
  mountain (1e9) are judged by shape, not size.
- Section "bita" pins a hash over 4000 steps: `0x8BD8BA38`, the same
  from MSVC 19.52, gcc 13 at -O0 and -O2, clang 18. With `-mfma
  -ffp-contract=fast` gcc gives `0x50B8F2AC`, so the hash does notice
  fusing; with `-mfma -ffp-contract=off` it is the pinned one again.
- Swapping the first two terms of a sum (`x + y` for `y + x`) keeps the
  bits; regrouping (`x + (y + z)`) does not. A last-bit change to one
  input can be rounded away in its own step, so the self-check of the
  hash plants its bit in steps 0 and 2000 only.
