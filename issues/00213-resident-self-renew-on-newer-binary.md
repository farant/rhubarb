<!-- issue 00213 | source: tabularium 01M35SD0Q6449M2TVT6AJ5KR1N | written 2026-12-15 -->
# Should a resident server renew itself when a newer binary is on disk and it is idle?

slug: resident-self-renew-on-newer-binary
tabularium id: 01M35SD0Q6449M2TVT6AJ5KR1N
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-23   last event: 2026-09-23
tags: tabularium, vigilia, renovare, consilium, mcp, regio-tabularii
within: Tabularii project management (region)
blocked by / blocks / follows / relates to: none

## Description
Question as filed: residens [a resident, i.e. a long-lived server
process such as the tabularium MCP server]: should it renew itself when
the binary on disk is newer and it is idle between requests (today
'renovare' [renew] is called 9 times, after every commit; a CAUTIO
[warning] after every write)?

Measured 2026-09-22: nine tabularium commits, nine manual 'renovare'
calls, a CAUTIO VIGILIAE [watch warning] in every response between the
commit and the renewal. Related wanted item: 'renovatio residentium uno
gestu (post commissum gestae)' [renewing residents in one gesture
(after a gesta commit)]. Policy question: (a) stays manual (renovare =
a deliberate act, like tacere [silence]); (b) the resident transforms
itself spontaneously when the binary is newer AND no request is in
progress (like the excubitor [watcher] after a success); (c) commissio
[the commit tool] (Python) requests renewal through a channel. Risks:
transformation in the middle of a request; a duplicated resident; a
session that does not see a new tool until it reconnects (host) -
renewal does not cure that. legatus [the language-server resident] has
the same policy (K2.3). A judgment about trust: what a resident may do
on its own.

Nature: consilium [a design decision].

## Notes
(none)

## Original (Latin)
titulus: residens: an se ipse renovet cum binarium in disco novius sit et inter petitiones otiosus (hodie renovare IX vocatum post commissum quodque; CAUTIO post omnem scripturam)?

corpus: Mensuratum 2026-09-22: novem commissa tabularii, novem 'renovare' manu, CAUTIO VIGILIAE in omni responso inter commissum et renovationem. Desideratum cognatum 'renovatio residentium uno gestu (post commissum gestae)'. Quaestio consilii: politica - (a) manet manu (renovare = actus consultus, ut tacere); (b) residens se transformat sponte cum binarium novius ET nulla petitio in cursu (ut excubitor post successum); (c) commissio (pythonica) renovationem petit per canalem. Pericula: transformatio media petitione; residens duplex; sessio quae instrumentum novum non videt donec reconnectat (hospes) - renovatio non sanat. Legatus eandem politicam habet (K2.3). Iudicium de fiducia: quid residens sponte facere licet.

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/tabularium.h:66-80 describes renewal only
  through the 'renovare' tool (launcher rebuilds, then the resident
  execs itself or exits); no spontaneous idle-time renewal was found
  in gesta/fontes/tabularium.c, and pythonica/silva.py (the commit
  tool) does not request a renewal. The 'CAUTIO VIGILIAE' warning
  text is still at gesta/fontes/tabularium.c:63. No decision found.
suggest: keep (policy question for Fran)
