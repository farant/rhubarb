<!-- issue 00677 | source: audit of 2026-12-15 | written 2026-12-15 -->
# gesta/tabularium.sh and gesta/frigida.sh link sqlite (FTS5 calls log) without -lm

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: gesta (launcher scripts)
platforms: Linux with glibc (link likely fails); macOS fine
found by: R05-gesta-oracula-oratio-musica.md F5

## What is wrong

Both launchers link the vendored sqlite3.o, built with
`-DSQLITE_ENABLE_FTS5`. FTS5 calls `log()` from the math library.
On macOS the math functions are in libSystem, so no flag is needed;
on glibc Linux they are in libm and need `-lm`.

gesta/tabulariumd.sh knows this: it sources tools/hospes.sh and adds
`$HOSPES_MATHEMATICA` (set to `-lm` off macOS) with the comment
"-lm extra macOS (sqlite FTS5 log vocat)" (sqlite FTS5 calls log).
gesta/tabularium.sh and gesta/frigida.sh do neither, so on Linux their
final link would likely fail with an undefined reference to `log`.
Not run.

## Where

- `gesta/tabularium.sh:30` `"-O2" "-DSQLITE_ENABLE_FTS5" "-DSQLITE_THREADSAFE=0"`
- `gesta/tabularium.sh:86` `obj_files="$sqlite_obj"`
- `gesta/tabularium.sh:117` `clang "${GCC_FLAGS[@]}" "${INCLUDE_FLAGS[@]}" "$main_src" $obj_files -o "$BIN" >&2 || exit 1`
- `gesta/frigida.sh:44` `obj_files="$BUILD_DIR/sqlite3.o"`
- `gesta/frigida.sh:58` `clang "${GCC_FLAGS[@]}" -I"$RADIX_DIR/include" -I"$GESTA_DIR/fontes" "$main_src" $obj_files -o "$BIN" >&2 || exit 1`
- For comparison, `gesta/tabulariumd.sh:23-24` and `:110` (`$HOSPES_MATHEMATICA`).

## Why it matters

The stdio MCP server (tabularium) and the frigida tool cannot be built
on Linux as they stand. Only tabulariumd's path was taught about libm,
and the Linux smoke links that one by hand with `-lm`
(tools/linux/fumus_tabulariumd.sh:33), so no gate exercises these two.

## Suggested fix

In both scripts: `source "$RADIX_DIR/tools/hospes.sh"` and append
`$HOSPES_MATHEMATICA` to the final link line, as tabulariumd.sh does.

## How to verify

In the Linux container, run `gesta/tabularium.sh -struere` and
`gesta/frigida.sh` (or its build step): today the link should fail on
`log`; after the fix both link. On macOS the build is unchanged.
