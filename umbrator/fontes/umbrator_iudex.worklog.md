# umbrator_iudex worklog

## 2026-12-18 — step 3: the checker

`umbrator_iudicare` takes a table of sources (path + text) and the
path of the root, and returns a judgement: the located errors, and for
a sound unit the cooked declarations (blocks, structs, resources,
functions) plus the type of every expression. It reads no files; the
build tool (step 4) will hand it the table.

Three phases: load (root and includes, each parsed once), declare (in
source order, includes first where they stand), then sort the recorded
expression types by node pointer so `umbrator_iudicium_typus` can
search them.

### Rules the spec left open, decided here

- **One name per unit.** Types, built-ins, blocks, structs, resources,
  functions, parameters and locals share one space; no shadowing at
  all, not even in an inner block. A sibling block may reuse a name.
  The emitters can then print names unchanged.
- **Slot names are reserved only when a block uses them.** `materia`
  is a function in communis and a slot name; both must work. Declaring
  a block in slot `materia` after a function of that name is refused.
- **Declared before use**, includes too: an `includere` after the
  function that needs it does not help.
- **A written whole number has no type of its own** (`LITTERA`): it
  takes the type of its neighbour (`x * 2` is f32, `n * 2` is i32),
  and i32 when nothing says otherwise. `1.0` is always f32. There are
  no other implicit conversions: `f32 a = n;` is refused, write
  `f32(n)`.
- **Vector with scalar** of the same base broadcasts for `+ - * /`.
  `m4 * f4` is the only matrix operation; `f4 * m4`, `m4 * m4` and
  `m4 + m4` are refused.
- **Comparisons are for scalars** (and `==`/`!=` for b32); they give
  b32. `&& || !` take b32 only. Conditions must be b32: `si (n)` is
  refused.
- **Bit operators** (`<< >> & |`) on integer types only.
- **Ternary** arms must agree (scalars, vectors, b32); not structs,
  not m4.
- **Constructors:** one scalar broadcasts; one vector of the same size
  converts the base (`f2(w2)`, `i2(v2)`); several arguments must add
  up to the size, and vector arguments must have the target's base.
  `i32(x)` and `f32(n)` convert scalars. No constructor for b32, m4 or
  structs.
- **Assignment and `++`/`--` are statements only.** `++`/`--` only on
  an i32 local. Assignment targets: a local or parameter, a struct
  member, a swizzle without a repeated letter. Block members are
  read-only. A compound assignment must give back the target's type
  (`x += v3` is refused).
- **`per` is strict:** `per (i = A; i < B; i++)` (or `<=`), `i` an i32
  local declared before, A and B written whole numbers (a sign is
  allowed), at most 1024 steps. Inside the body `i` can not be
  assigned and can not drive a nested loop.
- **A function with a value must return on every path.** `excide`
  does not count as returning. A `per` body never counts.
- **Stage rules:** `excide`, `lege`, `derivata_x`, `derivata_y` are
  pixel-only, also through calls: a vertex entry that calls a helper
  that calls a helper that discards is refused at the call. A vertex
  entry returns a struct with a `positio` member and takes numeric
  parameters (`index_verticis` on an i32 one); a pixel entry takes
  exactly one struct and returns f4 or nothing. Entries can not be
  called. A function calling itself is RECURSIO; calling a later
  function is FUNCTIO_IGNOTA, which also rules out mutual recursion.
- **Members:** block members f4 or m4 only (spec III); struct members
  float types only (they cross between stages); `positio` only on an
  f4 struct member, once per struct. Resource index 0..3, unique per
  kind (a texture and a sampler may both be 0).

### Not checked

- Use of a local before it is assigned.
- That a vertex entry's struct matches the pixel entry's parameter.
- That a member or function name is not a reserved word of HLSL or
  Metal (the emitters will have to prefix or the checker refuse;
  decide in step 4).
- Division by a written zero, constant ranges, unused declarations.

### One error, one report

A wrong operand gives type NULLUS, and NULLUS is silent everywhere
else, so `(ignotum + 1.0) * v3` is one error, not three. A local of an
unknown type is still declared (as NULLUS), so its uses stay quiet. A
function with an error in its body is still recorded, so calls to it
are judged normally.

A file with syntax errors yields only SYNTAXIS errors (one per derived
diagnostic of the tree) and none of its declarations are judged: the
language rules on a half-parsed tree would be noise.

### Resource sets

Each function records which blocks (bit per slot), textures and
samplers (bit per index) it uses, closed over calls. This is what the
Metal emitter needs to pass resources down from the entry point.
Because callees are always declared earlier, the closure is a plain
OR at the call, no fixed point.

### Found while testing

- The first run of the 262 refused cases had three failures, all mine
  in the test (the needle `f3` first matches inside `f32`); the
  checker was right in each.
- cl accepted a four-argument call of a three-parameter test macro
  with only a warning (C4002); clang would not have.
- Mutation test: 3,000 real shaders with 1 to 3 characters swapped
  (operator for operator, letter for letter, so many stay
  syntactically sound): about 530 refused, the rest accepted (most
  swaps land in comments). Every error carries a position inside its
  own file.
