<!-- issue 00235 | source: tabularium 01M3MFDFRMSTQ6K7HVNBMM5VF3 | written 2026-12-15 -->
# nexus include graph ignores the includer's directory for quote includes

slug: nexus-quote-include-ignores-includer-dir
tabularium id: 01M3MFDFRMSTQ6K7HVNBMM5VF3
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-28   last event: 2026-09-28
tags: silva, nexus, inclusiones, toml
within: none
anchored to: silva/nexus.sh, toml/fontes/toml.h
blocked by / blocks / follows / relates to: none

## Description
[nexus = the repository's include/dependency graph tool.]

C: #include "x.h" searches the INCLUDER's directory first, then -I
paths. build/inclusiones.tsv (./silva/nexus.sh -renovare [refresh])
resolves toml/fontes/toml.c -> include/toml.h although
toml/fontes/toml.h sits next to it (measured 2026-09-28, toml Q10).
Harmless while basenames are unique; wrong whenever two headers share a
name (today: the new toml/fontes/toml.h vs the old include/toml.h until
toml Q12 deletes the old one). Consequence: the excubitor [watcher]
staleness guard and the legati [language server] symbol cards follow
the wrong header for those includers. The fix belongs in the nexus
resolver (silva, a bug fix, its own gate); toml Q12 removes today's
only live instance.

Signed: Opus 5.5.

## Notes
- 2026-09-28: the only live instance (include/toml.h vs
  toml/fontes/toml.h) is gone - toml Q12 (74642c4f) deleted the old
  header. The resolver bug itself (includer's directory ignored for
  quote includes) remains; harmless while basenames are unique.

## Original (Latin)
titulus: nexus include graph ignores the includer's directory for quote includes

corpus: C: #include "x.h" searches the INCLUDER's directory first, then -I paths. build/inclusiones.tsv (./silva/nexus.sh -renovare) resolves toml/fontes/toml.c -> include/toml.h although toml/fontes/toml.h sits next to it (measured 2026-09-28, toml Q10). Harmless while basenames are unique; wrong whenever two headers share a name (today: new toml/fontes/toml.h vs old include/toml.h until toml Q12 deletes the old). Consequence: excubitor staleness guard and legati symbol cards follow the wrong header for those includers. Fix belongs in the nexus resolver (silva, bug fix, own gate); toml Q12 removes today's only live instance.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/instrumenta/principalia/nexus_percursus.c:29-31 and
  :81 resolve headers through a basename -> full-path table,
  'primus-vincit' [first one wins], with no use of the includer's
  directory. include/toml.h is gone (as the 2026-09-28 note says), so
  no live instance was checked.
suggest: keep (low: harmless while header basenames are unique)
