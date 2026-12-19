<!-- issue 00538 | source: tabularium 01M5ZVY3C8GNH2HHWR7NDRXXK6 | written 2026-12-15 -->
# Merge budget B1: inventory of libraries by measured time, and bundles for sub-agents to propose performance ideas

slug: merge-budget-b1-library-time-inventory
tabularium id: 01M5ZVY3C8GNH2HHWR7NDRXXK6
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-28
tags: budget-fusionis, perficientia, agentes
actor: fran
within: merge budget: cut merge time on main through many small
  interventions (single thread first) (parcum, parcatum = parked)

## Description
Fran 2026-10-27. (1) The ~12 heaviest suites/gates according to mensor
[the measurement tool] (silva canon_corpus, exemplaria_lint/obsoleta/
inutilia, arbor_plagula; cellae; md_stml; toml_totalitas;
exemplar_applicatio; tls_servus; vicus_saltus; examen-corpus; fabrica
iudex) under 'sample' - self time per function, function -> library
(silva/legati). (2) A table: library, share of measured time, the
suites it slows, earlier performance work (memory silva-performance-rp
etc.). (3) Bundles (silva core; substrate piscina/chorda/xar/
tabula_dispersa; stml/materia; extensio/surdus/quaternio;
flatura/sigillum/git; credo; ...) for agents: a profile excerpt,
sources, a contract (API unchanged, readability, hot path cited,
estimate, test + plant) -> RANKED ideas, not edits. (4) Triage with
Fran, implementation inline one per commit, measured gain.

## Notes
- 2026-10-28: B1 steps 1-2 (2026-10-27). Merge 7dc70441 window: 63
  roots 105.9 min, 2139 leaves 91.1 min. Library exposure via fabrica
  lectiones [recorded reads] was USELESS (18.5/91 min mappable,
  dominated by titles that compile half of lib/) - ranked leaf FAMILIES
  instead (frigida:/porta: prefixes and #sections stripped). Top:
  oratio 10.6 (frigida 8.5 cold), radix 6.5 (frigida cold), pre-commit
  hook 5.7 (23 runs, B5), briar 5.4 (frigida 4.5), pythonica 4.3,
  ludus_tessera 4.2, cellae 3.5, instrumenta 3.3; silva corpus cluster
  ~17 min (exemplaria_lint 3.0, inutilia 2.6, excludenda_silva 2.5,
  canon_corpus 2.4, examen-corpus 2.3, arbor_plagula 1.9, obsoleta 1.4,
  oraculum 1.0). Profiles (sample 1ms, scratchpad b1/): silva corpus
  suites each wait 12-15 s on 'bin/aedilis --corpus lib --partes'
  (silva/probationes/apparatus.c apparatus_clausuras_petere; aedilis
  does a FULL silva parse of every lib file just for includes) = 17-21%
  of lint/canon/arbor_plagula, x7 suites x2 (fusio+frigida); STML
  round-trip dominates the rest: silva_arbor_scribere_parsuram 18-28%,
  stml_legere 8-22%, stml_expandere ~14%; primitives xar_obtinere ~10%
  and tabula_dispersa_invenire ~10% inclusive. probatio_cellae under
  ASan: 57% __asan_memcpy inside algebraicus/magnus arithmetic (Magnus
  is only 24 B - the copies are elsewhere, polynomium?). frigida suites
  are single leaves - cold-compile vs test share unknown.

## Original (Latin)
titulus: budget B1: inventarium bibliothecarum per tempus mensum (sample suitarum gravissimarum) + fasciculi agentibus subsidiariis pro ideis perficientiae

corpus: Franus 2026-10-27. (1) Suitae/portae ~XII gravissimae ex mensore (silva canon_corpus, exemplaria_lint/obsoleta/inutilia, arbor_plagula; cellae; md_stml; toml_totalitas; exemplar_applicatio; tls_servus; vicus_saltus; examen-corpus; fabrica iudex) sub 'sample' - tempus proprium per functionem, functio -> bibliotheca (silva/legati). (2) Tabula: bibliotheca, pars temporis mensi, suitae quas tardat, opera perficientiae priora (memoria silva-performance-rp etc.). (3) Fasciculi (silva nucleus; substratum piscina/chorda/xar/tabula_dispersa; stml/materia; extensio/surdus/quaternio; flatura/sigillum/git; credo; ...) agentibus: excerptum profili, fontes, contractus (API immutatum, legibilitas, via calida citata, aestimatio, probatio + planta) -> ideae ORDINATAE, non editiones. (4) Triage cum Frano, implementatio inline una per commissum, saltus mensus.

## Audit (2026-12-15)
verdict: already done
evidence: the four steps happened: the inventory and profiles (note of
  2026-10-28), the analyst bundles A-E compiled into tiers
  (project-specs/budget-fusionis.md sections II-IV), triage with Fran
  (decision "budget B1 cursus II: decreta Frani 2026-10-30" in
  decreta.json), and implementation with measured gains (section V
  LUCRUM; note "budget B1 cursus II in main (ff 20f603f1)").
suggest: close (status is still apertum)
