# sonoritas worklog

## 2026-11-16 — T5 step 1: the published cases, read before any test

Sources read (nothing saved in the repo): EBU Tech 3341 v4 (Nov 2023)
Table 1 and §2.2-2.3; EBU Tech 3342 (2023) §3.1, Table 1 and its
MATLAB reference; ITU-R BS.1770 Table 1/2 (48 kHz coefficients, same
in -1 and -5, confirmed through two copies).

**Definitions (Tech 3341 §2.2-2.3, BS.1770).** Momentary = sliding
rectangular 0.4 s, not gated. Short-term = sliding rectangular 3 s,
not gated. Integrated: 400 ms blocks, 75% overlap (100 ms step),
absolute gate -70 LUFS, relative gate 10 LU below the
absolute-gated loudness; an incomplete block at the end is
discarded. Loudness = -0.691 + 10 log10(sum G_i z_i), G = 1.0 for L
and R, z_i = mean square of the K-weighted channel.

**K-weighting at 48 kHz (BS.1770 Tables 1-2).**
Stage 1 (shelf): b0 1.53512485958697, b1 -2.69169618940638,
b2 1.19839281085285, a1 -1.69065929318241, a2 0.73248077421585.
Stage 2 (RLB high-pass): b0 1.0, b1 -2.0, b2 1.0,
a1 -1.99004745483398, a2 0.99007225036621.
"Other rates require different coefficients chosen to give the same
frequency response" - the standard gives no formula. Ruling for T5:
derive by bilinear transform from analog parameters (shelf fc
1681.9744509555319 Hz, gain 3.99984385397 dB, Q 0.7071752369554193;
high-pass fc 38.13547087613982 Hz, Q 0.5003270373253953 - the
values the open implementations use), and PIN the derivation by a
test: at 48 kHz the derived coefficients must equal Tables 1-2 to
1e-6. A wrong formula cannot pass that.

**LRA (Tech 3342 §3.1 + MATLAB).** Short-term (3 s, ungated)
loudness sampled at >= 10 Hz; absolute gate -70; relative gate
-20 LU below the power-mean of the absolute-gated values;
LRA = value at the 95th percentile minus the 10th, percentile index
round((n-1)*p/100 + 1) (1-based) of the sorted gated vector.

**Cases used (Tech 3341 Table 1; stereo 1 kHz sine, in phase, per-
channel peak level):**
- #1: -23.0 dBFS, 20 s -> M, S, I = -23.0 +-0.1 LUFS
- #2: -33.0 dBFS, 20 s -> M, S, I = -33.0 +-0.1
- #3: 10 s -36, 60 s -23, 10 s -36 -> I = -23.0 +-0.1
- #4: 10 s -72, 10 s -36, 60 s -23, 10 s -36, 10 s -72 -> I = -23.0
- #5: 20 s -26, 20.1 s -20, 20 s -26 -> I = -23.0 +-0.1
- #9: (1.34 s -20, 1.66 s -30) x5 -> S = -23.0 +-0.1 constant after 3 s
- #12: (0.18 s -20, 0.22 s -30) x25 -> M = -23.0 +-0.1 constant after 1 s
(#6 5.0 channel, #7/#8 authentic programme, #10/#11/#13/#14 segment
files, #15-23 true peak: out of scope - stereo only, no files, no
true peak.)

**Cases used (Tech 3342 Table 1):**
- #1: 20 s -20 then 20 s -30 dBFS -> LRA 10 +-1 LU
- #2: -20 and -15 -> LRA 5 +-1
- #3: -40 and -20 -> LRA 20 +-1
- #4: 5 x 20 s: -50, -35, -20, -35, -50 -> LRA 15 +-1
(#5/#6 authentic programmes: no files.)

Calibration note (3341 §2.9): 1 kHz stereo at -18 dBFS reads -18.0 LUFS.

## 2026-11-16 — T5 implementation

One pass over the samples: K-weighting in double per channel, energy
per sample summed over channels (weights 1.0), collected into 100 ms
sub-blocks (fs/10 samples; an incomplete last sub-block is dropped,
Tech 3341 §2.3). The causal series use a 3 s ring of per-sample
energies with running sums for 0.4 s and 3 s (the 0.4 s slot leaving
is read before the 3 s slot is overwritten - different slots since
0.4 s < 3 s). After the pass, from the sub-blocks: 400 ms blocks
(4 sub-blocks, step 1 = 75% overlap) give momentary max and the
gated integrated value; 3 s windows (30 sub-blocks) give short-term
max and LRA (heapsort, MATLAB percentile index - no libc qsort).

**Coefficients** come from the analog parameters by the bilinear
transform (shelf: fc 1681.974450955533, G 3.999843853973347 dB,
Q 0.7071752369554196, Vb = Vh^0.4996667741545416; high-pass fc
38.13547087602444, Q 0.5003270373238773). `_k_ponderatio_probare`
runs the same signal through the BS.1770 48 kHz TABLE coefficients
(written in the test) and requires agreement within 0.002 LU at 30,
100, 1k, 5k, 15k Hz - passes, so the derivation reproduces the tables.

**Rulings.** Silence / nothing through the gate: LUFS values are
SONORITAS_FUNDUS, but `ambitus` is 0.0 LU (a range of nothing, not a
level). Sounds shorter than 400 ms have no complete block: integrated
and momentary max are FUNDUS (BS.1770 discards incomplete blocks) -
short game sounds get their level from auris rms/peak, not here.
Non-integer fs/10 (11 025 Hz) truncates the 100 ms step.

**Results.** All Tech 3341 cases in scope (#1-#5 integrated, #1/#2
M and S max, #9 S series constant after 3 s, #12 M series constant
after 1 s) and Tech 3342 #1-#4 within tolerance; -23 dBFS sine reads
-23.0 at 44 100, 22 050 and 8 000 Hz. 6 sections, 42 checks, first
run green. Plants red (5/5, restored): relative gate skipped (:127),
48 kHz coefficients at every rate (:348), channel weight 1.41
(:119), LRA 5th percentile (:231), momentary window 300 ms (:119).
