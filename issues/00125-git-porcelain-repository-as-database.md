<!-- issue 00125 | source: tabularium 01M08ZTRK3V3TSAF3EJHXSTTWW | written 2026-12-15 -->
# git porcelain: the repository as a database (after the native reader)

slug: git-porcelain-repository-as-database
tabularium id: 01M08ZTRK3V3TSAF3EJHXSTTWW
kind: wanted (desideratum)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-17   last event: 2026-08-18
tags: git, porcellana, differre, historia, census
within: none
blocked by / blocks / follows / relates to: none
written by: Fable 5

## Description

From Fran's question of 2026-08-17 ("repo as a database"), in order of value:

(1) differre -git FULL WALK - tree against tree, recursive (entry shas compared - almost free), changed paths -> unit difference per file: "what did this commit do, in symbols" for a WHOLE commit ('git log --stat' at the level of symbols - the best review porcelain);
(2) SYMBOL HISTORY - "when did function X change?" - parent walk, two-level seal sieve (the file's blob sha first, then the unit's seal - parsing only in commits where the file changed), = silex's 'history -via' at the level of the SYMBOL over git;
(3) "who last touched symbol X" (symbol blame) = special case of (2);
(4) the census of the world OVER HISTORY - rhubarb.census at every commit = the repository's growth curve (the code is a database, also across time);
(5) joining the tabularium - ULID/nid in commit messages -> "which commits touched this thing" (gesta/annales are committed - ledger-history joins);
(6) exposure through the resident legatus [the house LSP/MCP server]/MCP - history queries as point calls for agents.

All foundations are present: lib git (0f7ad83), silva_unitates, differentia, the seal-sieve proven everywhere.

## Notes

- 2026-08-17: Item (1) done (rhubarb a930731): git_arbores_differre in lib/git (tree against tree, recursive, entry shas BEFORE content - equal subtrees for free; a scattered name join against git's fussy tree order; a change of kind = REMOVED+ADDED; mode only = CHANGED with equal shas) + differre -commissum [ref | old new] (no ref = HEAD against parent; C files unit by unit in rows only, the others as a line total, binaries marked; -machina prefixes a path column). Oracle: the library's birthday commit (4aafde9) against its parent, transcribed from git show --name-status; the first run of the test was green. Free refactor: _paria_computare/_paria_emittere extracted from main, rows byte-identical. First light: the tool told the story of ITS OWN birthday commit (a930731: 6 files, 28 pairs, total +1071 -263 == git stat). Next in order: (2) symbol history - the same walk backwards through parents, a two-level sieve.

- 2026-08-18: Items (2) and (3) done (rhubarb ecfb86c): git_sha_per_viam in lib/git (the entry's sha WITHOUT reading content - the first-level sieve; massam_per_viam is a wrapper over it, a byte oracle = the refactor gate) + differre -historia <path> <title> [ref] (walk of first parents; two-level sieve exactly as designed; ALL units with one title as one identity - prototype+definition together; CHANGED/ADDED/REMOVED events with classification and body; -summa; -machina TSV; flat memory via short pools). Item (3) 'who last touched' = the first line of -summa itself, a special case as predicted. First light: git_ref_resolvere (born 4aafde9, +6 at 0f7ad83, a930731 rightly OMITTED - file changed with the symbol untouched = level II sieve proven); piscina_generare_dynamicum back to 2025-10-25 'move things around' in ~4s (ten months); imprimere in latina.h never substantively changed - both events [cosmetic]. Two stones in the differre worklog: 'brevis' = a latina macro; '??-' in a string = a TRIGRAPH that the check does not see. REMAIN in order: (4) census over history, (5) joining the tabularium, (6) MCP exposure.

## Original (Latin)

### titulus

porcellana git: repositorium ut basis datorum (post lectorem nativum)

### corpus

Ex quaestione Frani 2026-08-17 ("repo ut basis datorum"), ordine pretii: (1) DIFFERRE -git PERCURSUS TOTUS - arbor contra arborem recursiva (shas introituum comparati - gratis fere), viae mutatae -> differentia unitatum per plagulam: "quid commissum hoc fecit, in symbolis" pro commisso TOTO ('git log --stat' gradu symbolorum - porcellana recensionis optima); (2) HISTORIA SYMBOLI - "quando functio X mutata est?" - ambulatio parentum, cribrum sigillorum duplici gradu (sha massae plagulae primum, sigillum unitatis deinde - parsatio sola in commissis quibus plagula mutata), = 'historia -via' silicis gradu SYMBOLI super git; (3) "quis symbolum X ultimum tetigit" (culpa symboli) = casus specialis (2); (4) census orbis SUPER HISTORIAM - rhubarb.census ad quodque commissum = curva incrementi repositorii (codex est basis datorum, etiam trans tempus); (5) iunctio tabularii - ULID/nid in nuntiis commissorum -> "quae commissa rem hanc tetigerunt" (gesta/annales committuntur - iunctiones ledger-historia); (6) expositio per legati/MCP residentem - quaestiones historiae ut vocationes punctuales agentibus. Fundamenta omnia adsunt: lib git (0f7ad83), silva_unitates, differentia, sigillum-cribrum ubique probatum.

## Audit (2026-12-15)

verdict: partly done
evidence: (1)-(3) done per the ticket's notes; -commissum and
  -historia modes are documented in
  silva/instrumenta/principalia/differre.c:40-60. (4) census over
  history, (5) tabularium join, (6) legatus/MCP exposure: not found.
  lib/git is used only by principalia/differre.c, tools/fabrica_sutura.c,
  tools/mensor.c, lib/mensura_contextus.c (grep 'git_'); no git_ call
  in gesta/fontes/tabularium.c or in census tools (tools/census_*.sh).
suggest: keep (remaining 4, 5, 6)
