<!-- issue 00511 | source: tabularium 01M5WZCHFRFY4AWZKV85C174RY | written 2026-12-15 -->
# auditio (and the music tools) should warn when the binary is older than the libraries it links

slug: warn-when-auditio-binary-is-stale
tabularium id: 01M5WZCHFRFY4AWZKV85C174RY
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-26   last event: 2026-10-26
tags: ["sonus" "musica" "instrumenta" "auditio"] (stored as split JSON fragments: `["sonus"`, `"musica"`, `"instrumenta"`, `"auditio"]`)
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
A rough edge in the tools (Fran asked on 2026-10-26). While building
Q7G5 step 3, a bin/auditio [the music listening/analysis tool] that had
been built BEFORE a change to lib/comitatus.c [accompaniment generator]
printed the OLD voicing (D7 as A C D) and nearly misled the judgement
of the new rule. fabrica [the house build system] already knows about
staleness ("inputs changed after installation"). auditio could print
one line on stderr ('auditio: binarium stalum - lib/comitatus.c
recentior; bin/fabrica sanare bin/auditio', i.e. "auditio: binary
stale - lib/comitatus.c is newer; run bin/fabrica sanare bin/auditio")
when its build inputs have changed. Do the same for praeco and vicus
if it is cheap.

## Notes
(none)

## Original (Latin)
titulus: auditio (et instrumenta musicae): monitum si binarium vetustius est quam bibliothecae quas nectit

corpus: Tool rough edge (Fran asked 2026-10-26). While building Q7G5 step 3, bin/auditio built BEFORE a lib/comitatus.c change printed the OLD voicing (D7 as A C D) and nearly misled the judgement of the new rule. fabrica already knows staleness (ingressus mutati post institutionem). auditio could print one stderr line ('auditio: binarium stalum - lib/comitatus.c recentior; bin/fabrica sanare bin/auditio') when its build inputs changed. Same for praeco, vicus if cheap.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/auditio.c (rhubarb dd41b2c2e) has no staleness check
  at start-up: its stderr messages (lines 259-855) are usage and error
  lines only, and nothing compares the binary with lib/comitatus.c or
  other inputs. Staleness logic lives elsewhere (lib/fabrica.c,
  tools/instrumentum_nectere.sh, tools/auditio_fumus.sh), not as a
  runtime warning in auditio. auditio's header (lines 156-157, 163-165)
  now says it is installed as ~/.bin/auditio via 'bin/fabrica sanare
  installata' with a provenance answer, which narrows but does not
  close the case of a hand-built bin/auditio.
suggest: keep
