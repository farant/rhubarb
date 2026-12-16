<!-- issue 00046 | source: tabularium 01KXVHZP9WBK977ZS5670G2GP0 | written 2026-12-15 -->
# Entity projection: links between files go stale after a rename or retag (needs reverse reconciliation)

slug: entity-projection-stale-links-after-rename
tabularium id: 01KXVHZP9WBK977ZS5670G2GP0
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-18   last event: 2026-07-18 (no later event)
tags: gesta, ergonomia

## Description
In the entity projection (entities/), each file's ## Nexus [links]
section holds relative markdown links to the partner's file, the path
being built from the partner's TITLE-slug + FIRST tag
(_entitatem_semita_relativa). When partner B is renamed (gerere
mutatio titulus [a write changing the title]) or retagged (tags[0]
changes), B's file name changes, but the incremental reconciliation
rewrites only B itself — all OTHER entities that link to B keep the
stale path (a broken link) until the next full sweep
(_entitates_reconciliare_omnes at initialize / agere / ramus). The
staleness window = per resident session.

v1 MITIGATION: healed automatically at every resident initialisation
(full sweep). The window is bounded.

FULL SOLUTION (deferred): on every write to entity X, find the
REVERSE partners (those who link to X — table membra: membrum=X
pars=b -> vinculum -> the other membrum pars=a = the linker) and
reconcile them too. Cost: a reverse query + a cascading reconciliation
on every write path; to be weighed against how often linked entities
are renamed. Found in the Group 2 review (2026-07-18). See
project-specs/gesta-entitates-spec.md.

## Notes
(none)

## Original (Latin)
titulus: Proiectio entitatum: nexus-ligamina inter plagulas obsolescunt post renominationem/retag (reconciliatio inversa)

corpus: In proiectione entitatum (entities/), sectio ## Nexus cuiusque plagulae ligamina relativa markdown continet ad plagulam socii, semitam ex TITULO-slug + PRIMO-tag socii aedificatam (_entitatem_semita_relativa). Cum socius B renominatur (gerere mutatio titulus) aut retagatur (tags[0] mutatur), nomen plagulae B mutatur, sed reconciliatio incrementalis solum B ipsum rescribit — omnes ALIAE entitates quae B nectunt retinent semitam obsoletam (ligamen fractum) usque ad proximam scobem plenam (_entitates_reconciliare_omnes ad initialize/agere/ramus). Fenestra obsolescentiae = per sessionem residentis.

MITIGATIO v1: sanatur automatice ad quamque initializationem residentis (scobis plena). Fenestra limitata.

SOLUTIO plena (deferred): in quaque scriptura ad entitatem X, socios INVERSOS reperire (qui X nectunt — mensa membra: membrum=X pars=b -> vinculum -> alter membrum pars=a = nectens) et eos quoque reconciliare. Sumptus: quaestio inversa + reconciliatio in cascata in omni via scripturae; iudicanda contra frequentiam renominationis-entitatis-nexae. Repertum in recensione Group 2 (2026-07-18). Vide project-specs/gesta-entitates-spec.md.

## Audit (2026-12-15)
verdict: still valid
evidence: _entitatem_reconciliare_cum (gesta/fontes/tabularium.c
  ~4990-5020) still rewrites only the entity itself; links are still
  built by _entitatem_semita_relativa (4649, used at 4912); I found no
  reverse-partner reconciliation. Full sweeps
  (_entitates_reconciliare_omnes) still run at several entry points
  (11268, 11323, 11516, 11727, 11780, 14492).
suggest: keep
