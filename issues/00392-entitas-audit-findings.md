<!-- issue 00392 | source: tabularium 01M5AJF0X49V0TK8TP636Y9TTT | written 2026-12-15 -->
# entitas: three medium and one low finding (library audit of 2026-10-18)

slug: entitas-audit-findings
tabularium id: 01M5AJF0X49V0TK8TP636Y9TTT
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, entitas, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
MEDIUM (3):
- The header says entitas_relationes_generis_capere returns 'Xar de
  Relatio*, vel NIHIL si nullae' ('a Xar [growable array] of Relatio*,
  or NIHIL if there are none'). The code returns a Xar of Relatio
  values (copies), and an empty Xar when nothing matches.
  (include/entitas.h:277)
- _parsare_s32 truncates the value to 63 bytes, and _parsare_f64 to
  127 bytes, before strtol/strtod. Characters past the cut are
  ignored, so a long invalid value parses as a valid number and a long
  vali[...] (the text is cut off here in the original).
  (lib/entitas.c:34 `si (len > 63) len = 63;`, lib/entitas.c:162
  `si (len > 127) len = 127;`)
- _parsare_s64, which TYPUS_TEMPUS [the time type] also uses, rejects
  the most negative s64 (-9223372036854775808). The overflow check
  runs on the magnitude before the sign is applied.
  (lib/entitas.c:105-109 `si (val > 922337203685477580LL || (val ==
  922337203685477580LL && (c - '0') > 7)) redde FALSUM;`)

LOW (1):
- The header comment of typus_literalis_ex_chorda lists the accepted
  names as chorda, s32, s64, f64, b32 and tempus, but the code also
  accepts "blobum" and returns TYPUS_BLOBUM. (include/entitas.h:32)

Probes [sondae]: build/sonda/entitas_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: entitas: 3 media, 1 humilia (audit 2026-10-18)

corpus: MEDIA (3):
- The header says entitas_relationes_generis_capere returns 'Xar de Relatio*, vel NIHIL si nullae'. The code returns a Xar of Relatio values (copies), and an empty Xar when nothing matches. (include/entitas.h:277)
- _parsare_s32 truncates the value to 63 bytes, and _parsare_f64 to 127 bytes, before strtol/strtod. Characters past the cut are ignored, so a long invalid value parses as a valid number and a long vali (lib/entitas.c:34 (si (len > 63) len = 63;), lib/entitas.c:162 (si (len > 127) len = 127;))
- _parsare_s64, which TYPUS_TEMPUS also uses, rejects the most negative s64 (-9223372036854775808). The overflow check runs on the magnitude before the sign is applied. (lib/entitas.c:105-109 (si (val > 922337203685477580LL || (val == 922337203685477580LL && (c - '0') > 7)) redde FALSUM;))

HUMILIA (1):
- The header comment of typus_literalis_ex_chorda lists the accepted names as chorda, s32, s64, f64, b32 and tempus, but the code also accepts "blobum" and returns TYPUS_BLOBUM. (include/entitas.h:32)

Sondae: build/sonda/entitas_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: no commit to lib/entitas.c or include/entitas.h since
  2026-10-19. lib/entitas.c:34 `si (len > 63)`, :113-114 the same
  overflow check on the magnitude, :162 `si (len > 127)`;
  include/entitas.h:277 still "Xar de Relatio*, vel NIHIL si nullae";
  include/entitas.h:32 lists six names while lib/entitas.c:271 accepts
  "blobum". Not run.
suggest: keep
