# auris Plan — Fourier, WAV reader, loudness, analysis, report, picture, `auditio -inspicere`

**Ledger:** parcum "auris" filed at T1; one opus per task.

**STATUS: DRAFT 2026-11-16** — awaiting Fran's review.

> **For agentic workers:** REQUIRED SUB-SKILL: Use
> superpowers:executing-plans (inline, per house convention, no
> implementer subagents) to implement this plan task by task, ONE
> TASK PER TURN with Fran's approval. Every task OPENS with a
> measurement that may re-slice it; a re-slice is shown to Fran
> before work continues. Steps use checkbox (`- [ ]`) syntax. Each
> task ends with an "Executed" note.

**Goal:** `auditio <any render> -inspicere [-imago x.png] [-json]
[-conferre B] [-circulus]` prints a report of what a sound is (level,
loudness, envelope, bands, brightness, noisiness, onsets, pitch,
partials, chroma, faults, stereo) and draws it, so Claude can judge
sound without Fran's ear.

**Spec:** `project-specs/auris-spec.md` (D1-D13, §II Fourier, §III WAV
reader, §IV auris, §V tests, §VII-VIII non/anti-goals, AUDIENDA).

**Architecture.** Five libraries, each one job, then a thin shell:
- `fourier` — real FFT plans, windows, short-time cursor over
  interleaved samples. Knows bins and samples, not Hz.
- `sonus_wav` (extended) — `sonus_wav_decodificare` / `_legere`.
- `sonoritas` — ITU-R BS.1770-4 loudness (K-weighting, gating,
  momentary, short-term, integrated, range). Reusable later for
  mixing levels.
- `auris` — `auris_metiri`: one streaming pass → `AurisAnalysis`
  (summary + per-frame `AurisTabula` + log-binned spectrogram +
  waveform columns + fault list).
- `auris_relatio` — text report, JSON, comparison with words.
- `auris_pictura` — the picture as `Mandata` (the vicus drawing list)
  plus a spectrogram `Imago`; `auris_picturam_scribere` rasterises
  through `delineare_mandata` into a PNG. The later vicus pane calls
  `auris_picturam_componere` directly (spec D4).
- `tools/auditio.c` — flags and wiring only.

## Global Constraints

- C89 with latina.h; Latin identifiers, comments, messages;
  latina.h macros and Roman numerals are forbidden identifiers;
  `nomen` is `typedef`.
- `chorda` NOT NUL-terminated; `i32`/`i64` UNSIGNED — "none" is
  `s32` -1 or NIHIL.
- f32 analysis, at the input's own rate; no resampling (D10).
- No outside library, no downloaded test vectors (spec VIII); EBU
  signals synthesised in the tests.
- Clipping = |x| > 1.0 in f32 (1.0 licit), extreme codes in integer
  files; silence = −60 dBFS; same as `auscultatio` (D11, D12).
- Loop seam measured only with `circulus` (D13).
- auris working memory bounded (spec IV.6): no full linear spectrum
  per frame is kept.
- Analysis code never in `tools/auditio.c` (D4).
- Levels printed as finite numbers: digital silence floors at
  −120 dBFS, never `-inf`/`nan` in report or JSON.
- New C files through `./silva/scribe.sh`; aedilis tag in each
  header; `git add -N` new files, then
  `./tools/compile_tests_fontes_generare.sh`.
- Every test section born red by a plant that COMPILES
  (`silva.planta`), recorded in the Executed note and the worklog.
- Commit through `silva.commissio(NUNTIUS, files, opus=ID)`; tree
  frozen while gates run; touched a tool's source → rebuild it
  before commissio.
- **Headers reviewed by Fran before implementation:** T1 and T4 STOP.

## Review Focus

Five conditions the spec implies but does not test; each pinned by a
test in the named task.

1. **Sounds shorter than one FFT frame** — `baculum` and
   `cymbalum_pedis` last 0.033 s (1 584 samples at 48 kHz), shorter
   than a 2 048 frame: full report, spectral values from one
   zero-padded frame, no crash, no NaN. (T6 `_brevis_probare`.)
2. **Silence and empty input** — 0 frames, all zeros, one sample:
   report says so ("silentium"), levels at the −120 floor, no
   division by zero, empty pitch/partials. (T6 `_silentium_probare`.)
3. **Other sample rates** — a 22 050 Hz and an 8 000 Hz WAV: bands
   above Nyquist marked absent (not 0 dB), spectrogram top =
   Nyquist, pitch range capped below Nyquist/4.
   (T6 `_frequentiae_probare`.)
4. **Non-finite samples** — a float WAV holding NaN or ±inf: the
   reader keeps them, auris counts them as a fault ("non finita"),
   treats them as 0 for every measurement, report stays finite.
   (T3 `_non_finita_probare`, T6 `_non_finita_probare`.)
5. **Comparing unlike sounds** — A mono 48 kHz vs B stereo 22 kHz,
   different lengths: comparison names the differences of format
   and still compares the groups; A vs itself gives "nullae
   differentiae" with no words from rounding noise.
   (T8 `_conferre_probare`.)

---

## Task T1: Headers `fourier.h` and the WAV reader (STOP: Fran reviews)

