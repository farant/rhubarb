<!-- issue 00821 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# importatio_visus.h gives a zoom range the code does not use, and keeps debounce fields that debounce nothing

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/importatio_visus.h, lib/importatio_visus.c (dithered
  image-import preview widget)
platforms: all
found by: inventory/out/L09.md, section importatio_visus, Notes and
  Unit summary finding 5

## What is wrong

1. The doc comment on `importatio_visus_ponere_zoom` says the zoom
   factor is 0.25 to 4.0. The struct comment in the same header says
   1.0 to 8.0, and the body clamps to 1.0 to 8.0.
2. The struct has "debounce" fields (`tempus_ultima_mutatio`,
   `zoom_pendens`, `crop_center_x_pendens`, `crop_center_y_pendens`,
   commented "Debounce pro zoom/pan - differere redithering", i.e. to
   delay re-dithering). The body applies every change at once ("Apply
   immediately - no debounce") and simply keeps the *_pendens fields
   equal to the live ones; `tempus_ultima_mutatio` is only ever set to
   0. They are vestigial mirrors, and the drawing code reads the mirror
   (`zoom_pendens`) instead of the live value.

The file is also pre-convention code (English identifiers such as
`toggle_color`, `reset_view`, `dragging`, mixed-language comments).

## Where

- `include/importatio_visus.h:198` ` * @zoom: Zoom factor (0.25 - 4.0)`
- `include/importatio_visus.h:60` `f32 zoom;            /* Zoom factor (1.0 - 8.0) */`
- `include/importatio_visus.h:72-76` the debounce fields
- `lib/importatio_visus.c:431-437` clamp to 1.0f and 8.0f
- `lib/importatio_visus.c:442` `/* Apply immediately - no debounce */`
- `lib/importatio_visus.c:691` `/* Apply immediately - no debounce
  (values are clamped positive) */`
- `lib/importatio_visus.c:238, 287, 473` `tempus_ultima_mutatio` set to
  0.0, never read for a decision
- `lib/importatio_visus.c:644-645, 673-674` reads of the *_pendens
  mirrors

## Why it matters

A caller following the function's own comment will pass 0.25 and get
1.0. The mirror fields double the state that must be kept in step;
any future edit that updates one and not the other gives a preview
that disagrees with the stored view.

## Suggested fix

Correct the comment to 1.0 - 8.0. Remove the four debounce fields and
read `zoom` and `crop_center_*` directly, or, if debounce is still
wanted, implement it and say so. Consider bringing the identifiers to
house convention when the file is next touched.

## How to verify

Grep for the removed field names (none left); the importatio_visus test
still passes; a manual run of the preview zooms and pans as before.
