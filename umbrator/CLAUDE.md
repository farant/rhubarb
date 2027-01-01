# umbrator — the shader language, a materia client

**Status: all six build steps done (tokenizer, tree, checker, HLSL
and C emitters with the tool, the real shaders moved, the Metal
emitter), 2026-12-19. The Metal text compiles and links on a Mac,
held by the gate there, and since 2026-12-19 it draws: the Metal
backend `lib/pictrix_macos.m` passes the card suites on the Mac
mini with these shaders.**
Spec: `project-specs/umbrator-spec.md` (decisions U1–U8, the language in
section III, the six scene shaders rewritten by hand in section XI).
It is step 6 of `project-specs/pictura-gpu-spec.md`. Substrate changes
in materia so far: **none** (keep it that way; a change inside
`materia/` owes every client's suites).

One shader source in the house Latin, translated at build time into
HLSL text, Metal text and the C structs of the parameter blocks.

## What exists

- `fontes/umbrator_lexicon.{h,c}` — the token kinds (57, prefix
  `umbrator-`). `UmbratorLexGenus` in the header is the source of
  truth; the table in the `.c` follows its order.
- `fontes/umbrator_lector.{h,c}` — the tokenizer. One mode; every byte
  lands in a token; the tokens joined give back the source.
- `probationes/probatio_umbrator_lector.c` — the tokenizer gate.
- `grammatica/umbrator.registrum.stml` — the node declaration: 34
  node kinds, 109 slots, every "missing" message. Cooked into
  `fontes/umbrator_registrum_coctum.{h,c}` by `./materia/coquere.sh
  umbrator/grammatica/umbrator.registrum.stml -scribere` (needs clang:
  run it on a Mac; never edit the cooked files). The build action is
  `registrum_umbrator` in the root `aedificatio.stml`.
- `fontes/umbrator_registrum.h` — slot enums per node kind, written
  by hand; `probatio_umbrator_registrum` checks each against the
  cooked table by name.
- `fontes/umbrator_arbor.{h,c}` — the tree builder:
  `umbrator_arbor_parsare` (never fails on bad source; every byte
  lands in the tree) and `umbrator_arbor_diagnostica` (the located
  errors, derived from the declaration).
- `probationes/probatio_umbrator_arbor.c` — about 120 small sources,
  each with its expected tree written out in a short notation
  (`binarium(a + binarium(b * c))`), expected error counts, and the
  rule that the tree written back equals the source.
- `probationes/probatio_umbrator_totalitas.c` — generated garbage,
  every shader cut at every byte, mutated shaders, huge inputs.
- `probationes/fixa/umbratores/*.umbrator` — the eight sources of spec
  section XI, copied out. They are the corpus every later gate reads.
- `fontes/umbrator_typi.{h,c}` — the type numbers and the table of the
  20 built-in functions (`UMBRATOR_INSITAE`): parameter shapes, result,
  pixel-only flag, and the HLSL and Metal spelling of each. The
  spellings are NOT verified until the emitters use them (steps 4, 6).
- `fontes/umbrator_iudex.{h,c}` — the checker. `umbrator_iudicare`
  takes a table of sources (path + text) and the root's path; it reads
  no files. It returns the located errors (`UmbratorCulpa`, 60 codes)
  and, for a sound unit, the cooked blocks, structs, resources and
  functions, the type of every expression
  (`umbrator_iudicium_typus`), and per function the blocks, textures
  and samplers it uses, closed over calls.
- `probationes/probatio_umbrator_iudex.c` — about 130 accepted
  sources (each asserts a type through `T a = EXPR;`), about 260
  refused ones (each with its error code and the byte it must point
  at; every code has a case), includes, the eight real shaders with
  their resource sets, and 3,000 mutated shaders.

## Choices that are not obvious

- **Type names and built-ins are identifiers**, not keywords (`f4`,
  `m4`, `textura2`, `vacuum`, `lege`, `misce`). Only statement and
  declaration words are keywords. The checker resolves the rest from
  its tables, so the type table lives in one place.
- **A number is one greedy run** from a digit over letters, digits,
  `_` and `.`. Well-formed runs are NUMERUS_INTEGER or
  NUMERUS_FLUITANS; anything else (`1.0f`, `0x1F`, `1.`) is ONE
  NUMERUS_PRAVUS token, so the error points at the whole thing.
- **A sign is its own token**: `-1` is MINUS, NUMERUS. The exception
  is inside an exponent (`2.5e-3`).
- **Strings have no escapes** (they only name files for `includere`)
  and end at the line end: CHORDA_APERTA. A comment with no close runs
  to the end of the source: COMMENTUM_APERTUM. Both are substantive
  kinds, so the tree builder must report them; they can not vanish as
  trivia.
- **`//` is not a comment** (house comment form only).
- A lone CR is IGNOTUM; CRLF is one LINEA.

## Tree builder: what to know

- **The tree is syntax only.** `f4 c = x;` is a declaration because
  two identifiers follow each other; nothing else is checked. The
  language rules (declarations first, the strict `per` form, what may
  be assigned, types) belong to the checker, step 3.
- **Errors are data, not failures.** What can not be placed becomes a
  `malum` node; a required piece that is missing leaves its slot
  empty. `UmbratorParsura` counts both, and the derived diagnostics
  are exactly `mala + absentiae` (the tests hold this for every
  input).
- **Recovery points**, so that one mistake costs one function: a
  top-level keyword ends whatever is still open; inside a block a bad
  run ends after `;` or before `{`, `}` or a statement keyword;
  between `( )` it ends before `,` or `)`.
- **Commas are strict.** A leading, doubled or trailing comma, and an
  element without a comma, each become `malum`.
- **Nesting limit 128** (`UMBRATOR_ARBOR_LIMES`). It also counts
  left-to-right chains (`a + b + c`, `a.b.c`), because those make the
  tree tall and materia's own walkers recurse over height: without
  it 20,000 terms overflowed the stack inside materia. A sum of more
  than about 120 terms in one expression is therefore refused.
- **Precedence is C's**, nine binary levels. The spec's first draft
  had it slightly wrong; the spec is corrected.
- **Found in the substrate, not fixed:** `materia_diagnostica_derivare`
  is quadratic in source size (140,000 clean tokens: 3.4 s; 520,000:
  52 s; tokenizer plus builder do those in 0.1 s). Real shaders have
  hundreds of tokens. The garbage test skips diagnostics above
  20,000 bytes for this reason.

## Checker: what to know

- **The rules it decided are in `fontes/umbrator_iudex.worklog.md`**
  (one name per unit, no shadowing; no implicit conversions except
  that a written whole number takes its neighbour's type; strict
  `per`; assignment only as a statement; stage rules through calls).
- **Declared before use**, across includes too; so there is no
  recursion, and resource sets close with a plain OR at each call.
- **One mistake, one error:** a wrong operand gives type NULLUS, and
  NULLUS is silent everywhere else.
- **A file with syntax errors is not judged further:** it yields
  SYNTAXIS errors only and none of its declarations exist.
- **Not checked:** use before assignment (D3DCompile refuses it, with
  our line number); that a vertex entry's struct matches the pixel
  entry's parameter.
- **Arrays** exist only as `truncus` members (`f4 foci[32];`, `m4 x[N]`,
  1 to 256): read `block.name[i]` with an i32 index. A written index is
  checked; a computed one is the author's duty (put it under a `per` with
  the same bound). An array is no value and cannot be assigned. No other
  element types: smaller ones pack differently in HLSL and Metal.
