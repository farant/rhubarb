<!-- issue 00799 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# delineare's dithered gradients allocate error rows from the context arena on every call

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/delineare.c (QuickDraw-style 2D drawing)
platforms: all
found by: inventory/out/L05.md, section delineare, Notes (hazard) and unit finding 3

## What is wrong

Each of the four dithered-gradient functions allocates its error rows
(six rows, or two for the palette variant) from `ctx->piscina`, the
arena the drawing context was created in, and nothing gives them back.
A context that draws a gradient every frame grows its arena by
roughly 6 x (max(width, height) + 1) x 4 bytes per call for as long as
the context lives.

## Where

- `lib/delineare.c:1312` `error_r = (s32*)piscina_allocare(ctx->piscina, (i32)(dimension` (linear, five more rows to :1322)
- `lib/delineare.c:1494` `error_r = (s32*)piscina_allocare(ctx->piscina,` (radial, to :1504)
- `lib/delineare.c:1759` `error = (s32*)piscina_allocare(ctx->piscina, (i32)(dimension` (palette variants)

## Why it matters

No library or app calls the gradient functions today (grep finds
calls only in delineare.c and its test), so this is latent; the first
caller that animates a gradient will leak memory without bound.

## Suggested fix

Use a scratch arena per call (create and destroy, or a mark and
reset if piscina offers one), or keep the error rows in the context
and grow them only when a wider gradient is asked for. Say in
delineare.h which is chosen.

## How to verify

Draw the same gradient 1000 times on one context and check that the
arena's used size (piscina usage) does not grow after the first call.
