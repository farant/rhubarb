<!-- issue 00878 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# vicipaedia fetches articles from Wikimedia's deprecated rest_v1 endpoint

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/vicipaedia.c (used by lib/navigator_petitio.c)
platforms: all
found by: inventory/out/L13.md, section navigator_petitio (Notes); unit summary item 5

## What is wrong
The navigator (vicus's article reader) fetches Wikipedia articles
through vicipaedia, whose source path is `/api/rest_v1/page/html/`.
Its own worklog records that rest_v1 is on Wikimedia's deprecation
path and already answers some requests with a redirect to the new
MediaWiki REST API (`/w/rest.php/v1/page/<T>/html`), and that
switching is "a one-line change when we choose to". Nothing schedules
the switch.

## Where
- `lib/vicipaedia.c:1496` `#define VIA_FONTIS   "/api/rest_v1/page/html/"`
- `lib/vicipaedia.c:1499` `#define VIA_REST     "/w/rest.php/v1/page/"`
- `lib/navigator_petitio.worklog.md:22-23` "rest_v1 is on Wikimedia's deprecation path; switching url_fontis to rest.php is a one-line change when we choose to."

## Why it matters
When Wikimedia retires rest_v1, every fetch in the navigator fails at
once, with no warning in the house. The fix is cheap now and the
canonicalization already understands both paths.

## Suggested fix
Point `VIA_FONTIS` (url_fontis) at rest.php, keep accepting rest_v1
paths when canonicalizing saved URLs, and adjust the scripted-server
test.

## How to verify
The navigator_petitio test passes with the new path; a live fetch
(worklog's Thomas_Aquinas case) gives the same fingerprint.
