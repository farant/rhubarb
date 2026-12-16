<!-- issue 00617 | source: tabularium 01M9GYP2QGVWYXEMZ4J88PDB3S | written 2026-12-15 -->
# tabularium and questions across machines: agents on other machines through MCP tools

slug: cross-machine-agents-and-tabularium-mcp
tabularium id: 01M9GYP2QGVWYXEMZ4J88PDB3S
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-12-10   last event: 2026-12-10
tags: (none)
within: none
blocked by / blocks / follows / relates to: none

## Description
Fran 2026-12-10 (Alienware session, porta-windows [the Windows port
branch]). Two connected things.

(I) An agent on one machine (e.g. the Alienware) should be able to
ask an agent on another (the laptop) about its state - is main
clean? what has not been pushed? gate timings? - instead of wider SSH
access (ssh cannot read ~/Documents; Full Disk Access for every
session is too broad). Today this is done by hand: a command is
pasted, a REPORT comes back.

(II) The tabularium itself should be reachable by every agent, through
MCP tools as the laptop's agent already does, not by cold writing
[direct writes without the server] over ssh. Forms considered: git as
shared memory (several writers, merging); one resident server over
ssh on an always-on machine (the mini); an API on a VPS (outside the
house, authentication and TLS). Fran: MCP has worked well; he wants
to offer it if the conveniences are enough. Today the tabularium /
forum / legatus servers do not connect from the Alienware. Written
cold from the laptop's test tree (~/code/rhubarb-proba) by Claude on
the Alienware.

## Notes
- 2026-12-10: Fran, later on 2026-12-10: a tabularium MCP server over
  ssh (the configured command = ssh host server-command; no new code,
  no public port) seemed a good plan. The mobile app starts and
  drives sessions on the Alienware or the Mac mini through Remote
  Control, so it reaches the tabularium through a house session - a
  public API (VPS) is perhaps not needed. Still to decide: where the
  log lives, on the always-on machine (the mini) or on the laptop
  that sleeps.

## Original (Latin)
titulus: tabularium et quaestiones inter machinas: agentes aliarum machinarum per instrumenta MCP

corpus: Franus 2026-12-10 (sessio Alienware, porta-windows). Duo conexa. (I) Agens in una machina (e.g. Alienware) agentem in alia (laptop) de statu rogare possit - main mundum? quid non pulsum? tempora portarum? - pro accessu SSH latiore (ssh ~/Documents legere nequit; Full Disk Access omnibus sessionibus nimis latum). Hodie manu fit: mandatum glutinatur, REPORT redit. (II) Tabularium ipsum ab omnibus agentibus attingendum, per instrumenta MCP ut agens laptopi iam solet, non per scripturam frigidam trans ssh. Formae consideratae: git ut memoria communis (scriptores plures, fusio); residens unus per ssh in machina semper vigili (mini); API in VPS (extra domum, authenticatio et TLS). Franus: MCP bene valuit, id praebere vult si commoda sufficiunt. Hodie servi tabularii/fori/legati ex Alienware non conectuntur. Scriptum frigide ex arbore probationis laptopi (~/code/rhubarb-proba) a Claude in Alienware.

## Audit (2026-12-15)
verdict: cannot tell (probably still valid)
evidence: the repository's .mcp.json still starts the tabularii,
  fori and legati servers as local commands (./gesta/tabularium.sh
  -mcp etc.), with no ssh-wrapped form. A per-machine MCP setting
  outside the repository could exist and cannot be seen from here.
  No recorded decision in decreta.json settles where the log lives
  (the open point of the 2026-12-10 note).
suggest: keep
