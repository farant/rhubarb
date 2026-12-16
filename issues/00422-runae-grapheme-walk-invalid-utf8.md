<!-- issue 00422 | source: tabularium 01M5AJR3YBA40YEESFJBMSD4G3 | written 2026-12-15 -->
# runae: two medium-severity findings and nine proposed tests (library audit of 2026-10-18)

slug: runae-grapheme-walk-invalid-utf8
tabularium id: 01M5AJR3YBA40YEESFJBMSD4G3
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, runae, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (2):

- runae_graphema_proximum / runae_graphema_ex_politica [next grapheme
  / grapheme by policy] (compared with runae_unitas_proxima /
  runae_latitudo_textus / runae_columnam_quaerere): the probe was
  re-run with the same output. The grapheme walk folds ea [the text
  breaks off here in the original] (lib/runae.c:235-239, which returns
  whatever cursor utf8_decodere advanced to; lib/utf8.c:131-134,
  152-162, 181-191)
- runae_graphema_proximum / runae_graphema_ex_politica: E2 82 41 ->
  [1:1][1:1][1:1] (3 cells). F0 9F 41 -> 3 cells. E2 82 E2 82 AC ->
  [1:1][1:1][3:1] (3 cells). F5 80 80 80 -> one [4:1] series, while F8
  [the text breaks off here in the original] (lib/runae.c:235;
  lib/utf8.c:63-66, where F5-F7 are treated as a 4-byte lead; 123-127,
  142-146, 170-174, a 1-byte advance on a bad continuation byte)

Proposed tests [probationes propositae] (9; cases that behave
correctly but are not tested):

- runae_graphema_proximum / runae_unitas_proxima: all 1,187
  GraphemeBreakTest 15.1 lines, encoded as UTF-8 and walked with the
  walkers (the boundary offsets from repeated [breaks off])
- runae_graphema_ex_politica / runae_unitas_proxima /
  runae_latitudo_textus / runae_columnam_quaerere: a progress and
  bounds property over every 1- and 2-byte string, plus 3-4 byte
  strings from a small alphabet: the returned [breaks off]
- all walkers (runae + utf8_decodere): multi-byte sequences cut at
  finis [the end pointer] inside an exact-size malloc block: [E2 82],
  [F0 9F 98], [65 CC], a cut ZWJ chain, a cu[breaks off]
- runae_graphema_proximum: width-rule edges: 231A FE0E 093F = II (the
  non-zero rule beats VS15), 231A FE0E 0301 = I, Prepend + digit = II,
  lone Mn [breaks off]
- runae_rumpitur [is there a break]: an invalid runa [code point] on
  either side (-1, INT_MIN, 0x110000), including invalid followed by
  Extend; surrogate values D800/DFFF + [breaks off]
- runae_unitas_proxima / runae_latitudo_textus /
  runae_columnam_quaerere: hardening: (NIHIL, NIHIL) [null, null]
  returns 0 / NIHIL. A walker return equal to the cursor while cursor <
  finis must stop the loop
- runae_graphema_ex_politica / runae_unitas_proxima: very long
  clusters: a + 200k U+0301, a + 50k Mc, a 20k ZWJ chain, a 10,001-RI
  run (giving 5,000 pairs + 1 single RI), 20k [breaks off]
- runae_graphema_ex_politica (SIMPLEX policy): profession ZWJ (man ZWJ
  2695 FE0F), rainbow flag, heart on fire, a skin-toned family, a
  trailing ZWJ at finis, EP ZWJ ZW[breaks off]
- runae_columnam_quaerere [find column]: a leading ZWSP or C1 (skipped
  to the first visible unit), a trailing zero-width unit (gives finis),
  column 0xFFFFFFFF, e[breaks off]

Probes [sondae]: build/sonda/runae_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: runae: 2 media, 9 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (2):
- runae_graphema_proximum / runae_graphema_ex_politica (vs runae_unitas_proxima / runae_latitudo_textus / runae_columnam_quaerere): I re-ran the probe and got the same output. The grapheme walk folds ea (lib/runae.c:235-239 (returns whatever cursor utf8_decodere advanced to); lib/utf8.c:131-134, 152-162, 181-191)
- runae_graphema_proximum / runae_graphema_ex_politica: E2 82 41 -> [1:1][1:1][1:1] (3 cells). F0 9F 41 -> 3 cells. E2 82 E2 82 AC -> [1:1][1:1][3:1] (3 cells). F5 80 80 80 -> one [4:1] series, while F8 (lib/runae.c:235; lib/utf8.c:63-66 (F5-F7 = 4-byte lead), 123-127, 142-146, 170-174 (1-byte advance on a bad continuation))

PROBATIONES PROPOSITAE (9; casus recte se gerentes sed non probati):
- runae_graphema_proximum / runae_unitas_proxima - All 1,187 GraphemeBreakTest 15.1 lines encoded as UTF-8 and walked with the WALKERS (the boundary offsets from repeated 
- runae_graphema_ex_politica / runae_unitas_proxima / runae_latitudo_textus / runae_columnam_quaerere - Progress and bounds property over every 1- and 2-byte string, plus 3-4 byte strings from a small alphabet: the returned 
- all walkers (runae + utf8_decodere) - Multi-byte sequences cut at finis inside an EXACT-SIZE malloc block: [E2 82], [F0 9F 98], [65 CC], a cut ZWJ chain, a cu
- runae_graphema_proximum - Width-rule edges: 231A FE0E 093F = II (the non-zero rule beats VS15), 231A FE0E 0301 = I, Prepend + digit = II, lone Mn 
- runae_rumpitur - Invalid runa on either side (-1, INT_MIN, 0x110000), including invalid followed by Extend; surrogate values D800/DFFF + 
- runae_unitas_proxima / runae_latitudo_textus / runae_columnam_quaerere - Hardening: (NIHIL, NIHIL) returns 0 / NIHIL. A walker return equal to the cursor while cursor < finis must stop the loop
- runae_graphema_ex_politica / runae_unitas_proxima - Very long clusters: a + 200k U+0301, a + 50k Mc, a 20k ZWJ chain, a 10,001-RI run (gives 5,000 pairs + 1 single RI), 20k
- runae_graphema_ex_politica (SIMPLEX) - Profession ZWJ (man ZWJ 2695 FE0F), rainbow flag, heart on fire, a skin-toned family, a trailing ZWJ at finis, EP ZWJ ZW
- runae_columnam_quaerere - A leading ZWSP or C1 (skipped to the first visible unit), a trailing zero-width unit (gives finis), column 0xFFFFFFFF, e

Sondae: build/sonda/runae_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/runae.c runae_graphema_ex_politica (line 246) and
  runae_graphema_proximum (line 316) still walk with utf8_decodere
  (lines 265, 277, 346); lib/utf8.c still advances 2/3/4 bytes on a
  rejected sequence (e.g. `(*ptr) += 2` on overlong at about line
  131) and 1 byte on a bad continuation. Line numbers in the ticket
  have drifted (runae.c:235 is now inside the break rules). Probes not
  re-run; the proposed tests were not checked.
suggest: keep (refresh line numbers)
