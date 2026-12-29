# bibliothecae.c worklog

## 2026-11-02 — T2 (officina-bibliothecae): born

Resolver: `#include` lines -> radix-relative `.c` paths for the
interpreter, through aedilis (spec project-specs/officina-bibliothecae-spec.md).

**A header scope misses its own implementation.** `bin/aedilis
include/filum.h --enumerare` returns chorda, piscina,
chorda_aedificator - but NOT filum.c or lectiones.c: the scope is
walked, it is not itself an object. So every resolution goes through
a throwaway `.c` scope holding just the include lines
(`build/bibliothecae_scopi/scopus_<pid>_<n>.c`), deleted on every
return path. `bibliothecae_ex_via` scopes a real `.c` and puts it
first itself.

**Scope names are unique per PROCESS, not per resolver.** First cut
kept the counter in the struct; the test then built a resolver per
section (credo forbids cross-section state), every resolver started
at 0, and a later successful call overwrote + deleted an earlier
refusal's leftover - the "scope left behind" plant went GREEN (mute
gate). Counter is now a file static. AedilisSilva also caches parse
results by path within one extractor, which is the other reason a
path is never reused.

**Mac-only detection must look at ORIGO, not just caput.** First rule
was "a `.m` in the default-variant derivation whose caput has no
object in the posix derivation". fenestra.h defeated it: it carries
`<aedilis corpus="lib/fenestra_textus.c"/>`, so under posix the caput
DOES have an object (origo CORPUS = 4) even though its real
implementation, fenestra_macos.m (origo DERIVATUM = 0), has no posix
counterpart. Rule now: refuse when posix has no DERIVATUM object for
that caput (`_fons_conventionis`). A `_macos.c` in the detection set
is never a refusal - only `.m`.

**Symbol index is 193 MB and unsorted** (build/nexus.tsv, 2026-11-02),
so `bibliothecae_sedem_quaerere` streams it in 64 KiB chunks
(filum_octeti_*) and copies only matching rows - a line reader would
have allocated every line into the pool. Rows carry both declaration
(include/x.h) and definition (lib/x.c) sedes; one header wins
(variant bodies like fenestra_tempus_posix/_macos.c sit under one
header), else exactly one body, else AMBIGUA.

Plants (all red, IDEM): detection skipped, scope kept on refusal,
load variant NIHIL, size check x100, header preference flipped,
origo check dropped.

## 2026-11-03 — bibliothecae_mundum_totum (M5 T0)

