<!-- issue 00579 | source: tabularium 01M6MXQ4S6XJMHV20RTXKQHYXH | written 2026-12-15 -->
# negotia: creating a project starts a new conversation by itself (tmux, directory, attached)

slug: new-project-starts-attached-conversation
tabularium id: 01M6MXQ4S6XJMHV20RTXKQHYXH
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-05   last event: 2026-11-05
tags: negotia, colloquia
within: "negotia: projects as places, first slice (list, feature list,
  details, Cmd+H/L ring, conversations)" (parcum, clausum = closed)
blocked by / blocks / follows / relates to: -
other fields: signed Opus 5.5

## Description

Fran, 2026-11-04 (negotia T6): the future flow "create a project and
a conversation is created for you" - a new negotium [project] starts
a Claude session in tmux (a named tmux session, a given directory)
and attaches it to the project with its path (T6: link {negotium,
sessio, via}). T6 foundations: the path is kept in the link, Resume
in tmux (new-session -A), the ring holds conversations. Related: the
transcript archive 01M6MXK6MW.

## Notes
(none)

## Original (Latin)
titulus: negotia: negotium creare -> colloquium novum sponte (tmux, directorium, adiunctum)

corpus:
Franus 2026-11-04 (negotia T6): fluxus futurus "negotium crea et colloquium tibi creatur" - negotium novum sessionem Claude in tmux (sessio tmux nominata, directorium datum) incipit et eam negotio adiungit cum via (T6: nexus {negotium, sessio, via}). Fundamenta T6: via in nexu servata, Resume in tmux (new-session -A), anulus colloquia continet. Cognatum: archivum transcriptorum 01M6MXK6MW.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/negotia.c:722 negotia_negotium_creare starts no tmux or
  Claude session (no tmux, sessio or colloquium code in it);
  lib/negotia.phase-log.md:49-50 still lists this wish as open. Its
  parent is closed.
suggest: keep (re-parent, since the first slice is closed).
