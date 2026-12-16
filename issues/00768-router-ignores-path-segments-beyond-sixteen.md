<!-- issue 00768 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# router drops request path segments beyond sixteen, so a longer path can match a shorter route

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/router.c (HTTP path matching, used by lib/hospitium.c)
platforms: all
found by: inventory/out/L17.md, router Notes and Unit summary finding 1

## What is wrong
`_parse_request_via` (the function that splits an incoming request
path into segments) stops after `ROUTER_SEGMENTA_MAXIMA` (16)
segments and returns 16, silently dropping the rest of the path.
Matching then compares only segment counts and the first 16 segments.
So a request `/a/b/.../p/q` with 17 or more segments is treated as
its first 16 and can match a 16-segment route (including one ending
in a `:param`). The route parser `_parse_via` has the same loop, so
a route registered with more than 16 segments is also silently cut.

## Where
- `include/router.h:42` `#define ROUTER_SEGMENTA_MAXIMA  XVI    /* 16 path segments maximum */`
- `lib/router.c:200` `    dum (p < via_end && numerus < max_segmenta)` (request path; the loop ends with the path unread and the count is returned as if complete)
- `lib/router.c:133` `    dum (*p && numerus < max_segmenta)` (route pattern, same truncation)
- `lib/router.c:247` `    si (routa->segmenta_numerus != req_numerus)` (the only length check)
- `lib/hospitium.c:1017` `    routa = router_matching(h->router, methodus_efficax, petitio->via,` (the HTTP server feeds client paths in)

## Why it matters
A client-chosen path reaches a handler it does not name: the handler
sees a parameter or route that is not what was requested. For a server
that ships files or acts on ids this is a correctness and possibly an
access-control hazard. Nothing reports that the path was too long.

## Suggested fix
In `_parse_request_via`, if the loop stops with `p < via_end` and
non-slash bytes remain, return -1 (or a distinct "too long" value) and
have `router_matching` report no match (404). Do the same in
`_parse_via` so `router_adicere` refuses a route that is too long.

## How to verify
Add a test in probationes/probatio_router.c: register a route of 16
segments ending in `:x`, request the same path with a 17th segment
appended, and expect no match; register a 17-segment route and expect
`router_adicere` to fail.
