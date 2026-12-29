# statua worklog

## 2026-11-09 - T2 of project-specs/statuae-plan.md

- **The name.** Planned as `simulacrum`. In this house that word is a
  test double: `probationes/horreum_simulacrum.h` defines `Simulacrum`,
  `SimulacrumPars`, `simulacrum_creare` and ~20 more, and
  `horreum_simulacrum_rete.h` defines `SimulacrumRete`. Fran chose
  `statua` (2026-11-09). Found by `git grep` before any file was
  written, after `spatium` was found the hard way in T1.
- **A loop returns to its start at t == duration.** `statua_positura`
  wraps time into [0, duratio), so the last key is only ever
  approached, never shown (glTF loops repeat the first pose as the
  last key, so nothing is lost). The plan's "gradatim" test asked for
  the second key's value at t = 1.0 of a 1 s clip; that contradicts
  the wrap, so the test uses three keys and checks the middle one.
- **The bounding sphere samples without wrapping** (internal
  `_positura` takes resolved time), so both ends of each clip are in
  it: 32 evenly spaced times including 0 and duratio, plus the rest
  pose. Centre = centre of the box over all sampled vertices, radius
  = largest distance from it. Only vertices reached through a node's
  mesh count; an unreferenced mesh does not enlarge the sphere.
- **`statua_finire` is the one validator.** Every index a later stage
  follows is checked there (parents, meshes, parts, vertex indices,
  materials, textures, channel nodes, key times non-decreasing and
  not NaN). The pose function and the renderer may then index
  without checks. Key times are compared with negated `>=` so NaN is
  refused.
- No allocation in `statua_positura`: per node it scans the clip's
  channels (golem: 54 nodes x 140 channels, ~7.5 k comparisons per
  frame). If T4's measurement shows it, sort channels by node once in
  `statua_finire`.
- Plants: blend factor forced to 0 -> "linearis", "gradatim",
  "involutio", "sine_canali" red; wrap removed -> "involutio" red.

## 2026-12-29 - posing cheaper, poses bit-identical

- The note above ("if a measurement shows it, sort channels by node")
  came due: a crowd of sporelings (98 nodes, 77 parts) spent most of
  its posing time in the nodes x channels scan and in the linear key
  search. Now `_partes_locales` goes over the channels ONCE per 64
  nodes (`TURMA`, on the stack, still no allocation) and
  `_canalem_sumere` bisects the keys. No sorted tables, so nothing new
  in `Statua` and nothing for `statua_finire` to build.
- Trap: a batch must run by node INDEX, not by `ordo`. The first
  version batched by order and looked channels up by index, which is
  wrong above 64 nodes. Hence two passes: all LOCAL matrices by index
  into `matrices`, then composition in place in `ordo` order.
- The arithmetic is untouched and in the same order, so results are
  the same bits: old and new compared with memcmp over 17 real models,
  every clip, 50 times each, simple and blended, 0 differences.
- Windows (MSVC /O2), microseconds per pose, simple and blended:
  sporeling 36.5 -> 12.2, 72.8 -> 27.2; fox 18.8 -> 8.5, 51.0 -> 17.2;
  troll 19.2 -> 9.8; stone golem 15.5 -> 9.0; sheep 11.2 -> 7.8.
  Small models with few channels (thornling, badger): no change.
- In the game this does not show: crowded dungeon rooms on the mini
  1.81 -> 1.80 ms per frame, the walker with full flocks unchanged
  (both wait for the graphics processor). Posing was about 28 of 663
  profile samples in a crowd, creature updates about 3. Do not look
  for frame time in creatures before measuring again.