**Files:** Create `include/fourier.h`, `lib/fourier.worklog.md`;
modify `include/sonus_wav.h`, `oratio/glossarium.stml` (entry
`fourier`, classis `ignotum-permissum`, contextus `latinus`, nota
"nomen proprium: J. Fourier" — the only identifier word the lint
refuses, probed 2026-11-16).

**Interfaces:** Produces (T2, T3 implement):
- `nomen structura FourierConsilium FourierConsilium;` (opaque) —
  `FourierConsilium* fourier_consilium_creare(i32 magnitudo,
  Piscina*)`: N a power of two, 2 ≤ N ≤ 65 536, else NIHIL;
  `i32 fourier_magnitudo(constans FourierConsilium*)`.
- `vacuum fourier_directa(constans FourierConsilium*, constans f32*
  x, f32* re, f32* im)` — N real in, N/2+1 bins out, unscaled
  (X[k] = Σ x[n] e^{−2πikn/N}).
- `vacuum fourier_inversa(constans FourierConsilium*, constans f32*
  re, constans f32* im, f32* x)` — scaled 1/N: exact round trip.
- `FourierFenestraGenus`: `FOURIER_FENESTRA_RECTA`,
  `FOURIER_FENESTRA_HANN` (periodic Hann).
  `nomen structura { f32* pondera; i32 magnitudo; f32
  lucrum_coherens; f32 latitudo_strepitus; } FourierFenestra;`
  (coherent gain = mean of weights; noise bandwidth in bins =
  N·Σw²/(Σw)²) — `b32 fourier_fenestram_parare(FourierFenestra*,
  FourierFenestraGenus, i32 magnitudo, Piscina*)`.
- Short-time cursor: `FourierCursus` (public struct, fields
  documented, caller-owned) — `b32 fourier_cursum_parare(
  FourierCursus*, constans f32* exempla, i32 quadra, i32 canales,
  i32 magnitudo, i32 passus, FourierFenestraGenus, Piscina*)`;
  `b32 fourier_cursus_proximus(FourierCursus*, constans f32**
  amplitudines, s32* initium)` — VERUM while frames remain; frame
  t starts at sample t·passus (first frame at 0, last frame the
  first whose start ≥ quadra is not produced; tail zero-padded);
  the frame is the MEAN of the channels, windowed;
  `amplitudines[0..N/2]` scaled so a full-scale sine centred on a
  bin reads 1.0 under any window (×2/(N·cg), DC and Nyquist
  ×1/(N·cg)); `initium` = first sample of the frame. Allocates once
  at `parare`, nothing per frame. `i32 fourier_cursus_numerus(
  constans FourierCursus*)` = frames it will yield (≥ 1 when
  quadra ≥ 1, 0 when quadra = 0).
- In `sonus_wav.h`: `nomen structura { f32* exempla; i32 quadra;
  i32 canales; i32 frequentia; } SonusWav;`
  `b32 sonus_wav_decodificare(chorda octeti, Piscina*, SonusWav*,
  ChordaAedificator* causa)` and `b32 sonus_wav_legere(constans
  character* via, Piscina*, SonusWav*, ChordaAedificator* causa)`
  — accepted/refused formats exactly as spec §III and D11; refusal
  reasons in Latin, each naming what was found (e.g.
  "WAV: bits 8 non sustinentur (XVI, XXIV, fluitans XXXII)").

