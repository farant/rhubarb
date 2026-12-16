<!-- issue 00793 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# clipboard_platform's doc page and header say images only; text writing was added 2026-10-22

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/clipboard_platform.html, include/clipboard_platform.h
platforms: doc only
found by: inventory/out/L04.md, section clipboard_platform, Notes; unit finding 1

## What is wrong

The doc page opens "The system clipboard, images only" and names
schirmata as the user. The header's own opening comment says
"Platform-agnostic API pro clipboard imaginum" (for the image
clipboard). Since 2026-10-22 the library also has
`clipboard_textum_ponere` (put UTF-8 text on the clipboard), used by
lib/testa.c to copy scriba's register.

## Where

- `docs/bibliothecae/clipboard_platform.html` "The system clipboard, images only"
- `include/clipboard_platform.h:4` `Platform-agnostic API pro clipboard imaginum.`
- `lib/testa.c:33` `redde clipboard_textum_ponere((constans character*)textus.datum,`

## Why it matters

Someone looking for how to copy text to the clipboard is told this
library cannot.

## Suggested fix

Update the ledger inventory entry and the header comment: images
read, text written; users schirmata and testa (pictor, scriba).

## How to verify

Regenerate the page; it names clipboard_textum_ponere.
