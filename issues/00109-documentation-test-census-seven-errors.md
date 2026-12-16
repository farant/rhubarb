<!-- issue 00109 | source: tabularium 01KZPSA3G1DG67RNHMZEDZKXFV | written 2026-12-15 -->
# documentatio-probatio.census: 7 pre-existing ERRORS (unresolved citations + a 'causat' attribute outside the canon)

slug: documentation-test-census-seven-errors
tabularium id: 01KZPSA3G1DG67RNHMZEDZKXFV
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-08-10   last event: 2026-08-10
tags: natura, canon, census, citatio, documentatio
within: none
blocked by / blocks / follows / relates to: none
signature: Fable 5

## Description
Found 2026-08-10 in the gates of the Porphyrian-tree arc, and MEASURED
as pre-existing: judged against individua.canon from BEFORE the arc
(b6152c1) it gives the same 7 ERRORS, so it was not broken by this arc.
Six unresolved citations (&canon_individuorum; &natura_corpus;
&glossae_plagula; &canon_examen;: keys missing in scope) + one
attribute 'causat' outside the canon (line 198). The file = the census
that tests the documentation arc in project-specs/; the other censuses
(rhubarb, hortus, the documentation examples) are CLEAN. Suspicion: the
scope of keys changed after the sigil migration, or the keys were never
declared. To be decided: fix it, or mark it as a deliberate red
fixture.

## Notes
(none)

## Original (Latin)
titulus:

    documentatio-probatio.census: VITIA 7 praeexsistentia (citationes insolutae + attributum causat extra canonem)

corpus (exactly as stored):

Inventum 2026-08-10 in portis arboris porphyrianae, MENSURATUM praeexsistens: iudicatum contra individua.canon PRE-ARCUM (b6152c1) eadem VITIA 7 dat - non hoc arcu fractum. Sex citationes insolutae (&canon_individuorum; &natura_corpus; &glossae_plagula; &canon_examen; - claves absentes in scopo) + unum attributum 'causat' extra canonem (linea 198). Plagula = census probans arcus documentationis in project-specs/; ceteri census (rhubarb, hortus, documentatio exempla) MUNDI. Suspicio: scopus clavium mutatus post migrationem signorum aut claves numquam declaratae. Diiudicandum: emendare aut ut fixturam ruborem consultam notare.

## Audit (2026-12-15)
verdict: cannot tell
evidence: project-specs/documentatio-probatio.census still exists (476
  lines) and still holds the same citations (&canon_examen; at 17 and
  63, &canon_individuorum; at 26, 60, 65, &glossae_plagula; at 59 and
  114, &natura_corpus; at 75, 86, 111) and the attribute
  causat="&vitium_silentii;", now at line 199. Some of these keys are
  declared inside the file itself (schema nomen="&canon_individuorum;"
  at 138), and 'causat' now exists in the canon as a relation
  (natura/causa.genera:70, relatio nomen="causat"), though the file
  uses it as an attribute. The census check was not run, so whether
  the seven errors remain is unknown. A copy of the file is a golden
  fixture: probationes/fixa/stml_aurea/fontes/project-specs/
  documentatio-probatio.census.fons.
suggest: keep; rerun the census judge (tools/canon_examen) on the file
  and either fix or mark as a deliberate red fixture, as the ticket asks
