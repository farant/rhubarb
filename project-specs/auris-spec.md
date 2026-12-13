# auris — letting Claude see a sound: Fourier transform, WAV reader, analysis, `auditio -inspicere`

*2026-11-16. Born in main right after the psalter pane merged
(merge #10, ff 9f3e4266b). Fran asked what to work on next, "more
psalm stuff or more daw/sound effect type stuff, probably with a
focus on helping your authoring workflow first". The gap Claude
named: it authors sound blind. It can write a `sonitus` preset or a
`cantus` jingle and render a WAV, but it cannot perceive the result;
every sound so far has been Fran's ear plus Claude's guess about
what numbers will sound like. Fran: "the more tools you have to be
able to evaluate things autonomously the better probably". Fran
approved the arc and this first spec's scope on 2026-11-16. Each
decision says whose call it was.*

**What it is.** The first spec of an arc (§0, D1) that gives Claude
ears it can read. It builds:

1. a **Fourier transform** library (real FFT, windows, short-time
   transform), the house's first;
2. a **WAV reader** beside the existing writer;
3. **auris**, an analysis library: one pass over a sound gives a
   time series of measurements and a summary, a text report and a
   picture;
4. **`auditio … -inspicere`**: anything auditio can render, it can
   inspect, plus a comparison of two sounds (`-conferre`).

**Why now.** The sound stack is broad (sonus primitives, 17 sfxr
presets, mixtura, cantus jingles, cantuale, carmen with MusicXML and
gabc readers, the psalm fitter), and every next step on it (sound
effects for games and vicus, music, a DAW) is authored by Claude.
Without a way to perceive output, each sound costs Fran a listening
round per adjustment. With it, Claude renders, looks, reads the
numbers, fixes the obvious, and brings Fran something close to the
target. Fran's ear stays the final judge; auris cuts the rounds.

**How Claude reads.** Numbers and tables more reliably than fine
picture detail. A spectrogram gives the gestalt ("burst, falling
whistle, noisy tail"); exact claims ("the second partial is 4 dB
hotter") need a table. So auris gives both: the picture for shape,
the text for verification.

## 0. Decisions

| # | Decision | Whose |
|---|----------|-------|
| D1 | The arc, in order: (1) Fourier + WAV reader, (2) auris core + `-inspicere` + `-conferre`, (3) checking rendered music against its score voice by voice, (4) a vocabulary map from Fran's words ("harsh", "thin") to measurements + a roughness (dissonance) measure, (5) "match this sound": search sfxr parameters toward a reference, (6) a vicus pane. Order adjustable with experience. | proposed by Claude, **Fran approved 2026-11-16** ("a great starting point and we can always adjust") |
| D2 | This spec covers arc steps 1 and 2 together: the FFT alone gives Claude nothing usable. | Claude, **Fran approved** |
| D3 | Command line first, for Claude. A vicus view "at some point" (arc step 6). | **Fran**, 2026-11-16 |
| D4 | The analysis lives in a library; `auditio` is a thin shell over it, so the later vicus pane reuses the same code and draws the same picture. | Claude (stated to Fran) |
| D5 | The Fourier transform is its own library, not part of auris: filters, pitch work, the DAW and the math tier will use it. | Claude (stated to Fran) |
| D6 | `-inspicere` is a modifier on auditio's existing render modes (preset + seed, `-cantus`, `-carmen`, `-gabc`, `-psalmus`, `-musicxml`), analysing the same buffer `-via x.wav` would write; plus a WAV file as an input of its own. | Claude (stated to Fran) |
| D7 | Every measurement is validated against signals with known answers (§V), never against "looks right". | Claude (stated to Fran) |
| D8 | Usefulness is validated by a **blind test**: the 17 presets rendered in shuffled order, Claude names each from auris output alone (§V.3). | proposed by Claude, **Fran approved** with the plan |
| D9 | The 17 presets' auris summaries at a fixed seed are pinned in a test, so a change to `sonitus` that alters how a preset sounds shows up red. This is the "approved sounds get pinned" step of the feedback cycle (§VI); Fran has listened to all presets (sexta S1, 2026-10-20). | Claude |
| D10 | Analysis is f32 like the sound stack, at the input's own sample rate. No resampling. | Claude |
| D11 | `-inspicere` measures the **f32 render** (what vicus plays), not the 16-bit file `-via` writes. Clipping in f32 = samples with \|x\| > 1.0, 1.0 itself licit: the definition `auscultatio` already uses (`tonsa`, `include/auscultatio.h`). The WAV reader keeps float-WAV samples above 1.0 (so clipping stays visible), reads 16-bit as code/32767 (exact round trip with the writer's symmetric mapping; −32768 lands just below −1 and is kept), and for integer files clipping = runs at the extreme codes. Inspecting a render and inspecting its WAV differ only by quantisation; the pins (D9) use the render. | Claude (builder check) |
| D12 | `auscultatio` (carmen render, peak, clipping, RMS per bar, per-part solo levels, silent bars; behind `-auscultare` and the "sonus" part of `-recensio`) **stays**: it is the score-aware layer, and arc step 3 builds on its per-bar and per-part slicing, calling auris per slice. auris uses the same definitions of peak, clipping and silence (−60 dBFS, `AUSCULTATIO_TACITUM`) so there is one rule; no migration and no `-recensio` change in this spec. | Claude (builder check) |
| D13 | The loop-seam check runs **only when asked**: `-circulus` on `-inspicere` renders a preset through `sonitus_reddere_sine_sutura` (what a looping texture plays) and measures the seam; on a WAV input it means "this file is meant to loop". Without it no seam is measured, so one-shot sounds (abrupt start, silent end) never report a false seam. | Claude (builder check) |

## I. What exists (2026-11-16)

- **No FFT, no complex type** anywhere in `include/` or `lib/`
  (`ls include lib | grep -iE 'fft|fourier|spectr|complex'` empty).
- **WAV writing only**: `sonus_wav_codificare` / `sonus_wav_scribere`
  (`include/sonus_wav.h:37,47`) write 16-bit PCM, mono or
  interleaved stereo, 44-byte header. The header says reading is
  "later" (`include/sonus_wav.h:13`). Pattern to follow:
  `codificare` = pure computation into bytes, `scribere` = plus the
  file (through `filum`, examen 96).
- **Sample rate** fixed for house rendering: `SONUS_FREQUENTIA` =
  48 000 (`include/sonus.h:47`). Files read from elsewhere may differ.
- **Filters**: `SonusResonans` is an RBJ biquad (low/high/band-pass,
  `include/sonus.h:200-216`); `SonusColum` a one-pole. The loudness
  K-weighting needs a high-shelf + high-pass biquad pair, with the
  BS.1770 coefficients.
- **Presets**: 17, listed by `auditio` with no arguments (punctum,
  passus, susurrus, fragor, ventus, radius, crepitus, rivus, tonus,
  cymbalum, cymbalum_clausum, cymbalum_pedis, scopae, laqueus,
  quassatio, tympanum_grave, baculum). One 20-parameter sfxr schema
  (`include/sonitus.h`). Same seed + same parameters = identical
  samples. Long textures loop seamlessly via
  `sonitus_reddere_sine_sutura` (`include/sonitus.h:196`).
- **auditio** (`tools/auditio.c`, 2669 lines): render modes and
  flags parsed at :2112-2330; `-via x.wav` writes offline instead of
  playing (presets mono, cantus/carmen stereo through mixtura,
  usage at :11-39). `-json` exists (for `-recensio`).
- **Pictures**: `imago_png_scribere_rgb` (`include/imago_png.h:111`);
  bitmap fonts `fons_6x8.h`, `fons_8x16.h` (`include/fons.h`).
- **JSON**: `include/json.h`.
- **Existing analysis**: `auscultatio` (`include/auscultatio.h`,
  `lib/auscultatio.c`) renders a carmen offline
  (`auscultatio_reddere`) and measures peak, clipped-sample count
  (`tonsa`, \|x\| > 1.0), total RMS, RMS per bar, per-part solo
  levels, and bars that should sound but are silent. Used by
  `auditio -carmen -auscultare` and `lib/recensio_carminis.c`.
  Score-aware, not spectral (D12).
- **Render paths** (checked by the builder review): presets via
  `sonitus_reddere`, `-cantus` via mixtura, `-carmen`/`-gabc`/
  `-psalmus`/`-musicxml` via `auscultatio_reddere`; each yields one
  complete f32 buffer.
- **Prior spec for the sound stack**: `project-specs/sonus-spec.md`.

## II. The Fourier library (arc step 1)

- **Real FFT**, power-of-two sizes from 2 to at least 65 536, f32.
  Forward gives N/2+1 complex bins; inverse round-trips.
  Precomputed plans (twiddles) per size, allocated from a `Piscina`;
  no hidden global state.
- **Windows**: at least Hann (default) and rectangular; a window
  knows its coherent gain and its noise bandwidth, so magnitudes
  can be reported in true dBFS (a full-scale sine reads 0 dBFS
  whatever the window).
- **Short-time transform**: frames of size N with hop H over a
  buffer, yielding one magnitude spectrum per frame, without
  holding all frames at once (§IV.6).
- The library knows nothing about sound; units are bins and
  samples. Conversions to Hz live in auris.

## III. The WAV reader (arc step 1)

Next to the writer in `sonus_wav`, same pattern: a pure decode from
bytes, and a convenience that reads a file (through the house read
channel, `filum`/`lectiones`, examen 96).

- Accepts: PCM 16-bit, PCM 24-bit, IEEE float 32-bit, each also
  inside `WAVE_FORMAT_EXTENSIBLE`; 1 or 2 channels; any sample rate.
- Skips unknown chunks (`LIST`, `fact`, `bext`, …) and honours
  odd-length chunk padding.
- Returns f32 samples in [-1, 1] (interleaved as the writer takes
  them), frame count, channels, rate.
- Refuses everything else (8-bit, 32-bit integer, >2 channels,
  compressed, truncated `data`) with a named reason, never a crash.

## IV. auris (arc step 2)

### IV.1 Input and units

A buffer of f32 frames, mono or stereo, at a given rate. Spectral
measurements run on the mid signal (L+R)/2; stereo measurements on
L and R. All times in seconds, frequencies in Hz, levels in dBFS or
LUFS, pitch as note name + cents (A4 = 440 Hz).

### IV.2 Measurements

Per frame (the time series) and summarised over the whole:

| Group | Measurement | Notes |
|-------|-------------|-------|
| Level | sample peak (dBFS), RMS, crest factor (peak/RMS, dB) | crest = punchy vs squashed |
| Loudness | integrated, momentary (400 ms), short-term (3 s) loudness in LUFS, loudness range | ITU-R BS.1770-4 with gating; EBU R128 terms |
| Envelope | attack (10% → 90% of envelope peak), time of peak, decay to −20 dB and −60 dB below peak, total sounding length | envelope = RMS over ~10 ms |
| Bands | energy per band per frame, dB: sub 20–60, bass 60–250, low-mid 250–500, mid 500–2k, upper-mid 2k–4k, presence 4k–6k, brilliance 6k–20k | the usual seven engineering bands |
| Spectral shape | centroid (brightness), roll-off (85%), flatness (noise vs tone), flux | |
| Onsets | times where something new starts, from spectral flux with an adaptive threshold | |
| Pitch | f0 track with confidence (YIN, de Cheveigné & Kawahara 2002), range ~50–2000 Hz, as Hz and note + cents; unvoiced frames marked | monophonic lines: jingles, chant |
| Partials | for the steadiest stretch: the strongest spectral peaks (parabolic interpolation), as Hz, dB, and ratio to f0 | 1, 2.00, 3.01 = string/voice; 1, 2.76, 5.40 = bell |
| Chroma | energy per pitch class (C … B) per frame | which notes sound, from the audio |
| Faults | clipping (runs at full scale), DC offset, clicks (sample-step outliers against the local signal), leading/trailing silence (below −60 dBFS), loop seam (jump in value and slope from last sample to first) | a fault list is empty when clean |
| Stereo | L/R correlation, width (side/mid energy), balance (L−R, dB), loss when summed to mono | absent for mono input |

### IV.3 Text report

Plain text, fixed section order, readable at a glance: a header
(source, duration, rate, channels), a summary block (one line per
group above), the faults list, the partials table, and a **coarse
time table**: the time series aggregated to at most ~40 rows, one
column per key measurement (level, centroid, flatness, dominant
band, pitch, onset mark). `-json` gives everything at full frame
resolution through `json.h`, for scripts and later tools.

### IV.4 Picture

One PNG (path given by the caller; in auditio `-imago via.png`, the
house flag for screenshots):

- top strip: waveform (min/max per column) with the RMS envelope
  drawn over it; onsets as ticks;
- main area: spectrogram, **log frequency** 20 Hz–20 kHz (or
  Nyquist), dB mapped through a colour scale whose luminance rises
  monotonically (so it also reads in grey), gridlines and labels at
  100 Hz, 1 kHz, 10 kHz; pitch track overlaid where voiced;
- a time axis in seconds along the bottom, labels in the house
  bitmap font.

### IV.5 Comparison (`-conferre`)

Analyse A and B, then report per group: both values, the
difference, and **plain words** from fixed thresholds
(brighter/darker, sharper/softer attack, longer/shorter,
louder/quieter, noisier/purer, higher/lower by N cents, new or
gone faults). The words are the seed of arc step 4's vocabulary;
thresholds live in one table so step 4 can replace them.
A is anything auditio renders; B is a WAV path or a preset name
with optional seed (e.g. `fragor:7`).

### IV.6 Memory

The input buffer is the caller's: renders and the WAV reader hand
over whole buffers (a three-minute stereo piece is ~69 MB of f32,
accepted). The limit is on auris's **own working memory** on top of
that: analysis streams over the buffer, keeping per-frame
measurements and a log-binned spectrogram (a few hundred frequency
rows), never the full linear spectrum of every frame. For that
three-minute piece (8.6 M frames at 48 kHz) the working memory stays
under tens of MB. The memory test measures auris's arena only.
Streaming decode and block-by-block rendering are not in scope.
Any corpus-wide run goes under `tools/custos.sh`.

## V. Tests

### V.1 Correctness (credo; each test watched failing first)

- **FFT**: against a direct O(N²) DFT written in the test, all
  sizes 2–4096, random and structured input (impulse, DC, Nyquist,
  sine on and between bins), tolerance stated per size; inverse
  round-trip; Parseval (energy equal in both domains).
- **Windows**: a full-scale sine reads 0 dBFS ± 0.1 under each
  window.
- **WAV reader**: round-trip with the writer (16-bit); hand-built
  headers for 24-bit, float, extensible, odd chunk padding, unknown
  chunks; each refusal case returns its reason.
- **auris**, one known signal per measurement:
  - sine at known frequency/level: peak, RMS, crest 3.01 dB, pitch
    within ±5 cents, centroid at the frequency, one partial;
  - sawtooth: partials at integer ratios with 1/n levels;
  - white noise: flatness near 1; pink noise: band slope;
  - impulse train: onsets at the known times;
  - an attack-decay tone with known times: attack, decay −20/−60 dB;
  - planted faults: a single-sample click, clipped run (f32 > 1.0
    and integer extreme codes), DC offset, silence padding, a loop
    with a seam under `-circulus` — each found; the clean versions
    report none; a one-shot sound without `-circulus` reports no
    seam;
  - peak, clipping and silence agree with `auscultatio_metiri` on
    the same buffer (D12);
  - EBU Tech 3341 / 3342 test signals (built in the test, not
    downloaded): their published loudness and range readings;
  - chroma: a C major triad shows C, E, G;
  - stereo: identical channels = correlation 1, width 0;
    inverted = correlation −1.
- **Memory**: analysing a long buffer keeps the arena flat per
  frame (the psalterium `_memoria_probare` pattern).

### V.2 Pinned presets (D9)

Each of the 17 presets at a fixed seed: its auris summary
(duration, peak, centroid, flatness, attack, dominant band, pitch
if voiced) pinned. Exact match is expected (deterministic
rendering); a deliberate preset change re-pins with a reason in
the commit.

### V.3 Blind test (D8)

Not a credo test but an acceptance exercise, recorded in the
phase log / worklog with its result. The builder has read the
preset table and written the pins, so it cannot be blind: the test
is done by a **fresh agent with no access to the repo or the pins**.

- A small harness renders the 17 presets at one seed, shuffles
  them, names them `A`–`Q`, and writes each one's `-inspicere`
  report and picture to a directory; the key (letter → preset)
  goes elsewhere.
- The fresh agent gets only that directory and the descriptions
  below, and assigns a preset to each letter with one line of
  reasoning each.
- The descriptions are fixed **here, before auris exists**, from
  the gloss in `lib/sonitus.c:50-60`, so they cannot lean toward
  the measurements:

  | preset | description |
  |--------|-------------|
  | punctum | blip: a short bright beep |
  | passus | footstep: a short noisy tap |
  | susurrus | whoosh: soft noise swelling and fading |
  | fragor | thump: a low, heavy impact |
  | ventus | wind: long low noise, slowly breathing |
  | radius | laser: a bright tone sweeping down |
  | crepitus | crackle: long stream of tiny pops |
  | rivus | water: long trickling, bubbling texture |
  | tonus | plain tone: a steady pitched note for melodies |
  | cymbalum | ride cymbal: bright metallic wash, long ring |
  | cymbalum_clausum | closed hi-hat: very short bright tick |
  | cymbalum_pedis | pedal hi-hat: a short dull "chick" |
  | scopae | brushes: soft swish on a snare |
  | laqueus | snare drum: sharp crack with rattle |
  | quassatio | shaker: short high grainy shake |
  | tympanum_grave | kick drum: deep short boom |
  | baculum | cross-stick: dry woody click |

Success: all 17, or every miss explained by two presets that
genuinely share a profile, with the report changes that would
separate them filed in the ledger. A failure does not block the
merge (Claude's call): it is the measure of how useful the report
is, and its misses become the next work.

### V.4 Smoke

`auditio radius 7 -inspicere -imago x.png` and the same on a
`-carmen` piece and a `-psalmus` render, pictures looked at by eye.

## VI. The feedback cycle this enables (context, not built here)

Claude authors against a target (a description, a reference WAV, or
the previous version plus Fran's note); renders, inspects, compares
with the target, adjusts until its checks pass; hands Fran a short
listening list, each item with one line on what it aimed for and
what the numbers say. Fran's verdict feeds the vocabulary map (arc
step 4). Approved sounds get their summaries pinned (D9's pattern).

## VII. Non-goals

- The vicus pane (arc step 6).
- Real-time analysis while sound plays; microphone input.
- Checking music against its score, vocabulary, roughness, sound
  matching (arc steps 3–5).
- MP3, FLAC, AIFF or any format but WAV; resampling.
- True-peak (oversampled) measurement; sample peak only for now.
- Polyphonic pitch transcription (chroma covers "which notes").
- Playing a WAV file through auditio (only inspecting it).

## VIII. Anti-goals

- Any outside library or downloaded test vectors (EBU signals are
  synthesised in the test from their published definitions).
- Measurements validated by eye instead of known-answer signals.
- A report so long or so fine-grained Claude can't take it in at a
  glance; detail belongs in `-json`.
- Analysis code living in `tools/auditio.c` (D4).
- Unbounded memory on long input.

## IX. Left to the builder

Library and function names (Latin; Fran reviews headers), the FFT
algorithm (split-radix, radix-2 with a real-input pack, …), frame
and hop sizes per measurement, the exact click and onset detectors,
partial-picking thresholds, the colour scale, report column widths,
the `-json` layout, comparison thresholds, and flag spellings beyond
those named here.

## AUDIENDA (not verified when written)

- The EBU Tech 3341/3342 test-signal definitions and expected
  readings were cited from memory, not re-read. Confirm them from
  the published documents before writing those tests (reading the
  PDFs is fine; nothing is downloaded into the repo).
- That f32 is precise enough for a 65 536-point FFT within useful
  tolerance; the DFT comparison will measure it.
- That the house bitmap fonts can be drawn into an RGB buffer for
  PNG without the vicus drawing stack; `gabc_pictura` /
  `delineare_mandata` were not traced.
  **Closed T9:** they can. `MANDATUM_TEXTUS` rasterises through
  `tabula_pixelorum_pingere_chordam_fonte` into a nude table, and
  `probatio_auris_pictura` checks the label pixels.
- Whether 17 presets are distinguishable at all by these
  measurements (that is what V.3 finds out).
