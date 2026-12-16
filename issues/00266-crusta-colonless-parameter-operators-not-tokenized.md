<!-- issue 00266 | source: tabularium 01M47V0ZMK09M1CYNJBZCKZV7M | written 2026-12-15 -->
# crusta: ${H-d} and ${H=d} (without ':') do not tokenize the operator - '-'/'=' is left in the argument ('-d'); ${H:-d} is right

slug: crusta-colonless-parameter-operators-not-tokenized
tabularium id: 01M47V0ZMK09M1CYNJBZCKZV7M
kind: defect
status: (none recorded)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-06   last event: 2026-10-06
tags: (none)
within: crusta - bash parser (region)
blocked by / blocks / follows / relates to: (none)

## Description
Found 2026-10-06 (effectus-2 T6) through ./crusta/arbor.sh [the parse
tree printer]: '${H-data/h}' gives a pars-expansio [expansion part]
without tok_operator, the argument a literal word '-data/h'. The forms
with ':' (':-', ':=') are tokenized. Byte fidelity remains; the
semantics are lost for every consumer. crusta_effectus handles it
locally (op NIHIL + an argument beginning '-' or '=' -> default, first
character dropped; '+' '?' -> unknown operator). True remedy: the
crusta grammar should tokenize the operators '-' '=' '+' '?' without
':' (bash 5.2 as oracle), then the local handling in crusta_effectus.c
(`_praedefinitum_aestimare` [estimate default], the op NIHIL branch)
removed.

## Notes
- 2026-10-06: violation: unknown kind at creation (the kind definition
  is missing).

## Original (Latin)
titulus: crusta: ${H-d} et ${H=d} (sine ':') operatorem non tokenizant - '-'/'=' in argumento iacet ('-d'); ${H:-d} recte

corpus: Inventum 2026-10-06 (effectus-2 T6) per ./crusta/arbor.sh: '${H-data/h}' dat pars-expansio sine tok_operator, argumenta verbum litteralis '-data/h'. Formae cum ':' (':-', ':=') tokenizantur. Fidelitas octetorum manet; semantica perditur pro omni consumente. crusta_effectus id localiter tractat (op NIHIL + argumentum incipiens '-' aut '=' -> praedefinitum, character primus omissus; '+' '?' -> operator ignotus). Remedium verum: grammatica crustae operatores '-' '=' '+' '?' sine ':' tokenizet (oraculum bash 5.2), deinde tractatio localis in crusta_effectus.c (_praedefinitum_aestimare, ramus op NIHIL) removenda.

## Audit (2026-12-15)
verdict: still valid
evidence: crusta/fontes/crusta_effectus.c:3585-3605 still has the op NIHIL branch, with the comment that crusta does not tokenize ${H-d}; the grammar (crusta/grammatica/crusta.canon) was not checked in depth.
suggest: keep
