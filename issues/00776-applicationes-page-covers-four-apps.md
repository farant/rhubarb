<!-- issue 00776 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# applicationes.html describes 'the four applications in apps/'; apps/ has 9 programs and 17 manifest apps

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/applicationes.html
platforms: documentation
found by: audits/2026-12-15/inventory/out/D14.md, section forum (Notes) and Unit summary item 1

## What is wrong

The page's subtitle and text speak of four applications (forum, villa,
mensor, pictor). apps/ now holds nine compiled programs (adding vicus,
scriba, terminale, exemplar, quaestio) and seventeen manifest apps
(organum.stml side panels hosted by vicus). None of those is described
there.

## Where

- `docs/bibliothecae/applicationes.html:13` `<p class="subtitulus">The four applications in apps/</p>`
- `docs/bibliothecae/applicationes.html:16` `a person. Three of the four are ...`
- `docs/bibliothecae/applicationes.html:19` `All four share two habits. ...`

## Why it matters

The one page meant to orient a reader in apps/ covers less than a
fifth of it, and says nothing of vicus, the hub of the GUI work.

## Suggested fix

Extend the page with a section per compiled program and a table of
the manifest apps (name, body file, what it shows), or split it.

## How to verify

Every directory under apps/ is named on the page.
