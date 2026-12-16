<!-- issue 00616 | source: tabularium 01M8ZR0FQ3GNH7G74V7TKMQ3FA | written 2026-12-15 -->
# imago photographica: what do Fire tablets' camera app and Silk upload write?

slug: fire-tablet-photo-upload-measurement
tabularium id: 01M8ZR0FQ3GNH7G74V7TKMQ3FA
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-04   last event: 2026-12-04
tags: imago_photographica, mensura
within: imago photographica (parcum, clausum: closed)
blocked by / blocks / follows / relates to: none

## Description
An AUDIENDA [to-be-heard / open-to-measure] item of the spec left
open at T10 (2026-12-03): orientation tag vs rotated pixels, EXIF
date, resolution, and what Silk's file input sends. No device run
yet. The library already handles every case the spec names (tag, no
tag, no date), so this is a measurement with a real Fire tablet (same
throwaway page + listener as the 2026-12-02 Safari measurement), not
a design question.

Signature: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: imago photographica: what do Fire tablets' camera app and Silk upload write?

corpus: Spec AUDIENDA item left open at T10 (2026-12-03): orientation tag vs rotated pixels, EXIF date, resolution, and what Silk's file input sends. No device run yet. The library already handles every case the spec names (tag, no tag, no date), so this is a measurement with a real Fire tablet (same throwaway page + listener as the 2026-12-02 Safari measurement), not a design question.

## Audit (2026-12-15)
verdict: still valid
evidence: project-specs/imago-photographica-spec.md:467-469 still
  says "STILL OPEN: what the Fire tablets' camera app writes ... No
  device run yet"; project-specs/imago-photographica-plan.md:701 and
  lib/imago_photographica.worklog.md:300 say the same. A device
  measurement cannot be checked from the code.
suggest: keep
