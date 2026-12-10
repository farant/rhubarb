# silva_expandere worklog

## 2026-09-25 — `__attribute__` as a built-in empty macro (silva-migratio T17a; lapide bugs/010)

Before: `__attribute__` was a plain identifier. Prototype-suffix and
leading positions died in the GLR; worse, `struct s {...}
__attribute__((packed));` parsed SILENTLY as a function declarator named
`__attribute__` taking `(packed)` — the error only surfaced on the next
line, or never.

Decision (Fran): accept the extension; the house rule (T17b) names its
use. Route chosen after measuring both: an erasing macro, not a grammar
node. An empty function-like expansion already leaves a
`SilvaExtentumInvocationis` with `vacua` set — its bytes go to
reinserenda and the projection emits `<invocatio-vacua>` (a canon
element, queryable). examen's `tolera` matches by LINE of the node's
first token's root, so a node-less finding can be absorbed by a
per-line variant (T17b). The grammar form is parked (…WFM6): it only
pays when silva must model attribute semantics (packed/aligned change
sizeof; cleanup, noreturn change flow).

Where: `_def_internum_quaerere` supplies a lazily created def
(`exp->def_attributi`) at the expansion loop's lookup ONLY when the
macro table has none:
- NOT in the table: `silva_conditio.c` evaluates `defined()` through
  `silva_expansio_quaerere`, and clang answers FALSE (a keyword, not a
  macro). Test pins `#ifdef` and `#if defined(...)`.
- NO synthetic `<api>` source: `_def_api_creare` would have created one
  (shifting later source indices) in every file that uses an attribute.
  fons_index -1 + ex_api VERUM, the header's documented "from API" form;
  consumers of def->fons_index already skip < 0.
- NO definition event in `acta`.
- A user `#define __attribute__(x) …` wins (table first).
One parameter suffices: `((a, b(c)))` is ONE argument (commas nest).

Costs, all named: sizeof(SilvaExpansio) +8 → computus gold regenerated
(usus/apex +8, otiosa −8, allocations and lexemes unchanged).
syntaxis_v1 corpus 123 → 125: line 2's `__extension__` passes the
SYNTAX layer only (read as an unknown type name; semantics rejects it
— `__extension__` is NOT accepted). Oracle 470 unchanged (no house file
uses an attribute), M3 6/6.

## 2026-09-25 — `#line` consumed like `#pragma` (silva-migratio T19a)

Found while re-pinning the stale `examen_vectis -corpus` exclusions: 21
of the 22 new rejections were briar-generated files, all failing at
`#line N "x.thistle"`. `#line` is standard C89 (§6.8.4), but the
directive classifier only knew define/undef/include/conditionals/pragma
— everything else was IGNOTA and its tokens flowed into the grammar.
Now SILVA_DIR_LINEA, captured as a directive line and consumed exactly
like `#pragma` (never in the parse stream; `scribere` re-emits it —
byte round-trip pinned). Positions stay PHYSICAL (silva is byte-faithful);
mapping diagnostics through `#line` would be a separate feature. No
oracle-corpus file uses `#line` → no divergence. `#error` (zero house
uses) left as IGNOTA.

Ripple (same day): the first commit was refused by the oratio gate —
the briar fixtures now PARSE, so the identifier index saw their words
for the first time: `summare` (briar fragmenta fixtures, many pinned
sites) → glossary entry `summo` (Medieval Latin, "to sum up") rather
than a rename through pinned fixtures. A fix that makes more files
readable enlarges every census that reads them.

## 2026-10-15 - lazy header lexing (silva_includendum_lexemata)

Profile (percursus, quinta): header provision was 59% of the run, lexing
48% - every caller that hands silva the repository's headers (percursus:
all 552 per file) paid a full lex of each one, though a file includes a
dozen. `silva_includendum_praebere` now only registers the file (fons
index, map keys, text pointer); `silva_includendum_lexemata(exp, incl)`
lexes on the first resolved #include and caches. No new lifetime rule:
tokens were already views into the provided text (silva_lexare never
copies), and all four real callers read into piscina buffers. The guard
check needs no tokens up front - `est_custos` is set by
_plagulam_processare when the file is first processed. silva_scribere's
EOF lookup reads `incl->lexemata` as-is: a header whose tokens are in the
tree was included, therefore lexed; never-included = NIHIL = the old
"no EOF" fallback.

