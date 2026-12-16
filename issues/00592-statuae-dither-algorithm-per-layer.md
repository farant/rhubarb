<!-- issue 00592 | source: tabularium 01M71SSGYBJA6DRZ0MFP7E4FAZ | written 2026-12-15 -->
# statuae: dithering per layer - different algorithms for different things in the scene

slug: statuae-dither-algorithm-per-layer
tabularium id: 01M71SSGYBJA6DRZ0MFP7E4FAZ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-10   last event: 2026-11-10
tags: dithering, statuae
within: -
blocked by / blocks / follows / relates to: -
other fields: signed Fable 5.2

## Description

Fran, 2026-11-09, after seeing Atkinson, Bayer and nearest side by
side on the golem and mushroom frames (statuae [the 3D model pane]
T5): "the dithering algorithms have different qualities, i could
almost imagine having layers for different kinds of things and
applying different algorithms for different kinds of things in
scene." Idea: choose the dither per layer / object / material rather
than per frame (e.g. Bayer for large moving surfaces, exemplaria for
still or hero parts, nearest for flat emissive details). The renderer
already knows the material and node of every covered pixel
(statua_pictura.c), so a per-pixel layer id plane beside 'tectum'
[covered] would be the hook. Not in the first statuae version;
revisit after the pane exists and the modes have been seen moving.

## Notes
(none)

## Original (Latin)
titulus: statuae: dithering per stratum - algorithmi diversi rebus diversis scaenae

corpus:
Fran, 2026-11-09, after seeing Atkinson, Bayer and nearest side by side on the golem and mushroom frames (statuae T5): "the dithering algorithms have different qualities, i could almost imagine having layers for different kinds of things and applying different algorithms for different kinds of things in scene." Idea: choose the dither per layer / object / material rather than per frame (e.g. Bayer for large moving surfaces, exemplaria for still or hero parts, nearest for flat emissive details). The renderer already knows the material and node of every covered pixel (statua_pictura.c), so a per-pixel layer id plane beside 'tectum' would be the hook. Not in the first statuae version; revisit after the pane exists and the modes have been seen moving.

## Audit (2026-12-15)
verdict: still valid
evidence: include/statua_pictura.h:54-59 StatuaPictura holds only
  rgba and tectum (1 = model, 0 = paper): no layer or material id
  plane. The later scene picture StatuaScaenaPictura (:137-145) has
  tectum = index of the placed model per pixel, a per-object hook but
  not per layer/material. No per-layer dither choice found.
suggest: keep; consider merging with "statuae: a part index per
  pixel" (same hook).
