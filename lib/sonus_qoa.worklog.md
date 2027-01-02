# sonus_qoa worklog

## 2027-01-01 - first version

Written from the published specification, version 1.1 (2026-09-27), not
from the reference C code. The golden vector in the tests was computed
by a separate decoder written from the same document in Perl, so the
encoder and the decoder are not only checked against each other.

**Limit of the format.** The largest residual step is 14336. A
full-scale white noise jumps further than that from one sample to the
next, so it comes back with only about 5 dB of signal over noise. That
is the format, not a bug here. Recordings at ordinary levels do not come
near it. The test thresholds for noise and square waves are set with
this in mind.

**Scale search.** The encoder tries all 16 scales for every slice and
keeps the one with the least squared error. The sum also carries a
penalty once the predictor weights grow large (limit 2303, shift 18):
without it the weights can run away on loud, tonal material and a whole
stretch turns to noise.

**A bug worth remembering.** A slice is built in two 32-bit halves. The
four scale bits must start in the LOW half, because the twenty residuals
then push them up into the high half. Starting them in the high half
shifts them out completely: every slice then decodes with scale 0 and
the signal over noise goes negative.

**Very quiet recordings.** QOA stores 16 bits, like a CD. A recording
that is later amplified a lot (nox_hiemis, about 100 times) should be
raised to a normal peak first: `bin/qoa IN OUT.qoa -apex 0.9`. The
ambient sound player levels its files itself, so the loudness in the
game does not change.
