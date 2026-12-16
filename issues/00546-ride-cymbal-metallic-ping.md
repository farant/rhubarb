<!-- issue 00546 | source: tabularium 01M600XC76VR0EZKQY7XWC9AH2 | written 2026-12-15 -->
# Sound: a ride cymbal with a metallic ping on top of the wash

slug: ride-cymbal-metallic-ping
tabularium id: 01M600XC76VR0EZKQY7XWC9AH2
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-28   last event: 2026-10-28
tags: sonus, percussio
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
@cymbalum (the cymbal, in the walking-bass/ambulatio pattern) is a
wash alone with no metallic ping; a second voice or ring modulation
would give the ping.

## Notes
(none)

## Original (Latin)
titulus: sonus: cymbalum ride cum ictu metallico (ping) super undam

corpus: @cymbalum (ambulatio) unda sola sine ictu metallico; vox secunda aut modulatio annularis ictum daret.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/sonitus.c:102-107, the "cymbalum" preset, still says in
  its comment that it is the cymbal's wash, not a metallic ring, from
  one voice; no second voice or ring modulation added (last change
  c89214e7a, 2026-10-27).
suggest: keep
