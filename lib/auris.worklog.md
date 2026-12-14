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

## 2026-11-16 — T7: pitch, partials, chroma, nota

**YIN** per frame on the mid signal: integration window W = N/2,
lags up to fs/50 (960 at 48 kHz), shortest lag fs/min(2000, fs/8).
d(τ) = e1 + e2(τ) - 2c(τ): e1, e2 from prefix sums of squares (double),
c(τ) by FFT cross-correlation of the first W samples with the segment
(M = next power of two ≥ W + τmax + 1: no circular wrap since j + τ <
M). Direct O(W·τmax) would be ~1 M multiplies per frame, ~17 G for a
3-minute piece. Cumulative-mean normalisation, first dip below 0.12
then down to its local minimum (else the global minimum), parabola on
d'. Voiced = d' < 0.2 and f0 in range; frames below -60 dBFS skipped.
Sines 55..1800 Hz within ±5 cents (all voiced ≥ 0.9); white noise
voiced < 0.1; glide 880→440 tracked within ±20 cents, monotone; the
real `tonus` preset reads 440.16 Hz (+0.6 cents).

**Chroma** from spectral PEAKS only (local maxima 50 Hz-5 kHz, above
-60 dB of the frame's strongest, frequency by parabola in log
amplitude): at 23 Hz per bin a raw-bin chroma smears middle C into
C# and B. Frame chroma max = 1; summary = per-class energy summed over
frames, max = 1.

**Partials**: one long FFT (4 × the frame length, 8192 at 48 kHz),
Hann, centred on the 4 consecutive sounding frames with the least
flux (frame 0 excluded - its flux is the onset); peaks above -60 dB
with parabolic frequency and level; 16 strongest, sorted by
frequency; fundamental = lowest partial within 30 dB of the
strongest (not the YIN pitch - robust for bells and missing
fundamentals). Sawtooth 220 Hz: ratios 1-4 within ±0.01, -6 dB per
doubling within 1 dB; bell 1/2.76/5.40 × 300 Hz exact to ±0.01.

**Side-lobe mask removed.** I first masked peaks within 5 bins of a
peak 20 dB stronger. Its plant (mask off) SURVIVED: sampled at bin
spacing, Hann side lobes decrease monotonically (each bin sits at the
same relative point of successive lobes), so they never form local
maxima - the mask caught nothing. Removed rather than kept untested.

**Nota**: MIDI = 69 + 12 log2(f/440), rounded; cents signed always
("A4 +0", "A4 -40"); sharps; offset +1200 semitones keeps the class
and octave arithmetic on unsigned i32.

Tests: 4 new sections (altitudo, partialia, chroma, nota); suite 18
sections / 150 checks. Plants red 3/3 (YIN without cumulative mean,
YIN without parabola, chroma one class off); the mask plant survived
→ mask removed. Lint: cents → centesimae, tau → mora (mora_minima/
_maxima); glossary correlatio, fundamentalis.

## 2026-11-16 — T8: report, JSON, comparison (lib/auris_relatio.c)

Report sections in fixed order (header, summarium lines per group,
vitia, initia, partialia, tempus). The public functions take no
arena but `auris_nota` needs one, so report and comparison make a
small arena of their own and destroy it at the end (no duplicated
note logic). Bands in the summary = power mean over frames
("absens" when any frame marks the band above Nyquist). Time table:
min(frames, 40) rows, each the power-mean rms, mean centroid and
flatness, dominant band, mean voiced pitch, onset mark of its frames.

Comparison words describe B relative to A; thresholds in ONE static
table `AURIS_LIMITES` (arc step 4 replaces it): 1 dB rms, ×1.1
centroid, 0.1 flatness, ×1.5 and ≥2 ms attack, ×1.1 and ≥10 ms
length, ≥10 cents pitch (both ≥50% voiced), faults new/removed.
A vs A → "nullae differentiae", no "verba:" line.

**Test vocabulary bit the test twice**: the finite-number check found
"inf" in *infimum* (band name) and "nan" in *sonans* and in the test's
own source label "nan". Now whole-word only (no letter either side);
the NaN case is labelled "nonfinitum". Code was right both times.

JSON: compact (17 k frames pretty-printed would be enormous); ABSENS
and NaN → null. Tests: 3 sections, 40 checks; plants 4/4 red (time
table uncapped, rms threshold 0, stereo line for mono, absens as a
number).

## 2026-11-16 - T9: auris_pictura

- **The rasteriser does not scale images.** `imaginem_pingere` in
  `delineare_mandata.c` copies min(image, fines) pixels 1:1. The header
  sketch said "a pixel per frame and per row", which would put a 1 s
  sound in a 94 × 256 corner. The Imago is built at the spectrogram
  area's own size: each column takes the max over its frames, and each
  row interpolates between the two nearest log rows.
- **Text needs no vicus stack.** `MANDATUM_TEXTUS` goes straight to
  `tabula_pixelorum_pingere_chordam_fonte` (fons.h FONS_PARVUS, 6x8),
  so it works into a nude table. `_pixela_probare` finds the "1k"
  label's own colour inside its 6x8 box. Spec AUDIENDA III is closed.
