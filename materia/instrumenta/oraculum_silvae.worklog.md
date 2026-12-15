# oraculum_silvae — worklog

## 2026-09-24 — born (silva-migratio-plan T2)

**What it is.** One source, two binaries. `-DORACULUM_PIGNUS` compiles
against `silva.h` of the amalgam at the pinned commit (`PIGNUS=7a4847b0`
in `materia/oraculum_silvae_struere.sh`) and links ONLY that amalgam's
object; without the define it compiles against live silva's headers and
links `silva/build/*.o` (the shim's exclusion list). Output: one
tab-separated line per file — `octeti circuitus emissio stml errores
semantica`, plus `lectio comparator` under `-legere` (live only).

**The one real difference between the builds** is the vendored substrate:
the amalgam renames it (`SilvaPiscina`, `SilvaChorda`, `silva_piscina_*`);
silva's own functions keep their names. So the alias block covers only
`PiscinaOraculi`, `ChordaOraculi` and two arena calls. Live headers the
tool needs: `silva_contextus.h`, `silva_c89_oraculum.h`,
`silva_scribere.h`, `silva_arbor.h`, `silva_c89_semantica.h`,
`silva_tabulae_c89.h` — from T7 on, these names are part of the facade
this tool proves. (The plan first named `silva_parsare.h`; the real
entry `silva_c89_parsare` lives in `silva_c89_oraculum.h`.)

**Isolation is checked, not assumed.** The build asserts that every
symbol the pinned tool object needs is defined by the amalgam or is on
a fixed libc list. First run it fired on six innocent names the
COMPILER emits (`printf` → `puts`/`putchar`, `__stack_chk_*`,
`__chkstk_darwin`, `__sprintf_chk`) — list extended, second line of
`LIBC` says why. Plant: a call to the unprefixed house
`piscina_vacare` under `ORACULUM_PIGNUS` → "ISOLATIO VIOLATA:
piscina_vacare", exit 1.

**`-legere` compares like with like.** silva's M2 gate only runs the
parsura comparator AFTER bytes diverge (as diagnosis), so whether a
fresh parse and a loaded document compare equal on healthy files was
never measured. The tool therefore loads BOTH documents — the pinned
one and the live one — with the live reader and compares the two loaded
parsurae (FIDELITAS). `lectio` = the pinned document, read by the live
reader and emitted, equals the source. Negative control: one byte of a
pinned document changed → `lectio=vitium:STML parsari non potuit@40`.

**Default context = latina.h lexicon** (`silva_contextus_latinam_addere`),
so the expansion machinery is exercised; `-nudum` = no context, the
shim's mode. Consequence seen on day one: `include/latina.h` hashes no
symbols — with the lexicon loaded, `LATINA_H` is already defined and the
guarded body is an untaken arm. Correct, not a bug.

**Semantics digest is in INDEX order** (registration order = source
order), not sorted as the plan first said — index order is the stronger
check and nothing in the migration should reorder registration. If a
switch ever does, that is a named divergence, not a reason to sort.

**Cost — and the arena bug it exposed.** Corpus = the shim's
(`lib/*.c include/*.h silva/fontes/*.c`, 390 files today). First
measurement: pinned 21 s, live `-legere` **8 min 47 s, 293 s of it
system time**. Cause: `piscina_vacare` RETAINS its blocks; after
`lib/biblia_dr.c` (6 MB source, ~4 GB resident with `-legere`, the
STML document alone 61 MB) every later file paid for the retained
memory — 389 files without biblia took 1 min 47 s. Fix: a fresh arena
per file, destroyed after (comment at `principale`). Now: pinned
`-stml` **10 s**, live `-legere` **29 s**; 390/390 lines identical
between the two builds, 390 `lectio=idem comparator=aequales`. Amalgam
object: compiled once per pin, ~6 s.

**Checks run.** (b) five files (a roundtrip fixture, `lib/chorda.c`,
`include/latina.h`, a syntax error, `lib/piscina.c`): identical lines.
(c) plant in LIVE `silva_scribere_fontem` (emission shortened by one
byte) → all five live lines `circuitus=dispar`, pinned lines unmoved.
A trap on the way: zsh does not word-split `$FILES`, so the first
"identical" diff compared two identical error messages — always count
the lines before trusting a diff.

## 2026-09-24 — the gate (silva-migratio-plan T3)

**`materia/oraculum_probare.sh`, gate `oraculum-silvae`.** Builds live
silva's objects itself (silva's runner with a filter no probatio
matches: steps 1–2 compile, nothing runs — a gate over stale objects
judges yesterday's code), builds both binaries, runs pinned `-stml`
and live `-legere` over the corpus, and compares every column per
file. Corpus = the shim's (`lib/*.c include/*.h silva/fontes/*.c`) +
the M3 roundtrip fixtures (`probationes/fixa/roundtrip/*.{c,h}` — at
the repo ROOT, not under silva/) = **468 files, 40 s**. Green at
birth with an EMPTY `materia/oraculum_silvae.dispares`.

**Named divergences, never counted.** `via<TAB>columna<TAB>causa`; a
named row that no longer differs is STALE and red. Plants: live
emitter shortened by a byte → 468 × {circuitus, emissio, lectio}
unnamed, exit 1 (stml and comparator did not move — the writer was
untouched, which is itself a check that the columns are independent);
a named row for an agreeing file → STALE, exit 1; a pin that does not
exist → `git show` fails, exit 2. Positive control (the half a
negative probe cannot give): the same emitter plant on one file with
its three columns named → `sanum (nominati 3)`, exit 0.

**Birth measurement — do silva's and materia's STML TEXTS agree?**
Yes: `shim_probare.sh -stml` = STML idem 399, circuitus (bis) idem
399, comparator idem 399 (one file has no root node). So the `stml`
hash column stays a byte column. NB this is the SUBTREE writer; the
whole-file writer's frontend sections (`<fontes>`, regions,
directives) meet materia for the first time at T6/T10 — if they
diverge there, they are named then.

