<!-- issue 00533 | source: tabularium 01M5ZB5PX7J8V6BB98YCTDPFR4 | written 2026-12-15 -->
# http_exsequi_cum_redirectionibus sends Authorization to a foreign host and does not handle 303

slug: redirect-leaks-authorization-ignores-303
tabularium id: 01M5ZB5PX7J8V6BB98YCTDPFR4
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: http, securitas, redirectio, navigator
anchored to: symbol http_exsequi_cum_redirectionibus
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Found by reading (navigator N2.3, secunda 2026-10-27). In lib/http.c,
http_exsequi_cum_redirectionibus (the blocking path) copies every
header except Host into the new request - Authorization and Cookie are
sent to a different origin (scheme/host/port); 303 See Other is not
followed (only 301/302/307/308), nor are 301/302 after a POST turned
into a GET. navigator does not use it (the non-blocking path http_vocare
with redirectiones_maximae, N2.3, does these things correctly). Remedy:
the same rules as N2.3 (sensitive headers dropped for a different
origin; 303 and 301/302 after a non-GET -> GET without a body). Inspect
the callers before changing it.

## Notes
(none)

## Original (Latin)
titulus: http_exsequi_cum_redirectionibus: Authorization ad hospitem alienum transit; 303 non tractatur

corpus: Inventum legendo (navigator N2.3, secunda 2026-10-27). lib/http.c http_exsequi_cum_redirectionibus (via obstruens): capita omnia praeter Host in petitionem novam copiat - Authorization et Cookie ad originem aliam (schema/hospes/portus) mittuntur; 303 See Other non sequitur (solum 301/302/307/308), nec 301/302 post POST in GET vertit. Navigator non utitur (via non-obstruens http_vocare cum redirectiones_maximae, N2.3, haec recte facit). Remedium: eaedem regulae ac N2.3 (capita sensibilia ad originem aliam tolluntur; 303 et 301/302-post-non-GET -> GET sine corpore). Vocantes inspicere ante mutationem.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/http.c http_exsequi_cum_redirectionibus (line 1987):
  follows only 301/302/307/308 (lines 2014-2017), copies every original
  header except Host (2049-2053), keeps the method on 301/302.
  lib/http.interrogationes.stml lines 111-118 say the same and add
  that the function has no test and no caller.
suggest: keep (or, since it has no caller, consider removing the
  function instead of fixing it)
