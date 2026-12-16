<!-- issue 00381 | source: tabularium 01M5AJBJ6XYJKXSJ5TS21QKBT5 | written 2026-12-15 -->
# credo v2: assertions across sections (probatio_polynomium) - flags once checked once after ALL sections are now checked per section: accept it, or a suite fixture with a final assertion?

slug: credo-v2-cross-section-assertions-polynomium
tabularium id: 01M5AJBJ6XYJKXSJ5TS21QKBT5
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, migratio, polynomium, decisio
natura [nature]: consilium (a design decision)
anchored to: probationes/probatio_polynomium.c
within: none
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
Migration A2 (028b32af): probatio_polynomium at HEAD wrote two flags
(canonica_omnia, lectio_integra) in its sections and checked them once
after 'leges (D casus)' [laws (500 cases)], covering sections I-XI
together. v2 sections are independent (state between them is
forbidden, by the check), so now each flag covers only its own
section, and CREDO_VERUM(lectio_integra) in 'leges' always passes. A
reviewer confirmed today that nothing is hidden (all sections have
their flags TRUE). Options: (a) accept it - independent sections by
design; (b) a suite fixture (credo_suitam_currere_cum [run the suite
with]) with state that the sections READ and a final section that
checks the aggregate - but sections do not change suite state, so the
aggregation would need credo itself (e.g. a hook after the sections);
(c) each section carries its own assertion about its own flag
(already nearly so). The same pattern may be hiding in other converted
suites.

## Notes
(none)

## Original (Latin)
titulus: credo v2: assertiones trans sectiones (probatio_polynomium) - vexilla olim post OMNES sectiones semel probata nunc per sectionem: accipitur, an fixura suitae cum assertione finali?

corpus: Migratio A2 (028b32af): probatio_polynomium in HEAD duo vexilla (canonica_omnia, lectio_integra) in sectionibus scripsit et post 'leges (D casus)' semel probavit, sectiones I-XI simul tegens. Sectiones v2 independentes sunt (status inter eas vetitus, examen), ergo nunc quodque vexillum suam solam sectionem tegit, et CREDO_VERUM(lectio_integra) in 'leges' semper transit. Recensor confirmavit hodie nihil occultari (omnes sectiones vexilla VERUM habent). Optiones: (a) accipere - sectiones independentes per consilium; (b) fixura suitae (credo_suitam_currere_cum) cum statu quem sectiones LEGUNT et sectio finalis aggregatum probat - sed sectiones statum suitae non mutant, ergo aggregatio per credo ipsum (e.g. hamus post sectiones) requireretur; (c) quaeque sectio assertionem suam de vexillo suo fert (iam fere sic). Idem exemplar fortasse in aliis suitis conversis latet.

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e. probationes/probatio_polynomium.c still
  asserts the two flags only once, at 4049-4050 (CREDO_VERUM
  lectio_integra / canonica_omnia), inside the 'leges (D casus)'
  section (table entry 4318); option (c), an assertion in each section
  on its own flag, has not been done. No decision in decreta.json
  settles it (searched for polynom and cross-section terms).
suggest: keep (question still waits for Fran)
