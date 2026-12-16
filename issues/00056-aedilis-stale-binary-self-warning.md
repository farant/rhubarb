<!-- issue 00056 | source: tabularium 01KY39MSNPVDS01V6855KM3QVT | written 2026-12-15 -->
# bin/aedilis should warn when its own binary is stale (the unknown-option class)

slug: aedilis-stale-binary-self-warning
tabularium id: 01KY39MSNPVDS01V6855KM3QVT
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-21   last event: 2026-07-21 (no later event)
tags: aedilis, vigilia, ergonomia

## Description
Found in the amalgamation arc 2026-07-21: a stale bin/aedilis [the
build tool's binary] silently ignores new flags ("Optio ignota:
--partes" [unknown option] — the auditor's first round entirely
broken; [ -x ] tests existence, not freshness). examen has a
precedent: detection in the binary, a CAUTION on stderr when the
sources are newer than the binary (2026-07-17). Aedilis deserves the
same: compare the binary's mtime against tools/aedilis.c +
lib/aedilis.c + include/aedilis.h (+ the snippet sources) -> a
STALENESS CAUTION on stderr. The scripts' consumers already call
aedilis_struere.sh unconditionally (the first defence); self-watching
= defence in depth for direct callers.

## Notes
(none)

## Original (Latin)
titulus: bin/aedilis vigilia-sui: CAUTIO binarii stali (classis optio-ignota)

corpus: Inventum in arcu amalgamatis 2026-07-21: bin/aedilis stalum vexilla nova tacite ignorat ("Optio ignota: --partes" — auditor gyrus primus totus fractus; [ -x ] existentiam probat, non recentiam). Examen praecedens habet: detectio-in-binario, CAUTIO in stderr cum fontes binarium excedunt (2026-07-17). Aedilis idem meretur: comparatio mtime binarii contra tools/aedilis.c + lib/aedilis.c + include/aedilis.h (+ fontes snippet) → CAUTIO VIGILIAE in stderr. Consumptores scriptorum iam aedilis_struere.sh incondicionaliter vocant (defensio prima); vigilia-sui = defensio profunda pro vocatoribus directis.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/aedilis.c has "AEDILIS CAUTIO" messages only for quoted
  includes (749, 1300); I found no comparison of the binary's mtime
  against its sources and no vigilia_ call in tools/aedilis.c or
  lib/aedilis.c. tools/aedilis_struere.sh exists (the first defence).
suggest: keep
