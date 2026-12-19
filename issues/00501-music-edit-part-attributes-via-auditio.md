<!-- issue 00501 | source: tabularium 01M5NVZH80518KS8MKW6570AH6 | written 2026-12-15 -->
# music: edit a part's attributes (gain, instrument, mute) through auditio, not by hand

slug: music-edit-part-attributes-via-auditio
tabularium id: 01M5NVZH80518KS8MKW6570AH6
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-24   last event: 2026-10-24
tags: sonus, musica, emendatio
within: sonus: the sound system (synthesis, mixing, output) - spec in
  worktree sexta, PROPOSED (parked, status tractum [taken up])
blocked by / blocks / follows / relates to: none

## Description
"vigilia" 10-23: balancing (the bell melody under the bass) needed
lucrum [gain] changes; emendatio [the music-edit commands] only edits
MML text, so I edited the STML attribute by hand. Same tree route (stml
attribute set, non-pretty writer, re-judge): `auditio -pars P -lucrum
0.6 / -instrumentum campana [-scribere]` [auditio = the listen/play
command; pars = part; instrumentum campana = bell instrument; scribere
= write]. Also lets an agent audition one part on another instrument
(the pastorale melody on campana) without copying the song.

## Notes
(none)

## Original (Latin)
titulus: musica: emendatio attributorum partis (lucrum, instrumentum, mutus) per auditio, non manu

corpus: 'vigilia' 10-23: balancing (bell melody under the bass) needed lucrum changes; emendatio only edits MML text, so I edited the STML attribute by hand. Same tree route (stml attribute set, non-pretty writer, re-judge): auditio -pars P -lucrum 0.6 / -instrumentum campana [-scribere]. Also lets an agent audition one part on another instrument (pastorale melody on campana) without copying the song.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/auditio.c accepts `-pars` (line 2522) but has no
  `-lucrum`, `-instrumentum` or `-mutus` option (searched tools and
  lib for those strings).
suggest: keep