**Finding on the way: the registered shim gate ran ONE oracle of
three.** `STML_AGERE` defaults to FALSUM in `shim_c89.c`; the STML
comparison, the double round trip and the tree comparator run only
under `-stml`, and pythonica's `materia-shim` gate called the runner
bare. Every document (materia-spec §10, the migration spec §2,
memory) said "three oracles". Fixed in the gate table (`-stml`, 17 s
vs 15 s). Lesson for the house doctrine "silent gate ≡ dead gate": a
gate can be partly dead — read the COMMAND the gate table runs, not
the runner's header.

## 2026-09-25 — the pinned side reads today's latina.h (silva-migratio T18)

T18 added a one-line description at byte 0 of include/latina.h (briar's
`-bibliothecae` reads `/* latina.h - … */` there). Dry run in a scratch
snapshot: 810 unnamed divergences, every house file. Cause, shown on a
six-line file: only the `stml` column (and the comparator reading it)
differs — tree, emission, errors and semantics are equal. silva does
not read latina.h from disk: it carries a compiled-in copy
(silva_latina_datum.c, loaded as source 0), so the pinned binary
carried 7a4847b0's latina.h. Every token expanded from a latina macro
records its home inside latina.h (`<lex-static f="0" b="12300"
linea="399">`, `def-l="399"`); the new line moves each by +1 line and
+65 bytes on the live side only. Columns stay (a whole line inserted);
an append at the END would not diverge at all — positions, not size.

