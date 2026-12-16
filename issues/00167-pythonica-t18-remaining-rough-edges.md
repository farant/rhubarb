<!-- issue 00167 | source: tabularium 01M1YPXPF9ZABV718SESR4ASE9 | written 2026-12-15 -->
# Pythonica: remaining rough edges from session T18 (Editio in-memory lines, plant flags, STML canon on write, VETITAE reason)

slug: pythonica-t18-remaining-rough-edges
tabularium id: 01M1YPXPF9ZABV718SESR4ASE9
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-07   last event: 2026-09-08
tags: pythonica, editio, planta, canon, vetitae
within: pythonica (region)
blocked by / blocks / follows / relates to: (none)

## Description

From the pythonica usage review of 2026-09-07 (live receipt and lock
DONE the same day). Remaining:
(I) an ambiguous Editio anchor names the lines of the IN-MEMORY text
after earlier replacements, not the file's lines (590/863 instead of
719/992) — return the original lines, or accept an occurrence index;
(II) the plant preflight (_inclusiones_clang) holds a second copy of
the flags policy — tools/vexilla.sh should be the single source
(VEXILLA_C89 + include directories from the runner);
(III) a .stml file with a registered root, written through
Editio/Textus, does not get the canon judge (bin/canon_examen) in
applicare the way C gets examen;
(IV) the VETITAE [forbidden files] refusal names the file but not the
reason ('Fran's file in progress') nor the remedy;
(V) a Python face for the new-words report (oratio_vocabula_nova)
returning words with identifiers and sites, so a session can generate
glossary lines for the patterns it feeds.

## Notes

- 2026-09-08: 2026-09-07 night: (I) DONE — an ambiguous Editio anchor
  after earlier edits names lines in memory AND in the file ('in
  memory after N edits; in the file — lines [...]' or 'absent'); (IV)
  DONE — the VETITAE refusal names the reason (Fran's file in progress,
  Fran commits it himself, remove it from the paths). Remaining: (II)
  the plant preflight should take tools/vexilla.sh as its source,
  (III) a written .stml file not judged in applicare (note:
  resolutio.stml has NO registered canon — its rules are never judged;
  a policy question), (V) a Python face for the new-words report.

## Original (Latin)

titulus: Pythonica: asperitates residuae sessionis T18 (Editio lineae memoriae, planta vexilla, canon STML in scriptura, VETITAE causa)

corpus: Ex recensione usus pythonicae 2026-09-07 (receptum vivum et sera FACTA eodem die). Restant: (I) Editio ancora ambigua lineas textus IN MEMORIA post substitutiones priores nominat, non lineas plagulae (590/863 pro 719/992) - lineae originales reddendae aut index occurrentiae acceptandus; (II) praevolatus plantae (_inclusiones_clang) copiam secundam consilii vexillorum tenet - tools/vexilla.sh fontanda (VEXILLA_C89 + directoria inclusionum ex cursore); (III) plagula .stml cum radice registrata per Editio/Textus scripta iudicem canonis (bin/canon_examen) in applicare non accipit ut C examen accipit; (IV) refusio VETITAE plagulam nominat sed non causam ('plagula Frani in cursu') nec copiam; (V) facies Pythonica relationis verborum novorum (oratio_vocabula_nova) verba cum identificatoribus et sedibus reddens, ut sessio lineas glossarii generet pro exemplaribus pastis.

## Audit (2026-12-15)
verdict: partly done
evidence: (I) and (IV) done per the note. (II) half done: the flags now
  come from tools/vexilla.sh (pythonica/silva.py:105-116 _vexilla), but
  the include directories are still a hand list in _inclusiones_clang
  (138-153), not taken from the runner. (III): no canon judging of
  written .stml files found in Editio.applicare (pythonica/silva.py:862
  onward). (V): oratio_vocabula_nova exists in C
  (oratio/instrumenta/vocabula.c:476) but nothing in pythonica calls it
  (grep).
suggest: rewrite to the three remaining items