- Limits: 256 locals in scope, 16 arguments in a call, 1024 loop
  steps.

## Emitters and tool: what to know

- `fontes/umbrator_hlsl.{h,c}` — `umbrator_hlsl_scribere`: a sound
  unit to HLSL text. Blocks are a struct inside a cbuffer of the same
  name, so `quadrum.lux` prints as written. Output lines stand on
  their source lines (`#line`), so a Direct3D compiler error names
  our file and line.
- `fontes/umbrator_c.{h,c}` — header and source text of the generated
  C file: block structs, entry names, resource masks, the HLSL text.
- `fontes/umbrator_fontes.{h,c}` — reads a root file and its includes
  from disk into the table the checker takes.
- `tools/umbrator.c` -> `bin/umbrator` (`./tools/umbrator_struere.sh`;
  Windows: `./tools/windows/instrumentum_struere.sh umbrator`):
  `proba FILE...`, `hlsl FILE`, `generare -caput H -corpus C
  NAME=FILE...`. Errors print as `file:line:column: message [code]`
  with the source line and carets.
- `probationes/probatio_umbrator_hlsl.c` — exact text for a small
  shader, every construct and all six scene shaders compiled by
  D3DCompile with warnings as errors (Windows only; elsewhere the
  text checks still run), line fidelity, the loader, the C file.
