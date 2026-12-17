<!-- issue 00498 | source: tabularium 01M5NEM5BGM8X4N1TAHCWGNAST | written 2026-12-15 -->
# fabrica: the six remaining provenientia="ignota" outputs are where the evidence graph guesses - make each judgeable, self-reporting, or explicitly unknowable

slug: fabrica-unknown-provenance-outputs-remaining
tabularium id: 01M5NEM5BGM8X4N1TAHCWGNAST
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: fabrica, provenientia, determinismus, ignota
within: none
blocked by / blocks / follows / relates to: none

## Description
[fabrica = the house build system; provenientia = provenance; ignota
= unknown.]

Found while fixing …4HNHT89B (2026-10-23). An `ignota` output is never
judged, so anything downstream can only be approximated: by-existence
keying, or a precondition only.

The 8 there were now leave 6, after the speculum capsule became
deterministic (b71fcc72). By aedificatio.stml file:
- root: 3 (tabulariumd, obiecta_briar, …);
- officina 1, silva 1, tessera 1.

Per output, ask:
1. Can it be made reproducible (tempus [time] = commit time,
   normalized manifests, no wall clock), i.e. `regeneratio`?
2. Can it self-report its inputs (`-provenientia`, i.e. `relatio`),
   like house binaries?
3. If neither, why? Write the reason next to the declaration.

Related: question …3TECZMA (capsula_generare: same inputs, 22.4 MB vs
12.8 MB committed). Possibly the same determinism theme.

## Notes
(none)

## Original (Latin)
titulus: fabrica: the remaining provenientia="ignota" outputs (6) are where the evidence graph guesses - make each judgeable, self-reporting, or explicitly unknowable

corpus: Found while fixing …4HNHT89B (2026-10-23). An `ignota` output is never judged, so anything downstream can only be approximated: by-existence keying, or a precondition only.

The 8 there were now leave 6, after the speculum capsule became deterministic (b71fcc72). By aedificatio.stml file:
- root: 3 (tabulariumd, obiecta_briar, …);
- officina 1, silva 1, tessera 1.

**Per output, ask:**
1. Can it be made reproducible (tempus = commit time, normalized manifests, no wall clock), i.e. `regeneratio`?
2. Can it self-report its inputs (`-provenientia`, i.e. `relatio`), like house binaries?
3. If neither, why? Write the reason next to the declaration.

**Related:** question …3TECZMA (capsula_generare: same inputs, 22.4 MB vs 12.8 MB committed). Possibly the same determinism theme.

## Audit (2026-12-15)
verdict: still valid
evidence: exactly six `provenientia="ignota"` outputs remain, as the
  ticket counts: aedificatio.stml:26 (build), :36 (briar/build), :1258
  (gesta/build/tabulariumd); silva/aedificatio.stml:62,
  tessera/aedificatio.stml:46, officina/aedificatio.stml:53. Each
  already carries a comment giving its reason ("strategia ignota,
  praecondicio sola" - objects built by mtime, linked blindly by the
  installers; tabulariumd relinked in place), so step 3 is answered in
  part; steps 1-2 (make reproducible / self-reporting) are not done.
suggest: keep (or rewrite to say the six are each explained, and ask
  only whether any can become regeneratio / relatio)
