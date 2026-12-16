<!-- issue 00486 | source: tabularium 01M5JBAN6TH55XWF8Y67M7NJ7Q | written 2026-12-15 -->
# horreum: twelve minor defects from the whole-branch review (2026-10-22) - small hardenings

slug: horreum-twelve-minor-review-defects
tabularium id: 01M5JBAN6TH55XWF8Y67M7NJ7Q
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-22   last event: 2026-10-22
tags: horreum, recensio, roboratio
anchors: lib/horreum.c, lib/horreum_cliens.c, lib/horreum_probatio.c
within: none
blocked by / blocks / follows / relates to: none

## Description
Final whole-branch review of horreum [S3-style object-store client]
T1-T7 (worktree quarta, 2026-10-22). Critical/important findings plus
M3/M8 were fixed in the review fix pass (spec V). These twelve minors
are deferred for Fran to schedule:

- M1 `_numerus` (lib/horreum.c ~219) has no overflow check:
  Content-Length, `<Size>`, Retry-After from a hostile server ->
  signed-overflow garbage.
- M2 horreum_etag_perfecti_legere dereferences a NULL error when the
  body is `<Error>`.
- M4 header values are not validated for CR/LF/NUL (they reach the
  wire raw; the request is signed, so the result is a misleading 403,
  not injection) -> should be MALUM [error].
- M5 dotted buckets on DO/R2 are always MALUM; spec II.3 says path
  style if the profile allows.
- M6 ListParts / ListMultipartUploads: no pagination, no truncation
  flag - cleanup (`pendentes -abicere`) sees only the first 1000.
- M7 DeleteObjects XML passes control chars raw (\r normalized by the
  server parser -> wrong key; XML-invalid chars fail the batch).
- M8b capere_in_filum: no fsync before rename; destination is 0644
  (the trace-file part is FIXED, 0600).
- M9 horreum_responsum_purgare (lib/horreum_probatio.c ~1244) does
  not scrub `<AWSAccessKeyId>`/`<SignatureProvided>` echoed by
  AWS-style error bodies; the T7 worklog's claim is false.
- M10 silent truncation: regio >= 64 / situla >= 256 chars dropped
  [region / bucket names]; a profile file > 4 KiB is cut (can
  truncate the secret line).
- M11 429 and 400 RequestTimeout are not retried (AWS SDKs retry
  both).
- M12 the unknown-provider error echoes the value ("aws9") -
  contradicts review focus 5's wording; not secret.
- M13 piscina_generare_dynamicum NULL unchecked in the part/range
  loops (lib/horreum_cliens.c).
- M14 a zeroed non-NULL HorreumPonendi passed to horreum_copiare =
  REPLACE with nothing, which wipes metadata.

Also: bin/horreum has no flag for periculum_accipere [accept the
risk] (generic + `-solum-si-abest` [only-if-absent] is now INCAPAX
[unsupported]).

## Notes
(none)

## Original (Latin)
titulus: horreum: XII vitia minora ex recensione totius rami (2026-10-22) - roborationes parvae

corpus: Final whole-branch review of horreum T1-T7 (quarta, 2026-10-22). Critical/important + M3/M8 were fixed in the review fix pass (spec V). These twelve minors are deferred for Fran to schedule:
M1 _numerus (lib/horreum.c ~219) no overflow check: Content-Length, <Size>, Retry-After from hostile server -> signed-overflow garbage.
M2 horreum_etag_perfecti_legere dereferences NULL error when body is <Error>.
M4 header values not validated for CR/LF/NUL (reaches wire raw; signed, so misleading 403 not injection) -> MALUM.
M5 dotted buckets on DO/R2 always MALUM; spec II.3 says path style if profile allows.
M6 ListParts / ListMultipartUploads: no pagination, no truncation flag - cleanup (pendentes -abicere) sees only first 1000.
M7 DeleteObjects XML passes control chars raw (\r normalized by server parser -> wrong key; XML-invalid chars fail batch).
M8b capere_in_filum: no fsync before rename; destination 0644 (trace file part FIXED, 0600).
M9 horreum_responsum_purgare (lib/horreum_probatio.c ~1244) does not scrub <AWSAccessKeyId>/<SignatureProvided> echoed by AWS-style error bodies; T7 worklog claim false.
M10 silent truncation: regio >=64 / situla >=256 chars dropped; profile file >4 KiB cut (can truncate secret line).
M11 429 and 400 RequestTimeout not retried (AWS SDKs retry both).
M12 unknown-provider error echoes the value ('aws9') - contradicts review focus 5 wording; not secret.
M13 piscina_generare_dynamicum NULL unchecked in part/range loops (lib/horreum_cliens.c).
M14 zeroed non-NULL HorreumPonendi to horreum_copiare = REPLACE with nothing, wipes metadata.
Also: bin/horreum has no flag for periculum_accipere (generic + -solum-si-abest now INCAPAX).

## Audit (2026-12-15)
verdict: still valid (sampled, not every item checked)
evidence: lib/horreum.c:217-232 `_numerus` still does
  `n = n * X + ...` with no overflow check (M1); no mention of
  AWSAccessKeyId / SignatureProvided anywhere in lib/horreum*.c (M9);
  no 429 / RequestTimeout handling in lib/horreum*.c (M11);
  tools/horreum.c has `-solum-si-abest` but no periculum_accipere flag
  (lib/horreum.c:1107 still refuses without it). Only two commits
  have touched these files since (815ed0ea6 xml migration,
  4d221c68e secretum), neither a review fix.
suggest: keep