- **Constness.** `ImagoFons` ctx is `vacuum*`, so the header's USUS
  line `(vacuum*)s` on a `constans Imago*` failed -Wcast-qual. The
  function now returns a non-const `Imago*` (the image is the caller's
  anyway).
- **Groups as handles.** `coetus` provenientia "auris:unda" and
  "auris:scala" let the test find the waveform strip and colour bar
  without copying layout constants. The walker adds coetus offsets to
  check that every primitive stays inside the fines. Cases: fines
  translated (50,30), tiny fines (20×10: background only, Imago 0×0,
  no imago primitive), and a 0-sample sound.
- **The colour scale** has six control points with luminance 0, 22,
  53, 108, 184, 252. Luminance is linear in RGB, so linear
  interpolation keeps the whole scale strictly rising. Pitch-track cyan
  has luminance 194, under the top of the scale, so a flipped
  spectrogram still loses the brightest-row test.
- **First real catch: `radius` carries DC.** The picture shows a
  near-white band at 20–40 Hz for the whole sound. The preset is a
  pulse at 18% duty, so its DC is about (2·0.18−1)·A = −0.64·A, which
  leaks through the Hann main lobe into the bottom rows. That is real,
  not a drawing bug. Fixing presets is out of scope; filed in
  tabularium.
- **Plants 3/3 red:** linear frequency axis → brightest row 1 kHz
  check; flipped spectrogram → same; label 40 px left → walker
  `r.intra`.

## 2026-11-16 - T10: the seam gets a reading even when clean

`AurisAnalysis.sutura` (the jump from the last sample to the first,
against slope prediction) and `sutura_limes` (max(10 × mean second
difference, 0.001)) are set whenever `circulus` is on, and are
AURIS_ABSENS otherwise. The report prints
`sutura saltus X · limes Y · sana|VITIUM`; JSON carries both (null
without circulus). Reason: under `auditio -circulus` a clean loop left
no trace, so the check's result was invisible. Observed: crepitus
plain render saltus 0.0005 / limes 0.0049, sine_sutura 0.0000; noise
textures get a high limit (their own sample roughness), so only a jump
well above the noise counts.

## 2026-11-16 - T11: pins and the blind test

- **Pins (spec V.2, D9):** `probationes/fixa/auris/praeparata.tsv`,
  one row per preset at seed 1: duration, peak, centroid, flatness,
  attack, dominant band, median pitch (`%.4g`). `AURIS_SCRIBERE=1`
  rewrites it (read through `lectiones_ambitus`). Plant: laqueus
  amplitude 0.30 → 0.31 (≈0.3 dB) → red. Read through by eye. Notes:
  tympanum_grave peaks at −0.10 dBFS (no headroom). crepitus's "pitch"
  of 72 Hz is YIN on a few noise frames (the report also shows the
  voiced fraction). Flatness is low for band-limited noise (passus
  0.003), because the empty upper bins collapse the geometric mean.
