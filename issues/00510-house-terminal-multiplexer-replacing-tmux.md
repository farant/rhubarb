<!-- issue 00510 | source: tabularium 01M5WP72CEB8VF4J4D5N5MZK3A | written 2026-12-15 -->
# House multiplexer: a server that owns the ptys and the emulator, with vicus as client (tmux retired from vicus's path)

slug: house-terminal-multiplexer-replacing-tmux
tabularium id: 01M5WP72CEB8VF4J4D5N5MZK3A
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-26   last event: 2026-10-26
tags: vicus, terminale, multiplexor, quies
within: none
blocked by / blocks / follows / relates to: none

## Description
Fran 2026-10-26 (vicus quies [rest/idle] T2 discussion): could we
replace tmux with our own multiplexer, built into terminale [the house
terminal]?

Key point: Ghostty-style tabs/splits are NOT a multiplexer - the value
of tmux for vicus is PERSISTENCE (a server outlives the GUI; Claude
Code sessions survive vicus quitting/crashing).

House version: a daemon owning ptys + one aemulator [terminal
emulator] per pane (screen state); vicus terminale panes attach over a
unix socket and receive the GRID (structured, e.g. nuntium [the house
message encoding]) instead of re-encoded VT - one emulator instead of
two (tmux re-emulates and re-encodes: graphics, sync output, OSC
passthrough suffer), events instead of polling (attach/detach/switch
known natively - no terminalia poll, no Task 2b).

Prior art: WezTerm mux server (closest), dtach/abduco (detach only,
tiny), zellij. Pieces already in house: aemulator (esctest oracle),
pseudoterminale, reactor, nuntium. Stepping stone: dtach-like
persistence (pty + emulator server, attach/detach/resize/list), since
vicus already owns layout. Needs an equivalent of TMUX_PANE for Claude
Code hooks (praeconium [announcement] records panellus/servitor
[pane/server]). The multiplexor lib stays for tmux outside vicus.

## Notes
(none)

## Original (Latin)
titulus: Multiplexor domesticus: servitor qui pty et aemulatorem possidet, vicus cliens (tmux retiretur ex via vici)

corpus: Fran 2026-10-26 (vicus quies T2 discussion): could we replace tmux with our own multiplexer, built into terminale? Key point: Ghostty-style tabs/splits are NOT a multiplexer - the value of tmux for vicus is PERSISTENCE (a server outlives the GUI; Claude Code sessions survive vicus quitting/crashing). House version: a daemon owning ptys + one aemulator per pane (screen state); vicus terminale panes attach over a unix socket and receive the GRID (structured, e.g. nuntium) instead of re-encoded VT - one emulator instead of two (tmux re-emulates and re-encodes: graphics, sync output, OSC passthrough suffer), events instead of polling (attach/detach/switch known natively - no terminalia poll, no Task 2b). Prior art: WezTerm mux server (closest), dtach/abduco (detach only, tiny), zellij. Pieces already in house: aemulator (esctest oracle), pseudoterminale, reactor, nuntium. Stepping stone: dtach-like persistence (pty + emulator server, attach/detach/resize/list) since vicus already owns layout. Needs an equivalent of TMUX_PANE for Claude Code hooks (praeconium records panellus/servitor). multiplexor lib stays for tmux outside vicus.

## Audit (2026-12-15)
verdict: still valid
evidence: include/multiplexor.h is still the tmux wrapper ("tmux per
  lineam imperii"); lib/vicus.c and lib/vicus_applicatio.c still refer
  to tmux. No house pty/emulator server or dtach-like persistence
  found in lib, include or project-specs.
suggest: keep