- [ ] **Step 1: Measure.** File parcum "auris" + opera T1-T11 in the
  ledger. Read `lib/sonus_wav.c` (writer's mapping, header layout)
  and `include/filum.h` read calls (`filum_legere_totum`); confirm
  `ChordaAedificator`'s header name from `include/psalterium.h`.
- [ ] **Step 2: Draft both headers** — head comments: why a real FFT
  (sound is real), the scaling rule above with its reason (0 dBFS
  reads 0 whatever the window), USUS blocks.
- [ ] **Step 3:** `./silva/examen.sh`, `./silva/formator.sh -vitia`,
  `VOCABULA_VIAE_ADDITAE=… ./oratio/vocabula.sh -nova` (0 nova
  after the glossary entry); headers compile alone.
- [ ] **Step 4: STOP — show Fran both headers.** Commit after
  approval.

---

## Task T2: `fourier` implementation

**Files:** Create `lib/fourier.c`, `probationes/probatio_fourier.c`.

**Interfaces:** Consumes T1. Produces nothing new.

- [ ] **Step 1: Measure.** Check whether any house lib already
  computes sin/cos tables or bit reversal (`bin/natura quaere
  sinus`, `./silva/selecta.sh`); reuse if so.
- [ ] **Step 2: Write the failing tests** in `probatio_fourier.c`:
  - `_dft_probare` — for N = 2, 4, …, 4096: random input (`sors`,
    fixed seed), impulse, DC, Nyquist alternation, sine on bin 3 and
    at bin 3.5: every bin within `1e-5·N·max|x|` of a direct O(N²)
    DFT in `duplex` written in the test.
  - `_inversa_probare` — inverse(directa(x)) within 1e-5 of x, all
    sizes; N = 65 536 within 1e-4 (records the f32 error in the
    worklog — spec AUDIENDA).
  - `_parseval_probare` — Σx² = (|X0|² + |X_{N/2}|² + 2Σ|Xk|²)/N
    within 1e-4 relative.
  - `_consilium_probare` — N = 0, 1, 3, 100, 131 072 → NIHIL.
  - `_fenestra_probare` — Hann: cg 0.5, noise bandwidth 1.5 bins;
    rect: 1.0, 1.0; a full-scale sine on bin 10 reads 1.0 ± 0.012
    (±0.1 dB) under both windows through the cursor.
  - `_cursus_probare` — 10 000 stereo frames, N 1024, hop 256:
    numerus = ⌈10000/256⌉ = 40, initium 0, 256, …; L = −R gives an
    all-zero spectrum (mean of channels); `piscina_summa_usus`
    unchanged across `proximus` calls; quadra 0 → numerus 0,
    first `proximus` FALSUM; quadra 1 → numerus 1.
- [ ] **Step 3: Run** `./compile_tests.sh fourier` → FAIL (no
  `lib/fourier.c`).
- [ ] **Step 4: Implement** — iterative radix-2 complex FFT of size
  N/2 over packed even/odd samples plus the real-split post-pass
  (twiddles in `duplex`, stored f32, computed once at
  `consilium_creare`); `<math.h>` as `lib/sonus.c` does.
- [ ] **Step 5: Run** `./compile_tests.sh fourier` → PASS. Plants:
  twiddle sign flipped (→ `_dft_probare` red); inverse unscaled
  (→ `_inversa_probare`); Hann cg left 1.0 (→ `_fenestra_probare`);
  cursor uses L only (→ `_cursus_probare`). Restore; worklog.
  Commit.

---

## Task T3: WAV reader implementation

**Files:** Modify `lib/sonus_wav.c`; create
`probationes/probatio_sonus_wav_lectio.c` (or extend the writer's
suite if one exists — Step 1 decides).

**Interfaces:** Consumes T1. Produces `sonus_wav_decodificare/_legere`
for T10.

- [ ] **Step 1: Measure.** `bin/natura quaere sonus_wav` for the
  writer's tests; hand-built byte builders go in the test file.
- [ ] **Step 2: Write the failing tests:**
  - `_reditus_probare` — writer → decoder, mono and stereo 16-bit:
    every sample equal to `round(x·32767)/32767` exactly; −32768
    reads −32768/32767 (kept, D11); quadra/canales/frequentia
    equal.
  - `_formae_probare` — hand-built: 24-bit PCM (0x7FFFFF →
    8388607/8388607 = 1.0), float32 with 1.5 kept as 1.5,
    `WAVE_FORMAT_EXTENSIBLE` wrapping PCM 16 and float 32, 22 050 Hz
    rate kept, a `LIST` chunk and an odd-length chunk with pad byte
    before `data`.
  - `_recusationes_probare` — 8-bit, 32-bit integer, 3 channels,
    format 0x0055 (MP3), `data` length beyond the file, missing
    `fmt `, not RIFF: each FALSUM with its reason containing the
    found value; nothing written to `SonusWav`.
  - `_non_finita_probare` (Review Focus 4) — float WAV with NaN and
    +inf decodes, values kept.
  - `_legere_probare` — through a file in the credo area: same as
    decodificare; missing path → FALSUM with the path in the reason.
- [ ] **Step 3: Run** → FAIL (undefined `sonus_wav_decodificare`).
- [ ] **Step 4: Implement** — chunk walk with pad, format dispatch;
  the file read through `filum_legere_totum` (examen 96).
- [ ] **Step 5: Run** → PASS. Plants: /32768 instead of /32767
  (→ `_reditus_probare`); pad byte ignored (→ `_formae_probare`);
  float clamped to [−1, 1] (→ `_formae_probare`); data length
  unchecked (→ `_recusationes_probare`). Restore; worklog. Commit.

---

## Task T4: Headers `sonoritas.h`, `auris.h`, `auris_relatio.h`, `auris_pictura.h` (STOP: Fran reviews)

**Files:** Create the four headers, `lib/auris.worklog.md`.

**Interfaces:** Produces (T5-T10 implement):
- **sonoritas**: `nomen structura { f32 integrata; f32 ambitus;
  f32 momentanea_maxima; f32 brevis_maxima; } SonoritasSummarium;`
  (LUFS, LU; −120 floor when nothing passes the gate);
  `b32 sonoritas_metiri(constans f32* exempla, i32 quadra, i32
  canales, i32 frequentia, Piscina*, SonoritasSummarium*,
  f32* momentanea, f32* brevis, i32 passus)` — optional per-frame
  series (NIHIL allowed) sampled every `passus` samples so auris
  can store them in its frames. K-weighting coefficients derived
  for any rate (BS.1770 formulas, not the 48 kHz table only).
- **auris** (constants `AURIS_BANDAE` 7 with edges 20, 60, 250,
  500, 2 000, 4 000, 6 000, 20 000 Hz; `AURIS_CHROMA` 12;
  `AURIS_PARTIALIA_MAXIMA` 16; `AURIS_SILENTIUM_DBFS` −60;
  `AURIS_FUNDUS_DBFS` −120):
  - `AurisTabula` (one frame): `tempus`; `rms_dbfs`, `apex_dbfs`;
    `bandae[7]` dB (`AURIS_ABSENS` = sentinel for bands above
    Nyquist); `centrum`, `declinatio` (85% roll-off), `planities`,
    `fluxus`; `initium` (b32 onset); `altitudo` Hz, `fiducia`
    0..1, `vocalis` b32; `chroma[12]`; `momentanea`, `brevis` LUFS.
  - `AurisVitiumGenus`: `AURIS_VITIUM_TONSURA`, `_CONTINUUM` (DC),
    `_CREPITUS`, `_SILENTIUM_PRAEVIUM`, `_SILENTIUM_CAUDAE`,
    `_SUTURA`, `_NON_FINITA`; `AurisVitium { genus; f32 tempus;
    f32 valor; i32 numerus; }`.
  - `AurisPartiale { f32 frequentia; f32 dbfs; f32 ratio; }`.
  - `AurisAnalysis` (public): source `quadra`, `canales`,
    `frequentia`, `duratio`; level `apex_dbfs`, `tonsa`,
    `rms_dbfs`, `crista_db`; `SonoritasSummarium sonoritas`;
    envelope `impetus`, `tempus_apicis`, `lapsus_viginti`,
    `lapsus_sexaginta`, `longitudo_sonans` (s; −1 when not reached);
    shape `centrum_medium`, `planities_media`, `declinatio_media`,
    `banda_dominans`; pitch `altitudo_media` (median of voiced),
    `fiducia_media`, `vocalium_pars` (fraction voiced); partials
    array + count; `chroma[12]` (sum over frames, max = 1);
    `continuum`; stereo `stereo` b32, `correlatio`, `latitudo`,
    `aequilibrium_db`, `iactura_mono_db`; `vitia` + count;
    `tabulae` + count; spectrogram `f32* spectrogramma` (dB,
    `ordines` log-spaced rows from 20 Hz to min(20 kHz, Nyquist) ×
    `tabularum_numerus`, row-major by frame); waveform `f32*
    unda_minima`, `unda_maxima` per frame; `b32 silentium` (whole
    input below −60 dBFS or empty).
  - `nomen structura { b32 circulus; i32 ordines; } AurisOptiones;`
    (`ordines` 0 = default 256).
  - `AurisAnalysis* auris_metiri(constans f32* exempla, i32 quadra,
    i32 canales, i32 frequentia, constans AurisOptiones*,
    Piscina*)` — NIHIL only on memory failure; never on content.
  - `constans character* auris_vitii_titulus(AurisVitiumGenus)`;
    `chorda auris_nota(f32 frequentia, Piscina*)` ("A4 +3",
    A4 = 440 Hz).
- **auris_relatio**: `vacuum auris_relationem_scribere(constans
  AurisAnalysis*, chorda fons, ChordaAedificator*)`; `b32
  auris_json_scribere(constans AurisAnalysis*, chorda fons,
  ChordaAedificator*, Piscina*)`; `vacuum auris_conferre(constans
  AurisAnalysis* a, chorda fons_a, constans AurisAnalysis* b, chorda
  fons_b, ChordaAedificator*)`.
- **auris_pictura**: `vacuum auris_picturam_componere(constans
  AurisAnalysis*, Fines fines, Mandata*, Piscina*)` — emits a
  `mandata_imago` whose fons is `"auris:spectrogramma"`;
  `constans Imago* auris_imago_fons(chorda provenientia, vacuum*
  ctx)` (an `ImagoFons`; ctx = the analysis) building the
  spectrogram Imago on first call; `b32 auris_picturam_scribere(
  constans AurisAnalysis*, i32 latitudo, i32 altitudo, constans
  character* via, Piscina*)`.

- [ ] **Step 1: Measure.** Read `include/mandatum.h` (Fines, Punctum,
  ColorMandati RGBA), `include/delineare_mandata.h`, `include/json.h`
  writer calls, `include/auscultatio.h`; note frame/hop the builder
  picks (spec IX) — default proposal: analysis frame 2 048, hop 512
  at 48 kHz, scaled to the rate (≈ 42.7 ms / 10.7 ms).
- [ ] **Step 2: Draft the four headers** — auris head comment: the
  measurement table of spec IV.2 with each field's unit, the
  shared definitions with auscultatio (D12), the circulus rule
  (D13), USUS for analysis → report → picture.
- [ ] **Step 3:** examen, formator -vitia, vocabula -nova; headers
  compile alone.
- [ ] **Step 4: STOP — show Fran the four headers.** Commit after
  approval.

---

## Task T5: `sonoritas` implementation

**Files:** Create `lib/sonoritas.c`, `probationes/probatio_sonoritas.c`.

**Interfaces:** Consumes T4. Produces `sonoritas_metiri` for T6.

- [ ] **Step 1: Measure (closes a spec AUDIENDA).** Read EBU Tech
  3341 (v4) and 3342 test-signal tables and BS.1770-4's
  K-weighting definition from the published documents (read only;
  nothing saved in the repo). Write the cases used below, with
  their expected readings and tolerances, into the worklog verbatim
  before any test.
- [ ] **Step 2: Write the failing tests** (`_ebu_3341_probare`,
  `_ebu_3342_probare`, `_frequentiae_probare`, `_silentium_probare`)
  — signals synthesised in the test from the Step 1 tables: at
  minimum the stereo 1 kHz sine at −23 dBFS → −23.0 ± 0.1 LUFS
  integrated, the −33 dBFS case → −33.0, the gating cases, and the
  3342 range cases; the same −23 dBFS sine at 44 100 and 22 050 Hz
  → −23.0 ± 0.1 (coefficients per rate); silence → −120 floor,
  no NaN.
- [ ] **Step 3: Run** `./compile_tests.sh sonoritas` → FAIL.
- [ ] **Step 4: Implement** — two biquads (pre-filter shelf +
  RLB high-pass) per channel from the bilinear-transform formulas,
  400 ms blocks with 75% overlap, absolute −70 LUFS and relative
  −10 LU gates; range per 3342 (3 s windows, −20 LU relative gate,
  10th-95th percentile).
- [ ] **Step 5: Run** → PASS. Plants: relative gate skipped,
  48 kHz coefficients used at every rate, channel weight 1.41 for
  L/R. Restore; worklog. Commit.

---

## Task T6: `auris_metiri` I — level, envelope, bands, shape, onsets, faults, stereo, spectrogram

**Files:** Create `lib/auris.c`, `probationes/probatio_auris.c`.

**Interfaces:** Consumes T2 (`fourier_*`), T5 (`sonoritas_metiri`),
T4 types. Pitch, partials, chroma fields stay zero/empty until T7.

- [ ] **Step 1: Measure.** `auscultatio_metiri` definitions of
  `apex`, `tonsa`, `rms` (lib/auscultatio.c) — auris must agree
  exactly (D12).
- [ ] **Step 2: Write the failing tests** (signals synthesised at
  48 kHz unless named):
  - `_gradus_probare` — sine 1 kHz at −6 dBFS, 1 s: apex −6.02 ±
    0.01, rms −9.03 ± 0.01, crista 3.01 ± 0.02, centrum 1 000 ± 30,
    banda_dominans = mid (index 3), planities < 0.05, declinatio
    within one band of 1 000 Hz, fluxus near 0 after the first
    frame.
  - `_strepitus_probare` — white noise (`sors`, fixed seed):
    planities > 0.5 and sine's < white's; pink noise: band dB
    falling with frequency from low-mid upward.
  - `_involucrum_probare` — 5 ms linear attack, exponential decay
    with −60 dB at 0.5 s: impetus 0.004 ± 0.002 (10→90%),
    lapsus_sexaginta 0.5 ± 0.03.
  - `_initia_probare` — clicks every 0.25 s for 2 s: onsets at
    0, 0.25, …, 1.75 each within 15 ms, no others.
  - `_vitia_probare` — planted: one-sample click in a sine, run of
    10 samples at 1.2, DC 0.05, 0.3 s leading and trailing silence,
    loop with a seam (sine cut mid-cycle) under `circulus` — each
    found once with its time; clean sine → `vitiorum_numerus` 0;
    the seamed loop WITHOUT `circulus` → no seam.
  - `_auscultatio_probare` — on a stereo buffer with a clipped run:
    `apex`, `tonsa`, `rms` equal `auscultatio_metiri`'s (D12).
  - `_stereo_probare` — L = R: correlatio 1, latitudo 0; L = −R:
    −1, iactura_mono_db at the floor; R = L at −6 dB:
    aequilibrium_db +6.0 ± 0.1 (positive = left louder); mono input:
    `stereo` FALSUM.
  - `_sonoritas_probare` — `analysis->sonoritas` equals
    `sonoritas_metiri` on the same buffer.
  - `_spectrogramma_probare` — sine 1 kHz: the brightest row in
    each frame is the row whose band contains 1 kHz.
  - `_brevis_probare` (RF1) — 1 584-sample `baculum` render: one
    frame, all fields finite.
  - `_silentium_probare` (RF2) — 0 frames, 48 000 zeros, 1 sample:
    `silentium` VERUM, levels −120, no NaN anywhere in the struct.
  - `_frequentiae_probare` (RF3) — sine 1 kHz at 22 050 and 8 000 Hz:
    bands above Nyquist `AURIS_ABSENS`; top row frequency =
    Nyquist.
  - `_non_finita_probare` (RF4) — a NaN and an inf planted: fault
    `AURIS_VITIUM_NON_FINITA` numerus 2, all summary fields finite.
  - `_memoria_probare` — 3 min stereo noise: arena use after
    `auris_metiri` ≤ 40 MB beyond the input, and doubling the length
    grows it only by the per-frame arrays (frames × fixed bytes).
- [ ] **Step 3: Run** `./compile_tests.sh auris` → FAIL.
- [ ] **Step 4: Implement** — one cursor pass (T2) for spectral
  values, sample pass for level/faults/stereo/waveform columns,
  `sonoritas_metiri` with `passus` = hop for the frame series;
  envelope from frame RMS; onsets = flux above a running median ×
  factor (builder picks, test pins behaviour).
- [ ] **Step 5: Run** → PASS. Plants (one per section, each
  compiling): rms over L only; attack 0→100%; onset threshold
  fixed instead of adaptive; seam measured without circulus;
  correlation sign dropped; tonsa counting |x| ≥ 1.0; Nyquist
  bands left 0 dB; NaN not zeroed. Restore; worklog. Commit.

---

## Task T7: `auris_metiri` II — pitch, partials, chroma

**Files:** Modify `lib/auris.c`, `probationes/probatio_auris.c`.

**Interfaces:** Consumes T6. Fills the pitch/partials/chroma fields.

- [ ] **Step 1: Measure.** Render `tonus` (440 Hz preset) and
  `radius` (downward sweep from 1 400 Hz) and note durations; they
  are the real-sound checks below.
- [ ] **Step 2: Write the failing tests:**
  - `_altitudo_probare` — sines at 55, 220, 440, 1 000, 1 800 Hz:
    voiced, median within ±5 cents; white noise: vocalium_pars <
    0.1; a sine gliding 880 → 440 Hz over 1 s: track monotonically
    falling within ±20 cents of the true curve after the first
    frame; `tonus` preset reads A4 ± 10 cents.
  - `_partialia_probare` — sawtooth 220 Hz (16 harmonics summed,
    1/n): ratios 1, 2, 3, 4 within ±0.01, levels falling 6 dB per
    doubling ± 1 dB; inharmonic sum at 1, 2.76, 5.40 × 300 Hz:
    those ratios ± 0.01.
  - `_chroma_probare` — C4-E4-G4 triad: chroma C, E, G each > 0.5,
    every other class < 0.2; single A4: A = 1.
  - `auris_nota` — 440 → "A4 +0", 261.63 → "C4 +0", 450 → "A4 +39".
- [ ] **Step 3: Run** → FAIL.
- [ ] **Step 4: Implement** — YIN (difference function, cumulative
  mean normalisation, threshold 0.1-0.15, parabolic interpolation)
  on the mid frame, range 50 Hz-min(2 000, Nyquist/4); partials by
  peak picking with parabolic interpolation on the average
  magnitude spectrum of the steadiest stretch (lowest flux, ≥ 4
  frames) using a longer FFT (8 192 at 48 kHz); chroma by mapping
  bins 50 Hz-5 kHz to pitch classes.
- [ ] **Step 5: Run** → PASS. Plants: YIN without cumulative
  normalisation (octave errors → red); no parabolic interpolation
  (cents → red); chroma off by one class. Restore; worklog. Commit.

---

## Task T8: `auris_relatio` — report, JSON, comparison

**Files:** Create `lib/auris_relatio.c`,
`probationes/probatio_auris_relatio.c`.

**Interfaces:** Consumes T6-T7.

- [ ] **Step 1: Measure.** Read `json.h` writer calls and one
  existing `-json` output in `tools/auditio.c` (recensio) for key
  style.
- [ ] **Step 2: Write the failing tests** (analyses from synthesised
  buffers):
  - `_relatio_probare` — report sections in order: header line
    with fons, duration, rate, channels; summary lines `gradus`,
    `sonoritas`, `involucrum`, `bandae`, `forma`, `altitudo`,
    `stereo` (absent for mono); `vitia` (or "vitia: nulla");
    `partialia` table; time table ≤ 40 rows for a 3-minute input
    and one row per frame for a 0.1 s input; no "nan"/"inf" in any
    report of T6's RF tests.
  - `_json_probare` — round-trips through `json_legere`; keys
    `fons`, `summarium`, `tabulae` (one per frame), `vitia`;
    `tabulae[0].tempus` equals the analysis value.
  - `_conferre_probare` (RF5) — sine 1 kHz vs 2 kHz → "acutior"
    (brighter) and pitch "+1200 cents"; fast vs slow attack →
    "impetus acrior"; A vs A → "nullae differentiae"; mono 48 kHz
    vs stereo 22 050 Hz of different length → format line names
    channels, rate, duration, and the groups still compared.
  - The thresholds sit in one static table in `auris_relatio.c`
    (spec IV.5); a test changes nothing there, it just reads the
    words.
- [ ] **Step 3: Run** → FAIL.
- [ ] **Step 4: Implement.**
- [ ] **Step 5: Run** → PASS. Plants: time table uncapped;
  A vs A prints a word (threshold 0); stereo line shown for mono.
  Restore; worklog. Commit.

---

## Task T9: `auris_pictura` — the picture

**Files:** Create `lib/auris_pictura.c`,
`probationes/probatio_auris_pictura.c`.

**Interfaces:** Consumes T6-T7, `delineare_mandata`,
`tabula_pixelorum_creare_nuda`, `imago_ex_tabula`,
`imago_png_scribere_rgb`, fons 6×8.

- [ ] **Step 1: Measure (closes a spec AUDIENDA).** Rasterise a
  `mandata_textus` with `delineare_mandata` into a nude table to
  confirm text draws without the vicus stack; note the result.
- [ ] **Step 2: Write the failing tests:**
  - `_componere_probare` — for a 1 s 1 kHz sine at 1200 × 600: the
    Mandata hold one `imago` with fons "auris:spectrogramma", axis
    labels "100", "1k", "10k", and a time label "1.0"; every
    primitive inside `fines`.
  - `_pixela_probare` — rasterised: in the spectrogram area, the
    brightest pixel row at mid-time lies within ±3 px of the y for
    1 kHz on the log axis; the waveform strip's middle column is
    non-background; colour scale luminance strictly rising over
    its 16 sample points (reads in grey).
  - `_scribere_probare` — `auris_picturam_scribere` writes a PNG in
    the credo area that `imago_caricare_ex_file` reads back at
    1200 × 600.
- [ ] **Step 3: Run** → FAIL.
- [ ] **Step 4: Implement** — layout: waveform+envelope strip top
  (~20%), spectrogram below, frequency labels left, time axis
  bottom; onset ticks; pitch track overlaid in a contrasting
  colour where voiced.
- [ ] **Step 5: Run** → PASS. Plants: linear frequency axis
  (→ `_pixela_probare`); spectrogram flipped; label outside fines.
  Restore. Look at the PNG for `radius` by eye (Read it); worklog.
  Commit.

---

## Task T10: `auditio -inspicere`

**Files:** Modify `tools/auditio.c`, `tools/auditio.worklog.md`.

**Interfaces:** Consumes T3, T6-T9. Flags: `-inspicere`,
`-imago VIA`, `-json` (existing flag, now also for inspection),
`-conferre B` (B = WAV path or `preset[:semen]`), `-circulus`,
input `-wav VIA`.

- [ ] **Step 1: Measure.** Trace each render mode's buffer (presets
  `_audire` → `sonitus_reddere`; `-cantus` → `_cantum_scribere`;
  `-carmen`/`-gabc`/`-psalmus`/`-musicxml` → `auscultatio_reddere`)
  and plan one helper per mode that yields `(exempla, quadra,
  canales)` without writing a file, used by both `-via` and
  `-inspicere`. If a mode can't yield one buffer cheaply, re-slice
  and tell Fran.