Whole-world mode for the cursor and interpretare's IGNOTA fallback:
one bibliothecae_ex_textu per include/*.h (alphabetical), union of
the posix closures, refusals collected as "include/x.h: causa"
instead of failing. Measured: ~8 s and ~350 MiB peak for ~415
headers - the AedilisSilva extractor caches parses per path in
b->piscina, which is why callers build the Bibliothecae in a
THROWAWAY pool and copy out only the paths (otherwise 350 MiB rides
into every forked cursor child via COW). The per-header derivation
also gets its own scratch pool, destroyed each iteration.

Gotchas found while testing: lib/testa.c is the macOS window shell
(fenestra.h is .m-only), so testa.h is correctly omitted - "one
variant per header" does not mean "every lib/*.c". Vendor refusal is
whole-header: 92 headers drop because sqlite3 appears somewhere in
their closure, taking their house .c files with them. Softening that
(drop only the vendor file) is parked with "credo non
interpretabilis" (01M6H28D) - no consumer until credo runs
interpreted.

## 2026-11-17 - M5b I.7: house code above vendor code

The whole-world rule changed from "a header is dropped when anything
in its closure cannot load" to: an unloadable SOURCE (vendor, .m,
over 4 MB, absent) is skipped and named once in a new fourth list
(`praeterita_out`, "via: short cause"); house sources in the same
closure stay. Explicit loads (`bibliothecae_ex_textu`, `_ex_via`)
keep the loud refusal - only `bibliothecae_mundum_totum` skips.
Measured: omitted headers 132 -> 6, skipped sources 8, world 326 ->
459 modules, 0 broken in lowering.

A first version kept EVERY house source, including those of a header
whose own body was skipped (per-source rule). The sweep showed why
that is wrong: `lib/tabula_nodorum.c` loaded while its data source
`tabula_nodorum_data.c` (6 MB) was skipped, so `TABULA_NODORUM[]`
was an unresolved extern DATA symbol. Unresolved data links silently
and reads as a null or wild address: probatio_tabula_nodorum halted
VITIUM with no symbol name, probatio_laqueus_rete crashed the
interpreter child (RUINA signum 11, reproducible). Final rule: a
header whose own body is skipped is BROKEN; every source attributed
to a broken header (aedilis `o->caput`) is kept out of the world,
whichever closure reached it. Mechanism: all closures feed (via,
caput) pairs and a set of broken headers into one `MundusCribrum`;
the world is filtered once at the end. Both suites are back to a
named trap (`tabula_nodorum_quaere`, `tabula_nodorum_numerus`).

`silva/amalgama/silva.h` now appears in the omitted list (its body
is the 5 MB amalgam). It is not an include/ header; it is listed
because it is true, and nothing else is attributed to it.

Still open (desideratum 01M7NECYPX7W1QME1CVY1J95E5): unresolved
extern data is not a named halt. probatio_speculum reads a generated
capsule (`capsula_speculi_hospes`) that is outside the world and
halts VITIUM without the symbol's name. Globals defined in vendor
code would behave the same.

Plants (5, all red, source byte-identical after): vendor source kept
in the world; a house header dropped with its vendor; the final
filter disabled; broken header not recorded; skipped list unsorted.

## 2026-12-18 - macOS-only detection is a tree question, not a host question (M6 I.5)

`_resolvere` used to derive twice: once under "posix" (what gets
loaded) and once under the CURRENT host (varians NIHIL) to spot
headers whose only implementation is a `.m` file. That second
answer changed with the machine: on Linux no `.m` is ever derived,
so `fenestra.h`, `clipboard_platform.h` and `vitrea.h` were accepted
with nothing behind them, and nothing said so.

Asking for the second derivation under "macos" by name does not
work off the Mac: the macOS derivation has to read the `.m` files
and cannot ("plagula imparsabilis"), which poisons every header
that reaches one (87 omitted).

Now: for each header of the posix derivation with no conventional
implementation, look for `lib/<x>_macos.m` on disk
(`_viam_macos_solam`). One naming rule, same on every host. The
fixed lists in probatio_officina_bibliothecae "mundus totus" are
the proof that this equals the old detection on today's tree.

## 2026-12-26 - M6 2b.1: the variant is the host's, and can be pinned

The loader asked aedilis for the "posix" variant on every host. On
Windows that would load `x_posix.c` bodies the native build there
never uses. Now the variant is a field of the resolver: default
"windows" on Windows and "posix" elsewhere (`VARIANS_ONERIS`), set
with `bibliothecae_variantem_ponere(b, "posix" | "windows")`; any
other name is refused and the variant stays.

Every user of the loader gets the host default: interpretare,
sessio, cursor, census_nativus. On Windows the session therefore
answers `#include "fenestra.h"` differently: under "posix" the
header is refused as macOS-only (`lib/fenestra_macos.m`); under
"windows" it has a body, `lib/fenestra_windows.c`, which cannot be
lowered yet (`windows.h` is absent in the Windows lexicon) and the
session says `bibliotheca demitti nequit: lib/fenestra_windows.c`.
probatio_officina_sessio expects that text on Windows.

Tests: the suite's helper pins "posix", so the old sections judge
the same thing on every host; new section "varians windows" pins
"windows" and runs everywhere, the Mac included (fenestra_tempus
and fenestra resolve to their `_windows.c` files; an unknown name is
refused). A planted wrong variant turned 5 of its 10 checks red.

Not looked at: `_viam_macos_solam` under the Windows variant (a
header whose only body is `.m` and has no `_windows.c` is still
refused as macOS-only, which is right, but no test pins it).
