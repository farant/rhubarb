<!-- issue 00208 | source: tabularium 01M350KRC45E4Z5GCFQR500QA1 | written 2026-12-15 -->
# Tabularium vision: a map of top-level projects in which ideas and tasks are located, so a large project's status is seen across several dimensions, not in one bucket

slug: vision-project-map-status-dimensions
tabularium id: 01M350KRC45E4Z5GCFQR500QA1
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-22
tags: tabularium, gesta, visio, regio-tabularii, consilium, mappa
nature (alia.natura): visio (vision)
within: "Tabularii project management" (a regio [region], no status)
blocked by / blocks / follows / relates to:
  gave birth to (this ticket side b of natum-de): "Tabularium map:
    regions, visions, the activity of ordering (a third layer over the
    dependency graph)" (clausum, closed)

## Description
Fran's vision (his words, 2026-09-22): "it also needs to be a bit of a
mind map where there are very high level projects that i would want to
map out so that ideas and tasks can be located in them and i can kind of
look at the status of one of these larger picture projects across
different dimensions not just have everything be in one bucket... some
kind of 'mapping' layer even if it was something relatively simple like
nested tags feels like it might be important."

Proposed distinction: the GRAPH (links, the life of items, changing
weekly: what can be done now) versus the MAP (regions, where an idea
lives, stable for years). Status across dimensions = a census within the
region (kind x status, blocked, dormant, last touch) + ready items within
the region.

## Notes
(none)

## Original (Latin)
titulus: VISIO tabularii: mappa proiectorum summorum in qua ideae et opera locantur, et status proiecti magni trans dimensiones plures videtur, non in situla una

corpus:
```
Visio Frani (verba eius, 2026-09-22): "it also needs to be a bit of a mind map where there are very high level projects that i would want to map out so that ideas and tasks can be located in them and i can kind of look at the status of one of these larger picture projects across different dimensions not just have everything be in one bucket... some kind of 'mapping' layer even if it was something relatively simple like nested tags feels like it might be important." Distinctio proposita: GRAPHUS (nexus, vita rerum, hebdomadatim mutans: quid nunc agi potest) contra MAPPAM (regiones, ubi idea habitat, per annos stabilis). Status trans dimensiones = census intra regionem (genus x status, impedita, dormientia, tactus ultimus) + parata intra regionem.
```

## Audit (2026-12-15)
verdict: partly done
evidence: the map layer was built after this was written: the kind
  'regio' exists (gesta/fontes/tabularium.c:77 `GENUS_REGIONIS
  "regio"`), and recorded decisions 01M35650Z4ZQMF0VSSJ99G43ZN
  (placement by 'intra', one tree), 01M35656PVFG4AXBPW6TQF1BW6 (a
  region has no status), and 01M35C0556808SZBMX26WRVRVH (six first
  roots, 2026-09-22) settle its shape; the parked item it gave birth
  to is closed. Whether the per-region census across dimensions
  (kind x status, blocked, dormant, last touch) is shown was not
  checked.
suggest: keep as a standing vision (decision 01M37VBJ936H6852WFMTYRBYR4
  treats region visions as continuous, not as tasks)
