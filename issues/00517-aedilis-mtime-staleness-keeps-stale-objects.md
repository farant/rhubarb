<!-- issue 00517 | source: tabularium 01M5XD21FEJW523NBK03VWJKVB | written 2026-12-15 -->
# aedilis struere.sh judges object staleness by whole-second mtime, so a stale object survives and fabrica calls it fresh

slug: aedilis-mtime-staleness-keeps-stale-objects
tabularium id: 01M5XD21FEJW523NBK03VWJKVB
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-11-04
tags: aedilis, fabrica, staleness, provenientia, sexta
anchored to: tools/auditio_struere.sh
within: (none)
arose from: silva.planta: restoring within the same second - aedilis
  struere.sh ('-nt', bash 3.2, seconds) keeps the PLANTED object, so a
  false green after restore is possible (parcum, parcatum = parked)
relates to (other side): producers' policy: 'sana bin/canon_examen'
  BROKEN (wrote outside its trace
  build/aedilis/obiecta/build__fabrica__provenientia__canon_coquere.o)
  - cause: aedilis struere.sh run by hand for canon_coquere; after the
  BROKEN result the next heal judges bin/canon_* 'fresh' (nota, no
  status)

## Description
Original title in English: "aedilis [build-script generator]
struere.sh: vetustum() [is-stale check] by mtime (-nt) - a stale
object is kept, provenientia [provenance record] states a new digest,
fabrica judges it 'fresh'".

Found 2026-10-26 in sexta (43HA step 3). The generated
build/aedilis/<scopus>/struere.sh decides object staleness with
`[ "$fons" -nt "$obj" ]` (mtime), while provenientia_scribere records a
CONTENT digest of the inputs. Sequence: insert a debug printf into
lib/functio.c, bin/fabrica sanare bin/auditio (object built with
debug), restore the clean source with cp + touch within the same
second, sanare again -> 'SANATUM' (healed) but lib__functio.o NOT
recompiled (mtime not newer at /bin/bash 3.2's one-second granularity,
or equal); the binary now carries the clean source's digest but the
debug code. Afterwards `bin/fabrica sanare bin/auditio` reports 0
healed - fabrica trusts the provenance digest, so the stale binary is
judged fresh indefinitely. Symptom: `strings bin/auditio | grep DBG`
found the debug string while the source was clean; analysis output
came from the wrong code (a before/after comparison silently compared
new against new). Workaround: rm build/aedilis/obiecta/lib__X.o then
rebuild. Fix idea: vetustum() compares a per-object recorded source
digest (or nanosecond mtime via stat -f %Fm), so the object judgement
matches the provenance judgement. Plant scripts (silva.planta
swap/restore) are exposed to the same race.

## Notes
- 2026-11-04: HIT: 2026-11-04 (gabc T8, sexta): silva.planta on
  tools/auditio.c with gate auditio-fumus. The plant was compiled at
  09:39:10.28, planta restored the source at 09:39:10.83 (the gate ran
  in under 1 s). /bin/bash 3.2's '-nt' compares WHOLE SECONDS, so the
  restored source was "not newer" and the planted object survived the
  rebuild -> gate red after restore (reproduced: bash -c '[ b -nt a ]'
  with a 0.55 s gap -> NOT_NEWER). planta's own restore is not enough
  when the gate is faster than a second. Workaround in
  tools/auditio_fumus.sh: rm the covered objects before struere. The
  real fix belongs in the aedilis generator (compare content digest or
  sub-second stat).

## Original (Latin)
titulus: aedilis struere.sh: vetustum() per mtime (-nt) - obiectum stalum servatur, provenientia digestum novum dicit, fabrica 'recens' iudicat

corpus: Found 2026-10-26 in sexta (43HA step 3). Generated build/aedilis/<scopus>/struere.sh decides object staleness with `[ "$fons" -nt "$obj" ]` (mtime), while provenientia_scribere records a CONTENT digest of the inputs. Sequence: insert debug printf into lib/functio.c, bin/fabrica sanare bin/auditio (object built with debug), restore the clean source with cp + touch within the same second, sanare again -> 'SANATUM' but lib__functio.o NOT recompiled (mtime not newer at /bin/bash 3.2 second granularity, or equal); binary now carries the clean source's digest but the debug code. Afterwards `bin/fabrica sanare bin/auditio` says 0 sanata - fabrica trusts the provenance digest, so the stale binary is judged fresh indefinitely. Symptom: `strings bin/auditio | grep DBG` found the debug string with src clean; analysis output was from the wrong code (a before/after comparison silently compared new vs new). Workaround: rm build/aedilis/obiecta/lib__X.o then rebuild. Fix idea: vetustum() compares a per-object recorded source digest (or nanosecond mtime via stat -f %Fm), so the object judgement matches the provenance judgement. Plant scripts (silva.planta swap/restore) are exposed to the same race.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/aedilis.c lines 2263-2270 still generate
  `vetustum () { ... [ "$fons" -nt "$obj" ] && return 0 ... }` (whole-
  second mtime under bash 3.2); only the 'solitarius' (hermetic) mode
  at 2240-2245 always recompiles. tools/auditio_struere.sh (the anchor)
  exists. By contrast tools/instrumentum_nectere.sh now uses
  find -newer with nanoseconds for binaries, which shows the fix idea
  but not in aedilis.
suggest: keep
