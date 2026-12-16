<!-- issue 00676 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Suite runners call clang by name, so none can run under MSVC

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: compile_tests.sh, the 15 */compile_probationes.sh runners and the scripts they call
platforms: Windows (MSVC); any host without clang
found by: X1-shell-triage.md F4

## What is wrong

96 non-comment lines in the 163 scripts on the test path start a
command with `clang` (69 at command position by the stricter count,
in 28 scripts; 37 scripts by the loose count). Only the scripts under
`tools/windows/` call MSVC's `cl`. None of the 16 suite runners can
run under MSVC as written; GCC on Linux is handled only by separate
scripts under `tools/linux/`.

## Where

- `compile_tests.sh:334`
  `if clang "${VEXILLA_C89[@]}" -c build/probationes/nexus_plenus.c \`
- `compile_tests.sh:385`
  `|| ! clang ${GCC_FLAGS[@]} "build/$app_name.o" $obj_files $HOSPES_NEXUS -o "$output_binary" 2>&1; then`
- `silva/censor.sh:43`
  `clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" -c "$src" -o "$obj" || exit 1`
- and on (full list by `grep -n '\bclang\b'` over the class-c scripts
  named in X1-shell-triage.md)

## Why it matters

Windows parity needs every suite runner, and every fabrica action they
pull in, to compile through a compiler chosen by host. Today a
compiler choice exists only in `tools/windows/*` and in
`tools/cursor_communis.sh`'s `compilator_clang_exportare` path.

## Suggested fix

Route every compile through one place: either `bin/compilator` (the
house compiler driver, already used 49 times on the path) or a
`HOSPES_CC` variable set by `tools/hospes.sh`. In the longer run, the
house runner named in `shell-script-triage-reduce-outside-dependence`
replaces these scripts.

## How to verify

`grep -n '^\s*clang\b\|[|;&(] *clang\b'` over the class-c scripts
should find nothing outside the compiler driver; then run one suite
with `cl` under Git-Bash.
