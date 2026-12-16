<!-- issue 00837 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# legatus and tabularium keep private copies of the MCP server core that lib/mcp_servus was extracted from

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/mcp_servus.c; officina/instrumenta/legatus.c; gesta/fontes/tabularium.c
platforms: all
found by: inventory/out/D04.md, section "legatus" (Notes: "lib/mcp_servus.c duplicates the MCP framing extracted from here")

## What is wrong
`lib/mcp_servus.c` (the house MCP server core: initialize, dispatch,
tool schemas from tables) was extracted from two servers, legatus (the
C89 LSP/MCP server in officina) and tabularium (the ticket server in
gesta). Its head says those two servers were left untouched. They
still are: each keeps its own handling of `initialize`, the
`protocolVersion` echo and method dispatch, and neither includes
`mcp_servus.h`. Only `apps/exemplar/exemplar_mcp.c` and the mcp_servus
tests use the library. So the same protocol code exists three times.

## Where
- `lib/mcp_servus.c:3-5` `* Extractus ex sceletis copiatis (officina/instrumenta/legatus.c,` /
  `* gesta/fontes/tabularium.c: initialize, dispatch, schemata ex` /
  `* tabulis); illi servi in sub-projecto B intacti manent.`
  ("extracted from copied skeletons ...; those servers stay untouched
  in sub-project B")
- `lib/mcp_servus.c:655-666` protocolVersion handling
- `officina/instrumenta/legatus.c:5228` `* LEGATI - modus MCP (pars 1: framing + handshake)`;
  `:5442-5448` protocolVersion; `:8103`, `:8174` `"initialize"`
- `gesta/fontes/tabularium.c:14501-14505` protocolVersion; `:14702` `"initialize"`
- check: `grep -rl 'mcp_servus.h' --include=*.c .` names no file in
  officina/ or gesta/

## Why it matters
A protocol change (a new MCP version, a new error rule, the
slot-table bound that mcp_servus enforces) has to be made three times,
and the two private copies will drift from the tested library.

## Suggested fix
Do the deferred "sub-project B": move legatus and tabularium onto
mcp_servus one at a time, keeping their tool tables, and delete the
private framing. If that is not wanted, say so in mcp_servus.c's head
so the copies are a recorded choice.

## How to verify
After the move, `grep -n '"initialize"' officina/instrumenta/legatus.c
gesta/fontes/tabularium.c` finds nothing, both include `mcp_servus.h`,
and their existing MCP tests still pass.