- [ ] **Step 2: Write the failing check** — a shell smoke in the
  auditio gate style (the existing `auditio-fumus` gate,
  `pythonica/silva.py` PORTAE) or its script:
  `auditio radius 7 -inspicere` prints a line starting
  "radius (semen 7)" and "vitia:"; `-imago x.png` writes a PNG;
  `-wav x.wav` on the file `-via` wrote gives the same summary
  lines except where quantisation shows (D11: compare the `gradus`
  and `bandae` lines to 0.1 dB); `-conferre fragor:7` prints the
  comparison; `-circulus crepitus` reports a seam line; a bad WAV
  prints the reader's reason and exits non-zero.
- [ ] **Step 3: Run** → FAIL (unknown flag).
- [ ] **Step 4: Implement** the flags and helpers; usage text
  updated.
- [ ] **Step 5: Run** → PASS. Rebuild auditio
  (`./bin/aedilis tools/auditio.c && bash
  build/aedilis/auditio/struere.sh`); smoke V.4 by eye on a
  `-carmen` piece and a `-psalmus` render (Read both PNGs);
  worklog. Commit.

---

## Task T11: Pinned presets and the blind test

**Files:** Create `probationes/fixa/auris/praeparata.tsv`,
`tools/auris_caecum.sh`; modify `probationes/probatio_auris.c`.

