<!-- issue 00166 | source: tabularium 01M1Y9FZCGZSD7EXRTDD6PFW6E | written 2026-12-15 -->
# silva: one SHARED header walker — 12 tools supply headers from '.' in readdir order, first wins (shadowing exposed through fixtures)

slug: shared-header-walker-for-silva-tools
tabularium id: 01M1Y9FZCGZSD7EXRTDD6PFW6E
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-07   last event: 2026-09-07
tags: silva, nexus, capita, fixturae, instrumenta, legati
within: C89 development stack (region)
blocked by / blocks / follows / relates to: (none)

## Description

After 01M1TD1FMFT3 (2026-09-07): the rule of supplying headers by rank
(nexus_ordines_capitis_gradus: include/ 0, a 'fixa' [fixtures] path
component 2, the rest 1, then strcmp) lives only in the nexus walk and
in the delegate's [legatus] preparer.

12 silva tools carry their own copy of the same loop (opendir +
_praetermittendum + silva_contextus_praebere inline, in readdir order —
nondeterministic): examen, renominare, censor, selecta, quaestio,
origo, identitates, emitte, infidelis, percursus, census_ambigui,
silva_iudicium. Today they are immune ONLY because they feed latina
through the LEXICON channel (LATINA_H defined -> the real include is
silent); a twin fixture of ANOTHER house header (chorda.h, piscina.h,
silva_token.h ...) under a path sorted before include/ would bite them
all — renominare and examen (the commit judge) included.

Class 'single cases that should have been a class' (the
amalgamation machinery): one walker in silva/instrumenta (collect,
order by rank, supply) called by the 12. silva is frozen: after the
materia fork, or as a fix if such a fixture appears. Test:
probatio_officina_capita section III (real tree) as the model
assertion.

## Notes

(none)

## Original (Latin)

titulus: silva: ambulator capitum COMMUNIS - XII instrumenta capita ex '.' ordine readdir primus-vincit praebent (expositio umbrationis per fixturas)

corpus: Post 01M1TD1FMFT3 (2026-09-07): lex praebitionis gradu (nexus_ordines_capitis_gradus: include/ 0, membrum 'fixa' 2, cetera 1, deinde strcmp) in percursu nexus et praeparatore legati sola vivit. XII instrumenta silvae copiam propriam eiusdem ansae ferunt (opendir + _praetermittendum + silva_contextus_praebere inline, ordine readdir - nondeterministico): examen, renominare, censor, selecta, quaestio, origo, identitates, emitte, infidelis, percursus, census_ambigui, silva_iudicium. Hodie immunia SOLUM quia latinam per canalem LEXICI alunt (LATINA_H definitum -> inclusio vera tacet); fixtura gemella capitis domus ALTERIUS (chorda.h, piscina.h, silva_token.h ...) sub via ante include/ ordinata ea omnia morderet - renominare et examen (iudex commissionis) inclusa. Classis 'casus singuli qui classis esse debebant' (amalgamatio-machinery): ambulator unus in silva/instrumenta (colligere, ordinare gradu, praebere) a XII vocatus. Silva gelata: post furcam materiae aut ut emendatio si fixtura talis nascitur. Probatio: probatio_officina_capita sectio III (arbor vera) exemplar assertionis.

## Audit (2026-12-15)
verdict: already done (by another route)
evidence: silva/fontes/silva_expandere.c ~1721-1740 (dated 2026-12-09)
  puts the rank rule (include 0, fixa 2, the rest 1) "in UNA sede ubi
  'primus vincit' deciditur, ne quodque instrumentum ordinem praebendi
  ipsum curet" [in the ONE place where 'first wins' is decided, so that
  no tool has to manage the order itself]. It names the bite that came
  true: examen on Windows rejected 45 files that the Mac accepted,
  because of three latina.h in the tree. The 11 tools still each
  enumerate with their own opendir (silva/instrumenta/principalia/*.c),
  but the order no longer decides the winner.
suggest: close
