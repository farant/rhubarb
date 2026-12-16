<!-- issue 00595 | source: tabularium 01M73GES5JAB80KMCA18HCHKZ4 | written 2026-12-15 -->
# statuae: a part index per pixel - so exemplaria can choose per part and brief changes can be suppressed

slug: statuae-part-index-per-pixel
tabularium id: 01M73GES5JAB80KMCA18HCHKZ4
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-10   last event: 2026-11-10
tags: statuae, exemplaria, dithering
within: -
blocked by / blocks / follows / relates to: - (the body names as
  related "dither per layer" 01M71SSGYBJA6DRZ0MFP7E4FAZ, open, and
  "frame-to-frame reuse" 01M71RPAN0GZXVM9SW8W633HYV, open; no formal
  link)
other fields: signed Fable 5.2

## Description

Fran's idea, 2026-11-10, after the crop and mask work (da095299c,
29031fc51). The renderer knows for each pixel which part (node /
mesh / material) it drew; it could write that as an index picture
beside rgba and tectum [covered]. Exemplaria could then (a) take its
regions from the model's parts instead of re-finding them by image
analysis every frame (thresholds, 300-pixel minimum, budget - the
measured source of popping: a binding budget raised flips between
frames, see lib/statuae_quadrum.worklog.md), (b) decide pattern and
colour pair once per part, (c) stop error diffusion at part
boundaries, (d) orient hatching by the surface. Fran's second idea:
temporal suppression - if a part's choice changes for a moment and
switches back (at least when the COLOURS change; a different pattern
in the same colours might be fine), suppress the change. That needs
memory between frames keyed by part (the dither is stateless today;
the pane would hold it and hand it in). Claude's notes: triangles
are too small a unit, parts (30-90 per model) are right; photos have
no index so the image-analysis path stays; cheap first experiment =
part index out of the renderer + hatching decided per part only,
then watch. Measured context: outline band flips about twice as
often as interior in every version. Related: dither per layer
01M71SSGYBJA6DRZ0MFP7E4FAZ, frame-to-frame reuse
01M71RPAN0GZXVM9SW8W633HYV.

## Notes
(none)

## Original (Latin)
titulus: statuae: index partis per pixelum - exemplaria per partem eligant, mutationes breves supprimantur

corpus:
Fran's idea, 2026-11-10, after the crop and mask work (da095299c, 29031fc51). The renderer knows for each pixel which part (node / mesh / material) it drew; it could write that as an index picture beside rgba and tectum. Exemplaria could then (a) take its regions from the model's parts instead of re-finding them by image analysis every frame (thresholds, 300-pixel minimum, budget - the measured source of popping: a binding budget raised flips between frames, see lib/statuae_quadrum.worklog.md), (b) decide pattern and colour pair once per part, (c) stop error diffusion at part boundaries, (d) orient hatching by the surface. Fran's second idea: temporal suppression - if a part's choice changes for a moment and switches back (at least when the COLOURS change; a different pattern in the same colours might be fine), suppress the change. That needs memory between frames keyed by part (the dither is stateless today; the pane would hold it and hand it in). Claude's notes: triangles are too small a unit, parts (30-90 per model) are right; photos have no index so the image-analysis path stays; cheap first experiment = part index out of the renderer + hatching decided per part only, then watch. Measured context: outline band flips about twice as often as interior in every version. Related: dither per layer 01M71SSGYBJA6DRZ0MFP7E4FAZ, frame-to-frame reuse 01M71RPAN0GZXVM9SW8W633HYV.

## Audit (2026-12-15)
verdict: still valid
evidence: include/statua_pictura.h:54-59 StatuaPictura has rgba and a
  0/1 tectum only - no part index picture; no per-part choice or
  temporal suppression found in lib/statuae_quadrum.c's worklog
  headings or the header.
suggest: keep; consider merging with "statuae: dithering per layer"
  (same per-pixel id plane).
