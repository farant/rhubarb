<!-- issue 00449 | source: tabularium 01M5B1VJR6K33C85APKDMQ7RN9 | written 2026-12-15 -->
# silva.planta: a revert within the same second leaves aedilis's struere.sh keeping the planted object, so a false green after the revert is possible

slug: planta-revert-same-second-stale-object
tabularium id: 01M5B1VJR6K33C85APKDMQ7RN9
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-27
tags: silva, planta, aedilis, mtime, staleness
within: (none)
relates to [natum-de, born from]:
  - this was born from "crusta: house census by STML templates
    (2026-09-17): '-nt' losing equality in 7 tools, literal flags,
    fixed /tmp" (status not given)
  - born from this: "aedilis struere.sh: vetustum() by mtime (-nt):
    the stale object is kept, provenance reports a new digest, fabrica
    judges it 'fresh'" (parcatum, parked)

## Description
Found 2026-10-19 (pecunia [money library] T1, a planta [planted
deliberate fault, used by silva to prove a test catches it] in
tools/pecunia_monetae_generare.c): after the plant was reverted and
the binary deleted, a new build (bin/aedilis +
build/aedilis/X/struere.sh [the generated build script]) produced the
PLANTED generator again: the object in build/aedilis/obiecta
[objects] was made from the planted source in the same second in
which silva.planta restored the source; struere.sh's '-nt' [newer
than] test (sh = bash 3.2 on macOS, one-second granularity) thinks the
object is fresh.

Consequence: a plant in a tool built through aedilis can (a) stay RED
after the revert (seen here) or (b) worse, if the timing falls the
other way, give a green run over planted code: false evidence.

Related: note ...FM4P ('-nt' losing equality in 7 tools), memory
plant-restore-mtime (cp -p).

Possible remedies: silva.planta sets the mtime +1 s after restoring
(os.utime) or deletes the object for that path; or struere.sh judges
by content (a digest) rather than mtime. Workaround here: the callable
gate deletes the binary before the run; not enough if the object
itself is stale.

## Notes
- 2026-10-27: HIT [ictus, it happened again]: 2026-10-26 in sexta
  [the sixth worktree]: a hand-swap of lib/functio.c (debug printf in,
  restored with cp+touch) within the same second kept the debug
  object; and fabrica sanare [the build-health check] then judged the
  binary FRESH (provenance digest = clean source); see ...VWJKVB. A
  before/after analysis comparison silently ran new-vs-new until
  `strings bin/auditio` showed the debug text.

## Original (Latin)
titulus: silva.planta: reversio intra secundam eandem - struere.sh aedilis ('-nt', bash 3.2, secundae) obiectum PLANTATUM servat, viridis post reversionem falsa possibilis

corpus:
Inventum 2026-10-19 (pecunia T1, planta in tools/pecunia_monetae_generare.c): post reversionem plantae et binarium deletum, aedificatio nova (bin/aedilis + build/aedilis/X/struere.sh) generatorem PLANTATUM iterum dedit - obiectum in build/aedilis/obiecta ex fonte plantato natum eadem secunda qua silva.planta fontem restituit; struere.sh '-nt' (sh = bash 3.2 macOS, granularitas secundae) obiectum recens putat. Consequentia: planta super instrumentum per aedilis structum potest (a) post reversionem RUBRA manere (visum hic) aut (b) peius, si ordo temporum alius, cursum viridem super codicem plantatum reddere - testimonium falsum. Cognata: nota ...FM4P ('-nt' aequalitatem perdens in VII instrumentis), memoria plant-restore-mtime (cp -p). Remedia possibilia: silva.planta post restitutionem mtime +1 s ponat (os.utime) aut obiectum viae deleat; aut struere.sh contentum (sigillum) non mtime iudicet. Circumventio hic: porta callabilis binarium delet ante cursum - non sufficit si obiectum ipsum stalum est.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/aedilis.c:2263-2270 still generates struere.sh's
  vetustum() from mtime alone (`[ "$fons" -nt "$obj" ]`, plus the
  newest header), no content digest. No utime/mtime bump after a
  restore found for silva.planta; instead gates work around it:
  tools/instrumentum_unitas.worklog.md:37-41 ("silva.planta restores
  the planted file's mtime ... The gate now deletes the unity binary,
  its cache and the object binary and always builds from source") and
  a comment in tools/dithering_tabulae_generare.sh:37. Its child
  ticket (...VWJKVB) is also still parked.
suggest: keep (or merge with "aedilis struere.sh: vetustum() by mtime
  (-nt)" ...VWJKVB, which is the same root cause)
