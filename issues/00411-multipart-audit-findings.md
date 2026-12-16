<!-- issue 00411 | source: tabularium 01M5AJNBKXB230WN47Z4A37C57 | written 2026-12-15 -->
# multipart: nine medium and two low findings, eight proposed tests (library audit of 2026-10-18)

slug: multipart-audit-findings
tabularium id: 01M5AJNBKXB230WN47Z4A37C57
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, multipart, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
multipart is the multipart/form-data body builder. "Re-ran" means the
auditor ran the probe a second time to confirm; "the oracle" is
Python's email parser.

MEDIUM (9):
- multipart_addere_textum [add a text field] (with
  multipart_corpus_finire [finish the body]): re-ran: the Python email
  oracle parses 2 parts, comment=b'hello' and a forged admin=b'true'.
  Nothing compares part content against the boundary (lib/m... (cut off
  in the original). (lib/multipart.c:289)
- multipart_addere_fasciculum [add a file] (with multipart_creare):
  re-ran: the A and B boundaries are identical
  (KMPuU2aaaaaaaaaaaaaaaaaaaaaaaaaa, idem [same]: 1). The oracle parses
  B as 3 parts: outer=x, form.txt with payload b'', a (cut off in the
  original). (lib/multipart.c:309)
- multipart_addere_textum / multipart_addere_fasciculum: re-ran: (a)
  the oracle reads name='x', filename='evil.exe', so a text field
  becomes a file part. (b) the oracle reads name='a"; filename=' and fi
  (cut off in the original). (lib/multipart.c:283)
- multipart_addere_fasciculum: re-ran: the oracle sees
  Content-Disposition (filename="a"), an injected Content-Type:
  text/html"", then Content-Type: image/png. The body contains
  'Content-Type:' twice. (lib/multipart.c:298)
- multipart_addere_fasciculum: re-ran: (a) the oracle sees an extra
  header X-Injected: 1. (b) the header block ends early and the payload
  is b'PREFIX\r\n\r\nDATA'. (lib/multipart.c:304)
- multipart_addere_fasciculum / multipart_addere_textum /
  multipart_corpus_finire: re-ran: ASan heap-use-after-free in
  multipart_corpus_finire at multipart.c:309 (addere_data). In the
  reuse case the bod[y] (cut off in the original).
  (lib/multipart.c:221)
- multipart_addere_fasciculum / multipart_corpus_finire: re-ran: UBSan
  reports 2 sites at multipart.c:120 (zero offset to null, load of
  null), then SEGV in multipart_corpus_finire. The text path with {N...
  (cut off in the original). (lib/multipart.c:120)
- multipart_addere_textum / multipart_addere_fasciculum: re-ran: 32
  parts in the body, f31 present, f32 and IMPORTANT_FILE absent.
  MULTIPART_MAX_CAMPI [maximum fields] = XXXII [32]; the extra parts
  are dropped silently at lines (cut off in the original).
  (lib/multipart.c:166)
- multipart_creare: re-ran: the child prints 'ALLOCATIO PISCINAE
  FRACTA: certa (indigentia 2848)' ['pool allocation failed: fixed
  (needed 2848)'] and exits 1. piscina_allocare (fatal) is used at
  lines 66/140 instead of piscina_conari_allocare [try to allocate], so
  the (cut off in the original). (lib/multipart.c:140)

LOW (2):
- multipart_corpus_finire: re-ran: the child exits 1 with 'ALLOCATIO
  PISCINAE FRACTA: certa (indigentia 6936)'. finire preallocates
  chorda_aedificator_creare(piscina, M * IV) [1000 * 4] = 4000 bytes
  whatever the b[ody size] (cut off in the original).
  (lib/multipart.c:268)
- multipart_addere_fasciculum: re-ran: the part is dropped, the body is
  only '--B--\r\n' (38 bytes), and the 7 data bytes are lost.
  (lib/multipart.c:194)

PROPOSED TESTS (8; cases that behave correctly but are not tested):
- multipart_corpus_finire: golden body: the exact byte-for-byte layout
  for one text part and one file part (boundary taken from
  content_type), plus zer[o] (cut off in the original)
- multipart_addere_fasciculum: binary datum with NUL, CR, LF, 0xFF,
  0x80, '--'; mensura [length] 0 with datum NIHIL and non-NIHIL
- multipart_addere_textum: a chorda valor [string value] that is a
  non-NUL-terminated slice of a larger buffer, and a valor with an
  embedded NUL
- multipart_addere_fasciculum: content_type NIHIL -> 'Content-Type:
  application/octet-stream'
- multipart_addere_textum: exactly MULTIPART_MAX_CAMPI (32) parts all
  emitted; nomen_campi [field name] NIHIL dropped (assert the body has
  no part)
- multipart_addere_fasciculum: mensura 3999/4000/4001/65536 around the
  body builder's initial capacity M*IV
- multipart_corpus_finire / multipart_content_type: finire called
  twice (idempotent), addere after finire (the next finire includes it,
  the earlier result intact), content_type bou[ndary] (cut off in the
  original)
- multipart_addere_textum / multipart_addere_fasciculum: duplicate
  field names keep insertion order

Probes [sondae]: build/sonda/multipart_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: multipart: 9 media, 2 humilia, 8 probationes propositae (audit 2026-10-18)

corpus: MEDIA (9):
- multipart_addere_textum (with multipart_corpus_finire): Re-ran: Python email oracle parses 2 parts, comment=b'hello' and forged admin=b'true'. Nothing compares part content against the boundary (lib/m (lib/multipart.c:289)
- multipart_addere_fasciculum (with multipart_creare): Re-ran: A and B boundaries identical (KMPuU2aaaaaaaaaaaaaaaaaaaaaaaaaa, idem: 1). Oracle parses B as 3 parts: outer=x, form.txt with payload b'', a (lib/multipart.c:309)
- multipart_addere_textum / multipart_addere_fasciculum: Re-ran: (a) the oracle reads name='x', filename='evil.exe', so a text field becomes a file part. (b) the oracle reads name='a"; filename=' and fi (lib/multipart.c:283)
- multipart_addere_fasciculum: Re-ran: the oracle sees Content-Disposition (filename="a"), an injected Content-Type: text/html"", then Content-Type: image/png. The body contains 'Content-Type:' twice. (lib/multipart.c:298)
- multipart_addere_fasciculum: Re-ran: (a) the oracle sees an extra header X-Injected: 1. (b) the header block ends early and the payload is b'PREFIX\r\n\r\nDATA'. (lib/multipart.c:304)
- multipart_addere_fasciculum / multipart_addere_textum / multipart_corpus_finire: Re-ran: ASan heap-use-after-free in multipart_corpus_finire at multipart.c:309 (addere_data). In the reuse case the bod (lib/multipart.c:221)
- multipart_addere_fasciculum / multipart_corpus_finire: Re-ran: UBSan reports 2 sites at multipart.c:120 (zero offset to null, load of null), then SEGV in multipart_corpus_finire. The text path with {N (lib/multipart.c:120)
- multipart_addere_textum / multipart_addere_fasciculum: Re-ran: 32 parts in body, f31 present, f32 and IMPORTANT_FILE absent. MULTIPART_MAX_CAMPI = XXXII, the extra parts are dropped silently at lines  (lib/multipart.c:166)
- multipart_creare: Re-ran: the child prints 'ALLOCATIO PISCINAE FRACTA: certa (indigentia 2848)' and exits 1. piscina_allocare (fatal) is used at lines 66/140 instead of piscina_conari_allocare, so the (lib/multipart.c:140)

HUMILIA (2):
- multipart_corpus_finire: Re-ran: the child exits 1 with 'ALLOCATIO PISCINAE FRACTA: certa (indigentia 6936)'. finire preallocates chorda_aedificator_creare(piscina, M * IV) = 4000 bytes whatever the b (lib/multipart.c:268)
- multipart_addere_fasciculum: Re-ran: the part is dropped, the body is only '--B--\r\n' (38 bytes), and the 7 data bytes are lost. (lib/multipart.c:194)

PROBATIONES PROPOSITAE (8; casus recte se gerentes sed non probati):
- multipart_corpus_finire - golden body: exact byte-for-byte layout for one text part and one file part (boundary taken from content_type), plus zer
- multipart_addere_fasciculum - binary datum with NUL, CR, LF, 0xFF, 0x80, '--'; mensura 0 with datum NIHIL and non-NIHIL
- multipart_addere_textum - chorda valor that is a non-NUL-terminated slice of a larger buffer, and a valor with an embedded NUL
- multipart_addere_fasciculum - content_type NIHIL -> 'Content-Type: application/octet-stream'
- multipart_addere_textum - exactly MULTIPART_MAX_CAMPI (32) parts all emitted; nomen_campi NIHIL dropped (assert the body has no part)
- multipart_addere_fasciculum - mensura 3999/4000/4001/65536 around the corpus builder's initial capacity M*IV
- multipart_corpus_finire / multipart_content_type - finire called twice (idempotent), addere after finire (next finire includes it, earlier result intact), content_type bou
- multipart_addere_textum / multipart_addere_fasciculum - duplicate field names keep insertion order

Sondae: build/sonda/multipart_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/multipart.c or probationes/probatio_multipart.c
  since 2026-10-19, so the code the audit described is unchanged; the
  cited lines were not re-read. Not run.
suggest: keep (the injection items are security-relevant; consider
  splitting them into their own defect)
