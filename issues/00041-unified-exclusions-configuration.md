<!-- issue 00041 | source: tabularium 01KXSAKDR6R56G9T07XQZ2TVEA | written 2026-12-15 -->
# One unified exclusions configuration (paths and files given special treatment)

slug: unified-exclusions-configuration
tabularium id: 01KXSAKDR6R56G9T07XQZ2TVEA
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-18   last event: 2026-10-16
tags: officina, silva, ergonomia, meta, aedilis
within: inventory management for batch processes (a region)
relates to (cognatum, this is side b): "Per-project filter
  configuration" (parked, parcatum / parked)

## Description
Fran's thought, 2026-07-17 (during the frozen-code decision): "if we
pin too many directories / files with special treatment in hard code,
perhaps someday consolidate them into a config file."

A growing inventory of hard-coded seats: the examen [linter] lexicon
exclusions (fixa/examinis/exclusiones.txt — already a file!), the
percursus/census walk skips (build/.git/results/node_modules/vendor in
find and in C), legatus's [the language-server's] _via_omissa
(amalgama/), the frozen VANA family (the neighbouring decision), fixa/
outside the judging jurisdiction (recommendation 69/70), the macro
filter config (legatus request table v0.2).

The CONVERGENCE is already named on the officina's pull board: examen
exclusions + macro filter + aedilis [the build tool] overrides = ONE
overrides philosophy — design the form once, at AEDILIS's on-ramp.
This parked item carries that convergence; the natural pull = the
AEDILIS arc, or when the next hard seat is added.

## Notes
- 2026-10-16: the convergence of this parked item has been LARGELY
  fulfilled by code units U4 (on main 27333111): one policy,
  unitates.stml with <iudex> (lifecycle care, provenance, language
  roles) for ALL directory-exclusion indices (lint, formatter, hooks,
  examen-custos, censor, prose, canon) — 'bin/fabrica quid -iudex T
  VIA' names the reason. REMAINING: per-FILE indices (examen
  exclusiones.txt, the formatter's), posix mode per file
  (lib/vigilia.c, related parked item ...JF3H). Can be closed when
  Fran approves; the rest to a new wanted item.

## Original (Latin)
titulus: Configuratio exclusionum unificata (viae/plagulae tractatu speciali)

corpus: Cogitatio Frani 2026-07-17 (inter decisionem codicis congelati): "si nimis multa directoria/plagulas cum tractatu speciali in codice duro figimus, fortasse aliquando in plagulam configurationis consolidanda." Inventarium sedium durarum crescens: examen lexicon exclusiones (fixa/examinis/exclusiones.txt — iam plagula!), percursus/census ambulationis praetermissa (build/.git/results/node_modules/vendor in find et in C), _via_omissa legati (amalgama/), familia congelata VANA (decretum vicinum), fixa/ extra dominium iudicii (recommendatio 69/70), filter config macronis (tabula postulationum legati v0.2). CONVERGENTIA iam nominata in tabula trahendi officinae: examen exclusiones + macro filter + aedilis overrides = UNA philosophia overrides — formam semel designare, ad on-ramp AEDILIS. Hoc parcum eam convergentiam fert; traho naturalis = arcus AEDILIS aut quando sedes dura proxima additur.

## Audit (2026-12-15)
verdict: partly done
evidence: unitates.stml carries 11 <iudex> entries (the directory
  policy the 2026-10-16 note describes). Per-file lists remain as the
  note says: silva/probationes/fixa/examinis/exclusiones.txt and
  silva/probationes/fixa/formatoris/exclusiones.txt; legatus still has
  its own _via_omissa (officina/instrumenta/legatus.c 773).
suggest: close (as the note proposes, with Fran's approval) and open
  a new wanted item for the per-file exclusion lists
