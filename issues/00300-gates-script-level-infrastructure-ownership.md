<!-- issue 00300 | source: tabularium 01M4RNDENAHCVXQMMCNH7FRSD9 | written 2026-12-15 -->
# Gates: ownership of infrastructure at the SCRIPT level (excubitor through silva/nexus.sh)

slug: gates-script-level-infrastructure-ownership
tabularium id: 01M4RNDENAHCVXQMMCNH7FRSD9
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-12   last event: 2026-10-12
tags: fabrica, portae-declaratae, derivatio
within: (none)
blocked by / blocks / follows / relates to:
- born of (natum-de): question "inventory of gates (covers paths, runs binaries) from the tabularium into the repository - commit policy under version control" (clausum, closed)

## Description
Finding of portae-declaratae [declared gates] T4 (2026-10-12):
instrumento="bin/x" (Fran's decision B) excludes only BINARY
infrastructure. Plumbing at the script level remains: silva/nexus.sh ->
excubitor.sh [sentry] -> fabrica.tsv (the link-index guard) appears in
the touches of many gates (silva-m3, oraculum-silvae, oratio, md, html,
ludus_tessera...) - they are not verdict steps. Candidate form: a script
declares itself as infrastructure (e.g. <porta pervia causa=.../>
[pass-through gate, reason] or script ownership by a gate), and callers
do not inherit its subtree; or use the 'verdict chain' effect
(crusta_effectus_catenae). Measure first: touches coming only from
excubitor/nexus in tools/portae_comparare (deleted in T5 - git show
def78408^:tools/portae_comparare.py).

## Notes
(none)

## Original (Latin)
titulus: portae: possessio infrastructurae in gradu SCRIPTI (excubitor per silva/nexus.sh)

corpus: Inventum portae-declaratae T4 (2026-10-12): instrumentum="bin/x" (decretum B Frani) infrastructuram BINARIAM solum excludit. Plumbing in gradu scripti manet: silva/nexus.sh -> excubitor.sh -> fabrica.tsv (custodia indicis nexus) apparet in tactibus multarum portarum (silva-m3, oraculum-silvae, oratio, md, html, ludus_tessera...) - gradus verdicti non sunt. Forma candidata: scriptum se ipsum ut infrastructuram declarat (e.g. <porta pervia causa=.../> aut possessio scripti per portam), vocantes subarborem eius non hereditant; vel effectus 'catenae verdicti' (crusta_effectus_catenae) adhibere. Mensura ante: tactus soli ex excubitor/nexus in tools/portae_comparare (deletum T5 - git show def78408^:tools/portae_comparare.py).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/portae.c:1049-1063: 'possession' (the owner inherits,
  this gate does not) applies only to a program another gate declares
  as its instrumentum (`_possessor`, line 896); no gate declares a
  script (e.g. silva/nexus.sh or excubitor.sh) as instrumentum, and no
  `pervia` gate form exists. The touches themselves were not measured.
suggest: keep
