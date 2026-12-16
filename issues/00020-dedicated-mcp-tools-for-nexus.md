<!-- issue 00020 | source: tabularium 01KXK33PH1TPBB3590796RPXX5 | written 2026-12-15 -->
# Dedicated MCP tools for nexus (links)

slug: dedicated-mcp-tools-for-nexus
tabularium id: 01KXK33PH1TPBB3590796RPXX5
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-15   last event: 2026-07-15
tags: gesta, mcp, messis-2026-07
within: mcp ergonomics
blocked by / blocks / follows / relates to: none

## Description
K2 delivered the complete engine for nexus [typed links between
things], with the MCP surface kept quiet (decision Q7). Dedicated
tools (defining nexus kinds through MCP, queries for linked partners,
active health checks) come when a tenant [a real user of the feature]
pulls for them. Meanwhile: the gerere nexus/denexus sugar [link and
unlink through the general act tool] + passive surfaces in
res/census/tabula.

## Notes
(none)

## Original (Latin)
Nexus: instrumenta MCP propria

K2 = machina completa, MCP quietum (decisio Q7). Instrumenta dedicata
(definitio generum nexus per MCP, quaesita sociorum, salus activa)
veniunt cum tenens trahat. Interim: gerere nexus/denexus saccharum +
superficies passivae in res/census/tabula.

## Audit (2026-12-15)
verdict: still valid
evidence: the tabularium MCP tools (gesta/fontes/tabularium.c
  13926-14074) are addere, gerere, quaerere, res, census, acta,
  parata, mappa, legere, tacere, renovare, agere, ramus, expeditio,
  inventarium; no dedicated nexus tool. Links are still made through
  gerere (tabularium.c:6910 `_chorda_est(actus, "nexus")`).
suggest: keep
