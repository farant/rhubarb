<!-- issue 00238 | source: tabularium 01M3N66RJES9K63JQCP6K14Y34 | written 2026-12-15 -->
# saltuarius: insert pasted text into the search prompt (/) - today the paste event is silently ignored everywhere

slug: saltuarius-paste-into-search-prompt
tabularium id: 01M3N66RJES9K63JQCP6K14Y34
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-28   last event: 2026-09-28
tags: saltuarius, glutinum
within: saltuarius - TUI IDE (region)
blocked by / blocks / follows / relates to: none

## Description
[saltuarius = the terminal IDE; glutinum = paste; quaestio here = the
'/' search prompt.]

Since tessera 1.2 T5, inserted text becomes a single GLUTINUM [paste]
event; saltuarius_claves_tradere and saltuarius_quaestio_tradere [hand
over keys / hand over to the search prompt] both ignore it (safe: the
commands are not executed). In search mode the body (up to the first
line, without control characters) could be added to the search text.
Small; no consumer asks for it yet.

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: saltuarius: glutinum in quaestionem (/) inserere - hodie eventum GLUTINUM ubique tacite neglegitur

corpus: Post tessera 1.2 T5 textus insertus unum eventum GLUTINUM fit; saltuarius_claves_tradere et saltuarius_quaestio_tradere ambo eum neglegunt (tutum: mandata non exsequuntur). In modo quaestionis corpus (usque ad lineam primam, sine regiminibus) litteris quaestionis addi posset. Parvum; nullus consumptor adhuc postulat.

## Audit (2026-12-15)
verdict: still valid
evidence: saltuarius/fontes/saltuarius_quaestio.c:149-153
  (saltuarius_quaestio_tradere) still passes over every event that is
  not TESSERA_EVENTUM_CLAVIS, so a paste event is ignored; no mention
  of glutinum/paste in saltuarius_quaestio.c or saltuarius_claves.c.
suggest: keep (small; no consumer asks yet)
