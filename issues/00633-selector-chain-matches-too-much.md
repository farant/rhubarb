<!-- issue 00633 | source: tabularium 01M9YG4XWS0WJKTWC8VDPBK52K | written 2026-12-15 -->
# selectio: selector chains of more than two compounds are not checked ('div > p .x' matches too much) + a dangling cache + malformed selectors reported as success

slug: selector-chain-matches-too-much
tabularium id: 01M9YG4XWS0WJKTWC8VDPBK52K
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-16 (UTC; 2026-12-15 local)   last event: same
tags: selectio, stml, auditus-capitum
anchored to: lib/selectio.c, project-specs/auditus-capitum-2026-12-15.md
within: none
blocked by / blocks / follows / relates to: none linked

## Description
Found 2026-12-15 by the header audit (second wave); the chain bug
checked in code by Claude. selectio_congruit [selector matches]
(lib/selectio.c:1318-1379) matches the last compound and one relation
to the compound before it; _sequentia_congruit compares a single
compound and nothing walks the rest of the chain, so 'div > p .x'
matches any .x under a p. Affects stml_quaerere, stml_quaerere_omnes,
selectio_invenire_*, stml_proximus_maior.

Not re-checked by the main session: the static selector cache keeps
pointers into the caller's interning table (use after free with the
same selector text after the pool is destroyed); malformed selectors
('div, p', 'div >') return successus VERUM [success TRUE].

Fix test-first (a three-part selector that must NOT match). Awaits
Fran's word. Details: project-specs/auditus-capitum-2026-12-15.md
D1-D3.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: selectio: catena selectorum ultra duo composita non probatur (div > p .x nimis congruit) + cache pendens + mala ut successus

corpus: Found 2026-12-15 by the header audit (second wave); the chain bug checked in code by Claude. selectio_congruit (lib/selectio.c:1318-1379) matches the last compound and one relation to the compound before it; _sequentia_congruit compares a single compound and nothing walks the rest of the chain, so 'div > p .x' matches any .x under a p. Affects stml_quaerere, stml_quaerere_omnes, selectio_invenire_*, stml_proximus_maior. Not re-checked by the main session: the static selector cache keeps pointers into the caller's interning table (use after free with the same selector text after the pool is destroyed); malformed selectors ('div, p', 'div >') return successus VERUM. Fix test-first (a three-part selector that must NOT match). Awaits Fran's word. Details: project-specs/auditus-capitum-2026-12-15.md D1-D3.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/selectio.c:1318-1379 selectio_congruit matches the last
  compound, finds the compound before it, and returns the result of
  one combinator check (_descendens_congruit etc.); those helpers
  call _sequentia_congruit (1303-1309), whose own comment says "NON
  recurrit in catenam - vocans tractat traversionem catenae" (does
  not recurse into the chain - the caller walks it), but no caller
  does. The static cache is at lib/selectio.c:22-46 (not traced for
  the use-after-free). Malformed-selector success not checked.
suggest: keep