A/B same machine, best of 3 / 2 runs: percursus lib (273 files) 17.2 s
-> 5.9 s wall (2.9x), totality unchanged (273 trees); examen chorda.c CPU
0.16 -> 0.11 s, silva_c89_semantica.c 0.49 -> 0.45 s (examen provides
only the file's closure, so less to skip). silva 55/55.

## 2026-10-15 - indices for the writer's extent lookups and the oracle's responses

`sample` of percursus after the xar clz change: xar ~31% of the run, and
62% of the `xar_obtinere` samples came from three LINEAR pointer-keyed
lookups - silva_scribere `_extentum_quaerere` (identity) and
`_extentum_continens` (containment), where every expanded token of an
object-like macro (si, redde, ZEPHYRUM, Roman numerals) scanned all
function-like invocations twice to find nothing ("numeri parvi" did
not hold for our Latin-macro C), and `silva_oraculum_responsum_quaerere`.

Now: `SilvaExpansio.indices_extentorum` (a pointer to a cache struct, so
lookups through `constans SilvaExpansio*` update it without a cast):
identity = tabula_dispersa keyed by the BYTES of the `invocatio` field
inside the stable xar element (xar never moves elements, so the key
stays valid; the query key is the bytes of the local pointer), first
recorded wins, indexed lazily past a watermark (extenta are append-only
and filled right after xar_addere). Containment = intervals sorted by
(fons, start, record order) + running max of ends per fons; binary
search to the last start <= offset, scan back while the running max
exceeds the offset, keep the minimum record order = exactly the linear
scan's "first recorded". Rebuilt when the count changed. Allocation
failure -> `fractus` -> the linear code (kept as
`_extentum_*_linearis`), never a wrong answer. Oracle: `responsa_per_sedem`
created with responsa, cleared with them, key = bytes of `slot->sedes`.
Public API: `silva_extentum_invocationis`, `silva_extentum_continens`.

Evidence: temporary instrumentation compared every indexed answer with
the linear one and aborted on mismatch - percursus lib + silva/fontes:
~131K identity lookups (plus their containment fallbacks) and ~90K
oracle lookups, zero discrepancies; totality unchanged (273 + 54 trees).
A/B CPU: lib 4.84 -> 4.15 s (-14%), silva/fontes 1.43 -> 1.32 s.

Not done (not hot in the profile): silva_frons `_silvae_extentum` and
silva_arbor `_extentum_laminam_quaerere` are the same linear identity
scan (frons could call silva_extentum_invocationis for expansio->extenta;
extenta_lecta is a separate list).

## 2026-10-23 — definition index: `exp->definitiones` (nexus full sweep 268 → 106 s)

**Found by profiling briar's preparation on a fresh clone.** `corpus_symbola_generare` runs `nexus.sh -renovare`. The full sweep (2,988 files) took 251–268 s, and `sample` put 48% of it in `_def_ad_indicem` plus 22% in `nexus_ordines_fundere`, which was `silva_macro_vista` inlined. Both found "definition k" by scanning `acta` from the start (the header said so: "O(acta) per vocatum - satis ad mensuram v1"). nexus_ordines asks for every k, and for every token of every body: definitions × events × tokens per file. latina.h alone brings thousands of definitions (every Roman numeral), so every file paid it.

**Change.**
- `SilvaExpansio.definitiones` (Xar of i32) holds the `acta` position of each DEFINITIO event, in order. It is appended in `_eventum_scribere`, the only writer of `acta` (no truncation or rewrite exists).
- `silva_macros_numerus` becomes `xar_numerus(definitiones)`.
- `_definitio_ad_indicem` is the O(1) lookup used by `silva_macro_vista` and `_def_ad_indicem`, so `silva_macro_corpus_numerus` / `_lexema` are O(1) too.
- The struct is internal to the amalgam: silva/amalgama/silva.h is unchanged, so consumers see no ABI change.

**Evidence.**
- In a fresh clone the sweep went 251/268 → 103/106 s.
- In quinta, `nexus.tsv` before vs. after is byte-identical apart from the header timestamp and rows of the four edited files (2,423,867 rows compared); `inclusiones.tsv` is identical.
- New test "indicem definitionum" in probatio_silva_expansio.c: `#undef` lines between definitions (one of an undefined name), a function macro and a redefinition, plus out-of-range indexes. It exists because the old cases had no non-definition events, so ordinal and position coincided.
- Plant: storing the ordinal (`xar_numerus(definitiones) - I`) instead of the position turns it red at the BETA check; restored, green.

**Next in the same profile (not done):** the remaining sweep is flat. The largest item is value extents (`_extentum_valoris` + `silva_valor_extensionem`, ~13%), then `_nodum_processare` and Xar/hash appends.

## 2026-11-03 — silva budget step 2: one name table with slots (no per-generation tables)

**Profile (percursus parse-only, after 1b).** Expansion (`silva_expansio_expandere_reliqua`) was 11.5% of the run, and 65% of that was hash work: `tabula_dispersa_inserere` 39% (plus its growth), `tabula_dispersa_invenire` 25%. Cause: every generation created a FRESH TabulaDispersa (64 slots) and replayed every event of `acta` into it by name. latina.h alone defines thousands of macros (all the Roman numerals), so every generation of every file inserted thousands of keys into a table that grew from 64 by rehashing.

**Change.**
- `exp->sedes_macrorum`: one table per exp, title (chorda) -> `SilvaMacroSedes*`, created when the first event for that title is written. It replaces both `exp->macros` (the live table) and the per-generation tables.
- `SilvaMacroSedes { def_viva; def_positionalis; signum; }`. The live state is `def_viva`. The positional table of a generation is `def_positionalis`, valid only when `signum` equals `exp->signum_activum`. A new generation takes a new stamp (`exp->signum_ultimum++`, 0 reserved for "live"), so every slot written by an older generation reads as absent: an empty table with no allocation.
- `SilvaEventum.sedes`: each event carries its title's slot, so replay is two stores with no hashing.
- `_eventum_scribere` is now the only writer of both `acta` and the live state; the three separate table writes (#define, #undef, API) are gone, so the two can't drift.
- Nested generations (argument pre-expansion) pass stamp 0 and keep the enclosing stamp active, exactly as `tabula == NIHIL` kept `tabula_activa` before.
- Public API unchanged: `silva_expansio_quaerere` keeps its signature, and `silva_expansio_macros_ad_lineam` still returns its own TabulaDispersa built from `acta`. SilvaExpansio and SilvaEventum are internal to the amalgam (silva.h only forward-declares SilvaExpansio); outside readers of `acta` read fields by name.

**Bench** (`silva_mensura.sh`; baseline re-taken at 7dfcd325 in the same session; load rose 2.9 -> 4.7 between runs, so the ms columns are noisy and even the unchanged glr phase is +11%):

| | before | after |
|---|---|---|
| percursus parse-only: instructions | 310.8 G | 306.1 G (-1.5%) |
| percursus -semantica: instructions | 718.2 G | 713.1 G |
| peak RSS parse / -semantica | 714 / 2579 MB | 660 / 2271 MB (-8% / -12%) |
| computus usus per file | 41.4 MB (stml.c) | 39.6 MB |
| profile: expansion share of run | 11.5% | 7.4% (subtree -36%) |

Time fell more than instructions: the removed work was inserts into a table that grew and rehashed to thousands of entries each generation, i.e. cache misses rather than instructions (same pattern as 1a). Allocations per file rise slightly (one small slot per title instead of a few large tables per generation).

**Equivalence.** aequivalentia -conferre vs a basis built from 7dfcd325: 482/483 byte-identical (silva_expandere.c itself changed).

**Test.** New section in probatio_silva_compat_expansio.c, "status ad punctum per generationes": a later #define stays invisible at an earlier point in the SECOND generation (`A X ... #define X 3`, with A -> B -> 2 forcing two generations); argument pre-expansion sees the state at its own point (`F(F(2))` then `#undef F`); a three-generation chain ending in a deleted name. The new cases pass on the old code too (run with the old expander swapped in), so they pin existing semantics.

**Plants** (silva.planta, all red on probatio_silva_compat_expansio): A stamp not renewed per generation; B nested generation switches to the live state; C deletions ignored in replay; D live state not cleared on #undef; E stamp not checked on lookup. B was GREEN at first with `F(G) ... #undef G ... F(G)`: the next generation's rescan is positional and re-expands G at its point, which hides the fault. It turned red only once the argument held the macro's own name, `F(F(2))`: the outer expansion paints F in its output, so the rescan can't recover it.

**Computus golden.** Memory columns only (allocationes, apex, usus, otiosa; e.g. arrays.c allocations 4501 -> 4499: no per-generation table). Regenerated in the same commit.

**What's left (not done).** Lookups are now ~40% of expansion: every generation rescans the WHOLE stream and hashes every identifier again. Two directions: (1) intern at lex time, so tokens carry a title id (changes SilvaToken/materia, an API change, outside steps 1-3); (2) stop rescanning unchanged stretches (a semantic redesign of the generation model, which `strata_out` exposes).

## 2026-11-06 — notable directive lines (budget fusionis item 5b)

`_directivam_capere` builds the line copy itself now (no `_lamina_capere`) so that, in the same loop, it can note whether any token carries `SILVA_TOKEN_COMMENTUM_LEXATUM`, whether sources mix, and whether the line belongs to `fons_capturae` (set in `silva_expansio_directivas_processare` from the first token of the list it was given). Such lines' indices go into `directivae_notandae` (i32, increasing); a failed allocation drops the whole list (NIHIL = every line must be read). The comment table walks only these. Details in silva_annotationes.worklog.md (item 5b).

## 2026-12-09 — basename registration ranks duplicates (found by the Windows port)

`silva_includendum_praebere` registers every offered header under two keys: its canonical path and its basename, "first wins" on both. A bare `#include "latina.h"` from `lib/x.c` falls through to the basename key, and there are three `latina.h` in the tree (the real one and two fixtures; eleven header basenames are duplicated in all). Which one was "first" depended on the order the caller's directory walk returned files: APFS happened to give `include/` early, NTFS lists alphabetically and gave `briar/probationes/fixa/.../latina.h` (a 32-line stub). The first native Windows build of `examen` rejected 45 of 493 lib files that the Mac accepts, exactly the files that include `latina.h` directly.

**Change.** On a duplicate basename the new header replaces the registered one only if `_praebitionis_gradus` ranks it strictly better: 0 = a path segment `include/`, 2 = a path segment `fixa/` (checked first, so `fixa/.../include/x.h` stays a fixture), 1 = everything else. Equal grades keep first-wins, so callers that offer directories in a deliberate order (`ambigua`, `formator`) are unaffected. The canonical-path key is untouched. Same ranking as `nexus_ordines_capitis_gradus` (2026-09-07), now applied where the decision is made instead of in each tool's walk.

**Absolute paths.** The first version matched `include/` only at the start of a relative path. `probatio_officina_vindex` offers absolute paths, so real header and fixture tied and the fixture still won (for `postulata_posix.h`). The grade now looks for the segment anywhere.

**Policy in the core.** Two repository directory names now live in the expander. A host with another layout loses nothing (all grade 1 = old behaviour). Path back if a host needs its own order: a comparator on `SilvaExpansio`, called where `_praebitionis_gradus` is called.

**Tried and withdrawn: sorting `directorium_ambulare`.** Sorting each directory's entries makes the walk identical on every filesystem, but on the Mac it broke `probatio_officina_vindex`, `probatio_officina_lanceatores` (interpreter: "forma localis ignota" in `piscina_generare_dynamicum`) and amalgamare's censor-corpus gate, with or without this expander change (bisected on the mini). So something on the officina side still depends on header offer order through a route that does not pass through this function. Not found. Until it is, the walk stays in system order.

**Verification.** Mac mini: `amalgamare.sh` VERIFICATUM (standalone, hospes 40/40, nm-intersectio 0, censura); officina 19/19; `examen` over lib/*.c byte-identical to before the change (663 lines). Windows (MSVC build): 493/493 ACCIPE, output byte-identical to the Mac's. NOT run: the silva suite on the mini (blocked there by the missing `/opt/homebrew/bin/python3`, unrelated).
