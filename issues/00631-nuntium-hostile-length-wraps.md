<!-- issue 00631 | source: tabularium 01M9YFSP0CQNCJZ9AX4N0VB6TN | written 2026-12-15 -->
# nuntium reader: a hostile length wraps (i32) - a string past the buffer with no error

slug: nuntium-hostile-length-wraps
tabularium id: 01M9YFSP0CQNCJZ9AX4N0VB6TN
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-16 (UTC; 2026-12-15 local)   last event: same
tags: nuntium, securitas, auditus-capitum
anchored to: lib/nuntium.c, project-specs/auditus-capitum-2026-12-15.md
within: none
blocked by / blocks / follows / relates to: none linked (it is item A1
  of "header audit 2026-12-15: 15 code faults + 25 false header
  promises", parcatum: parked)

## Description
Found 2026-12-15 by the header audit, checked in code by Claude.
_lector_habet_bytes (lib/nuntium.c:134) tests positio + n <= mensura
in unsigned 32 bits; the varint length is cast from i64 to i32
(lib/nuntium.c:709). A length near 2^32 wraps, passes, returns a
chorda [string slice] pointing past the buffer and moves positio
backwards, with lector->error unset; 2^32+5 is cut to 5.
nuntium_saltare_field (549-554) has the same flaw. No test feeds
hostile lengths. Matters wherever nuntium [the message/protobuf-style
codec] reads bytes it did not write (network, files from other
machines). Fix: compare n against mensura - positio and refuse
lengths over 32 bits, test first (red). Not fixed - awaits Fran's
word. Full audit: project-specs/auditus-capitum-2026-12-15.md (A1).

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: nuntium lector: longitudo hostilis involvitur (i32) - chorda ultra alveum sine errore

corpus: Found 2026-12-15 by the header audit, checked in code by Claude. _lector_habet_bytes (lib/nuntium.c:134) tests positio + n <= mensura in unsigned 32 bits; the varint length is cast from i64 to i32 (lib/nuntium.c:709). A length near 2^32 wraps, passes, returns a chorda pointing past the buffer and moves positio backwards, with lector->error unset; 2^32+5 is cut to 5. nuntium_saltare_field (549-554) has the same flaw. No test feeds hostile lengths. Matters wherever nuntium reads bytes it did not write (network, files from other machines). Fix: compare n against mensura - positio and refuse lengths over 32 bits, test first (red). Not fixed - awaits Fran's word. Full audit: project-specs/auditus-capitum-2026-12-15.md (A1).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/nuntium.c:129-134 `_lector_habet_bytes(lector, i32 n)`
  returns `(lector->positio + n) <= lector->mensura`;
  lib/nuntium.c:709 calls it with `(i32)length` on the varint length;
  lib/nuntium.c:549-554 (nuntium_saltare_field) does the same and
  then `lector->positio += (i32)length`. Exactly as the ticket says.
  The audit file project-specs/auditus-capitum-2026-12-15.md is not in
  this checkout (dd41b2c2e). Not run.
suggest: keep
