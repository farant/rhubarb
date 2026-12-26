# sonus_ambiens / sonus_terrae worklog

## 2026-12-26 - lifted out of the walker

About 700 lines of tools/ambulator.c (sound files, loops, calls, sheep,
per-frame gains) became two kit libraries. The older history of this
code is in lib/sonus_loci.worklog.md.

- `sonus_ambiens` knows layers, positioned calls and the sound output;
  it does not know terrain, sheep or where files live. The caller gives
  a file finder, a place reader and the names of its call files.
- `sonus_terrae` fills the forest, leaf, water and rock factors from a
  TerrenumRegio. It holds its own copy of the region, so castle shapes
  have to be set in it as in the other copies (the walker does this in
  its castle index code).
- Behaviour is meant to be unchanged. One order differs: calls are now
  issued after the frame's reverb and gain commands, not before. All
  take the current mixer time and the random sequence is the same.
- The measured peak in the exit report varies between two runs of the
  same walker (0.257 and 0.229), so it is no use for comparing builds;
  the loading lines are (loop length, factor, loudness, call counts).
- The tests do not open the sound device.