**Interfaces:** Consumes T10.

- [ ] **Step 1: Write the failing pin test** `_praeparata_probare`:
  for each of the 17 presets at semen 1, the line
  `titulus  duratio  apex  centrum  planities  impetus  banda
  altitudo` (4 significant digits) must equal the TSV row;
  `AURIS_SCRIBERE=1` rewrites the TSV (house pattern, like
  `COMPUTUS_SCRIBERE`). Run with an empty TSV → FAIL; write it with
  `AURIS_SCRIBERE=1`, review the 17 rows by reading them, run →
  PASS. Plant: change one `sonitus` preset parameter → red.
  Restore.
- [ ] **Step 2: The harness** `tools/auris_caecum.sh DIR [semen]` —
  renders the 17 presets, shuffles with the seed, writes
  `DIR/A.txt` … `DIR/Q.txt` and `.png` via `-inspicere`, and the
  key to `DIR.clavis` (outside DIR).
- [ ] **Step 3: Run the blind test (spec V.3).** DIR in the session
  scratchpad. Dispatch a fresh agent given ONLY DIR's path and the
  spec's description table (copied into its prompt), told not to
  read the repository; it returns letter → preset with one line
  each. Score against the key.
- [ ] **Step 4: Record** the score, each miss with its reason, and
  the report changes that would separate missed pairs (ledger
  desiderata) in the worklog and the Executed note. A failure does
  not block (spec V.3). Commit.

