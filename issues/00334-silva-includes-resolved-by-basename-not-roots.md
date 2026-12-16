<!-- issue 00334 | source: tabularium 01M50MZ7AP5ASP87B5MRKGC4Q5 | written 2026-12-15 -->
# silva tools resolve quoted includes by basename (first found in the walk wins), not by aedilis's include roots; the tree walk is copied in twelve tools

slug: silva-includes-resolved-by-basename-not-roots
tabularium id: 01M50MZ7AP5ASP87B5MRKGC4Q5
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: silva, examen, inclusiones, debitum-instrumenti
within: (none)
blocked by / blocks / follows / relates to:
  - responds to: "examen: resolution of quoted includes not relative
    to the includer - equal basenames are confused across folders"
    (wanted; impletum, fulfilled)

## Description
Found 2026-10-15 (worktree quarta [the fourth], tls-bearssl T1).

The silva tools (examen.c [the checker], silva_iudicium.c, censor,
nexus_percursus/legati, percursus, identitates, quaestio, origo,
emitte, infidelis, census_ambigui, renominare...) each have their own
tree walk (_capita_colligere [collect headers], skipping
build/.git/node_modules) and resolve a quoted include as: relative to
the includer -> exact path -> BASENAME (the first in readdir order
wins, silva_expandere.c:1210). The roots declared to aedilis
(aedilis.stml <inclusa>, bin/aedilis --radices) are NOT used.

Effect: '#include "bearssl.h"' (root vendor -> vendor/bearssl.h, as
clang does) was resolved by examen to vendor/bearssl/inc/bearssl.h
(the subdirectory walked first) - the C89 threshold was bypassed,
giving a false REICE [reject]. Evaded with a name of its own
(vendor/bearssl_amalgama.h); the defect remains for every repeated
basename.

True remedy: ONE shared walk plus an 'aedilis roots' step before the
basename step (as cpp -I does), deterministic. Also
pythonica/silva.py _inclusiones_clang by hand (vendor added via
_radices_aedilis 2026-10-15).

## Notes
(none)

## Original (Latin)
titulus: silva: capita per BASENAME (primus in ambulatione vincit),
non per radices aedilis - ambulatio XII instrumentis copiata

corpus: Inventum 2026-10-15 (quarta, tls-bearssl T1). Instrumenta
silvae (examen.c, silva_iudicium.c, censor, nexus_percursus/legati,
percursus, identitates, quaestio, origo, emitte, infidelis,
census_ambigui, renominare...) quisque suam ambulationem arboris
habent (_capita_colligere, praetermissis build/.git/node_modules) et
inclusionem citatam resolvunt: relativa includenti -> via exacta ->
BASENAME (primus in ordine readdir vincit, silva_expandere.c:1210).
Radices declaratae aedilis (aedilis.stml <inclusa>, bin/aedilis
--radices) NON adhibentur. Effectus: '#include "bearssl.h"' (radix
vendor -> vendor/bearssl.h, ut clang) ab examine ad
vendor/bearssl/inc/bearssl.h resolvebatur (subdirectorium prius
ambulatum) - limen C89 praeteritum, REICE falsum. Elusum titulo
proprio (vendor/bearssl_amalgama.h); vitium manet pro omni basename
iterato. Remedium verum: UNA ambulatio communis + gradus 'radices
aedilis' ante basename (ut cpp -I), deterministica. Etiam
pythonica/silva.py _inclusiones_clang manu (vendor additum per
_radices_aedilis 2026-10-15).

## Audit (2026-12-15)
verdict: partly done
evidence: silva/fontes/silva_expandere.c:1722-1740 (2026-12-09) now
  ranks basename candidates in one place (public "include" header
  over others over "fixa" fixtures), so readdir order no longer
  decides between unequal ranks. But resolution is still relative ->
  exact -> basename (1320-1360); aedilis's roots are not consulted
  there; and 14 tool files still open directories themselves
  (opendir/readdir in censor.c, examen.c, quaestio.c, selecta.c,
  lustrum.c, percursus.c, haruspex.c, infidelis.c, origo.c,
  nexus_percursus.c, emitte.c, renominare.c, identitates.c under
  silva/instrumenta/principalia/, and silva/instrumenta/
  silva_iudicium.c). pythonica/silva.py:123-151 (_radices_aedilis)
  still feeds only the clang include list.
suggest: rewrite - keep the remaining part: one shared walk and an
  "aedilis roots" step before basename.
