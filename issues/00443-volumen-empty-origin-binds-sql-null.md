<!-- issue 00443 | source: tabularium 01M5AJYCCN9X2EPGTKT4SXQ2XA | written 2026-12-15 -->
# volumen: one medium-severity finding (library audit of 2026-10-18)

slug: volumen-empty-origin-binds-sql-null
tabularium id: 01M5AJYCCN9X2EPGTKT4SXQ2XA
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, volumen, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- volumen_plagulam_condere [store a file in the volume] returns
  FALSUM when origo [origin] is "". chorda_ex_literis("") has datum
  NIHIL, so sqlite3_bind_text binds SQL NULL, and the NOT NULL
  constraint on plagulae.origo fails. The same mech[anism; the text
  breaks off here in the original] (lib/volumen.c
  volumen_plagulam_condere: origo_ch = chorda_ex_literis(origo, ...);
  scrinium_ligare_textum(e, 3, origo_ch); lib/scrinium.c:128 passes
  textus.datum straight to sqlite3_bind_text with no special case for
  the empty string, unlike scrinium_ligare_massam [bind a blob] at
  :160)

Probes [sondae]: build/sonda/volumen_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: volumen: 1 media (audit 2026-10-18)

corpus:
MEDIA (1):
- volumen_plagulam_condere returns FALSUM when origo is "". chorda_ex_literis("") has datum NIHIL, so sqlite3_bind_text binds SQL NULL, and the NOT NULL constraint on plagulae.origo fails. The same mech (lib/volumen.c volumen_plagulam_condere: origo_ch = chorda_ex_literis(origo, ...); scrinium_ligare_textum(e, 3, origo_ch) (lib/scrinium.c:128 passes textus.datum straight to sqlite3_bind_text, with no empty-string special case, unlike scrinium_ligare_massam at :160))

Sondae: build/sonda/volumen_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/volumen.c volumen_plagulam_condere (line 929 on) still
  does origo_ch = chorda_ex_literis(origo, ...) (line 943);
  scrinium_ligare_textum (lib/scrinium.c:466-476) still passes
  textus.datum straight to sqlite3_bind_text with no empty-string
  case; the schema still has "origo TEXT NOT NULL" (lib/volumen.c:54).
  Probe not re-run.
suggest: keep (fix in scrinium_ligare_textum, which covers every
  caller)
