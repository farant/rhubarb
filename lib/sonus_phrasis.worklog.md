# sonus_phrasis worklog

## 2026-12-30

- Came out of lib/aves_voces.c, whose synthesis was generalised. The robin and
  jay had to stay sample for sample the same (Fran approved them), so some
  details are deliberate: exactly three unplaced pitches use the old quadratic
  arc; the overtone phase offset 0.7 * j * j; the 0.6 in the loudness sum.
  probatio_aves_voces carries the old code verbatim and compares 40 variants
  of each call.
- The draw order inside `<syllaba>` is part of the format. Changing the order
  of the enum `Campus` changes every random variant of every call.
- Samples are compared with ==, not memcmp: summing into a zeroed buffer turns
  -0.0 into 0.0.
- Narrow noise filters let little through, so the noise gain is corrected for
  centre and Q. Without that a hiss gets quieter when it is made narrower.
- Loudness of a drum roll cannot be judged by its peak. `auditio -wav X
  -inspicere` gives LUFS; the woodpecker needed amplitudo 0.85 to stand level
  with calls at 0.3.
- Pitches of the five new birds come from general knowledge, not from measured
  recordings.
