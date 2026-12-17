<!-- issue 00558 | source: tabularium 01M64ZZV5F15TP6AA0PJYW8414 | written 2026-12-15 -->
# Music: checking modal polyphony: musica ficta (cadence leading notes, a Picardy third in a mode) and the final per voice

slug: modal-polyphony-ficta-and-finals
tabularium id: 01M64ZZV5F15TP6AA0PJYW8414
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-29   last event: 2026-10-29
tags: musica, censura, polyphonia
within: sonus: the sound system (synthesis, mixing, output), spec written in the sexta worktree, PROPOSED (tractum, being worked)

## Description
nata_lux (Tallis, 5 voices, key g Dorian) gives 11 censura (checker)
findings, all musically expected:

(1) the 'clavis' (key) rule flags C#, F# and B natural outside the
key - they are the cadences' leading notes (F#->G, C#->D) and the
Picardy third of the final chord (the alto's B3). The ticket fulfilled
as ...CSJZHF covers the Picardy third only in the minor mode (a tonal
key), not in a modal key. Rule (or a 'polyphonia' style): an altered
note a semitone below the next note at a cadence = ficta (musica ficta,
inflections singers add), not a fault; a major third in the last chord
in a mode = Picardy.

(2) the 'finalis' (final) rule demands that each line end on the
final - right for monody, but in polyphony the lowest voice (or one
voice) holds the final and the others sit on the third/fifth of the
final chord (alto B, second tenor D).

Source: carmina.stml nata_lux; auditio -carmen nata_lux -censura.

## Notes
(none)

## Original (Latin)
titulus: musica: censura polyphoniae modalis - musica ficta (sensibiles cadentiarum, tertia Picardiae in modo) et finalis per vocem

corpus: nata_lux (Tallis, V voces, clavis g dorius) dat XI inventa censurae, omnia musice expectata: (1) 'clavis' notat C#, F#, B naturalis extra clavem - sunt sensibiles cadentiarum (F#->G, C#->D) et tertia Picardiae acordi finalis (alti B3); impletum ...CSJZHF Picardiam solum in modo minore (clave tonali) tegit, non in clave modali. Regula (aut stylus 'polyphonia'): nota alterata semitonio sub nota proxima ad cadentiam = ficta, non vitium; tertia maior acordi ultimi in modo = Picardia. (2) 'finalis' lineam quamque in finali desinere iubet - pro monodia rectum, in polyphonia vox infima (aut una) finalem tenet, ceterae in tertia/quinta acordi finalis (altus B, tenor secundus D). Fons: carmina.stml nata_lux, auditio -carmen nata_lux -censura.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/censura.c:490-509, _picardiae_nota, exempts a Picardy
  third only through functio_tertia_picardiae (minor key); "ficta" and
  "polyphon" occur nowhere in lib/censura.c or include/censura.h; no
  commit to either since 2026-10-29.
suggest: keep
