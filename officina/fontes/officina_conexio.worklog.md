# officina_conexio worklog

## 2026-07-10 — natus + primus contactus mundi (M2a)

Model per sim-4 C1: GLOBAL symbol table (tabula_dispersa over
length-aware interned names; values = index+1 as pointer — dodges
any xar-element-stability question) + one s32 translation array per
module. Moduli never rewritten. nectere = two phases: (I) every
symbol gets a sedes — FUNCTIO → 16B descriptor in globalia
(address IS the fn-ptr value; signum INTERPRETATUM=1/DECIPULA=2,
never 0 so zeroed memory is never a valid descriptor), DATUM →
placed+copied per ordinatio, known extern cells (stdin/stdout/
stderr ansae 0/1/2 + errno 0), else DECIPULA; (II) relocations
patched ADDITIVELY via memcpy (no alignment assumption — ordinatio-1
data can hold slots).

FIRST WORLD-LINK CONTACT (the corpus-contact law, 4th data point) —
three real finds in one afternoon:
1. **Demissio stem-mangling gap**: anonymous data ($chorda_0 in
   EVERY module) + file-scope statics (_est_spatium in json.c AND
   lapifex_lexere.c) collided across modules. M1b couldn't see it —
   single-TU lowering can't collide. The sealed vocabulary already
   had the answer ($<stem>.<name>); demissio just never needed the
   file-stem half until a linker existed. Fixed at ONE chokepoint
   (_titulum_symboli — definitions AND references through the same
   path, or the link breaks silently).
2. **REAL CORPUS BUG**: include/coloratio.h (ColoratioIndex,
   StatusLinea) + include/biblia.h (LiberIndex) had bare
   `enumeratio {...} Name;` — MISSING `nomen`. Not typedefs:
   tentative definitions of anonymous-enum GLOBALS in every
   including TU. Native linking tolerates via common merging;
   honest strict linking caught it. All three names appear only in
   comments (intent obvious); `nomen` added. FILE-FILUM class find.
3. **State-corruption on duplicate**: first version returned early
   on duplicate definition leaving moduli/translationes desynced →
   downstream segfault. Now: collect ALL duplicates (census value —
   the whole collision wall in one run), state stays coherent,
   nectere refuses while numerus_fracturarum > 0.

Also re-confirmed from MEMORY.md, the hard way: STALE-OBJECT TRAP —
ran build/cursor directly after fontes edits; the fix "didn't work"
because it was never in the binary. cursor.sh relinks; use it.

Decipulae census note (M2a run): 164 named. Classes: real libc
(~60, the Wave 0/1/2 builtin list materializing), platform tier
(fenestra_*/tls_* — Tier-2 exclusion holding), biblia_* (cascade
from the one over-tectum TU), and ~70 BARE LOCAL NAMES (st, tv,
hints, stb-image internals) — the linker face of the POSIX/stb
sistere park (identifiers whose declarations live in regions
semantica couldn't type; demissio's global fallback interned them).
Named M2c classification row; harmless at link (fault-if-called).

## 2026-11-03 — M5 T1: signature agreement (B4)

Private side table ConexioSignaturaVisa (parallel to symbola, grown in
_globale_internare) holds the first signature seen per global: either a
typed EXTERNUM's MedullaSignatura or a definition (MedullaFunctio
parameter limina). Every later one must agree field-for-field (reditus,
variadica, count, each limen incl. signedness — narrow-int extension
differs by sign on arm64, B6) or modulum_addere records the fractura
"signaturae discordes symboli" naming the symbol. Kept out of the public
ConexioSymbolum so officina.h's Conexio mirror did not change.

## 2026-11-30 — M5b II.1b: absent external data lives in an unreadable range

**The fault.** `conexio_nectere` gave every unresolved external a
16-byte trap descriptor among the globals. A CALL through it is the
named trap. A data READ was not caught: a small read returned the
descriptor's own bytes (signum 2, index n) as the data, a larger
offset returned neighbouring globals, and a big table index ran out
of the region (the laqueus_rete RUINA of slice 1 task 7). The red
tests showed all four probes, one of them 5,000,000 bytes in,
returning BENE.

**Now.** An unresolved external that (a) has no function signature
in any module and (b) is not the direct target of a `vocare` in any
module is ABSENT DATA: genus `CONEXIO_SYMBOLUM_ABSENS`, listed
(`conexio_numerus_absentium`, `conexio_absens_obtinere`), and its
sedes is slot k of the regio's absence range
(`REGIO_ABSENTIA_BASIS` 0x301000000000, 512 slots of 1 GiB, mapped
PROT_NONE right after the region; `regio_absentiae_sedes` /
`regio_absentiae_index`). The interpreter's `_memoriam_probare`
gained one comparison against the two constants and halts VITIUM
`datum externum non solutum: <titulus>`.

**Why (b).** Hand-written medulla fixtures call `$printf`, `$time`
and others without an `externum` line; with (a) alone they all
became absent data (four machinula sections went red). demissio
always writes the signature, so (b) only matters for hand-written
text. `conexio_modulum_addere` marks direct call targets in one pass
over the module's instructions (Xar `vocata`, parallel to symbola).

**Header text changed while building:** the reservation is made when
the regio is created, at a fixed address, so the check is against
constants; there is no `regio_absentiam_reservare`. More than 512
absent symbols is a link failure ("data externa absentia nimia").

**Speed** (`mensura_nativa.sh`, interpreted ms, median of 5, before
-> after): fasti_ansa 180.0 -> 179.1, nucleus_integer 985.4 ->
969.5, nucleus_memoria 1012.9 -> 1026.4. Within run-to-run noise
except possibly the memory workload (+1.3%).

**Limits, named.**
- A symbol with no signature whose ADDRESS is taken and which is
  only ever called through the pointer is classed as data; the
  indirect call halts with the data text, not the trap text.
- A host built-in handed a pointer into the range (memcpy from
  absent data) faults in the host: the interpreter process dies.
  Under the cursor that is a RUINA line for the suite, never wrong
  data.
- Natively compiled code faults in the range and comes back through
  effugium as the existing unnamed memory fault.

**demissio.** A non-static global whose image is incomplete (II.1)
is no longer defined: `medulla_datum_retrahere` removes the datum it
just created and the symbol is EXTERNUM again, so other modules get
the halt above. Only the newest datum can be retracted; a global
with an earlier tentative definition keeps its (zero) definition.

**Test that had to change.** conexio section I interned `$ignotus`
with no signature and no call and expected a trap descriptor; it now
gets a signature, which is what a function external has.
