<!-- issue 00060 | source: tabularium 01KY418XKV02DW8DY7QDR1ZV8F | written 2026-12-15 -->
# MCP-side identity verbs: mint and resolve from the conversation

slug: mcp-identity-mint-resolve-verbs
tabularium id: 01KY418XKV02DW8DY7QDR1ZV8F
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-22   last event: 2026-07-22 (no later event)
tags: mcp, identitas, ergonomia

## Description
Today's author loop: I write an annotation (the lint hook fires at
once), then minting + the index = two explicit shell commands at
debrief time. If the loop wears: a verb of tabularium or legatus —
(a) solvere {praefixum} [resolve {prefix}] = the index row + the
unit's source (the pair of the subsellii ## verb), (b) mintare
{sicca?} [mint {dry?}] = list / fill the requests. Q8 of the ceremony
holds — the explicit tool remains, the MCP verb = a second door to the
same tool (it runs the identitates binary, never duplicated logic).
Fran signalled interest 2026-07-22.

## Notes
(none)

## Original (Latin)
titulus: Verba identitatum MCP-lateralia: mintare/solvere ex colloquio

corpus: Cauda authoris hodierna: annotationem scribo (uncus lint statim), deinde mintatio + index = mandata shell duo explicita tempore debrief. Si cauda teret: verbum tabularii aut legati (a) solvere {praefixum} = ordo indicis + fons unitatis (par verbi subsellii ##), (b) mintare {sicca?} = petitiones enumerare / implere. Q8 caerimoniae tenet - instrumentum explicitum manet, verbum MCP = ostium alterum ad instrumentum idem (identitates binarium exsequitur, numquam logica duplicata). Fran interesse significavit 2026-07-22.

## Audit (2026-12-15)
verdict: still valid
evidence: no "mintare" or "solvere" verb in gesta/fontes/tabularium.c
  or officina/instrumenta/legatus.c; tabularium.c only points to the
  shell tool (1144: "./silva/identitates.sh -renovare").
suggest: keep