---

## Final

Whole-branch review by a fresh reviewer (most capable model), fixes
per the executing-plans contract, then merge to main on Fran's word
(ritual: merge main into sexta, `silva.fusio_probare()`, ff).

---

## Executed

- **T1 (184fea2ce, 2026-11-16):** headers as planned except
  `magnitudo` → `longitudo` (sizeof macro) incl. `fourier_longitudo`,
  `FOURIER_LONGITUDO_*`; glossary `fourier` and `hann`. Fran approved.
- **T2:** `lib/fourier.c` (real FFT via M = N/2 complex radix-2 +
  split pass; inverse in the output buffer), `probatio_fourier` 6
  sections / 150 checks, first run green; N = 65 536 round trip
  5.4e-7. Plants 4/4 red (twiddle sign, inverse scale, Hann gain,
  cursor L only). Test locals renamed for the lint (`_dft` →
  `_directa_lenta`, Parseval section `_energia_probare`).
- **T3:** reader in `lib/sonus_wav.c`; tests as 5 new sections in the
  writer's existing suite `probatio_sonus_wav.c` (plan: extend if one
  exists) - 8/8 sections, 63 checks. Plants 4/4 red (/32768, pad byte,
  float clamp, data length). Refusal reasons quote found values in
  Arabic digits.
