<!-- issue 00850 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# plist.html says escaping is the XML layer's job, but the plist writer escapes text itself

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/plist.html, lib/plist.c
platforms: all
found by: inventory/out/L15.md, section plist (Notes); unit summary item 3

## What is wrong
plist reads and writes Apple XML property lists. Its doc page says
"Only the plist grammar lives here: XML escaping and entities are the
xml layer's job, so this builds and walks an XML tree." That is true
of the reader, which walks an xml_documentum tree. The writer does
not build a tree: it emits text directly and escapes `&`, `<` and `>`
itself, and refuses C0 control characters because its own escaping
layer cannot express them.

## Where
- `docs/bibliothecae/plist.html` paragraph: "XML escaping and entities are the xml layer's job, so this builds and walks an XML tree."
- `lib/plist.c:374` `chorda_aedificator_appendere_literis(aed, "&lt;");`
- `lib/plist.c:382` `chorda_aedificator_appendere_literis(aed, "&amp;");`
- `include/plist.h:171-172` ` * RECUSAT signum C0 in textu aut clave (PLIST_ERROR_SIGNUM): stratum` / ` * escapandi nostrum id exprimere non potest, ...`

## Why it matters
Someone fixing an escaping bug in plist output would look in the xml
library, as the page directs, and not find it. The page should state
where the escaping really lives.

## Suggested fix
Change the inventory description to say the reader walks an XML tree
and the writer emits text with its own escaping of & < > (and refuses
C0 characters), then regenerate the page.

## How to verify
The regenerated plist.html no longer says the writer leaves escaping
to the XML layer.
