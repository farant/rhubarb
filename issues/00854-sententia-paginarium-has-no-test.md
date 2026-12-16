<!-- issue 00854 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# sententia_paginarium (730 lines, used by librarium_lector) has no test

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/sententia_paginarium.c (paging text by sentence or verse line)
platforms: all
found by: inventory/out/L18.md, sententia_paginarium state and Notes, Unit summary finding 4

## What is wrong
`sententia_paginarium` splits text into sentences (prose) or lines
(verse), word-wraps each unit and packs them into pages. It is 730
lines with eight internal helpers (verse detection, paragraph ends,
wrapping) and is in use, but there is no probationes/
probatio_sententia_paginarium.c or any other test that includes it.

## Where
- `lib/sententia_paginarium.c:484` `sententia_paginarium_creare (`
- `lib/sententia_paginarium.c:317` `_wrap_sententia (`
- `lib/librarium_lector.c:338` `    lector->sententia_resultus = sententia_paginarium_creare(` (the user; librarium_lector serves librarium_visus, the book reader pane)

## Why it matters
Paging and wrapping code has edge cases (a word longer than the line,
a sentence longer than a page, empty paragraphs, verse detection) that
nothing pins; a regression shows only on screen.

## Suggested fix
Add probatio_sententia_paginarium.c: prose with paragraph breaks,
verse with enjambment, a word wider than the page, a sentence taller
than a page, empty input; check page count and line text. Record
planted faults red first, as the house does.

## How to verify
The new test fails when, for example, `_wrap_sententia` is made to
drop the last word, and passes on the current code.
