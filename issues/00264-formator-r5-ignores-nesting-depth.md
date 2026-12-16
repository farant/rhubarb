<!-- issue 00264 | source: tabularium 01M47M2DKY1N9TNTDN664PMCGT | written 2026-12-15 -->
# formator rule R5 (four-space indentation) does not judge nesting depth: a whole 'si' block one level too deep is called CONFORMING

slug: formator-r5-ignores-nesting-depth
tabularium id: 01M47M2DKY1N9TNTDN664PMCGT
kind: defect
status: (none recorded)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-06   last event: 2026-10-06
tags: (none)
within: formator (region)
blocked by / blocks / follows / relates to: (none)
anchored to: project-specs/formator-regulae.md, silva/formator.sh

## Description
Found 2026-10-05 (effectus-2 T1, d2e2ba5c): edits through the
scratchpad script flex.py (which prefixes the original line's
indentation to text already indented) put 'si {...}' [if] blocks and
parameters one level too deep; formator [the code formatter]
-scribere [write] did not reindent them and -vitia [faults] said
CONFORMIS [conforming], although R5 (project-specs/formator-regulae.md)
promises '4 spaces per level' FIX - in truth it sees only tabs and
multiples of four. Example: crusta/fontes/crusta_effectus.c at
d2e2ba5c lines 509-512, 607-610, 662-673 (level 2 instead of 1). A
crude detector (scratchpad indentatio.py: statement lines at 4*brace
depth, case +4) found 17 lines in d2e2ba5c, false positives in case
blocks with braces. Remedy: R5 should compute the level from the silva
tree (statement nesting), not from the column; gate: a plant 'si' one
level too deep -> -vitia red. My part: flex.py abandoned (exact edits
only).

## Notes
- 2026-10-06: violation: unknown kind at creation (the kind definition
  is missing).

## Original (Latin)
titulus: formator R5 indentatio-quaterna gradum nidi non iudicat: totus truncus 'si' gradu uno nimis profundus CONFORMIS dicitur

corpus: Inventum 2026-10-05 (effectus-2 T1, d2e2ba5c): editiones per scratchpad flex.py (indentationem lineae originalis praeponit textui iam indentato) truncos 'si {...}' et parametros gradu uno nimis profundos posuerunt; formator -scribere eos non reindentavit et -vitia CONFORMIS dixit, quamquam R5 (project-specs/formator-regulae.md) 'IV spatia per gradum' FIX promittit - re vera solum tabulas et multiplicem quaternarium videt. Exemplum: crusta/fontes/crusta_effectus.c ad d2e2ba5c lineae 509-512, 607-610, 662-673 (gradus II pro I). Detector crudus (scratchpad indentatio.py: lineae imperii ad 4*profunditatem uncorum, casus +IV) XVII lineas in d2e2ba5c invenit, falsa positiva in truncis casus cum uncis. Remedium: R5 gradum ex arbore silvae (nidus sententiae) computet, non ex columna; porta: planta 'si' gradu nimis profundo -> -vitia rubra. Pars mea: flex.py relictum (editiones exactae solae).

## Audit (2026-12-15)
verdict: still valid
evidence: silva/instrumenta/silva_formator.c:4241 reports indentatio-quaterna only for tabs ("tabulae pro spatiis"); project-specs/formator-regulae.md:317 still says depth checking deferred.
suggest: keep
