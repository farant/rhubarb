<!-- issue 00611 | source: tabularium 01M7K5QB5VQKVN3WM42QTCM209 | written 2026-12-15 -->
# sonitus: a pulse wave whose duty is not one half carries DC - the 'radius' preset sits at about -0.64 A

slug: sonitus-pulse-dc-offset
tabularium id: 01M7K5QB5VQKVN3WM42QTCM209
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-16   last event: 2026-11-16
tags: auris, sonitus, continuum, praeparata
anchored to: lib/sonitus.c, build/auris_pictura_radius.png
within: none
blocked by / blocks / follows / relates to: none

## Description
Found by auris T9 on the first picture: the `radius` preset (forma
pulsus [pulse waveform], officium [duty] 0.18, officium_clivus [duty
slope] 0.3) shows a near-white 20-40 Hz band for its whole length.
That is real DC. A pulse at duty d has mean (2d-1)·A, so about
-0.64·A here, and it leaks through the Hann main lobe into the lowest
spectrogram rows. A DC offset wastes headroom, causes a thump at
start and stop, and makes the auris 'continuum' [DC] fault fire.

Possible fix: in sonitus, subtract the pulse's mean (2d-1) per
sample, or apply a DC-blocking high-pass (~5-10 Hz) after the
oscillator. Check the other pulse presets too, and re-pin auris TSV
values (T11) if the presets change. Not in the auris scope; filed for
later.

Signature: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: sonitus: pulsus officii non dimidii continuum (DC) fert - 'radius' ~ -0.64 A

corpus: Found by auris T9 on the first picture: the `radius` preset (forma pulsus, officium 0.18, officium_clivus 0.3) shows a near-white 20-40 Hz band for its whole length. That is real DC. A pulse at duty d has mean (2d-1)·A, so about -0.64·A here, and it leaks through the Hann main lobe into the lowest spectrogram rows. A DC offset wastes headroom, causes a thump at start and stop, and makes the auris 'continuum' fault fire. Possible fix: in sonitus, subtract the pulse's mean (2d-1) per sample, or apply a DC-blocking high-pass (~5-10 Hz) after the oscillator. Check the other pulse presets too, and re-pin auris TSV values (T11) if the presets change. Not in the auris scope; filed for later.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/sonus.c:104-106 still makes the pulse as
  `x = ante < u->officium ? 1.0f : -1.0f;` with no mean subtracted;
  lib/sonitus.c has no DC-blocking filter (grep for continu / DC /
  high-pass finds none). The `radius` preset is unchanged at
  lib/sonitus.c:83 (duty 0.18 still visible in the row). Not run.
suggest: keep
