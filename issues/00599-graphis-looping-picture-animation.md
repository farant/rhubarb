<!-- issue 00599 | source: tabularium 01M7BBC8SDNJAFB8W4Y82DHKJS | written 2026-12-15 -->
# graphis: animating a picture (fire, candle, water) - a few frames in a loop

slug: graphis-looping-picture-animation
tabularium id: 01M7BBC8SDNJAFB8W4Y82DHKJS
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-13   last event: 2026-11-13
tags: graphis, scaena
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Fable 5.2

## Description

graphis-plan T9, follow-on. A picture is still today (the SCAENA01
blob: 360 x 240 indices, once). The hearth fire and the candle flame
in the casa [cottage] should be alive. Simplest path: a shape or
group with a frames attribute (2-4 variants), the compiler emits
several frames, the blob adds a small changeable region with its own
frames (not the whole picture again), and the $scene pane asks for
an animation tick only while the view has such a thing. Light that
flickers with the fire (a light whose strength varies by frame)
needs Atkinson over the whole picture per frame - dearer; at first
without flickering light. The blob format would then be SCAENA02.

## Notes
(none)

## Original (Latin)
titulus: graphis: animatio picturae (ignis, candela, aqua) - quadra pauca in orbem

corpus:
graphis-plan T9, sequens. Pictura hodie stans est (massa SCAENA01: indices CCCLX x CCXL semel). Ignis foci et flamma candelae in casa vivere debent. Via simplicissima: forma aut grex cum attributo quadrorum (variantes II-IV), compilator quadra plura reddit, massa regionem parvam mutabilem cum quadris suis addit (non picturam totam iterum), latus $scene pulsum animationis petit solum dum prospectus talem habet. Lux quae cum igne micat (lumen cuius vis per quadra variat) Atkinson totius picturae per quadrum poscit - carius; primo sine luce micante. Forma massae tum SCAENA02.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/scaena.c:22 still writes the "SCAENA01" blob; no frames
  attribute or SCAENA02 found. One detail is out of date: the picture
  is now 480 x 320 (include/graphis.h:4 and :142; 12205ab5b,
  2026-11-14), not 360 x 240.
suggest: rewrite - correct the picture size; otherwise keep.
