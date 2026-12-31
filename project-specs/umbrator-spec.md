# umbrator - one shader source, translated per graphics backend

*Step 6 of `project-specs/pictura-gpu-spec.md` (rule 6: one shader
source translated per backend). Written 2026-12-18 after a design talk
with Fran the same day: own small language (option B), built as a
materia client, C-like in our Latin ("cool, that looks great! i think
that makes sense to write up").*

**Status: APPROVED by Fran 2026-12-18** ("i think that all sounds good
to me", after reading the summary and the four questions of section
IX). **Nothing here is built.** Taken as agreed: the name `umbrator`
with directory `umbrator/` and `*.umbrator` files; five gates to
start, canon and STML gates deferred; the built-in names of section
III as a starting table. Where the shader sources live was put as an
either-or and is decided when they move (sequence step 5).

## I. Intent

Today every shader is an HLSL string inside a C file
(`lib/statua_pictrix.c`: six shaders, about 150 lines;
`tools/pictrix_specimen.c` and `lib/pictrix_windows.c`: one each).
Step 7 adds Metal. Without this step each shader would be written
twice and kept in step by hand, which is what solarium's `shaders.h`
is: 2,329 lines of twins.

After this step a shader exists once, in a source file of our own,
and a build tool writes the HLSL text, the Metal text and the C
struct of every parameter block into one generated C file.

Not intended: a card-code back end (Direct3D's and Metal's own
compilers still compile the emitted text), a general-purpose
language, compute shaders (the grammar leaves room; nothing needs
them before step 9), OpenGL.

## II. Decisions

- **U1. Own language, C-like, in our Latin.** Keywords from
  `latina.h` (`si`, `alioquin`, `per`, `redde`, `structura`), house
  scalar names (`f32`, `i32`), declarations at the top of a block.
  Plain C was rejected because it has no vector arithmetic.
- **U2. A materia client.** Tokenizer and tree builder by hand on
  materia, like toml; node tables generated from a declaration;
  syntax diagnostics derived; every byte in the tree. Target: zero
  substrate changes.
- **U3. Translated at build time.** The game carries no parser. The
  translator is still a library, so hot reload is possible later.
- **U4. Our own checker is the judge.** A shader that passes our
  checker must compile on both backends; a platform compiler error
  on emitted text is a bug in the translator, not in the shader.
- **U5. Parameter blocks are declared once.** The declaration
  generates the shader-side block and the C struct. Blocks hold only
  `f4` and `m4` members (and fixed arrays of them) in this version,
  which is all we use today and sidesteps the packing rules on which
  the two backends differ.
- **U6. Slots are named, never numbered.** A block names one of the
  four frequency slots of rule 4 (`quadrum`, `transitus`, `materia`,
  `propria`). Textures and samplers take their slot from an explicit
  small index, because C code fills `PictrixPictio.texturae[n]`.
- **U7. Built-ins are a table.** One row per built-in: name,
  argument and result types, HLSL spelling, Metal spelling.
- **U8. Nothing hidden.** The translator adds no clamps, no guards
  and no conversions the source does not show.

## III. The language

### Types

`f32 i32 b32`, vectors `f2 f3 f4`, `i2 i3 i4`, matrix `m4`,
`structura` types, and resource types `textura2`, `captor`.
Unsigned integers appear only as the vertex index. No pointers, no
arrays outside parameter blocks, no strings.

### File level

```
includere "communis.umbrator"

truncus Quadrum : quadrum {
    m4 proiectio;
    f4 lux;
    f4 sol;
}

textura2 imago           : 0;
textura2 tabula_umbrarum : 1;
captor   proximus        : 0;

structura Vertex {
    f4 locus : positio;
    f3 oculi;
    f2 uv;
}

f32 auxilium (f32 u) { ... }

vertex  Vertex vertices (f3 locus, f2 uv) { ... }
pixelum f4     pixela   (Vertex v)        { ... }
```

- A block is read through its slot name: `quadrum.lux`,
  `propria.color`. (The first sketch shown to Fran used bare member
  names as HLSL does; qualified names remove collisions between
  blocks and locals and make the Metal translation direct.)
- A block member may be an ARRAY of `f4` or `m4` (added 2026-12-30 for
  the dungeon lamps): `f4 foci[32];`, read as `quadrum.foci[i]` with an
  `i32` index. Length 1 to 256. An array is not a value (no copying, no
  passing); a written index is checked against the length, a computed
  one is the author's duty. In C the member is `f32 foci[32][IV]`.
- `vertex` inputs are the vertex attributes, in parameter order.
  Whether an attribute steps per vertex or per instance is the
  pipeline's business (`PictrixApparatusDescriptio`), not the
  shader's.
- A parameter or member may carry a card-supplied meaning after a
  colon: `positio` (clip position), `index_verticis`.
- `pixelum f4` writes colour target 0. `pixelum vacuum` writes
  nothing and exists to discard (the `sine_colore` pipelines).
- One file may hold several entry points; the tool is told which
  pair makes a shader.

### Statements

Declarations first in a block, then: assignment (`=`, `+=`, `-=`,
`*=`, `/=`), `si` / `alioquin`, `per`, `redde`, `excide;` (discard
this pixel), a call, a nested block.

`per` is restricted: `per (i = A; i < B; i++)` or `<=`, with `i` an
`i32` and `A`, `B` integer literals. No `dum`, no `fac`, no `frange`,
no recursion.

### Expressions

C precedence exactly, weakest first: assignment (right to left),
`?:` (right to left), `||`, `&&`, `|`, `&`, `== !=`, `< > <= >=`,
`<< >>`, `+ -`, `* /`, unary `- !`. Then postfix: call, member,
swizzle (`.xyz`, `.rgb`, `.x`), `++ --`. (Corrected 2026-12-18 when
the tree builder was written: the first draft listed comparison
below `|` and `&`, which is not C. As in C, `a & b == c` therefore
groups as `a & (b == c)`.)

- Arithmetic works on vectors component by component; scalar with
  vector broadcasts the scalar.
- `m4 * f4` is matrix times column vector. No other matrix product
  in this version.
- Constructors: `f4(c, 1.0)`, `f2(x, y)`, `i2(pavimentum(t))`,
  `i32(x)`. A scalar-to-vector conversion is always a written
  constructor.
- No implicit conversion between `i32` and `f32` except integer
  literals used where an `f32` is required.

### Built-ins (first table; names go through the word check)

| ours | does | HLSL | Metal |
|---|---|---|---|
| `lege(t, c, uv)` | sample | `t.Sample(c, uv)` | `t.sample(c, uv)` |
| `lege_gradu(t, c, uv, g)` | sample at a level | `t.SampleLevel(c, uv, g)` | `t.sample(c, uv, level(g))` |
| `lege_derivatis(t, c, uv, d)` | sample with given screen derivatives of `uv` (`d.xy` along x, `d.zw` along y); usable inside a branch (added 12-22 for projected materials) | `t.SampleGrad(c, uv, d.xy, d.zw)` | `t.sample(c, uv, gradient2d(d.xy, d.zw))` |
| `onera(t, p)` | read one pixel, level 0 | `t.Load(int3(p, 0))` | `t.read(uint2(p), 0)` |
| `misce(a, b, t)` | linear mix | `lerp` | `mix` |
| `satura(x)` | clamp to 0..1 | `saturate` | `saturate` |
| `coerce(x, a, b)` | clamp | `clamp` | `clamp` |
| `limen(e, x)` | 0 below e, else 1 | `step` | `step` |
| `scalare(a, b)` | dot product | `dot` | `dot` |
| `crux(a, b)` | cross product | `cross` | `cross` |
| `mensura(v)` | length | `length` | `length` |
| `norma(v)` | unit vector | `normalize` | `normalize` |
| `potentia(a, b)` | power | `pow` | `pow` |
| `exp(x)` `radix(x)` | | `exp` `sqrt` | `exp` `sqrt` |
| `sinus(x)` `cosinus(x)` | radians | `sin` `cos` | `sin` `cos` |
| `pavimentum(x)` | floor | `floor` | `floor` |
| `absolutum(x)` | absolute value | `abs` | `abs` |
| `maximum` `minimum` | | `max` `min` | `max` `min` |
| `derivata_x(v)` `derivata_y(v)` | screen derivative | `ddx` `ddy` | `dfdx` `dfdy` |

A built-in name cannot be reused for a variable.

## IV. What the translation has to do

Most lines map one to one. Three things do not, and they are why
this needs a checker and not text substitution:

1. **Resources reach helper functions differently.** In HLSL a
   texture or a block is a global any function may use. In Metal
   they are arguments of the entry point only. The checker therefore
   computes, for every function, the resources it uses directly or
   through calls, and the Metal emitter passes them down as extra
   parameters. (`materia()` in our scene shaders uses a texture, a
   sampler and a block.)
2. **Entry points have different shapes.** HLSL attaches meanings
   with semantics on parameters; Metal wants one input struct with
   numbered attributes and marks on the entry function. Generated
   from the same declarations.
3. **Block access.** `propria.color` is `color` inside a `cbuffer`
   in HLSL and a member of a struct reference in Metal.

Small spellings (matrix product, discard, casts, vector type names)
are table work.

The two backends agree on depth range (0 to 1), on clip space and on
texture origin, so no flip or remap is emitted. This is from
documentation and solarium's Metal backend; it is not verified on a
machine (section X).

Line markers: the emitters write `#line` so that a platform compiler
error points back into our source. Wanted, not verified for Metal.

## V. What is generated

One C source and header, first line `GENERATUM`, under the existing
generated-file gate:

- for each shader: the HLSL text and the Metal text as constants,
  plus the names of its two entry points;
- for each block: a C struct with the same layout (`f32 lux[IV]`,
  `f32 proiectio[XVI]`), replacing the hand-kept `TruncusQuadri`,
  `Propria`, `PropriaCaeli`, `PropriaNebulae`, `PropriaToni`;
- for each shader: which texture and sampler indices it reads, so a
  draw that leaves one empty can be refused in a test.

`lib/statua_pictrix.c` then holds no shader text.

## VI. Architecture

A materia client in its own directory, shaped like `toml/`:

| part | what | size guess |
|---|---|---|
| declaration | node kinds and slots, cooked by `materia/coquere.sh` | 150 lines |
| lexicon + tokenizer | every byte a token | 500 |
| tree builder | declarations, statements, expressions by precedence (crusta's arithmetic parser is the precedent) | 1,200 |
| checker | types, built-in table, resource use per function, stage rules; every refusal with a place | 1,500 |
| HLSL emitter | | 500 |
| Metal emitter | | 700 |
| C emitter | block structs, text constants | 300 |
| tool | `bin/umbrator`, a build action | 200 |

The sizes are guesses from toml's line counts, not measurements.

Errors print through `materia_pictor`: file, line, column, the
source line and carets.

## VII. Testing

- **Client gates, five to start:** generated tables equal the
  declaration; tokenizer (one token per byte); tree (emission equals
  source for every shader file and for inline cases; precedence and
  associativity); generated garbage never crashes; checker and
  emitters.
- **Checker:** every type rule and every refusal, asserted at its
  byte. A shader that a platform compiler would reject must be
  rejected by us first (U4): each such case found later becomes a
  checker test.
- **The real proof on Windows:** the emitted HLSL replaces the
  strings, and `probatio_pictrix`, `probatio_pictrix_ordo` and
  `probatio_statua_pictrix` pass unchanged. Those suites assert
  computed pixel values, so a wrong translation shows.
- **Metal text:** until step 7 it can at most be compiled, not run.
  If the mini has Apple's command-line Metal compiler, a gate
  compiles every emitted shader there; whether it has is not checked.
- **Deferred:** the grammar check (canon) and the STML round-trip
  gates that full clients carry. With eight shaders as the whole
  corpus they guard little yet. Fran to confirm (section IX).
- Deliberate breakages for every new gate, as in steps 1 to 5.

## VIII. Sequence proposed

1. **Skeleton and tokenizer.** Directory, declaration, lexicon,
   tokenizer, its gate.
2. **Tree.** Builder for the whole grammar; byte law; derived syntax
   diagnostics; garbage gate. Ends with our real shaders, rewritten,
   parsing clean. **BUILT 2026-12-18** (see `umbrator/CLAUDE.md`).
3. **Checker.** Ends with every real shader accepted and a table of
   refused cases. **BUILT 2026-12-18**; the rules it had to decide
   beyond section III are listed in
   `umbrator/fontes/umbrator_iudex.worklog.md`.
4. **HLSL and C emitters, the tool, the generated file.** Ends with
   text one can read beside today's strings. **BUILT 2026-12-18**
   (emitters, `bin/umbrator`, a sample under `build/umbrator/`;
   reserved names are refused by the checker; the generated file
   enters the repo and the generata gate in step 5). See
   `umbrator/fontes/umbrator_hlsl.worklog.md`.
5. **Move the six scene shaders.** `lib/statua_pictrix.c` uses the
   generated file; the three card suites pass unchanged; the strings
   and the hand-kept block structs are deleted. Then the demo's and
   the overlay's shader. **FIRST HALF BUILT 2026-12-19:** the six
   scene shaders live in `lib/umbratores/`, the generated files are
   `include/statua_pictrix_umbratores.h` and
   `lib/statua_pictrix_umbratores.c` (action `umbratores_statuae`,
   under the generata gate), strings and hand-kept structs deleted,
   card suites unchanged. Open question 4 (where shaders live) is
   answered: beside the library that uses them. **SECOND HALF BUILT
   2026-12-19:** the overlay (`lib/pictrix_ordo.c`) and the demo
   (`tools/pictrix_specimen.c`) take generated shaders too
   (`pictrix_ordo_umbratores`, `pictrix_specimen_umbratores`). Left
   hand-written on purpose: the Direct3D backend's blit and the
   shaders inside the card tests.
6. **Metal emitter.** Text only, compile-checked on the mini if
   possible. It is first RUN in step 7. **BUILT 2026-12-19:**
   `umbrator_metal`, `umbrator metal FILE`, `UMBRATOR_<NAME>_METAL`
   in the generated files. The mini has no command-line Metal
   compiler; the text of every real shader was compiled with the
   system's runtime compiler and each pair linked into a render
   pipeline (since 2026-12-19 by the umbrator gate on a Mac:
   `probatio_umbrator_metal_machina`). Blocks bind at buffer index = slot,
   so the Metal backend must put vertex data at index 4 or above.
   See `umbrator/fontes/umbrator_metal.worklog.md`.

Steps 1 to 5 change no picture. Any difference is a bug.

## IX. Open questions for Fran

- **Name and directory.** Working name `umbrator`, directory
  `umbrator/`, files `*.umbrator`.
- **Gates.** Five to start with canon and STML gates deferred, or
  the full client set from the beginning.
- **Built-in names.** The Latin names in III are first guesses.
- **Where shader sources live.** Beside their user
  (`lib/statua_pictrix.umbrator`) or in one directory.

## X. Not verified

- ~~Anything about Metal's shading language on a machine: resource
  arguments, `level()`, `read`, void pixel functions, `#line`.~~
  Compiled and linked on the mini 2026-12-19; still nothing drawn.
  Open: a depth-format texture read through `texture2d<float>`.
- That the two backends need no depth, clip-space or derivative-sign
  correction between them.
- ~~Whether Apple's command-line Metal compiler is installed on the
  mini.~~ It is not (2026-12-19); the runtime compiler is.
- A materia client's test suite on Windows (materia's sources compile
  here as part of the silva tool build; no client suite was run).
- All size guesses in VI.

## XI. Worked example: our scene shaders in the language

Rewritten by hand from `lib/statua_pictrix.c` as of commit
`53777ed5a`. Not parsed by anything yet; the point is to see whether
the language covers what we really write.

### communis.umbrator

```
truncus Quadrum : quadrum {
    m4 proiectio;
    f4 lux;             /* xyz ad lucem, w lux ambiens plana */
    f4 sol;
    f4 caelum;
    f4 humus;
    f4 sursum;
    m4 umbrae_matrix;
    f4 umbrae_modus;    /* x adsunt, y texelum, z inclinatio, w latus */
}

truncus Propria : propria {
    f4 color;
    f4 varia;           /* x limen alpha, y emissiva */
    f4 involutio;
}

textura2 imago           : 0;
textura2 tabula_umbrarum : 1;
captor   proximus        : 0;

structura Vertex {
    f4 locus : positio;
    f3 oculi;
    f2 uv;
}

vertex Vertex vertices (f3 locus, f2 uv, f4 c0, f4 c1, f4 c2, f4 c3)
{
    Vertex v;
    f4     o = c0 * locus.x + c1 * locus.y + c2 * locus.z + c3;

    v.locus = quadrum.proiectio * o;
    v.oculi = o.xyz;
    v.uv    = uv;
    redde v;
}

f32 involvere (f32 u, f32 repetit, f32 speculat)
{
    f32 bis = u - 2.0 * pavimentum(u * 0.5);

    si (repetit < 0.5)
    {
        redde satura(u);
    }
    si (speculat > 0.5)
    {
        redde bis > 1.0 ? 2.0 - bis : bis;
    }
    redde u - pavimentum(u);
}

f4 materia (Vertex v)
{
    f2 uv = f2(
        involvere(v.uv.x, propria.involutio.x, propria.involutio.z),
        involvere(v.uv.y, propria.involutio.y, propria.involutio.w));
    f4 c = lege_gradu(imago, proximus, uv, 0.0);

    si (c.a * propria.color.a - propria.varia.x < 0.0)
    {
        excide;
    }
    redde c;
}
```

### planus.umbrator (flat path)

```
includere "communis.umbrator"

pixelum f4 pixela (Vertex v)
{
    f4  c = materia(v);
    f3  n = crux(derivata_y(v.oculi), derivata_x(v.oculi));
    f32 m = mensura(n);
    f32 claritas = 1.0;

    si (propria.varia.y < 0.5 && m > 0.0)
    {
        claritas = quadrum.lux.w + (1.0 - quadrum.lux.w)
            * maximum(scalare(n, quadrum.lux.xyz) / m, 0.0);
    }
    redde f4(c.rgb * propria.color.rgb * claritas, 1.0);
}
```

### umbrosus.umbrator (shadow map: depth only, cut-out)

```
includere "communis.umbrator"

pixelum vacuum pixela (Vertex v)
{
    materia(v);
}
```

### lucidus.umbrator (lit path)

```
includere "communis.umbrator"

f3 in_lucem (f3 c)
{
    redde misce(c / 12.92,
        potentia(maximum((c + 0.055) / 1.055, 0.0001), 2.4),
        limen(0.04045, c));
}

f32 sol_attingit (f3 locus, f3 n, f32 incidentia)
{
    f3  p;
    f4  q;
    f32 ora;
    f2  t;
    i2  basis;
    f2  f;
    i32 ultimus;
    f32 d;
    f32 summa = 0.0;
    f32 pondus;
    i2  l;
    i32 i;
    i32 j;

    si (quadrum.umbrae_modus.x < 0.5)
    {
        redde 1.0;
    }
    p = locus + n * (quadrum.umbrae_modus.y
        * (0.75 + 1.75 * (1.0 - incidentia)));
    q = quadrum.umbrae_matrix * f4(p, 1.0);
    ora = satura((1.0 - maximum(absolutum(q.x), absolutum(q.y)))
        * 10.0);
    si (ora <= 0.0 || q.z <= 0.0 || q.z >= 1.0)
    {
        redde 1.0;
    }
    t = f2(q.x * 0.5 + 0.5, 0.5 - q.y * 0.5)
        * quadrum.umbrae_modus.w - 0.5;
    basis   = i2(pavimentum(t));
    f       = t - pavimentum(t);
    ultimus = i32(quadrum.umbrae_modus.w) - 1;
    d       = q.z + quadrum.umbrae_modus.z;
    per (j = -1; j <= 2; j++)
    {
        per (i = -1; i <= 2; i++)
        {
            pondus = (i < 0 ? 1.0 - f.x : i > 1 ? f.x : 1.0)
                * (j < 0 ? 1.0 - f.y : j > 1 ? f.y : 1.0);
            l = coerce(basis + i2(i, j), 0, ultimus);
            summa += pondus * limen(onera(tabula_umbrarum, l).r, d);
        }
    }
    redde misce(1.0, summa / 9.0, ora);
}

pixelum f4 pixela (Vertex v)
{
    f4  c = materia(v);
    f3  albedo = in_lucem(c.rgb) * propria.color.rgb;
    f3  n;
    f32 m;
    f32 incidentia;
    f3  directa;
    f3  ambiens;

    si (propria.varia.y > 0.5)
    {
        redde f4(albedo * quadrum.sursum.w, 1.0);
    }
    n = crux(derivata_y(v.oculi), derivata_x(v.oculi));
    m = mensura(n);
    si (m <= 0.0)
    {
        redde f4(albedo * quadrum.caelum.rgb, 1.0);
    }
    n = n / m;
    si (scalare(n, v.oculi) > 0.0)
    {
        n = -n;
    }
    incidentia = maximum(scalare(n, quadrum.lux.xyz), 0.0);
    directa = quadrum.sol.rgb * incidentia;
    si (incidentia > 0.0)
    {
        directa *= sol_attingit(v.oculi, n, incidentia);
    }
    ambiens = misce(quadrum.humus.rgb, quadrum.caelum.rgb,
        0.5 + 0.5 * scalare(n, quadrum.sursum.xyz));
    redde f4(albedo * (directa + ambiens), 1.0);
}
```

### triangulum.umbrator (shared by the full-screen passes)

```
textura2 imago    : 0;
captor   proximus : 0;

structura Vertex {
    f4 locus : positio;
    f2 uv;
}

vertex Vertex vertices (i32 index : index_verticis)
{
    Vertex v;

    v.uv    = f2((index << 1) & 2, index & 2);
    v.locus = f4(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0, 0.0, 1.0);
    redde v;
}
```

### caelum.umbrator (sky)

```
includere "triangulum.umbrator"

truncus Caelum : propria {
    f4 dexter;          /* w tangens dimidii campi per axem */
    f4 sursum;
    f4 ante;
    f4 sol;
    f4 lux_solis;
    f4 zenith;
    f4 horizon;
}

pixelum f4 pixela (Vertex v)
{
    f2  p = f2(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0);
    f3  radius = norma(propria.ante.xyz
        + propria.dexter.xyz * (p.x * propria.dexter.w)
        + propria.sursum.xyz * (p.y * propria.sursum.w));
    f32 altum = satura(radius.y);
    f3  c = misce(propria.horizon.rgb, propria.zenith.rgb,
        potentia(maximum(altum, 0.0001), 0.45));
    f32 ad_solem = maximum(scalare(radius, propria.sol.xyz), 0.0);

    c = misce(c, propria.horizon.rgb * 0.45, satura(-radius.y * 6.0));
    c += propria.lux_solis.rgb
        * (potentia(maximum(ad_solem, 0.0001), 3000.0) * 4.0
        + potentia(maximum(ad_solem, 0.0001), 24.0) * 0.06);
    redde f4(c, 1.0);
}
```

### nebula.umbrator (fog; `imago` is the scene depth here)

```
includere "triangulum.umbrator"

truncus Nebula : propria {
    f4 dexter;
    f4 sursum;
    f4 ante;            /* w planum propinquum */
    f4 oculus;          /* w densitas */
    f4 color;           /* w casus per altitudinem */
    f4 varia;           /* x altitudo ubi densitas plena */
}

pixelum f4 pixela (Vertex v)
{
    f32 d = lege_gradu(imago, proximus, v.uv, 0.0).r;
    f2  p;
    f3  radius;
    f32 via;
    f32 cadit;
    f32 densitas;
    f32 opacitas;

    si (d <= 0.0)
    {
        redde f4(0.0, 0.0, 0.0, 0.0);
    }
    p = f2(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0);
    radius = propria.ante.xyz
        + propria.dexter.xyz * (p.x * propria.dexter.w)
        + propria.sursum.xyz * (p.y * propria.sursum.w);
    via      = propria.ante.w / d * mensura(radius);
    cadit    = propria.color.w * norma(radius).y;
    densitas = propria.oculus.w * exp(coerce(
        -propria.color.w * (propria.oculus.y - propria.varia.x),
        -30.0, 30.0));
    opacitas = densitas * via;
    si (absolutum(cadit) > 0.0001)
    {
        opacitas = densitas
            * (1.0 - exp(coerce(-cadit * via, -30.0, 30.0))) / cadit;
    }
    redde f4(propria.color.rgb, 1.0 - exp(-maximum(opacitas, 0.0)));
}
```

### tonus.umbrator (tonemap)

```
includere "triangulum.umbrator"

truncus Tonus : propria {
    f4 expositio;
}

pixelum f4 pixela (Vertex v)
{
    f3 x = lege_gradu(imago, proximus, v.uv, 0.0).rgb
        * propria.expositio.x;

    x = satura((x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14));
    x = misce(x * 12.92,
        1.055 * potentia(maximum(x, 0.0001), 1.0 / 2.4) - 0.055,
        limen(0.0031308, x));
    redde f4(x, 1.0);
}
```

### What the rewrite showed

- Everything we write today fits; nothing needed a feature outside
  section III.
- The vertex index is used with shifts and bit-and and then as a
  float. With "no implicit integer to float conversion" the line
  `f2((index << 1) & 2, index & 2)` needs the constructor to accept
  integers. Decided here: vector constructors convert their
  arguments; plain assignment does not.
- `coerce(i2, 0, ultimus)` mixes a vector with scalar bounds. The
  table must say that clamp, min, max, mix and step broadcast scalar
  arguments.
- Declarations at the top make `sol_attingit` open with thirteen
  lines of declarations. That is the price of looking like our C; an
  alternative is to allow a declaration anywhere, as the target
  languages do. Left as written; easy to relax later, hard to
  tighten.
- A discard written as `si (...) { excide; }` is longer than HLSL's
  `clip(x)` but says what happens.
