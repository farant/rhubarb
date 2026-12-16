<!-- issue 00638 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Values of time, size and id pass through 'long', which is 32 bits on Windows

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: sure
area: lib/ (diurna, admonitiones, mensura, mensura_quaestio, norma_stml,
  norma_ad_c, communio_cliens, pictor_componentia, and others listed),
  tools/ (praeco, mensor, horreum, silex), apps/, silva/instrumenta,
  officina
platforms: Windows (64-bit, MSVC: LLP64). macOS and Linux are LP64,
  where long is 64 bits, so nothing shows there.
found by: R08-lib-d-l.md F1 (owner); R07-lib-a-c.md F2; R09-lib-m-o.md
  F6, F7, F8; R10-lib-p-r.md F8 (piscina); R02-officina.md F6; M01-
  foundations.md F3, F4 (earlier fixes); X4-libc-crt-assumptions-
  arena.md (Q1 counts, the 'long is 64' row); and the owner's own grep
  of lib/, include/, apps/, tools/, gesta/, silva/, officina/, crusta/,
  briar/ (vendor/ and knotapel/ left out)

This is a CLASS issue: one file for every instance.

## What is wrong

The house's 64-bit types `s64` and `i64` are `long long` (include/
latina.h:4074, :4079) and are 64 bits everywhere. But many places print
an `s64` by casting it to `longus` (the house name for C's `long`) or
`insignatus longus` (unsigned long) and using `%ld`, `%lu` or `%lx`;
some read numbers back with `strtol` or `atol`, which return `long`;
some declare a 64-bit quantity as `longus`; and a few comments say
outright that `long` is 64 bits. On 64-bit Windows `long` is 32 bits.
There a milliseconds-since-1970 time (about 1.77e12 today, which needs
41 bits) is cut to its low 32 bits when printed, and `strtol` of such a
number stops at 2147483647. The house knows the class:
porta_windows.worklog.md:43-45 says "any bare `longus` that assumes 64
bits ... compiles clean here and breaks at run time", and :686-689
records that mensura was already fixed for exactly this (commit
681cf54d8; chorda_ut_s32 got an errno check in 01029a69f). The fix was
made locally and the rest of the tree was not swept.

The Windows gate compiles with /Zs (syntax only) and Linux is LP64, so
no gate can see any of this.

A correct tool already exists: `chorda_ex_s64` (include/chorda.h:320,
lib/chorda.c:1820, a hand-written s64-to-decimal) and `chorda_ut_s64`
(chorda.h:306, a hand-written parser that does not use strtol), and
lib/horreum.c:241 and lib/credo.c:817 already print with `%lld`.

## Where

Grouped by how soon each bites. Lines checked against the code at
dd41b2c2e.

### A. Times in milliseconds since 1970: wrong on Windows today

- `lib/diurna.c:173-174` (the log store, reading back)
  `/* longus LXIV bitorum (LP64) */` then
  `redde (s64)strtol(tabula, NIHIL, X);` - a comment asserting long is
  64 bits, and a read that saturates at 2147483647 on Windows
- `lib/diurna.c:449` `sprintf(linea_numeri, "positum\t%ld\t", (longus)momentum);`
- `lib/diurna.c:605` `sprintf(numeri, "fixum\t%ld\t", (longus)_momentum_nunc());`
- `lib/diurna.c:692` `sprintf(numeri, "positum\t%ld\t", (longus)i->momentum);`
- `lib/diurna.c:940` `sprintf(numeri, "fixum\t%ld\t", (longus)i->momentum);`
- `lib/diurna.c:958` `(longus)corpus->momentum,`
  (diurna has _WIN32 branches at :25-29, so it is meant to run there;
  the worklog lib/diurna.worklog.md:28 also says "strtol into longus,
  64-bit on LP64")
- `lib/admonitiones.c:218-221` (notification ids)
  `sprintf(id, "colloquia:%.*s:%ld", ...` with `(long)e->tempus);`
- `lib/admonitiones_visus.c:662` `sprintf(tempus, "%ld", (long)x->tempus);`
  (persisted as the "admonitiones_lectae_ad" mark, read back at
  lib/vicus_applicatio.c:4015 with chorda_ut_s64, which is itself fine)
- `lib/mensura.c:130-131` `sprintf(tabula, "%012lx",` then
  `(insignatus longus)mensura_momentum_nunc());` - session ids; the
  stated rule at :129 that time-prefixed ids sort in time order fails,
  and the prefix wraps every ~49.7 days
- `lib/mensura.c:149-150` `sprintf(tabula, "%012lx-%x-%x",` then
  `(insignatus longus)mensura_momentum_nunc(),` (same, for ids)
  (these two sit beside the 64-bit helpers mensura.c:32-35 added for
  this very fault)
- `lib/mensura_quaestio.c:2454` `sprintf(numeri, "%ld", (longus)n);` -
  the general s64 writer; called with `i->initium` at :2496, which
  include/mensura.h:222 documents as "millisecunda ab epocha"
- `lib/communio_cliens.c:1894-1895`
  `sprintf(pendens, "{\"aditus\":\"%s\",\"incepta_ms\":%ld}",` then
  `ci->aditus, (longus)ci->incepta);` - the pending sign-up record,
  later compared with `_nunc_ms() - ci->incepta` (:1839)
- `lib/pictor_componentia.c:362-363` `sprintf(t, "%s:%ldx%ld:%ld:", ...`
  with `(longus)a->hora);` - `hora` is the hybrid logical clock
  (include/volumen.h:139, checked against hora_hybrida_physica in
  lib/volumen.c:695), so the cache key keeps only its low 32 bits
- `tools/praeco.c:580` `imprimere("%ld %.*s ...", (long)e->tempus,` -
  praeconium times are "ms ab epocha" (include/praeconium.h:41)
- `tools/mensor.c:1914` `(longus)c->initium.initium,` and the same field
  at `:2685`, `:2711`, `:3226` (mensura's run start, ms since 1970),
  printed in mensor's tab-separated output

### B. Integer bounds in schemas and generated C: wrong beyond 2^31

- `lib/norma_stml.c:168`, `:172` `longus  v;` ... `v = strtol(s, &finis, X);`
  - an s64 bound beyond +/-2^31 is rejected as out of range on Windows
- `lib/norma_stml.c:1421` `sprintf(buffer, "%ld", (longus)v.minimum);`
- `lib/norma_stml.c:1423` `sprintf(buffer, "%ld", (longus)v.maximum);`
- `lib/norma_ad_c.c:149` `sprintf(b, "(s64)%ldL", (longus)v);` - the
  generated C gets a different number on Windows
- `lib/norma_ad_c.c:144-146` `si (v == (s64)LONG_MIN)` then
  `"(s64)(-9223372036854775807L - 1L)"` - on Windows LONG_MIN is
  -2^31, so a bound of -2147483648 is emitted as -2^63 (I-R09's
  note); the literal itself is also an `L` constant that does not fit
  a 32-bit long (MSVC widens it as an extension; not portable C)
- `lib/norma_inferre.c:1415`, `:1422`, `:1437` `(longus)lucrum` in a
  message (R09 F8; low)

### C. Times in seconds since 1970: wrong on Windows from 2038-01-19

- `lib/apns_mittens.c:434` `sprintf(terminus, "%ld", (long)(nunc / M + DIES_S));`
- `lib/tessera_es256.c:115` `(longus)nunc_s);`
- `lib/nundinae_apple.c:168-169` `(longus)nunc_s,` and
  `(longus)(nunc_s + (s64)duratio_s));` (JWT iat/exp)
- `lib/aedilis.c:1682` and `:2171` `sprintf(tempus_litterae, "%ld", (longus)time(NIHIL));`
- `lib/git.c:1919` `commissum.tempus = (s64)strtol(` (commit time read back)
- `lib/compilator.c:311` `(longus)status.st_size, (longus)status.st_mtime,`
- `tools/fabrica_sutura.c:212` `(longus)status.st_size, (longus)status.st_mtime,`
- `apps/forum/forum.c:514-516` `(longus)status.st_mtime,`
  `(longus)status.st_size,` `(insignatus longus)status.st_ino);`
- `officina/instrumenta/praeparator.c:72` `redde (longus)indicium.st_mtime;`
- `silva/instrumenta/principalia/identitates.c:308`, `:314` `(longus)time(NIHIL)`
- `silva/instrumenta/principalia/nexus_percursus.c:615`
  `hic_manens long stampa_vetus = 0L;` and the `(long)st.st_mtime` /
  `(long)nunc_stampa` uses at `:1221`, `:1328`, `:1413`, `:1914`,
  `:1919`, `:1985`

### D. Sizes and file offsets: wrong beyond 2 GiB (signed) or 4 GiB (unsigned)

- `lib/piscina.c:101`, `:183`, `:297` `(insignatus longus)mensura` /
  `(insignatus longus)necessaria` with `%lu` - a size_t in the arena's
  fatal messages (R10 F8); the same lines are copied into
  `silva/amalgama/silva.c:15174`, `:15256`,
  `officina/amalgama/officina.c:7110`, `:7180`,
  `tessera/amalgama/tessera.c:6453`, `:6523`
- `lib/http.c:1798` `sprintf(longitudo, "%lu", (insignatus longus)longitudo_corporis);`
  (Content-Length written)
- `lib/hospitium.c:518` `responsum->status, (insignatus longus)longitudo);`
- `lib/tabellarius.c:65`, `:111` `longus mensura_corporis = -1L;` ...
  `mensura_corporis = strtol(linea + XV, NIHIL, X);` (Content-Length read)
- `tools/horreum.c:215`, `:276`, `:429` `(longus)ob->mensura` and the
  like - S3 object sizes, which are `i64` (include/horreum.h:108, :184)
- `tools/mensor.c:3708`, `:3809` `(longus)status.st_size`
- `lib/manus.c:2976` `(insignatus longus)ultima.mensura);`
- `fseek` takes a `long` offset on every platform, so these cannot seek
  past 2 GiB on Windows: `lib/git.c:372`
  `fseek(pl, (longus)offset, SEEK_SET)` (git pack files can exceed
  2 GiB); `lib/capsula_caudae.c:152`, `:262`, `:343`, `:475`;
  `lib/praeconium.c:326`, `:394`

### E. Sequence numbers and ids: wrong only past 2^31 (or 2^32)

Harmless while counters stay small; listed so the sweep is complete.
- `lib/negotia_visus.c:257` `sprintf(scriptum, "%ld", (longus)seq);` -
  written to the stored field "revisio" (R09 F8)
- `lib/arca.c:1793` `sprintf(nota, "actum %ld", (longus)nostrum->seq);`
- `lib/arca_situla.c:277-278`, `:306`, `:2275-2276` - `m` and `b` are
  `s64` (include/arca_situla.h:67-68) and become bucket object names
  through `"%016ld-%016ld"`; the file allows 16 digits
  (`lib/arca_situla.c:22` `#define NUMERUS_MAXIMUS ((s64)9999999999999999L)`,
  another `L` literal beyond 32 bits), so names made on Windows would
  differ from those made on a Mac once a value passes 2^31
- `lib/arca_instrumentum.c:351-352` `"%08lu-%016ld-%016ld"` (same names)
- `lib/arca_segmentum.c:458` `(i64)0x7fffffffffffffffUL`
- `lib/communio_cliens.c:180` `sprintf(textus, "%ld", (longus)valor);`
  (s64 cursor) and `:625` `(longus)c->descensus,`; `tools/communio.c:100`
- `lib/oceanus.c:460`, `:486` and `tools/oceanus.c:86`
  `(insignatus longus)id` - DNS record ids, `i64` (include/oceanus.h:27)
- `apps/exemplar/exemplar_nucleus.c:437` `sprintf(id, "%ld", (longus)n->id);`
  and `:604` `id = (s64)atol(id_l);` (written and read back)
- `gesta/fontes/tabularium.c:10809` `sprintf(buf, "\n%ld  ", (longus)seq);`
- `tools/silex.c:1319`, `:1383`, `:1530`, `:1598`, `:1609`, `:1642` `(longus)...seq`
- `lib/manus.c:335` `(longus)tessera` and `:827` `(longus)mora` (Mora is
  s64, include/fasti.h:138)

### F. Declarations and comments that assume long is 64 bits

- `lib/diurna.c:173` (above)
- `tools/runae_oraculum.c:68` `int64_t = longus (LP64, Darwin).` and
  `:77` the ICU function-pointer type declared with `longus longitudo`
  for an `int64_t` parameter - on Windows the declared type would not
  match the library's (macOS-only tool today)
- `officina/fontes/officina_machinula.c:1773`
  `/* time_t hospitis = longus (8 octeti) - verbum integrum;` and the
  interpreted `%ld` passed to the host's printf (:885-888; R02 F6)
- `officina/fontes/officina_regio.c:26-27`, `officina/fontes/officina_regio.h:85`,
  `officina/fontes/officina_effugium.h:25` - addresses such as
  `0x300000000000UL` written with `UL`, which on MSVC names a 32-bit
  type (R02 F6; six in all)
- `lib/norma_stml.worklog.md:58` "equal on macOS LP64 (the only target,
  CLAUDE.md)"

Checked and NOT instances: `chorda_ut_s64` and `chorda_ex_s64` (hand
written, no long); chorda_ut_s32/_i32 (errno check added); entitas.c:43
(strtol then range-checked into s32); casts of getpid(), small counts,
durations in ms, and nanosecond fields of timespec. Not covered: vendor/
and knotapel/ (frozen demo snapshots); the silva C front end's own
model of the target's type sizes is a separate issue
(silva-type-sizes-fixed-to-apple-arm64).

## Why it matters

Group A is wrong now on Windows: diurna's log times, notification ids
and read marks, mensura's session ids and query output, and the pending
sign-up time in communio would all be stored truncated, and anything
written on a Mac and read on Windows (or the reverse) would disagree.
Because the files are text and shared between machines, a bad value
written on one host spreads. Group B changes the meaning of a schema
between platforms. Groups C and D fail on dates after January 2038 and
on files or bodies over 2 GiB. Groups E and F are latent. None of this
can be seen by the present gates.

## Suggested fix

1. Write every s64 through `chorda_ex_s64` (or `%lld` with a
   `(long long)` cast, as horreum.c:241 does), and read every s64 back
   with `chorda_ut_s64`; give unsigned sizes the same treatment (an
   `i64` or size_t writer). Start with group A, then B.
2. Drop the LP64 comments (diurna.c:173, runae_oraculum.c:68) or make
   them true; write 64-bit constants without `L`/`UL` (build them from
   two 32-bit halves, or use the house s64 constant form).
3. For fseek past 2 GiB, a house wrapper over `_fseeki64` on Windows
   and `fseeko` elsewhere, if any caller needs large files.
4. Add a check the gates can run: a grep in porta_windows.sh that fails
   on new `(longus)` / `(insignatus longus)` casts next to `%ld`/`%lu`,
   or a compile-time assertion in a Windows test that a sample time
   round-trips through each writer.

## How to verify

On a Windows build, write one diurna entry and read it back: the
`positum` time should equal the time written (today about
1765800000000) rather than a 32-bit remnant. Do the same for
mensura_sessionem_novam (its first 12 hex digits should be the full
time) and for a norma schema with `summum` 5000000000. On macOS, a
`grep -nE '\((insignatus )?longus\)|\(long\)' lib tools apps` after the
fix should leave only the cases listed above as not instances.

Note: appends made before this file was written in full (by I-R02,
I-R07, I-R09, I-R10) were overwritten when it was written; every
instance they named is folded into Where above from the same audit
findings (R02 F6, R07 F2, R09 F6-F8, R10 F8).

## Further instances
