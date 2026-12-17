<!-- issue 00847 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# pictor's canvas starts with its top-left off-screen on the first frame

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: apps/pictor, lib/pictor_componentia.c
platforms: all (headless and real window agree)
found by: audits/2026-12-15/inventory/out/D14.md, section pictor (Notes)

## What is wrong

The worklog records that the first frame shows only the bottom-right
quarter of the 640x400 canvas, as if the canvas centre sat at the
view's origin. The pan starts at (0, 0), so the offset comes from
somewhere else (initial zoom, the canvas figure's drawing, or the
viewport clip). It was time-boxed and left open.

## Where

- `apps/pictor/pictor.worklog.md:71` `## 2026-10-06 — open: the canvas starts with its top-left off-screen`
- `apps/pictor/pictor.worklog.md:80` repro: `./apps/pictor/pictor.sh -fumus -imago /tmp/p.png`

## Why it matters

The user opens pictor and sees three quarters of the page missing
until they pan.

## Suggested fix

Follow the repro; find which of zoom, figure origin or clip adds the
half-size offset; add a test that the first frame's canvas origin is
on screen.

## How to verify

Run the repro and check the PNG shows the canvas's top-left corner.
