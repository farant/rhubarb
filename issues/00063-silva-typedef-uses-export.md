<!-- issue 00063 | source: tabularium 01KY53MV2FTBJ1MBA78Q5ZX8SG | written 2026-12-15 -->
# Export typedef USES from silva

slug: silva-typedef-uses-export
tabularium id: 01KY53MV2FTBJ1MBA78Q5ZX8SG
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-22   last event: 2026-07-22
tags: silva, saltuarius, quaestio
within: C89 development stack (regio)
blocked by / blocks / follows / relates to:
  - blocks: Saltuarius v0.1 [parked work, parcatum = parked] (01KXJ2TZ5MYXKKSEVZWX4F06DG)

## Description

Export of typedef USES from silva's [silva = the syntax-tree/query layer] tables for saltuarius [the code-navigation tool] to consume (type-jump, v0.1 backlog): "where is type X used" = a cross-file question. The tract was named in the parked ticket for query QB-QD (01KXJ2P8ZA, closed) - the QA-QD ladder did NOT build it; the saltuarius blocker was moved here. Note: the query machine now supports :utitur(x) [:uses(x)] within a single file - a cross-file export needs an index (the nexus.tsv pattern, or a derivation by aedilis [the build tool]).

## Notes

(none)

## Original (Latin)

titulus: Silva typedef-USES exportatio

corpus:

Exportatio USUUM typedef ex tabulis silvae ad consumptionem saltuarii (type-jump, v0.1 arretratum): "quo typus X adhibetur" = quaestio trans plagulas. Tractus nominatus in parco quaestionis QB-QD (01KXJ2P8ZA, clausum) - scala QA-QD eum NON aedificavit; impedimentum saltuarii huc migratum. Nota: machina quaestionis nunc :utitur(x) fert intra plagulam unam - exportatio trans-plagularis indicem postulat (nexus.tsv exemplar aut derivatio aedilis).

## Audit (2026-12-15)

verdict: partly done
evidence: the cross-file index the ticket asks for appears to exist:
  silva/instrumenta/nexus_ordines.h:1-20 emits every declaration site
  and every use site ("sedes"/"usus") from one analysis, consumed by
  nexus_percursus (sweep -> tsv) and legatus; nexus_ordines.c:25 maps
  SYMBOLUM_TYPEDEF to "typedef", so typedef uses are in it (inferred
  by reading; not run). No saltuarius consumer found: grep for
  nexus.tsv / type-jump over saltuarius/ finds only phase-log
  mentions of the old single-letter type-jump.
suggest: rewrite - the export side is nexus.tsv; what remains is
  saltuarius reading it for "where is type X used".