- **Harness `tools/auris_caecum.sh DIR [seed]`:** shuffles with awk
  `srand(seed)`, writes A..Q `.txt` + `.png`, and puts the key in
  `DIR.clavis` outside DIR. Report line 1 names the preset ("auris:
  radius (semen 1)"), so it is rewritten to "auris: X". I checked the
  reports for every preset name: only "passus" appears, as the hop-size
  term in every header, which can't distinguish anything.
- **Blind test (spec V.3): 17/17.** A fresh agent got only the directory
  and the spec's description table (no repo, no key). Its narrowest
  calls: fragor/tympanum_grave (split on length and depth),
  clausum/pedis/quassatio and scopae/quassatio (centroid, attack
  shape), baculum/punctum (pitched blip; decided by elimination),
  crepitus/rivus (onset count 45 vs 1). The measurements that would
  separate them are filed as desideratum 01M7K9EX32: noise share in the
  body, decay constant, grain/micro-onset density, onset noise-to-tone
  ratio, and event rate and regularity. These feed arc step 4.

## 2026-11-17 - Final review fix pass (I1-I7)

A fresh reviewer read the whole branch. It found nothing Critical and
five Important problems, and I raised two of its Minors. Each fix has a
test that failed first (`recensio finalis` sections in probatio_auris
and probatio_auris_relatio).

- **I1, onsets.** A steady tone produced 21 onsets because flux ripple
  (3e-5..2e-4) cleared the absolute floor. An onset frame now also needs:
  (b) new power (summed per-bin power increases) of at least 10% of the
  frame's power; (c) windowed power rising from the previous frame; and
  (d) flux within 60 dB of the sound's maximum flux.
  - Amplitude-domain novelty was tried first and failed: an aliasing
    square wave (cantus) has many tiny wandering bins, and summed linear
    amplitude counted them as new.
  - Without (c), the window crossing the sound's end splatters the
    spectrum and fires an onset (seen at 0.93 s on a 1 s sine).
  - Without (d), once DC is removed (I5), the leftover constant in the
    silence between clicks gets truncated at the end and fires.
  - Results: sine 1, tonus 1, cantus c4 e4 g4 c5 = 4, crepitus 44.
  - Pitfall I hit: `-cantus c4 e4 g4 c5` unquoted renders only "c4".
- **Still open (deferred):** legato onsets are rectified about 60 ms
  early. The refinement looks for the first sample at half the local
  maximum, which only works when the note starts from silence.
- **I2, pitch above range.** YIN now searches from lag 2. If the first
  dip below threshold sits at a lag shorter than `mora_minima`, the frame
  is unvoiced. Before, a 3 kHz tone read as 1500.7 Hz with fiducia 1.00.
- **I3, partials for short sounds.** The window now covers only the part
  of the 8192 span that lies inside the sound, and it is a 4-term
  Blackman-Harris (side lobes −92 dB, below the −60 dB peak floor),
  normalised by the sum of its weights.
  - Before, a 33 ms sound was effectively rectangular-windowed and its
    zero-padded side lobes became 16 "partials".
  - This was the cost of the T7 ruling that removed the side-lobe mask,
    and it landed.
  - baculum now reads 903.7 Hz with harmonics at 2 and 3.
- **I4, flatness.** Flatness is now measured over the occupied band, from
  1% to 99% of cumulative energy, at least an octave and 8 bins wide.
  - Noise textures went from 0.00 to 0.10–0.16, and hi-hats to 0.44–0.55.
  - Tones stay at or below 0.009. White noise reads about 0.56
    (single-frame periodogram, e^−γ); the header comment is fixed.
  - passus against tonus differs by 0.097, just under the 0.1 word
    threshold. The thresholds are arc step 4's to retune.
- **I5, DC.** The mean is subtracted before every spectral pass (frames,
  partials) and in onset rectification. radius's centroid went from 2390
  to 2701 Hz. The 20–40 Hz DC band also disappears from the picture,
  while the `continuum` fault still reports the DC.
- **I6, loudness of short sounds.** A sound under 400 ms now prints
  "nimis brevis" instead of −120 LUFS. Short-term max and range (3 s
  windows) print "absens" on sounds under 3 s. JSON gives null for both.
- **I7, comparison (spec IV.5).**
  - Each group now shows both values and the difference: "a / b (+d)",
    rounded, never "-0".
  - New groups: loudness (integrated and range), the 7 bands with the
    dominant band, pitch difference in cents, and stereo when either
    side is stereo (a mono side prints "mono").
  - A silent side prints "-" for attack and centroid; it printed
    "-1000 ms" and "(-1000) Hz" before.
- The praeparata TSV was rewritten: flatness changed on every preset and
  radius's centroid moved because of DC. No other column changed.

## 2026-11-18 - click detector: edge pairs of summed squares are not clicks

The cantus spikes (nota 01M7N3H17R, `auditio -cantus "c4 e4 g4 c5" -inspicere` ->
"crepitus ... numerus 10") were NOT a render bug. A per-voice trace in mixtura showed two
square voices sounding at once (the c4 release tail ~0.32 under e4 0.35), nearly in
antiphase so they mostly cancel. When their edges land one sample apart, that one sample
is a+b between +-(a-b): 0.6734 raw, 0.476 after the sum gain, against neighbours of
~0.02. Every spike fit spike = a+b, neighbours = +-(a-b). Single notes, "c4 c4" and
"c4 r4" made none; "c4 d4" made a negative one. It is the correct sum of two naive
(non-band-limited) squares.

The detector flagged it because the old rule only compared the jump with the MEAN |d|
in +-256 samples, and flat-topped squares make that mean tiny. New rule: a candidate is
a click only if its smaller jump is > 1.1 x the largest OTHER step within +-1024
samples (`_saltus_vicinus_maximus`; computed only for candidates, which are rare). The
wider window lets a bass square's edge fall inside it (a 65 Hz half-cycle is 7 ms).
Python prototype first: two squares 6 -> 0, bass+tenor 2 -> 0, sine+click 1 -> 1,
square+click 0.8 -> 1 -> 1.

Cost: a click smaller than the waveform's own edges (a small glitch on a sawtooth or
square) is no longer reported; it is masked to the ear as well. korobeiniki's 14
"clicks" were the same thing (7 per channel, jumps ~0.13 against neighbouring edges of
0.20-0.29) and are gone too. All 17 presets report byte-identically old vs new; the
`crepitus` preset (a crackle effect) reported no fault before and after.

Tests: probatio_auris vitia gains two cases: two near-antiphase squares (261.63 Hz 0.32
+ 329.63 Hz 0.35) -> no crepitus (RED before: 1 vitium), and a 0.8 click on a 0.25
square -> one crepitus at 24010/48000 s.

## 2026-12-12 — pin re-fixed after merge into quinta (-ffp-contract=off)

`probationes/fixa/auris/praeparata.tsv` line 5 (`fragor`, mean pitch)
moved 81.98 -> 81.99. Cause: officina M5b II.3 added
`-ffp-contract=off` to the house flags (tools/vexilla.sh), so clang no
longer fuses `a * b + c` into one arm64 instruction; the pin had been
written under the fused instruction. One last-digit change, nothing
else in the file moved. Regenerated with `AURIS_SCRIBERE=1`.
