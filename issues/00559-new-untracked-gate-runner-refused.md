<!-- issue 00559 | source: tabularium 01M654G43BBF48P83VGJZ1VAZ0 | written 2026-12-15 -->
# Owed gates: a NEW (untracked) runner's annotation is not seen, because git ls-files reads only the index; a commissio that adds a runner and its PORTAE key together is refused

slug: new-untracked-gate-runner-refused
tabularium id: 01M654G43BBF48P83VGJZ1VAZ0
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-30   last event: 2026-10-30
tags: fabrica, portae, commissio, instrumenta
within: xml_arbor: XML 1.0 + Namespaces 1.0 as the eighth materia client (spec + plan P1-P17 in the sexta worktree) (clausum, closed)

## Description
2026-10-30 (sexta worktree, xml_arbor P2): silva.commissio (the commit
tool) with xml/compile_probationes.sh (new, '<porta titulus="xml"
.../>' on line 8) and PORTAE['xml'] (the gates table) in the Python was
refused: 'REFUSAL gate xml (runner xml/compile_probationes.sh) without
annotation <porta titulus="..."/>'.

Cause: tools/fabrica_portae.c:72 _enumerare = 'git ls-files' (the
index only), lib/portae.c:564; an untracked file is invisible.
Workaround: git add -N <runner> before the commit. Proposed remedy:
commissio adds its own paths (VIAE) to the enumeration, or _enumerare
uses '--others --exclude-standard' with the commit's paths. Future
clients (MusicXML, others) will suffer the same.

## Notes
(none)

## Original (Latin)
titulus: portae debitae: cursor NOVUS (non tractus) annotationem suam non habet - git ls-files solum indicem legit, commissio quae cursorem et clavem PORTAE simul addit recusatur

corpus: 2026-10-30 (sexta, xml_arbor P2): silva.commissio cum xml/compile_probationes.sh (novus, '<porta titulus="xml" .../>' in linea VIII) et PORTAE['xml'] in pythonica recusata: 'RECUSATIO porta xml (cursor xml/compile_probationes.sh) sine annotatione <porta titulus="..."/>'. Causa: tools/fabrica_portae.c:72 _enumerare = 'git ls-files' (index solum), lib/portae.c:564; plagula non tracta invisibilis. Evasio: git add -N <cursor> ante commissionem. Remedium proponendum: commissio viae suas (VIAE) enumerationi addat, aut _enumerare '--others --exclude-standard' cum viis commissionis. Clientes futuri (MusicXML, alii) idem patientur.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/fabrica_portae.c:71-78, _enumerare, still runs only
  {"git", "ls-files"}; lib/portae.c:561-565 still gives the refusal
  "sine annotatione <porta titulus=...>"; pythonica/silva.py:3995,
  commissio runs 'git add' just before 'git commit', after the gates
  are checked.
suggest: keep
