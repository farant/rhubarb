<!-- issue 00600 | source: tabularium 01M7BBCB5Y6WJFQEPRSF1S07FP | written 2026-12-15 -->
# graphis: a "camera" helper - a room in perspective from a few numbers (walls, floor, ceiling, beams)

slug: graphis-room-perspective-camera-helper
tabularium id: 01M7BBCB5Y6WJFQEPRSF1S07FP
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-13   last event: 2026-11-13
tags: graphis, scaena
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Fable 5.2

## Description

graphis-plan T9, follow-on. The casa [cottage] made its room by hand
from polygons (graphis/res/casa_camera.stml): back wall, side walls
running to the vanishing point, floor, ceiling with beams - every
point computed by hand. The next views will repeat the same.
Helper: an element <camera> (or a parametric part) that, from the
edge of the back wall and the vanishing point, lays out the five
surfaces with their colours and patterns, and perhaps turns a 'place
on the floor' (x, depth) into pixels so furniture sits correctly.
Parts have no parameters today (use = source + place only) - this
must be looked into first.

## Notes
(none)

## Original (Latin)
titulus: graphis: adiutor "camera" - cubiculum in perspectiva ex paucis numeris (parietes, solum, tectum, trabes)

corpus:
graphis-plan T9, sequens. Casa cameram suam manu ex polygonis fecit (graphis/res/casa_camera.stml): paries tergi, parietes laterales in punctum fugae, solum, tectum cum trabibus - puncta singula manu computata. Prospectus proximi idem iterabunt. Adiutor: elementum &lt;camera&gt; (aut pars parametrica) quod ex fine parietis tergi et puncto fugae quinque superficies cum coloribus et exemplaribus suis ponit, et fortasse 'locus in solo' (x, profunditas) in pixela vertit ut supellex recte sedeat. Partes hodie parametros non habent (usus fons + locus solum) - hoc primum quaerendum.

## Audit (2026-12-15)
verdict: still valid
evidence: graphis/res/casa_camera.stml still exists; lib/graphis.c
  has no camera element (no "camera" string) and parts are still
  taken through 'usus' (lib/graphis.c:1644); whether usus has gained
  parameters was not checked in depth (no "parametr" in graphis.c).
suggest: keep
