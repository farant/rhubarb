<!-- issue 00370 | source: tabularium 01M56KRHQJN7XEHZEW9YWCCRKK | written 2026-12-15 -->
# organum_legere: sprintf of attribute text into fixed 256-byte stack buffers without a bound - a stack overflow driven by the document

slug: organum-legere-sprintf-stack-overflow
tabularium id: 01M56KRHQJN7XEHZEW9YWCCRKK
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-18
tags: audit, organum, sprintf, critica
anchored to: lib/organum.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[critical] The error paths of organum_legere [read an organum
document]: legibus_iudicare 'absens' [absent] (buffer[256],
lib/organum.c:330), an unknown reference binding (305), vitium_addere
[add an error] (70); line 400 has the same pattern. Attribute text
from the document is written into a fixed stack buffer by sprintf
without a bound -> a long attribute = a stack buffer overflow. The
probe is in refutatio_res.json (unit organum).

## Notes
(none)

## Original (Latin)
titulus: organum_legere: sprintf textus attributi in alvea fixa acervi (CCLVI) sine limite - inundatio acervi per documentum

corpus: [critical] Viae errorum organum_legere: legibus_iudicare 'absens' (buffer[CCLVI], lib/organum.c:330), ligamen ignotum referentiae (305), vitium_addere (70); 400 idem exemplar. Textus attributi ex documento in alveum fixum acervi per sprintf sine limite scribitur -> attributum longum = stack buffer overflow. Sonda in refutatio_res.json (unitas organum).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/organum.c still uses unbounded sprintf with "%.*s" of
  document text into fixed stack buffers: vitium_addere (buffer[DXII],
  :73), and the 'absens' message (buffer[CCLVI], :412-414), plus
  sprintf at :91, :354, :482, :494, :533. The precision is the
  attribute's own length, not the buffer's, so a long attribute still
  overruns. Line numbers have moved; not run.
suggest: keep (use snprintf, or build the message with
  chorda_aedificator)
