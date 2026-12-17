<!-- issue 00269 | source: tabularium 01M49GYEY595YAGGQR63WS3C2X | written 2026-12-15 -->
# effectus: 'recursion' accumulations (X="$X y" in a loop) through a fixed point over sets (A5, slice 3)

slug: effectus-loop-accumulation-fixed-point
tabularium id: 01M49GYEY595YAGGQR63WS3C2X
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-06   last event: 2026-10-06
tags: (none)
within: flow analysis (region)
blocked by / blocks / follows / relates to: (none)

## Description
130 sites after slice 3 (the same before): a definition that reaches
itself through a back arc (obj_files="$obj_files $obj"). The final
value = an ordered union of elements; it needs a fixed point over sets
(and a limit of 16 members). A5 (a) decided: leave it named, its own
slice. Corners not modelled in the same place: X=v f (prefix assignment
into a function), trap 'code' (not eval), shift (the argument stays).

## Notes
(none)

## Original (Latin)
titulus: effectus: accumulationes 'recursio' (X="$X y" in ansa) per punctum fixum super copias (A5 slice 3)

corpus: CXXX situs post slice 3 (idem ante): definitio quae se ipsam per arcum retro attingit (obj_files="$obj_files $obj"). Valor finitus = unio ordinata elementorum; poscit punctum fixum super copias (et terminum XVI membrorum). A5 (a) decisum: nominatum relinquere, slice proprium. Anguli non modellati eodem loco: X=v f (assignatio praefixa in functionem), trap 'codex' (non eval), shift (argumentum manet).

## Audit (2026-12-15)
verdict: cannot tell
evidence: crusta/fontes/crusta_effectus.c:213-224 and 1947 speak of recursion and a least fixed point; not read closely enough to say whether loop accumulations are now modelled.
suggest: keep
