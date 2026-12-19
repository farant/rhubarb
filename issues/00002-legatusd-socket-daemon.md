<!-- issue 00002 | source: tabularium 01KXJ2HZCPE2D2SX773M44GWMH | written 2026-12-15 -->
# LEGATUSD: a socket daemon for legatus

slug: legatusd-socket-daemon
tabularium id: 01KXJ2HZCPE2D2SX773M44GWMH
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: legatus, mcp, lsp, messis-2026-07
within: legati - lsp (the legatus code-intelligence / LSP region)
blocks: Symbol anchors carry no content seal (parcatum, parked)

## Description
One daemon per repository, with socket transport, a warm parsed world
shared across sessions, and mtime watching. It would solve:
resident-to-resident calls (tabularium anchors resolved through
legatus) and the git-pull hole [the warm world going stale when files
change under it through git pull]. Route to it: splitting legatus.c
(about 7000 lines) into units. It gets its own on-ramp when it is
pulled in.

## Notes
(none)

## Original (Latin)
LEGATUSD daemon socketorum

Daemon unus per repositorium, vectura socketorum, mundus calidus trans
sessiones communis, mtime-vigilia. Solvit: residens-ad-residentem
(ancorae tabularii per legati), foramen git-pull. Vector: divisio
unitatum legatus.c (~7000 lineae). On-ramp proprius cum trahitur.

## Audit (2026-12-15)
verdict: still valid (one detail out of date)
evidence: no socket transport in legatus (no socket/AF_UNIX/daemon in
  officina/instrumenta/legatus.c; it still runs as a resident over
  pipes, "PID eadem, fistulae manent", legatus.c:182). legatus.c is
  still one file, now 8441 lines (the ticket says ~7000). Note that
  tabularium itself now has a TCP daemon
  (gesta/instrumenta/tabulariumd_principale.c, port 8753), which may
  bear on the resident-to-resident half of this ticket.
suggest: keep; rewrite the size figure (8441 lines) and say whether
  tabulariumd changes the plan
