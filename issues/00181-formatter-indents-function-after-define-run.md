<!-- issue 00181 | source: tabularium 01M2NNE6WS7560N554V7VCBEHY | written 2026-12-15 -->
# Formatter indents a whole function definition as a declaration group when a run of #defines precedes it (column 23)

slug: formatter-indents-function-after-define-run
tabularium id: 01M2NNE6WS7560N554V7VCBEHY
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-09-16   last event: 2026-09-16
tags: formator, silva, crusta, vitium
within: none
blocked by / blocks / follows / relates to: none

## Description
Found during crusta [the shell parser client] P2 (2026-09-16), in
probatio_crusta_lector.c: a block of eighteen lines of the form
'#define INI CRUSTA_MODUS_INITIUM' sat between the last helper function
and 's32 principale (vacuum)' [the main function]. The formator [the C
formatter], run with -scribere [write in place], indented 's32',
'principale (vacuum)', '{' and the ENTIRE body of the function by 23
spaces (the alignment column of a declaration group: the '#define' lines
were treated as declarations, and the definition that followed was
pulled into the group), producing lines over 72 columns which -vitia
[the defect check] then itself reported.

A token-pasting macro '#define G(x) ((s32)CRUSTA_LEX_##x)' was suspected
at first, but was not the cause (the same happens without it).

Workaround: no '#define' between functions (use function wrappers for
mode abbreviations; make the kind an enumeration).

Rules: project-specs/formator-regulae.md.

To reproduce: a C file with a function, then eighteen lines of
'#define X  Y', then a function definition; run
./silva/formator.sh -scribere.

## Notes
(none)

## Original (Latin)
titulus: formator: series #define ante definitionem functionis definitionem totam ut gregem declarationum indentat (columna XXIII)

corpus:
```
Inventum crusta P2 (2026-09-16), probatio_crusta_lector.c: bloccum XVIII linearum '#define INI CRUSTA_MODUS_INITIUM' inter functionem ultimam adiutricem et 's32 principale (vacuum)' positum - formator -scribere 's32', 'principale (vacuum)', '{' et corpus TOTUM functionis XXIII spatiis indentavit (columna alineationis gregis declarationum: '#define' ut declarationes tractata, definitio sequens in gregem tracta), lineas ultra LXXII pariens quas -vitia deinde ipse reprehendit. Et macro token-paste '#define G(x) ((s32)CRUSTA_LEX_##x)' primo suspecta erat - non causa (sine ea idem). Circumventio: nulla '#define' inter functiones (involucra functionum pro abbreviationibus modorum; genus ut enumeratio). Regulae: project-specs/formator-regulae.md. Reproducere: plagula C cum functione, deinde XVIII '#define X  Y', deinde definitio functionis; ./silva/formator.sh -scribere.
```

## Audit (2026-12-15)
verdict: cannot tell
evidence: the formatter was not run (read-only audit). silva/formator.sh
  and project-specs/formator-regulae.md exist; the rules file mentions
  `#define` only at line 374 (multi-line guard-macro bodies), nothing
  about a #define run before a function definition. No commit since
  2026-09-16 found naming this fault. The workaround is in force:
  crusta/probationes/probatio_crusta_lector.c now holds no `#define`
  at all, so the original reproduction no longer exists in the tree.
suggest: keep (reproduce with the recipe in the ticket before closing)
