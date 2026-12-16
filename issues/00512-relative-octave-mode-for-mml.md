<!-- issue 00512 | source: tabularium 01M5WZCNZK80B47CYWJJFWQPSA | written 2026-12-15 -->
# cantus: relative octave mode in MML, each note placed in the octave nearest the previous note (like LilyPond \relative), with '<' and '>' to correct

slug: relative-octave-mode-for-mml
tabularium id: 01M5WZCNZK80B47CYWJJFWQPSA
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-26   last event: 2026-10-26
tags: ["sonus" "musica" "cantus" "mml"] (stored as split JSON fragments)
within: sound: the sound system (synthesis, mixing, output) - spec in the sexta worktree, PROPOSED (parcum, tractum = being worked)

## Description
A rough edge in the tools (Fran asked on 2026-10-26). Melodies are
written with explicit octave bookkeeping in every bar ('o5 e2 d4 | o5
c2 o4 b-4'); one slip put a B an octave too high in the scratch waltz.
A relative mode, where each note lands within a fourth of the previous
note and '<' and '>' shift from there, would remove that whole class
of error. Design questions: the syntax (an MML command [mandatum]
versus an attribute on <frustum> [a section of a piece]); how it
interacts with emendatio [the in-place note-correction feature, which
rewrites notes in place and restores status]; and how readable it
stays for partitura [the printed score view] and for agents. Existing
absolute MML must stay unchanged.

## Notes
(none)

## Original (Latin)
titulus: cantus: octava relativa in MML - nota ad octavam proximam notae priori (ut LilyPond relative), '<' '>' corrigunt

corpus: Tool rough edge (Fran asked 2026-10-26). Melodies are written with explicit octave bookkeeping per bar ('o5 e2 d4 | o5 c2 o4 b-4'); a slip put a B an octave high in the scratch waltz. A relative mode where each note lands within a fourth of the previous one and '<' '>' shift from there would remove that class of error. Design questions: syntax (MML mandatum vs <frustum> attribute), interaction with emendatio (rewrites notes in place and restores status), partitura/agent readability. Existing absolute MML must stay unchanged.

## Audit (2026-12-15)
verdict: still valid
evidence: no relative-octave mode in include/cantus.h or lib/cantus.c
  (grep for 'relativ' finds nothing; the MML syntax block in
  include/cantus.h lines 40-75 documents only absolute 'o N' and
  '<' '>' shifts, handled at lib/cantus.c ~461-466).
suggest: keep
