<!-- issue 00883 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# docs/bibliothecae/xml.html documents the deleted lib/xml.c and is wrong on every point

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/xml.html
platforms: all (documentation)
found by: inventory/out/D13.md, section xml (files, Notes first item)
  and "Five most notable findings" item 2

## What is wrong

The xml doc page still describes the old library: a plain reader and
writer with "No namespaces, DTDs or CDATA", refusing an internal DTD
subset, "plist ... is its one user", with header `include/xml.h` and
implementation `lib/xml.c`. Neither file exists. The xml library today
is `xml/fontes/` (public header `xml_documentum.h`): a non-validating
XML 1.0 Fifth Edition reader with Namespaces 1.0, CDATA, the internal
DTD subset (entities, attribute defaults, notations), located
diagnostics, and users in codex (EPUB), horreum (S3), plist, musicxml
and briar. It has no writer at all, which the page also gets wrong.

## Where

- `docs/bibliothecae/xml.html:16` `A plain XML reader and writer ... No namespaces, DTDs or CDATA, and a document type declaration with an internal subset is refused. ... plist (macOS property lists) is its one user.`
- `docs/bibliothecae/xml.html:20-21` links to `include/xml.h` and
  `lib/xml.c` (both absent at dd41b2c2e)
- `xml/fontes/xml_documentum.h` the real public header

## Why it matters

Anyone looking up how to read XML in rhubarb lands on a page that
sends them to missing files and tells them namespaces and DTDs are
unsupported, which is the opposite of the truth; both links are dead.

## Suggested fix

Regenerate the page for `xml/fontes/xml_documentum.h` (the consumer
API of about 20 functions), with the stated limits (non-validating,
UTF-8 only, no external entities, read-only) and the conformance
figures from xml/CLAUDE.md.

## How to verify

Every path the page links exists; the page's feature claims match
xml/CLAUDE.md and `xml_documentum.h`.
