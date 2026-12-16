<!-- issue 00234 | source: tabularium 01M3MFAA45JC4GRF4VGQ9FBRPJ | written 2026-12-15 -->
# scribe.sh accepts empty stdin: it writes a 0-byte file and examen says ACCIPE, so a pipe from the same file silently erases it

slug: scribe-accepts-empty-stdin-erases-file
tabularium id: 01M3MFAA45JC4GRF4VGQ9FBRPJ
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-28   last event: 2026-09-28
tags: scribe, silva, instrumenta, dolor
within: none
anchored to: silva/scribe.sh
blocked by / blocks / follows / relates to: none

## Description
[scribe.sh = the house tool that writes a file from stdin and checks it
with examen; ACCIPE = accept.]

2026-09-28, rhubarb-secunda [the second worktree], tessera vectors T1:
a Python transformation of the file
tessera/probationes/vectores_initus.h through a pipe into
./silva/scribe.sh writing THE SAME file. The classic 'cat f | ... > f'
case: the file was truncated before Python read it (its assertion
fails), Python output nothing, scribe said 'scriptum: ... (0 octeti, 0
lineae)' [written: ... (0 bytes, 0 lines)] + examen 'ACCIPE' + exit 0.
The file (not yet committed) was restored from the conversation.

Proposed remedy: scribe should refuse EMPTY stdin (exit 2, 'initus
vacuus - pipa fracta?' [empty input - broken pipe?]) unless given an
explicit flag (-vacuum [empty]); perhaps also warn if the path to write
is the same as a file open in a sibling process (hard) - at least the
refusal of empty input catches the whole case. Interim rule: transform
into a scratch file, then scribe from it.

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: scribe.sh stdin vacuum accipit: plagulam 0 octetorum scribit et examen ACCIPE dicit - pipa ex eadem plagula (cat f | … | scribe f) eam tacite delet

corpus: 2026-09-28, rhubarb-secunda, tessera vectores T1: transformatio python plagulae tessera/probationes/vectores_initus.h per pipam in ./silva/scribe.sh EANDEM plagulam scribentem. Cursus 'cat f | ... > f' classicus: plagula truncata antequam python legeret (assertio eius frangit), python nihil effudit, scribe 'scriptum: ... (0 octeti, 0 lineae)' + examen 'ACCIPE' + exitus 0. Plagula (nondum commissa) ex colloquio restituta. Remedium propositum: scribe stdin VACUUM recuset (exitus 2, 'initus vacuus - pipa fracta?') nisi vexillum explicitum (-vacuum); fortasse etiam monitum si via scribenda eadem est ac plagula aperta a processu fratre (difficile) - saltem refusio vacui casum totum capit. Regula interim: transformare in plagulam scratch, deinde scribe ex ea.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/scribe.sh:54-63 refuses only when stdin is the target
  file itself (same inode), which a pipe never is; :66-72 then writes
  whatever arrives, with no check for 0 bytes and no '-vacuum' flag
  (the flag loop at :31-39 rejects any unknown flag). An empty pipe
  still produces a 0-byte file followed by examen.
suggest: keep
