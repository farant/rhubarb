<!-- issue 00280 | source: tabularium 01M4CV47S56X977RGE4G7WY79X | written 2026-12-15 -->
# Lint rule: silent cap (append under an 'n < MAX' guard with no message) - especially in knotapel

slug: lint-rule-silent-capacity-cap
tabularium id: 01M4CV47S56X977RGE4G7WY79X
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: knotapel, examen, terminus-tacitus, demo-117
within: examen - lint (area)
blocked by / blocks / follows / relates to:
- answered by (respondet-ad, side b): note "silent cap: more forms than one - review of D117 (072b59dc)" (a note; no status)

## Description
Finding of the D117 audit (tertia c4f779d8, 2026-10-07): in the
knotapel demonstrations the dominant defect is not arithmetic but the
SILENT CAP [terminus tacitus] - the form `if (!found && g_nd < MAX_DIR)
{ g_dir[g_nd++] = ...; }` (and catalogues `catalog_size <
MAX_CATALOG`, MAX_WIN): a full table stops accepting without a word, and
a partial result looks like a complete one. It bites in D29 (catalogue
8192 of 69960; values 100 not 64), D79-D83 (axes 512 vs 1708-2431;
'direction saturation' in D81/D82 = the cap). Tests in every variant
are green (they assert the limits). The house libraries (cyclotomia,
laqueus, polynomium, tabula_nodorum) refuse loudly - the good form:
refuse the whole operation, never a partial result. WANTED: a silva
selector (selecta/quaestiones.stml) that flags the form 'append guarded
by a comparison against a capacity macro with no branch that otherwise
reports'; to be run in knotapel too, which is excluded from pre-commit
(decision ...EDKPM) - so an audit tool or its own gate, not a hook.
Manual tool today: knotapel/demo_117_cyclotomic_audit/audit_dircap.sh
(one form, by sed). Not urgent (Fran 2026-10-08: 'not worried about it
in the short term'). Related: an ignored b32 refusal value (C89 has no
warn_unused_result; the clang attribute as an extension behind a
macro).

## Notes
(none)

## Original (Latin)
titulus: regula lint: terminus tacitus (append sub custodia 'n < MAX' sine nuntio) - in knotapel praesertim

corpus: Inventum auditus D117 (tertia c4f779d8, 2026-10-07): in demonstrationibus knotapel vitium dominans non arithmetica sed TERMINUS TACITUS - forma `if (!found && g_nd < MAX_DIR) { g_dir[g_nd++] = ...; }` (et catalogi `catalog_size < MAX_CATALOG`, MAX_WIN): tabula plena accipere desinit sine verbo, eventus partialis completo similis. Mordet in D29 (catalogus 8192 de 69960; valores 100 non 64), D79-D83 (axes 512 vs 1708-2431; 'saturatio directionum' D81/D82 = terminus). Probationes in omni variante virides (limina asserunt). Bibliothecae domus (cyclotomia, laqueus, polynomium, tabula_nodorum) recusant clamanter - forma bona: recusatio totius operationis, numquam eventus partialis. DESIDERATUM: selector silvae (selecta/quaestiones.stml) qui formam 'append custoditum per comparationem cum macro capacitatis sine ramo alioquin nuntiante' signat; currendus in knotapel quoque, quod a pre-commit exclusum est (decretum ...EDKPM) - ergo instrumentum auditus aut porta propria, non uncus. Instrumentum manuale hodiernum: knotapel/demo_117_cyclotomic_audit/audit_dircap.sh (forma una, per sed). Non urgens (Franus 2026-10-08: 'not worried about it in the short term'). Affinia: valor b32 recusationis neglectus (C89 sine warn_unused_result; clang attributum ut extensio post macrum).

## Audit (2026-12-15)
verdict: still valid
evidence: No silent-cap selector in silva/quaestiones.stml (grep for
  capacity/MAX/tacit finds none);
  knotapel/demo_117_cyclotomic_audit/audit_dircap.sh is still the
  manual tool. Decision 01M429Q581FDNQFDR48T3EDKPM (knotapel excluded
  from the pre-commit hook) still recorded.
suggest: keep
