<!-- issue 00293 | source: tabularium 01M4HTQC94KEZ65WS9HAX6AT0C | written 2026-12-15 -->
# Cold tree WITHOUT bootstrap: generators run house tools without declaring them (glossae_pagina -> bin/natura_glossae, lectores_cocti -> bin/canon_coquere) - fabrica cannot heal itself from nothing

slug: generators-run-undeclared-house-tools
tabularium id: 01M4HTQC94KEZ65WS9HAX6AT0C
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-10   last event: 2026-10-17
tags: fabrica, arbor-frigida, bootstrap, fabrica-7
within: (none)
other fields: natura = consilium (plan); anchored to aedificatio.stml, tools/natura_struere.sh

## Description
Finding of fabrica-7 T8 (2026-10-09, cold tree, frigida_probare
-servare [cold test, keep]). The root gate through a composite in a
fresh tree: lectores_cocti [baked readers] broken ('bin/canon_coquere
abest' [is missing] - the action runs the tool but does not declare
it); a canon precondition was added (ordering; instrumentum_domus [house
tool] deliberately has no locations so that no bootstrap cycle forms).
Adding a natura precondition to probationes_radicis pulled the whole
graph above natura: glossae_pagina [glossary page] broke the same way
('bin/natura_glossae abest'), and the serial healing after the break
skipped everything (aedilis included). The natura precondition was
removed: the norm now = a fresh tree AFTER bootstrap (memory
worktree-quinta: natura_struere, canon_struere ...) - then the root
gate, cold, is HEALTHY 256/256 (6 min 44 s). For fabrica to heal a tree
from nothing: every generator that runs a house tool should declare it
as a precondition (ordering) + instrumentum_domus (key); a fabrica
census could find such cases (a command script that calls bin/X with
no declaration). Also: serial healing's 'after a break no new ones are
started' skips independent siblings.

## Notes
- 2026-10-17: 2026-10-16 (quinta, plan S3d): canones_cocti ->
  bin/natura_canones and glossae_pagina -> bin/natura_glossae are now
  DECLARED (natura precondition + instrumentum_domus input, on the
  lectores_cocti pattern); sanare -siccum [heal, dry run] orders wave 1
  natura, wave 2 canones_cocti. silva.commissio heals stale producers
  (outputs not committed, in the tree) through the plan before refusing.
  Other generators that run undeclared house tools remain - their census
  is not yet done (look for an action's 'mandatum' [command] that runs
  bin/X with no instrumentum_domus input).

## Original (Latin)
titulus: arbor frigida SINE bootstrap: generatores instrumenta domus currunt non declarata (glossae_pagina -> bin/natura_glossae, lectores_cocti -> bin/canon_coquere) - fabrica se ipsam ab nihilo sanare nequit

corpus: Inventum fabrica-7 T8 (2026-10-09, arbor frigida frigida_probare -servare). Porta radix per compositum in arbore recenti: lectores_cocti fractum ('bin/canon_coquere abest' - instrumentum currit, non declarat); praecondicio canon addita (ordo; instrumentum_domus loci nullos consulto habet ne cyclus bootstrap fiat). Praecondicio natura in probationes_radicis addita totum graphum supra natura traxit: glossae_pagina eodem modo fractum ('bin/natura_glossae abest'), sanatio seriata post fracturam omnia omisit (aedilis inclusa). Praecondicio natura sublata: norma nunc = arbor recens POST bootstrap (memoria worktree-quinta: natura_struere, canon_struere ...) - tum porta radix frigida SANA 256/256 (6 min 44 s). Ut fabrica arborem ab nihilo sanet: omnis generator qui instrumentum domus currit id ut praecondicionem (ordo) + instrumentum_domus (clavis) declaret; census fabricae talia invenire posset (mandatum scriptum vocans bin/X sine declaratione). Etiam: sanatio seriata 'post fracturam nova non incipiuntur' fratres independentes omittit.

## Audit (2026-12-15)
verdict: still valid
evidence: The 2026-10-17 note says two generators were fixed and the
  census is not done; I found no census. A rough scan I made (scripts
  named in each action's mandatum, grep for bin/X, compared with via=
  in the action) lists many actions whose scripts mention bin/aedilis,
  bin/fabrica or bin/compilator with no declaration in the action
  (e.g. pecunia_monetae, fragmentum_gesta_fori, fiducia_diffisa). Some
  may be bootstrap tools handled another way; not checked by running.
suggest: keep