Decision (Fran, option 1): code from the pin, INPUTS from today.
latina.h is input (the house lexicon), like the system stand-ins that
both sides already read from disk; it was the only input baked into the
binary. `oraculum_silvae_struere.sh` now keeps the pinned amalgam
pristine as `silva.pignus.c` and builds `silva.c` by transplanting
today's `silva_latina_textus`/`silva_latina_mensura` block (markers
anchored at line start, exactly one each on both sides, transplanted
length == datum length — else FRACTA, never a silent fallback to the
stale copy); the datum's sha is cached in `latina.sigillum`, so the
pinned amalgam recompiles only when latina.h changes. The pin does NOT
move.

Evidence: with unchanged latina the transplanted amalgam is
byte-identical to the pristine one; plant A (end marker broken) →
builder exit 1 with the counts named; plant B (pristine amalgam forced,
hash kept) → 810 innominati; restored → clean. Other owed gates (25)
run in the snapshot: 19 green; the 6 red fail identically WITHOUT the
latina change (snapshot artefacts: one-commit history for probatio_git,
no Mach-O build products, frigida/briar-fumus/silex-semen environment).

## 2026-10-30 — pinned oracle output cached by content (budget B1 A6)

`materia/oraculum_probare.sh` ran the pinned oracle over all 881 files
on every gate run (~34 s of the ~80 s gate). That oracle is silva at a
fixed commit. Its output for a file is a pure function of the pinned
code, the path and the file bytes: the Latin lexicon is built in, and
no IO happens besides reading the file. So each file's line and STML
document now live in `build/oraculum_silvae/memoria/<key>/`, named
`<sha256 of file>.<path with / as %>`. The pinned oracle runs only on
files whose key misses.

Key gotcha: hash the OBJECTS (oraculum.o + amalgama.o), not the binary.
`oraculum_silvae_struere.sh` relinks the pinned binary every run, and
the link is not deterministic (new sha each time), while the compiles
are. Keying on the binary missed 100% and pruned the cache every run.

Cached documents are hard-linked into `documenta/` (577 MB; copying
would eat the savings). `documenta/` is rm -rf'd each run, which
removes only the links. A default-corpus run prunes cache entries it
did not use, plus other keys' directories.

Measured at load 13: cold 91 s, warm 42-45 s. pignus.txt and all 881
documents are byte-identical to the uncached run. Plant: corrupt one
cached document → the live oracle names include/actio.h (lectio
dispar, comparator lexema/valor), gate FRACTUM.

## 2026-11-17 - the pin moved: 7a4847b0 -> 23e9b5b1 (Fran's decision)

First move since T2. Cause: officina M5b I.6b (23e9b5b1) makes silva
resolve the type inside `sizeof(type)` during analysis, so an unknown
type name there is now reported (EXAMEN_CODEX_TYPUS_NOMINATUS_IGNOTUS)
like in any declaration. The oracle analyses each file alone, without
its headers, so every `sizeof(HeaderType)` gained one diagnostic and
the `semantica` seal changed for 136 files (gate: nominati 5,
innominati 136).

Measured before moving (verbose copies of this tool, printing each
symbol and diagnostic, built against the amalgam at 9896b64aa and at
23e9b5b1, run over all 136 files): 862 diagnostics added, all code 4,
all on a line holding `magnitudo`/`sizeof`, none duplicated, no line
removed, order of the rest unchanged.

Why not name them in dispares: a named line holds only for today's
file content. Any file that later gains its first `sizeof` of a header
type would diverge from the old pin again and turn the gate red, and
any file that loses its last one would go stale. That is a standing
tax on every edit in lib/, not a one-time record.

Consequence: the five lines named under the old pin (lib/sonitus.c
stml/lectio/comparator from a1b658d4; lib/credo.c and lib/filum.c
semantica from c07d0259) no longer differ, because the new pin carries
those changes itself. The gate named all five STALI on the first run
under the new pin (so stale detection still bites); they were removed
with a dated note in the dispares file. After that: sanum, 975 files,
0/0/0. Cold run 59 s (cache is keyed by the pin's objects, so all 975
files were re-run once), warm 30 s.
