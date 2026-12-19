<!-- issue 00591 | source: tabularium 01M71RPAN0GZXVM9SW8W633HYV | written 2026-12-15 -->
# exemplaria in motion: reuse work between frames ('codec' mode)?

slug: pattern-dither-reuse-between-frames
tabularium id: 01M71RPAN0GZXVM9SW8W633HYV
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-10   last event: 2026-11-10
tags: dithering, exemplaria, statuae, celeritas
within: -
blocked by / blocks / follows / relates to: -
other fields: natura = consilium (a design proposal); signed Fable 5.2

## Description

Fran, 2026-11-09, during statuae T4: could exemplaria [the pattern
dither] reuse work from the previous frame for pixels that have not
changed, codec style? Claude's reading: (1) the stateless win comes
first - dither only the model's bounding box plus the blur margin;
the paper is ~70-75 % of a statuae frame and never changes. (2) True
frame-to-frame reuse pays little inside the model: each output pixel
reaches far (gauss radius up to 16 px, hatching field 8 passes of a
13x13 filter), and pictogram / region stages are not local, so a
dirty-tile scheme has few clean tiles while a model walks or turns,
and exactness needs every stage made local. (3) The form of reuse
that may be worth more is stability, not speed: keep the previous
frame's pattern choice for an area unless the new one is clearly
better (hysteresis) - aimed at shimmer (17-22 % of indices change on
a 1 px shift). That makes output depend on history;
dithering_exemplaria_velox_colorum itself stays pure (velox spec
anti-goal: no frame-to-frame reuse) and any stream state would live
in a separate wrapper. (4) Dithering the texture once (patterns stuck
to surfaces) is the limit case of reuse; statuae spec lists it as a
later style. Decide after exemplaria has been seen moving in the
pane (statuae T8/T9): if slow -> (1) and the 2x toggle; if it
shimmers -> (3) or (4).

## Notes
(none)

## Original (Latin)
titulus: exemplaria in motu: opus inter quadra iterum adhibere (modus 'codec')?

corpus:
Fran, 2026-11-09, during statuae T4: could exemplaria reuse work from the previous frame for pixels that have not changed, codec style? Claude's reading: (1) the stateless win comes first - dither only the model's bounding box plus the blur margin; the paper is ~70-75 % of a statuae frame and never changes. (2) True frame-to-frame reuse pays little inside the model: each output pixel reaches far (gauss radius up to 16 px, hatching field 8 passes of a 13x13 filter), and pictogram / region stages are not local, so a dirty-tile scheme has few clean tiles while a model walks or turns, and exactness needs every stage made local. (3) The form of reuse that may be worth more is stability, not speed: keep the previous frame's pattern choice for an area unless the new one is clearly better (hysteresis) - aimed at shimmer (17-22 % of indices change on a 1 px shift). That makes output depend on history; dithering_exemplaria_velox_colorum itself stays pure (velox spec anti-goal: no frame-to-frame reuse) and any stream state would live in a separate wrapper. (4) Dithering the texture once (patterns stuck to surfaces) is the limit case of reuse; statuae spec lists it as a later style. Decide after exemplaria has been seen moving in the pane (statuae T8/T9): if slow -> (1) and the 2x toggle; if it shimmers -> (3) or (4).

## Audit (2026-12-15)
verdict: partly done
evidence: option (1), the stateless win, is built: da095299c
  (2026-11-10, exemplaria only inside the model's box) and 29031fc51
  (mask: pixels the model does not cover are skipped). No hysteresis
  wrapper or texture-stuck dithering found; no recorded decision
  after seeing it move.
suggest: rewrite - record (1) as done; keep the question of (3)
  hysteresis vs (4) texture dithering for Fran.
