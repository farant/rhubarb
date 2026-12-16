<!-- issue 00494 | source: tabularium 01M5N4Y18T57AREHMP0THX7RJB | written 2026-12-15 -->
# pictor: picture gallery - an "open..." dialog to choose a picture in the volume or make a new one, on tablet and desktop

slug: pictor-picture-gallery-open-dialog
tabularium id: 01M5N4Y18T57AREHMP0THX7RJB
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-27
tags: pictor, mobilis, android, compositio, pinacotheca
within: Mobile apps: the house's own iOS + Android platform layer
  (house UI), headless store pipelines (wanted, open)
blocked by / blocks / follows / relates to: none

## Description
Fran 2026-10-23 (testa B1, after pictor [the house drawing program]
ran on the Fire and the C30 Pro): a button by the layers (stratum)
box, "open..." or similar, opening a screen/modal that lists the
pictures so you can choose an existing one or make a new one.

Grounding: the model already exists - several pictures per volumen
[the house storage volume] by spatium [space] (S3e/S3f):
pictor_picturam_ponere (show an existing one), pictor_picturam_condere
(new blank, sized to the montatio [mounting] surface - matches the B1
rule that a document belongs to the surface it was made on); vicus
[the house shell/desktop] drives them via routes (pictor/flores) and
$pictor-new.

Missing: the in-app UI (a PARTES_DIALOGUS [dialog part] like the
colour/size palettes) + a query listing the pictures of a volumen.

Open design questions for a short brainstorm: thumbnails (projection
bitmaps exist) vs names; naming without a keyboard (auto names until
B4); delete/rename now or later; the same dialog on desktop pictor and
inside vicus. Planned as its own sub-project right after B1 (T3b
lexicon, T3 commit, T4).

## Notes
- 2026-10-26: (worktree quarta) designed with Fran; spec
  project-specs/pictor-pinacotheca-spec.md APPROVED. A ⋯ square (all
  app platforms, capability flag; not vicus/terminal) -> elenchus
  [menu] (Open picture..., New picture, Import image... iOS only);
  gallery 12 per page, 3x4 portrait / 4x3 landscape by surface shape,
  thumbnails = composite shrunk + re-dithered
  (pictor_imaginem_aptare), order = seq of latest edit, paginated;
  relaunch reopens the last picture; no delete/rename/names yet;
  U+22EF glyph in fons 6x8 [the 6x8 font]. Plan next (inline, one task
  per turn).
- 2026-10-27: (dated 2026-10-26, quarta) BUILT and reviewed - T1-T7 +
  review fixes (5e8db818..756c78c2, spec VI 5863a8e9). ⋯ square +
  elenchus menu (Open picture…, New picture, Import image… on iOS),
  gallery 12/page (3x4 / 4x3 by surface shape), newest edit first,
  thumbnails re-dithered at pictor pixel size, relaunch reopens the
  last picture (window app only; terminal unchanged per D11). Fran
  tried it on the iPhone: "everything is working, i can see the glyph
  came through too". Still open (Fran: "test the tablets later"): Fire
  7 + C30 Pro runs, Mac/C30 surface sizes, Fire 7 gallery timing ->
  then the wish is fulfilled. Deferred minors in spec VI.
- 2026-10-27: (dated 2026-10-26) IN MAIN (ff 5863a8e9 on Fran's word;
  fusio_probare 14 gates + cold build green; main healed, installata
  26/26). The wish stays open for the deferred tablet runs (spec VI
  "Still open").
- 2026-10-27: (dated 2026-10-26) published to TestFlight from main -
  pictor 1.0 (6), commit 5863a8e9, VALID, notes posted, group Familia;
  Amanda's tester state INSTALLED (update offered by TestFlight).

## Original (Latin)
titulus: pictor: pinacotheca - dialogus 'aperire...' (picturas volumine eligere aut novam condere), tabula et mensa

corpus: Fran 2026-10-23 (testa B1, after pictor ran on the Fire and the C30 Pro): a button by the layers (stratum) box, "open..." or similar, opening a screen/modal that lists the pictures so you can choose an existing one or make a new one. Grounding: the model already exists - several pictures per volumen by spatium (S3e/S3f): pictor_picturam_ponere (show existing), pictor_picturam_condere (new blank, sized to the montatio surface - matches the B1 rule that a document belongs to the surface it was made on); vicus drives them via routes (pictor/flores) and $pictor-new. Missing: the in-app UI (a PARTES_DIALOGUS like the colour/size palettes) + a query listing the pictures of a volumen. Open design questions for a short brainstorm: thumbnails (projection bitmaps exist) vs names; naming without a keyboard (auto names until B4); delete/rename now or later; same dialog on desktop pictor and inside vicus. Planned as its own sub-project right after B1 (T3b lexicon, T3 commit, T4).

## Audit (2026-12-15)
verdict: partly done
evidence: the gallery is built and in main (notes; spec
  project-specs/pictor-pinacotheca-spec.md). The spec's "Still open"
  paragraph (lines 229-233) still lists the Fire 7 and C30 Pro device
  runs, their surface sizes and the Fire 7 gallery timing, "Then
  status -> IMPLETUM". No commit after 2026-10-28 mentioning
  pinacotheca records those runs.
suggest: keep (until the tablet runs; then close as fulfilled)
