<!-- issue 00352 | source: tabularium 01M53DZS9FZ82AYARSJ3CM8P1E | written 2026-12-15 -->
# tls13 final review: deferred minor items (M2 M3 M5 M6 M7 M8 M9)

slug: tls13-final-review-deferred-minors
tabularium id: 01M53DZS9FZ82AYARSJ3CM8P1E
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: tls, tls13, recensio
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Final review of the tls13 arc (Opus, 2026-10-16; plan tls13-plan.md,
"Final review") - I1, I2, M1, M4 fixed with tests; these deferred:

- M2: a forbidden downgrade (the sentinel failing) in BearSSL closes
  with close_notify, not alert 47.
- M3: the DOWNGRD sentinel in BearSSL is inspected only in
  gradus/obstruens [the stepped / blocking paths]; a caller using
  mittere/recipere [send/receive] without tls_gradus after a fallback
  skips it.
- M5: tls_tls13_recipere can return ITERUM [again] while decrypted
  data is waiting, if writing blocks (the shape of BearSSL's pump).
- M6: a handshake message that is too big is named record_overflow,
  and more than 16 certificates decode_error.
- M7: RFC 8446 MUST-aborts are lax (duplicate/unrequested extensions,
  legacy_version in SH, SH 1.2 after HRR, interleaved records, endless
  CCS).
- M8: a plaintext alert after the keys loses its name.
- M9: a memcmp of length 0 on a session (id) that may be NULL (a test
  path).

No known danger; to be taken up when someone is working in that area.

Anchored to: project-specs/tls13-plan.md, lib/tls13.c,
lib/tls_bearssl.c.

## Notes
(none)

## Original (Latin)
titulus: tls13 recensio finalis: minora dilata (M2 M3 M5 M6 M7 M8 M9)

corpus: Recensio finalis arcus tls13 (Opus, 2026-10-16; plan
tls13-plan.md, "Final review") - I1, I2, M1, M4 emendata cum
probationibus; haec dilata: M2 descensus vetitus in BearSSL
close_notify mittit non alertam 47; M3 signum DOWNGRD in BearSSL solum
in gradus/obstruens inspectum (mittere/recipere sine tls_gradus post
descensum praetereunt); M5 tls_tls13_recipere ITERUM reddere potest
cum data decrypta exspectant si scriptio obstruitur (forma antliae
BearSSL); M6 nuntius pactionis nimis magnus ut record_overflow, >16
certificata ut decode_error nominantur; M7 RFC 8446 MUST-abortiones
laxae (extensiones duplices/non petitae, legacy_version SH, SH 1.2
post HRR, recorda intexta, CCS sine fine); M8 alerta plana post claves
nomen amittit; M9 memcmp longitudine 0 in sessione fortasse NIHIL (via
probationis). Nullum periculum notum; trahenda cum quis in eo ambulat.

## Audit (2026-12-15)
verdict: still valid
evidence: project-specs/tls13-plan.md:328-343 still lists M2-M9 as
  "Final: minor (deferred)". The only later commit to lib/tls13.c or
  lib/tls_bearssl.c is 5356484a0 (2026-10-31, ALPN), which does not
  name them. The items were not checked one by one in the code.
suggest: keep
