<!-- issue 00572 | source: tabularium 01M6FZMQV269CZBGMR3R1NM853 | written 2026-12-15 -->
# sectio_invenire does not find sections in .o files (MH_OBJECT) because the segment name is empty

slug: sectio-invenire-misses-object-file-sections
tabularium id: 01M6FZMQV269CZBGMR3R1NM853
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-03   last event: 2026-11-03
tags: macho, sectio, officina-m5
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Opus 5.5

## Description

lib/sectio.c: sectio_invenire (find section) matches the segment by
name; an object file (MH_OBJECT) has a single segment WITH NO name,
so __TEXT,__text etc. are not found. The section iterator gets round
this. Found by explorer M5 IV (2026-11-03) while testing the house's
Mach-O reader against otool (the words agreed). Relates to M5 (.o
emission / verification through the house's reader).

## Notes
(none)

## Original (Latin)
titulus: sectio_invenire sectiones in .o (MH_OBJECT) non invenit - nomen segmenti vacuum

corpus:
lib/sectio.c: sectio_invenire segmentum per nomen congruit; filum obiecti (MH_OBJECT) segmentum unum SINE nomine habet, ergo __TEXT,__text etc. non inveniuntur. Iterator sectionum id circumit. Inventum ab exploratore M5 IV (2026-11-03) dum lectorem Mach-O domus contra otool probat (verba congruebant). Pertinet ad M5 (emissio .o / verificatio per lectorem domus).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/sectio.c:270 sectio_invenire still skips every
  LC_SEGMENT_64 whose segname does not equal the name asked for
  (`si (!_sectio_nomen_aequalis(segment->segname, nomen_segmenti))
  perge;`) and only then looks at section names, so the one unnamed
  segment of an MH_OBJECT file never matches. Not run.
suggest: keep (fix: in an MH_OBJECT, or when segname is empty, match
  on each section's own segname).
