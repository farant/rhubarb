<!-- issue 00598 | source: tabularium 01M7BBC6A3A4424S0R3ET782W6 | written 2026-12-15 -->
# mundus: a walking mode in a painted perspective (still graphis background, 3D character over it)

slug: walking-mode-over-painted-background
tabularium id: 01M7BBC6A3A4424S0R3ET782W6
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-13   last event: 2026-11-13
tags: graphis, scaena, mundus
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Fable 5.2

## Description

Fran, 2026-11-13: mundus [the world/game shell] should become
multi-modal ("mini-engines for different kinds of games"; game
content never to be copied). After the scene mode (still pictures
with touchable regions), a second mode: a painted background from
graphis (lib/graphis.c) with a fixed view, a character dithered with
exemplaria walking over it, a walk map and a depth mask (what covers
the character) from the picture's description. To be worked out:
where the walk map comes from ('floor' polygons in the picture?),
the character's scale by depth, transitions between views at the
edge. Nothing designed.

## Notes
(none)

## Original (Latin)
titulus: mundus: modus ambulandi in perspectiva picta (fundus graphidis stans, persona 3D super eum)

corpus:
Franus 2026-11-13: mundus multi-modalis fiat ("mini-engines for different kinds of games"; numquam contentum ludi exscribendum). Post scaenam (picturae stantes cum regionibus tangendis) modus secundus: fundus pictus ex graphide (lib/graphis.c) visu fixo, persona exemplaribus dithered super eum ambulat, tabula gressus et larva profunditatis (quid personam tegit) ex descriptione picturae. Quaerenda: unde tabula gressus venit (polygona 'solum' in pictura?), scala personae per profunditatem, transitus inter prospectus in margine. Nihil designatum.

## Audit (2026-12-15)
verdict: still valid
evidence: the mundus that exists (lib/mundus*.c,
  project-specs/mundus-spec.md) walks a character over a 3D ground
  model seen from above; no lib/mundus*.c file refers to graphis, and
  no painted-background walking mode was found.
suggest: keep
