<!-- issue 00761 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# http_exsequi_cum_redirectionibus sends Authorization and Cookie to whatever host a redirect names

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/http.c (blocking HTTP/1.1 client)
platforms: all
found by: inventory/out/L09.md, sections http and http_vocatio, Notes
  (redirect rules differ; duplicated logic) and Unit summary finding 2

## What is wrong

`http_exsequi_cum_redirectionibus` (the blocking client's "execute and
follow redirects") builds each follow-up request by copying every
header of the ORIGINAL request except `Host`, whatever the new URL's
origin. A request carrying `Authorization` or `Cookie` that is
redirected to another host hands those credentials to that host.

The newer non-blocking client, `http_vocatio`, already does this
correctly (it drops `Authorization` and `Cookie` when the origin
changes, and turns 303, and 301/302 after a non-GET, into GET). The
two redirect policies have drifted apart; the blocking one is the
unsafe copy.

Further faults in the same function, all visible in the code:
- 303 See Other is not followed at all.
- On 301 and 302 the method is kept (a POST stays a POST) but the body
  is dropped, so the follow-up is a POST with no body.
- The new request is made with `http_petitio_creare`, so a timeout set
  on the original with `http_petitio_tempus_ponere` is lost.
- `_resolvere_url_relativum` treats any Location that contains `://`
  anywhere as absolute, so a relative `/login?next=https://x/` is sent
  to host `x`.

The house's own FAQ already says all this ("Not yet: it has no test and
no caller ... Authorization included, even to another host"), but no
issue tracks it and the header still offers the function without a
warning.

## Where

- `include/http.h:290` `/* Exsequi petitio cum sequendo redirectiones
  (301, 302, 307, 308)` (no caveat)
- `lib/http.c:2013-2017` the status test: 301, 302, 307, 308 only
- `lib/http.c:2041-2042` `nova_petitio = http_petitio_creare(piscina,
  petitio->methodus, nova_url);` (method kept, timeout not copied)
- `lib/http.c:2049-2059` `/* Copiare capita originales (excepto Host) */`
  copying every header but Host
- `lib/http.c:2061-2065` body kept only for 307/308
- `lib/http.c:1866-1872` `/* Casus 1: URL absolutum (continet "://") */`
  scanning the whole Location for `://`
- `lib/http_vocatio.c:503-551` the correct policy (303, method change,
  `!origo_eadem && ... "Authorization" ... "Cookie"`)
- `docs/faq.html:839` the FAQ answer describing these faults

## Why it matters

There is no caller in lib/ or tools/ today (only audit probes under
probationes/fixa/sondae_auditus/), so nothing leaks now. But it is a
public function in the house's main HTTP header, named as the obvious
way to follow redirects, and the first caller that sends a bearer token
through it will leak it to any host a server redirects to.

## Suggested fix

Either remove the function (callers can use `http_vocatio`, or handle
3xx themselves with `http_exsequi`, as the FAQ advises), or make it
share one redirect policy with `http_vocatio`: drop `Authorization`,
`Cookie` and `Proxy-Authorization` across origins, follow 303, turn
301/302 after non-GET and 303 into GET without a body, copy the
timeout, and decide "absolute" only by a scheme at the start of the
Location. Add a test for each rule.

## How to verify

Two local servers on different ports: the first answers 302 with
Location pointing to the second; send a request with `Authorization:
Bearer x`. Today the second server receives the header; after the fix
it must not. Add cases for 303, POST-then-301, a relative Location
containing `://` in its query, and a timeout surviving the redirect.
