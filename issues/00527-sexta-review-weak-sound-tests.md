<!-- issue 00527 | source: tabularium 01M5XR742BJPWJGWTCX0X3ZTJH | written 2026-12-15 -->
# sexta review (tests): sound rules whose tests a plausible wrong implementation would still pass

slug: sexta-review-weak-sound-tests
tabularium id: 01M5XR742BJPWJGWTCX0X3ZTJH
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-27   last event: 2026-10-27
tags: sonus, probationes, plantae, recensio-sextae
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
Original title in English: "sexta review (tests): rules without a
discriminating test - bass nearest the previous one, limiter release,
fermata in another part, Picardy third alone, _vitium does not read
the cause, unison, vibrato delay, equal-voicing tie goes lower, figure
offset, portamento same part, censura sus".

From the 2026-10-26 sexta review (test-strength reviewer: rules whose
tests a plausible wrong implementation would still pass; predictions
only, plants [deliberate faults] not run; probes in the scratchpad
recensio/probationes/). Closed during the fix batches: added-tone
rotation (G-rooted cases), m6/7sus4 root-in-bass, pivot dominant forms
(D9, parallel key), figure wraps on a held chord (C | C), bass voice /
root omission rules. OPEN (rule -> predicted surviving plant ->
discriminating test):
1 comitatus [accompaniment] bass nearest the PREVIOUS bass
(comitatus.c ~606: drop the p->sonat branch) -> figura 'B:2.' acorda
'C | F' 3/4, expect 48 then 53 (mid-range gives 41).
2 mixtura [mixer] limiter release ~120 ms (mixtura.c ~605: x = 0.0f)
-> 1.6 for ~10 samples then 0.5: first out ~0.31, < 0.45 at +50 ms,
> 0.45 by +500 ms.
5 fermata ends at the next note in ANY part (carmen.c ~1289: p < I) ->
p 'c1|c1|c1', q 'r1|e2 e2|e1', fermata in bar 2 -> 7.000 s.
6 censura [rule checker] Picardy excuses only the third (censura.c
~366) -> finalis fixture with 'o4 a4 g#4 a2' -> exactly 1 finding
(G#4).
8 agogica 16-weight cap: the 17-weight test is rejected by
divisibility anyway (carmen.c ~280 '>=' -> '>' writes past
pondera[16]) -> 20 weights in 4/4; and ALL the new _vitium tests check
only failure + offset, never the cause - use _causa_est.
9 tibia [wind/pipe instrument] unison centred spread (tibia.c ~502
drop -0.5f) -> N=3, 200 cents, zero crossings ~880 vs ~932.
10 tibia vibrato delay linear ramp (tibia.c ~661) -> deviation at 0.25
s strictly between early and late.
11 comitatus voicing tie -> lower (comitatus.c ~708 '<' -> '>') ->
figura '1:1' Ab ambitus [range] 54..78 -> 60.
12 comitatus error offset (comitatus.c ~800 -> 0) -> 'B:2. | B:2' with
'C | C' 3/4 -> offset 7.
13 cantor [voice player] portamento same part only (cantor.c ~332 drop
the pars check) -> two parts gliding at once.
15 censura tertia: a sus window counts as having a third (worklog vs
header wording) -> D3 A3 D4 inside a Dsus4 window -> no finding.

## Notes
(none)

## Original (Latin)
titulus: recensio sextae (probationes): regulae sine probatione discriminante - bassus proximus priori, remissio limitatoris, fermata in parte alia, Picardia tertiam solam, _vitium causam non legit, unisonus, mora vibrati, aequales inferior, offset figurae, portamentum pars eadem, censura sus

corpus: From the 2026-10-26 sexta review (test-strength reviewer: rules whose tests a plausible wrong implementation would still pass; predictions, plants not run; probes in scratchpad recensio/probationes/). Closed during the fix batches: added-tone rotation (G-rooted cases), m6/7sus4 root-in-bass, pivot dominant forms (D9, parallel key), figure wraps on held chord (C | C), bass voice / root omission rules. OPEN (rule -> predicted surviving plant -> discriminating test):
1 comitatus bass nearest PREVIOUS bass (comitatus.c ~606: drop p->sonat branch) -> figura 'B:2.' acorda 'C | F' 3/4 expect 48 then 53 (mid-range gives 41).
2 mixtura limiter release ~120 ms (mixtura.c ~605: x = 0.0f) -> 1.6 for ~10 samples then 0.5: first out ~0.31, <0.45 at +50 ms, >0.45 by +500 ms.
5 fermata ends at next note in ANY part (carmen.c ~1289: p < I) -> p 'c1|c1|c1', q 'r1|e2 e2|e1', fermata bar 2 -> 7.000 s.
6 censura Picardy excuses only the third (censura.c ~366) -> finalis fixture with 'o4 a4 g#4 a2' -> exactly 1 inventum (G#4).
8 agogica 16-weight cap: the 17-weight test is rejected by divisibility anyway (carmen.c ~280 '>=' -> '>' writes past pondera[16]) -> 20 weights in 4/4; and ALL new _vitium tests check only failure+offset, never the cause - use _causa_est.
9 tibia unisonus centred spread (tibia.c ~502 drop -0.5f) -> N=3, 200 cents, zero crossings ~880 vs ~932.
10 tibia vibrato delay linear ramp (tibia.c ~661) -> deviation at 0.25 s strictly between early and late.
11 comitatus voicing tie -> lower (comitatus.c ~708 '<' -> '>') -> figura '1:1' Ab ambitus 54..78 -> 60.
12 comitatus error offset (comitatus.c ~800 -> 0) -> 'B:2. | B:2' with 'C | C' 3/4 -> offset 7.
13 cantor portamento same part only (cantor.c ~332 drop pars check) -> two parts gliding at once.
15 censura tertia: sus window counts as having a third (worklog vs header wording) -> D3 A3 D4 inside Dsus4 window -> no finding.

## Audit (2026-12-15)
verdict: cannot tell
evidence: the plants were not run (that would build in rhubarb).
  Partial sign for item 8: _causa_est is now used 40 times in
  probationes/probatio_carmen.c. probationes/probatio_censura.c has a
  Picardy section (_sectio_picardia, line 925) but I did not see the
  'o4 a4 g#4 a2' fixture of item 6. Since 2026-10-27 the only commit
  touching lib/comitatus.c, censura.c, tibia.c or mixtura.c is a tibia
  formant change (2026-10-28).
suggest: keep; run the listed plants to sort done from open
