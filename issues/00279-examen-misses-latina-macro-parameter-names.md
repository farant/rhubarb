<!-- issue 00279 | source: tabularium 01M4CSJ2R7TRRC6PXCJDH2Y6MT | written 2026-12-15 -->
# examen, on a header alone, accepts a parameter named after a latina macro (interior = static)

slug: examen-misses-latina-macro-parameter-names
tabularium id: 01M4CSJ2R7TRRC6PXCJDH2Y6MT
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: examen, silva, latina, instrumenta
within: (none)

## Description
Found 2026-10-07 (vates-plan-1 T3, the quarta tree):
`./silva/scribe.sh include/herbarium.h` wrote a header with the
declaration `HttpVectura herbarium_vectura (Herbarium* herbarium,
HttpVectura interior);` - examen [the house linter]: ACCEPT (0
violations). clang -fsyntax-only with VEXILLA_C89 through a translation
unit that includes the header: 'error: invalid storage class specifier
in function declarator' (interior -> static by latina.h:4065). So
examen, on a header ALONE (no including translation unit), either does
not expand latina macros in the parameter names of declarations, or
does not judge the storage-class constraint in a function declarator.
The house rule 'latina macro names are forbidden' (MEMORY) is not
guarded here by the tool - only clang caught it. Reproduction: a
header with `vacuum f (i32 interior);` through scribe/examen. To ask:
should examen judge headers through a synthetic translation unit
(`#include X.h`)? Should the vocabulary lint flag latina macro names
as forbidden words?

## Notes
(none)

## Original (Latin)
titulus: examen caput solum accipit parametrum nomine macri latinae (interior = static)

corpus: Inventum 2026-10-07 (vates-plan-1 T3, arbor quarta): ./silva/scribe.sh include/herbarium.h scripsit caput cum declaratione 'HttpVectura herbarium_vectura (Herbarium* herbarium, HttpVectura interior);' - examen: ACCIPE (violationes 0). clang -fsyntax-only cum VEXILLA_C89 per TU quae caput includit: 'error: invalid storage class specifier in function declarator' (interior -> static per latina.h:4065). Ergo examen in capite SOLO (nullo TU includente) aut macra latinae in nominibus parametrorum declarationum non expandit, aut constrictionem classis memoriae in declaratore functionis non iudicat. Regula domus 'macra latinae nomina vetita sunt' (MEMORY) hic ab instrumento non custoditur - solum clang eam cepit. Reproductio: caput cum 'vacuum f (i32 interior);' per scribe/examen. Quaerendum: examen capita per TU syntheticum ('#include X.h') iudicare? lint vocabulorum nomina macrorum latinae ut verba vetita notare?

## Audit (2026-12-15)
verdict: already done
evidence: A tool now guards this:
  silva/instrumenta/principalia/censor.c ('CENSOR LATINAE ... custos
  contra macra latinae in positionibus ligaminis nominum'; Classis A
  covers declarator, member, PARAMETER ...), run on every written
  .c/.h by .claude/hooks/censor-custos.sh (PostToolUse). Not run here,
  so not confirmed that it catches the header-alone case `vacuum f
  (i32 interior);`.
suggest: close after one run of the ticket's reproduction through
  silva/censor.sh
