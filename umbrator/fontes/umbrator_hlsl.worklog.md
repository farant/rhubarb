# umbrator_hlsl / umbrator_c / umbrator_fontes — worklog

## 2026-12-18 — build step 4: HLSL and C emitters, the tool

### Shape of the HLSL (tried on fxc and D3DCompile before writing)

- A block is `struct Quadrum { ... }; cbuffer Quadrum : register(b0)
  { Quadrum quadrum; };`. The same name for struct and cbuffer
  compiles, and `quadrum.lux` then prints exactly as written. This
  is also the shape Metal wants (a struct passed by reference), so
  the two emitters can share the expression walker in step 6.
- `SV_VertexID` must be `uint` (fxc X4576 for `int`). Our language
  has only `i32`, so the entry gets `uint umbrator_K : SV_VertexID`
  and the body opens with `{ int K = (int)umbrator_K;` on the line
  of its brace. Hence the prefix `umbrator_` is reserved.
- Vertex parameter n is `ATTRn` (pictrix's convention), counting
  attribute parameters only. Struct members: `positio` is
  `SV_Position`, the others `TEXCOORDn` in order. `pixelum f4` gets
  `: SV_Target`; `pixelum vacuum` gets nothing.
- `m4 * x` becomes `mul(a, b)` whenever the LEFT operand is m4 (the
  checker allows only m4 * f4 and m4 * m4).
- A written whole number that the checker typed as f32 gets `.0`
  (`x * 2` -> `x * 2.0`, `f4(p, 1)` -> `float4(p, 1.0)`), so no
  implicit conversion is left for the target compiler to warn about.
- `- -a` keeps its space (it must not become `--a`).
- Source parentheses are tree nodes (GREX) and are printed as
  written; the emitter adds none. Precedence is C's in all three
  languages, so none are needed.

### Line fidelity

Every function starts with `#line N "file"`, and each statement and
brace is put on the output line that stands for its source line: up
to three blank lines are padded, a bigger gap gets `#line N`. A
statement written over several lines is contracted onto its first
line. Checked two ways: every output line carrying `return`,
`discard;`, `for (` or `if (` must sit on a source line carrying
`redde`, `excide`, `per (`, `si (` (53 lines over the six scene
shaders); and a real D3DCompile error (uninitialised local, X3578)
must name `casus.umbrator(14,`.

Comments are dropped. Declarations (blocks, resources, structs)
come first without `#line`, then all functions in declaration
order, entries that the caller does not pick included.

### Reserved names (the question step 3 left open)

Decided: the CHECKER refuses them (`nomen-reservatum`), so a source
is either portable or an error; the emitters never rename. Reserved:
an empty name, a leading `_`, `__` inside, a list of HLSL and
C++/Metal keywords and intrinsics, the prefixes `Texture Sampler
RWTexture SV_ umbrator_ texture sampler packed_ gl_`, and a machine
type name followed by a digit (`float4`, `int2x2`, `half3`). First
version treated `int`/`float` as plain prefixes and refused `intus`
and `inter`; narrowed to "prefix + digit". The name is still
declared after the error, so its uses do not cascade.
The list is hand-made from memory of the two languages, not derived
from their specifications: a clash it misses shows up as a target
compiler error (with our line number).
NOT reserved: latina.h macro words and Roman numerals. A block
member with such a name would break the generated C header; clang
or cl would say so at once.

### The generated C file

- One C struct per block, `f32 x[IV]` for f4 and `f32 x[XVI]` for
  m4 (blocks hold nothing else). Named after the DECLARING file:
  `communis.umbrator` + `Quadrum` -> `UmbratorCommunisQuadrum`,
  written once however many shaders include it.
- Per shader: entry names, three bit masks (blocks, textures,
  samplers used by the two entries together, closed over calls),
  and the HLSL text as string pieces of at most 60 source bytes.
- First line carries GENERATUM. The file is NOT registered with the
  generata gate yet: where shader sources and the generated file
  live is step 5's decision. A sample is under build/umbrator/.

### The loader

`umbrator_fontes_legere` reads a root and what it includes, all
relative to the root's directory. Bug found by the first test run:
it kept a pointer into the caller's path buffer as the root's name;
the test passed a stack buffer and every `#line` lookup failed. It
copies now.

### Not done / not verified

- The emitted HLSL has NOT been run on the card: it compiles (all
  12 entries of the six scene shaders, plus a shader touching every
  construct, warnings as errors), but pictures only come in step 5.
- Use of a local before assignment is still not checked by us;
  D3DCompile refuses it (that is the error test above).
- The Metal column of the built-in table is still unused.
- `bin/umbrator` on Windows carries two compiler warnings from
  `materia/fontes/materia_diagnostica.c` (lines 224-225, a 64-bit
  shift into `unsigned long`); not touched (substrate).
