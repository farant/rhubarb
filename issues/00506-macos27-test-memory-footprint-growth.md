<!-- issue 00506 | source: tabularium 01M5QPYWX5EH2P9SCE1ANGW6J9 | written 2026-12-15 -->
# clang 21 (Xcode, macOS 27): test-process memory footprint grew - probatio_toml_totalitas depth 100k at 301.6 MiB (arena 2.6) under clang 21, green under the older clang the same day

slug: macos27-test-memory-footprint-growth
tabularium id: 01M5QPYWX5EH2P9SCE1ANGW6J9
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-24   last event: 2026-10-24
tags: toolchain, credo, memoria, clang21, macos27
within: none
notes that respond to it: "ANGW6J9 cause: macOS 27 zero-on-free, not
  clang 21 - toml depth 308 -> ~145 MiB under MallocZeroOnFree=0"
blocked by / blocks / follows: none

## Description
Found merging worktree sexta into main 2026-10-24. After the Xcode
update (Apple clang 21.0.0, SDK 27.0), credo's memory ceiling (256
MiB; "apex auctus" [peak growth] = growth of
ri_lifetime_max_phys_footprint) broke three sections whose own arenas
are tiny: oratio_canon corpus (291 MiB, arena ~1), md_canon corpus
(256.9), toml_totalitas "profunditas: parsura et coctio C milia"
[depth: parse and cook 100 thousand] (301.6, arena 2.6).

oratio/md were fixed by reusing one piscina [arena] per section
(piscina_vacare [empty the arena] per document, sexta). toml was
marked "gravis" [heavy] (Fran's OK) as a stopgap. Worktree quinta
passed toml_totalitas at 07:20 the same day on macOS 27 with the OLD
clang, so the trigger is clang 21 codegen/allocation, not the OS
allocator alone. MallocSpaceEfficient=1 / MallocNanoZone=0 change
nothing.

Investigation idea: NDK r27d ships clang 18 as a native arm64
(universal) binary - build the same test with both compilers and
compare footprint (stack frame sizes under -O2 in deep recursion? heap
growth in materia?). When understood: drop "gravis" from
toml_totalitas.

## Notes
(none in the ticket; the linked note above records that the cause was
later found to be macOS 27's zero-on-free, not clang 21)

## Original (Latin)
titulus: clang 21 (Xcode macOS 27): vestigium processus probationum crevit - probatio_toml_totalitas profunditas C milia 301.6 MiB (arena 2.6) sub clang 21, viridis sub clang priore eodem die

corpus: Found merging sexta into main 2026-10-24. After the Xcode update (Apple clang 21.0.0, SDK 27.0) credo's memory ceiling (256 MiB, 'apex auctus' = growth of ri_lifetime_max_phys_footprint) broke three sections whose own arenas are tiny: oratio_canon corpus (291 MiB, arena ~1), md_canon corpus (256.9), toml_totalitas 'profunditas: parsura et coctio C milia' (301.6, arena 2.6). oratio/md fixed by reusing one piscina per section (piscina_vacare per document, sexta). toml marked 'gravis' (Fran's OK) as a stopgap. quinta passed toml_totalitas at 07:20 the same day on macOS 27 with the OLD clang, so the trigger is clang 21 codegen/allocation, not the OS allocator alone. MallocSpaceEfficient=1 / MallocNanoZone=0 change nothing. Investigation idea: NDK r27d ships clang 18 as a native arm64 (universal) binary - build the same test with both compilers and compare footprint (stack frame sizes under -O2 in deep recursion? heap growth in materia?). When understood: drop 'gravis' from toml_totalitas.

## Audit (2026-12-15)
verdict: out of date (rests on details no longer true)
evidence: the linked note "ANGW6J9 causa: macOS 27 zero-on-free, non
  clang 21" found the cause to be macOS 27's zero-on-free (toml depth
  308 -> ~145 MiB under MallocZeroOnFree=0), not clang 21 as the title
  and body say. The stopgap is still in place:
  toml/probationes/probatio_toml_totalitas.c:788-792 marks
  "profunditas: parsura et coctio C milia" as "gravis", with a comment
  still blaming clang 21. No MallocZeroOnFree handling found in the
  code.
suggest: rewrite (cause = macOS 27 zero-on-free; remaining question:
  whether to raise credo's ceiling, set MallocZeroOnFree=0 for
  suites, or keep "gravis"; fix the stale comment)
