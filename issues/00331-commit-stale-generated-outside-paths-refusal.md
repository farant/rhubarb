<!-- issue 00331 | source: tabularium 01M4ZD9TJRZX3NW25QBRGCFQRN | written 2026-12-15 -->
# Commit refuses when committed generated files outside the commit's paths go stale; offer a named regeneration or print the exact command

slug: commit-stale-generated-outside-paths-refusal
tabularium id: 01M4ZD9TJRZX3NW25QBRGCFQRN
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-15   last event: 2026-10-15
tags: commissio, fabrica, amalgama, regeneratio, frictio
within: (none)
blocked by / blocks / follows / relates to:
  - referred to by: "commissio: generated artifacts that ITS OWN
    formatting (FORMATA before judgement) made stale should be
    regenerated and added by it, not refused - only if the chain of
    staleness springs from a file it formatted" (wanted; apertum, open)

## Description
2026-10-15, worktree quinta [the fifth worktree], twice on the same
day: a change to lib/xar.c (7eb56767) and to silva_expandere/commissio
(indices) made silva/amalgama/silva.c, officina/amalgama/officina.c
and silva/instrumenta/principalia/excludenda_generata.h stale, but
these lay OUTSIDE the commit's paths. The result, after 1 to 6
minutes (the judges [checks] having first been brought to pass), was:
'generated artifacts touched are NOT fresh - nothing run'.

Fran's rule 10-14 (a): silently adding files to a commit is forbidden
- and rightly so.

Remedy:
1. The refusal prints an EXACT command ('bin/fabrica sanare A B'
   [fabrica = the build tool; sanare = heal/regenerate] plus 'add A B
   to the paths').
2. An option commissio(..., regenerare_extra=True): COMMITTED
   generated artifacts that are stale outside the paths are
   regenerated and added to the paths, one line per artifact
   ('regenerated and added: X - reason'), never without the option.

Present cost: one attempt wasted for every lib/ change that is
embedded in the amalgamations [single-file concatenated builds].

Anchored to: pythonica/silva.py.

## Notes
(none)

## Original (Latin)
titulus: commissio: artificia generata commissa EXTRA vias stala
(amalgamata) -> recusatio; offerre regenerationem nominatam
(regenerare_extra) aut imperium exactum

corpus: 2026-10-15 quinta, bis eodem die: mutatio lib/xar.c (7eb56767)
et silva_expandere/commissio (indices) -> silva/amalgama/silva.c,
officina/amalgama/officina.c,
silva/instrumenta/principalia/excludenda_generata.h stala sed EXTRA
vias commissionis -> 'artificia generata tacta NON recentia - nihil
cursum' post 1-6 min (iudices prius sanati). Regula Frani 10-14 (a):
additio tacita commissionis vetita - recte. Remedium: (1) recusatio
imperium EXACTUM imprimit ('bin/fabrica sanare A B' + 'adde A B
viis'); (2) optio commissio(..., regenerare_extra=True): artificia
generata COMMISSA stala extra vias regenerantur et viis adduntur,
linea una per artificium ('regeneratum et additum: X - causa'),
numquam sine optione. Sumptus nunc: conatus unus perditus per
mutationem lib/ quae in amalgamatis infixa est.

## Audit (2026-12-15)
verdict: partly done
evidence: pythonica/silva.py:3625-3666 now regenerates committed stale
  artifacts, once, but only when they lie INSIDE the commit's paths;
  the comment at 3640 says those outside the paths are still refused.
  The refusal (3699-3704) now points to the SANATIO orders printed
  by bin/fabrica ('Sana (ordo SANATIO supra)'), and consilium S3d
  (3672) heals stale producers in the tree. Not found: any option
  regenerare_extra (grep), or a printed 'add A B to the paths' line.
suggest: rewrite - narrow it to what remains (the named opt-in for
  stale committed artifacts outside the paths); consider merging with
  "commissio: generated artifacts that its own formatting made stale
  should be regenerated and added..." (open).
