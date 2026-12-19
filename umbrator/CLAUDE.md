# umbrator — the shader language, a materia client

**Status: build step 1 of 6 (skeleton + tokenizer), 2026-12-18.** Spec:
`project-specs/umbrator-spec.md` (decisions U1–U8, the language in
section III, the six scene shaders rewritten by hand in section XI).
It is step 6 of `project-specs/pictura-gpu-spec.md`. Substrate changes
in materia so far: **none** (keep it that way; a change inside
`materia/` owes every client's suites).

One shader source in the house Latin, translated at build time into
HLSL text, Metal text and the C structs of the parameter blocks.

## What exists

- `fontes/umbrator_lexicon.{h,c}` — the token kinds (55, prefix
  `umbrator-`). `UmbratorLexGenus` in the header is the source of
  truth; the table in the `.c` follows its order.
- `fontes/umbrator_lector.{h,c}` — the tokenizer. One mode; every byte
  lands in a token; the tokens joined give back the source.
- `probationes/probatio_umbrator_lector.c` — the tokenizer gate.
- `probationes/fixa/umbratores/*.umbrator` — the eight sources of spec
  section XI, copied out. They are the corpus every later gate reads.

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

## Not built yet

The node declaration (`grammatica/`), the cooked tables and the tree
builder (step 2), the checker (3), the HLSL and C emitters and
`bin/umbrator` (4), moving the real shaders (5), the Metal emitter (6).
Deferred gates: canon, STML round trips.

## Running

- Mac: `./umbrator/compile_probationes.sh`
- Windows: `./tools/windows/probationes.sh
  umbrator/probationes/probatio_umbrator_lector.c` (the runner takes a
  test file path for suites outside the root `probationes/`)
