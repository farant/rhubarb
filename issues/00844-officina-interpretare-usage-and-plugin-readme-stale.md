<!-- issue 00844 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# officina: the usage comment of interpretare.sh describes cursor.sh, and the legatus plugin README lists only the v0 methods

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: officina (interpretare.sh; legatus-plugin/README.md)
platforms: all
found by: inventory/out/D04.md, sections "interpretare" (Notes) and "legatus" (Notes); Five most notable, item 5

## What is wrong
Two pieces of documentation inside officina (the house C89 toolchain)
no longer describe the thing they sit on.

1. `officina/interpretare.sh` (the launcher for `interpretare`, the tool
   that runs one corpus function in the interpreter) opens with a usage
   block copied from `cursor.sh` (the corpus sweep). Every usage line
   names `./officina/cursor.sh` and its `-celer` (fast build) variant,
   so a reader of the script learns how to run a different tool.
2. `officina/legatus-plugin/README.md` (the Claude Code plugin for
   `legatus`, the house LSP/MCP server) has a section "What it serves
   (v0)" listing only diagnostics, hover, documentSymbol and the .h
   didSave rebuild. legatus now also advertises definition,
   implementation, references, workspace symbols and call hierarchy.

## Where
- `officina/interpretare.sh:3-12`
  - `# officina/interpretare.sh - functionem corporis in machinula currere`
  - `# (instrumenta prima #5; cursor.sh exemplar)`
  - `#   ./officina/cursor.sh            # ex radice repositorii`
  - `#   ./officina/cursor.sh -celer ... # variante VELOCI (-O2 + LTO,`
- `officina/legatus-plugin/README.md:20-26` `## What it serves (v0)` ...
  `- hover (use-sites: ...)` `- documentSymbol (file-scope symbols)`
- `officina/instrumenta/legatus.c:5204-5212` sets `definitionProvider`,
  `implementationProvider`, `referencesProvider`,
  `workspaceSymbolProvider`, `callHierarchyProvider`

## Why it matters
Both are the first thing an agent or person reads before using the
tool. The interpretare usage block gives wrong commands outright; the
README undersells legatus, so a session may not try navigation that
works.

## Suggested fix
- Replace the usage block of interpretare.sh with interpretare's own
  invocation and flags (its own main in
  `instrumenta/principalia/interpretare.c` and the officina/CLAUDE.md
  entry give them).
- Rename the README section "What it serves" and add the five methods
  added since v0, with the date they arrived.

## How to verify
Read the head of `officina/interpretare.sh` and check that every
command it names is `interpretare.sh`. Compare the README list with the
capability object built at `legatus.c:~5200`.
