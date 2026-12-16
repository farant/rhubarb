<!-- issue 00182 | source: tabularium 01M2NPN6YCWM3GD2KZWHYW10DX | written 2026-12-15 -->
# The materia cooker copies a declaration's note verbatim into generated comments, leaving XML entities (&amp;amp;) literal in the C header

slug: cooker-leaves-xml-entities-in-comments
tabularium id: 01M2NPN6YCWM3GD2KZWHYW10DX
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-16   last event: 2026-09-16
tags: materia, coctor, crusta, vitium
within: none
blocked by / blocks / follows / relates to: none

## Description
Found during crusta [the shell parser client] P1 (2026-09-16): a note in
crusta.registrum.stml written with '&amp;amp;' (necessarily, because a
bare '&' is not allowed in an XML attribute) appeared in
crusta_registrum_coctum.h as a literal '&amp;amp;'. The coctor [the
cooker, which generates C from the STML registry] copies the note's text
without decoding entities.

Small remedy: decode the entities (amp, lt, gt, quot) before writing the
comment, or REFUSE notes containing entities, by name.

Workaround today: notes are written in words (crusta/CLAUDE.md warns of
this).

## Notes
(none)

## Original (Latin)
titulus: materia_coctor: nota declarationis in commentaria generata VERBATIM transit - entitates XML (&amp;amp;) litterales in capite C

corpus:
```
Inventum crusta P1 (2026-09-16): nota in crusta.registrum.stml cum '&amp;amp;' scripta (necessario, quia '&' nudum in attributo XML non licet) in crusta_registrum_coctum.h ut '&amp;amp;' litterale apparuit. Coctor textum notae sine decodatione entitatum copiat. Remedium parvum: entitates decodare (amp lt gt quot) ante scripturam commentarii, aut notas cum entitatibus RECUSARE nominatim. Circumventio hodie: notae verbis scriptae (crusta/CLAUDE.md id monet).
```

## Audit (2026-12-15)
verdict: still valid
evidence: materia/fontes/materia_coctor.c:268-274 `_attributum` returns
  the attribute from stml_attributum_capere unchanged, and lines 792-794
  and 1108-1110 pass `nota` straight to `_involvere` into a comment. The
  fault is visible in a generated header today:
  html/fontes/html_registrum_coctum.h:46-48 reads "tag clausurae sine
  pari aperto ('&lt;/br&gt;' et '&lt;/p&gt;' ..." (from
  html/grammatica/html.registrum.stml). No entity decoding found in the
  cooker.
suggest: keep (now also affects html, not only crusta)