- `fontes/umbrator_metal.{h,c}` — `umbrator_metal_scribere`: a sound
  unit to Metal text. Resources are not global in Metal: entries
  take the ones they use as parameters and every call passes them
  down (the checker's per-function sets). Read
  `fontes/umbrator_metal.worklog.md` before touching it: it says
  what was verified on the Mac mini, how, and what was not.
- `umbrator metal FILE` prints the Metal text; the generated C file
  carries `UMBRATOR_<NAME>_METAL` beside `_HLSL`.
- `probationes/probatio_umbrator_metal.c` — text checks (exact text
  of one shader, forms, resources passed down, lines); runs
  everywhere.
- `fontes/umbrator_metal_machina.h` (`_macos.m`, stubs `_posix.c`,
  `_windows.c`) — hands Metal text to the SYSTEM's runtime compiler
  and links a vertex + pixel pair into a render pipeline. Needs no
  `xcrun metal` (the mini has none). Test-only so far.
- `probationes/probatio_umbrator_metal_machina.c` — **on a Mac**
  every file of `lib/umbratores/` and both emitter fixtures must
  compile without warnings and link. Its list of files is written
  out: **a new `.umbrator` file must be added there.** Off the Mac
  it only checks that emission works and that the stub says no. It
  catches what does not compile or link, not a wrong meaning
  (`sample(c, uv, 0.0)` for `level(0.0)` compiles).
- `probationes/fixa/emissio/` — two sources for the emitter tests
  (`parvus`, `omnia`: every construct of the language).
- **Reserved names are refused by the checker** (`nomen-reservatum`),
  never renamed by an emitter. The list is hand-made; see
  `fontes/umbrator_hlsl.worklog.md`.
## Where real shaders live (step 5)

- Sources sit beside the libraries that use them: `lib/umbratores/`
  holds the scene shaders of `lib/statua_pictrix.c`, the overlay of
  `lib/pictrix_ordo.c` (`monstrator`) and the demo's shader
  (`specimen`, used by `tools/pictrix_specimen.c`).
- `./tools/umbratores_generare.sh` writes three pairs
  `include/T.h` + `lib/T.c`: `statua_pictrix_umbratores`,
  `pictrix_ordo_umbratores`, `pictrix_specimen_umbratores` (build
  action `umbratores_statuae`; under the generata gate, so source and
  generated files are committed together; `-probare` compares). A
  new shader for another library is a new pair: add a case to the
  script and two `exitus` lines to the action.
  On Windows: `UMBRATOR_BIN=bin/umbrator.exe
  ./tools/umbratores_generare.sh`.
- A block struct is named after the file that declares it, so two
  generated headers that both include `communis.umbrator` would each
  define `UmbratorCommunisQuadrum`; no translation unit includes two
  such headers today.
- `probationes/fixa/umbratores/` stays as the FROZEN corpus of this
  subsystem's tests (token counts, resource sets). It started as a
  copy of the real shaders and does not follow them.
- `lib/umbratores/*.umbrator` is covered by the umbrator gate (the
  Metal compile test reads every file). A broken source is also
  caught by the generator refusing, by the generata gate, and on
  Windows by the card suites.

## Not built yet

Hand-written HLSL that stays on purpose: the
Direct3D backend's own blit in `lib/pictrix_windows.c` (it belongs
to that backend) and the small shaders inside the card tests.
Deferred gates: canon, STML round trips.

## Running

- Mac: `./umbrator/compile_probationes.sh`
- Windows: `./tools/windows/probationes.sh
  umbrator/probationes/probatio_umbrator_lector.c` (the runner takes a
  test file path for suites outside the root `probationes/`; several
  paths may follow each other)