- **T4 (43ed30f06):** four headers; `brevis` (short macro) → `series_*`
  / `sonoritas_*`; onset times as refined list `initia`;
  `auris_picturam_componere` returns the spectrogram Imago (ctx of
  `auris_imago_fons`); analysis carries frame length, hop, frequency
  range. Glossary banda, partialis, spectrogramma, dbfs. Fran approved.
- **T5:** EBU Tech 3341 v4 / 3342 tables and BS.1770 coefficients read
  first (spec AUDIENDA closed; cases in `lib/sonoritas.worklog.md`).
  `lib/sonoritas.c`, `probatio_sonoritas` 6 sections / 42 checks, first
  run green; derived K-weighting = BS.1770 tables within 0.002 LU.
  Plants 5/5 red. Rulings: silence → ambitus 0 LU; <400 ms → FUNDUS.
- **T6:** `lib/auris.c` (all but pitch/partials/chroma/nota),
  `probatio_auris` 14 sections / 107 checks; plants 9/9 red. Rulings:
  frames centred (click at 0); envelope 1 ms with 10 ms trailing hold;
  band test averaged over frames and per-octave/per-Hz density (plan's
  pink claim wrong); clipping fault adds full-scale plateaus; width =
  side/(mid+side); fields `frequentia_infima/_suprema`. 3 min stereo
  = 21 MB. Glossary nyquist, rms, stereo.
