# auris worklog

## 2026-11-16 — T4 headers, T6 analysis part 1

Header (T4, 43ed30f06). T6 implements everything except pitch,
partials, chroma and `auris_nota` (T7).

**Frames are centred, not left-aligned.** A click at sample 0 lies at
the left edge of a left-aligned Hann frame, where the weight is 0 -
invisible. auris therefore frames itself (it does not use
`fourier_cursus`): frame t covers [t·hop - N/2, t·hop + N/2), zeros
outside, centre = t·hop, so `tempus` = t·hop/fs exactly and frames
= ceil(quadra/hop). Plant "non centratae" turns `_initia_probare` red
(7 onsets, the one at 0 lost).

**Envelope.** Max |x| per 1 ms block, then a 10 ms TRAILING hold
(causal: a rising edge is not shifted, so attack 10→90% is exact to
1 ms; a falling edge is delayed by the hold, so decay times subtract
it). A centred hold shifts both attack crossings to block 0 and gives
attack 0 - tried in head, rejected. Header comment updated (it said
"rms per frame": too coarse at 10.7 ms for any attack).

**Band levels** = Σ a_k² / (2·NBW) over the band's bins (a = cursor
amplitude, NBW = Hann noise bandwidth 1.5): unbiased for a sine (Hann
main lobe holds NBW·A²) and for noise. One frame's 250-500 Hz band
has 11 bins and swings ±1.5 dB; averaged over frames every band of
white noise reads -54.4..-54.9 dB/Hz (theory -54.6 for ±0.5
uniform). The first test used ONE frame and failed on band 2 -
the code was right, the test was wrong; now averaged. (The plan's
"pink falls with frequency" was also wrong: the seven bands span
unequal octaves; the test checks dB per octave for pink, per Hz for
white.)

**Onsets.** Positive spectral flux; onset at a local max (±2 frames)
above 1.5 × the median of ±8 frames and above 1e-4. Time refined in
the samples: first |mid| ≥ half the max in [centre - N/2 - 4 hop,
centre + N/2); duplicates within 30 ms dropped. Steady white noise
gives ≤ 1 onset (flux is a sum over ~1000 bins, so it concentrates;
a fixed threshold instead gives dozens - plant red).

**Faults.** Clipping = |x| > 1.0 (auscultatio's `tonsa`, exact match
tested against `auscultatio_metiri`) PLUS plateaus of ≥3 samples at
full scale (0.99997..1.0) - the integer-file case where the extreme
code reads exactly 1.0. Click = single-sample spike: |d[n]| > 8 × the
mean |d| of a centred 512-sample window, > 0.01, and the next step
reverses (> 4 × mean): abrupt attacks have no reverse step, so they
are not clicks. Seam (circulus only) = |x0 - (2x[n-1] - x[n-2])| >
10 × mean |second difference| and > 1e-3. Silence padding ≥ 50 ms
below -60 dBFS. DC > 0.01. Non-finite samples counted, a cleaned copy
analysed (only when there are any).

**Stereo width** = side/(mid+side): 0 mono, 1 out of phase (the
header's side/mid divides by zero for L = -R).

**Memory.** 3 min stereo: 21 MB working memory (limit 40); 1.5 min:
11 MB - grows with frames only (AurisTabula + 256 spectrogram rows).

**Tests.** probatio_auris 14 sections, 107 checks. Plants 9/9 red
(rms L only, attack 0%, fixed onset threshold, seam without
circulus, correlation sign, tonsa >= 1.0, Nyquist bands 0 dB, NaN not
cleaned, frames not centred). The attack plant first SURVIVED (ramp
from sample 0 made 0% and 10% both block 0); the test now has 50 ms
of silence before a 20 ms ramp. Renames for the lint came after the
plants (ima/summa → infima/suprema - `imus` never enters the
glossary; locals) - mechanical, suite green after.