- **T7:** YIN via prefix sums + FFT cross-correlation (direct would be
  ~17 G multiplies for 3 min), chroma from spectral peaks, partials from
  one long FFT at the steadiest stretch (fundamental = lowest within
  30 dB), `auris_nota`. 18 sections / 150 checks; `tonus` reads A4
  +0.6 cents. Plants 3/3 red; side-lobe mask's plant survived (sampled
  Hann side lobes are monotone) → mask removed.
- **T8:** `lib/auris_relatio.c` (report, compact JSON, comparison with
  one threshold table); own short arena for `auris_nota`. 3 sections /
  40 checks; plants 4/4 red. The finite check first matched *infimum*
  and *sonans* - now whole words.
- **T9:** `lib/auris_pictura.c`: one coetus "auris:pictura" (clipped)
  holding sub-groups "auris:unda" and "auris:scala", tagged so tests and
  inspectors find them. The rasteriser draws images 1:1 and never
  stretches them, so the spectrogram Imago is built at the pixel size of
  its area, not one pixel per frame and row. Rows interpolate on the log
  axis; when a column covers several frames it takes their max, so
  transients survive. The dB scale runs from the spectrogram's max
  (floor −60) down 90 dB. Text rasterises through
  `tabula_pixelorum_pingere_chordam_fonte` with no vicus stack: spec
  AUDIENDA III is closed, and `_pixela_probare` checks the label pixels.
  3 sections / 41 checks; plants 3/3 red (linear axis, flipped, label
  outside). Ruling: `auris_picturam_componere` returns `Imago*`, not
  const, because the ImagoFons ctx is `vacuum*` (-Wcast-qual). The
  `radius` picture shows a white 20–40 Hz band: real DC from its 18%
  pulse.
- **T10:** `auditio -inspicere` for every render mode plus `-wav`;
  `-imago`, `-json`, `-conferre B` (WAV or `preset[:seed]`),
  `-circulus` (preset/WAV). Each mode already ends in one f32 buffer,
  so two helpers feed both `-via` and `-inspicere`. Exit 0/1/2 (faults
  are not an error). Ruling: `AurisAnalysis.sutura`/`sutura_limes`
  added and the report prints a `sutura` line whenever the seam was
  measured, because a clean loop otherwise left no trace. auditio_fumus
  IX: 13 checks. Plants: 4/4 red in auditio (one survived first; fixed
  by pinning the 100 ms crossfade cut) and 3/3 in auris. Eye check:
  korobeiniki and Ps 116 PNGs read correctly; korobeiniki has 14
  clicks and DC (filed).
- **T11:** pins: 17 rows at seed 1 (`praeparata.tsv`, `AURIS_SCRIBERE=1`);
  plant (laqueus amplitude +0.01) red. `tools/auris_caecum.sh`
  shuffles, writes A..Q, keeps the key outside DIR, and rewrites the
  name-bearing report line 1. **Blind test 17/17** by a fresh agent with
  only the directory and the description table. Narrow pairs and the
  measurements that would separate them are in desideratum 01M7K9EX32
  (arc step 4). probatio_auris 19 sections / 192 checks.
