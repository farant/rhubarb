<!-- issue 00565 | source: tabularium 01M6ACJWH2ZAZKG9PMXDQ9XD55 | written 2026-12-15 -->
# http2: small review findings (10, deferred)

slug: http2-deferred-review-findings
tabularium id: 01M6ACJWH2ZAZKG9PMXDQ9XD55
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-01   last event: 2026-11-01
tags: http2, recensio, minora
born from (natum-de): decision "http2 stage I FULFILLED: our own
  HTTP/2 client (hpack, frames, sans-IO connection, ALPN, nexus) -
  APNs sandbox BadDeviceToken"

## Description
Final fable review 2026-10-31, quarta branch (lib/http2.c,
lib/http2_nexus.c, lib/hpack.c, lib/apns.c). None of these concern the
APNs CLI; they should be looked at before a long-running push service:
#3 frames on idle streams (never sent) are accepted as open - should be
   PROTOCOL_ERROR (hostile server only).
#4 an interrupted CONTINUATION sequence: a frame the code judges a
   'stream error' -> RST, not a connection PROTOCOL_ERROR (move
   in_capitibus, "in headers", above !j->bona, "not good").
#5 the connection's idle timeout counts only bytes received (a large
   slow send gets killed).
#6 [FIXED along with the big #1].
#7 a request with headers over ~250 KiB blocks the tail header (refuse
   it in http2_petere, the request call).
#8 response frame shapes not judged: DATA before HEADERS; final
   HEADERS without :status -> success with status 0.
#9 hpack_huffman_legere (Huffman read) n*8/5 wraps around above 2^28
   (unreachable through http2).
#10 the apns configuration accepts a port with non-digits.
#11 O(n) lookups (the connection's requests, the encoder table).
#12 http2.h should say that events must be drained between
   http2_recipere (receive) calls.

## Notes
(none)

## Original (Latin)
titulus: http2 minora recensionis (X, dilata)

corpus: Recensio finalis fable 2026-10-31, ramus quarta (lib/http2.c, lib/http2_nexus.c, lib/hpack.c, lib/apns.c). Nullum ad APNs CLI pertinet; ante servitium push diuturnum inspicienda:
#3 formae in rivis exspectantibus (numquam missis) acceptae ut aperti - debet PROTOCOL_ERROR (servus hostilis solum).
#4 series CONTINUATION interrupta forma quam codex 'errorem rivi' iudicat -> RST, non PROTOCOL_ERROR connexionis (in_capitibus supra !j->bona movere).
#5 tempus otii nexus solum octetos receptos numerat (missio magna lenta necatur).
#6 [FIXUM cum magno I].
#7 petitio cum capitibus > ~250 KiB caput caudae obstruit (in http2_petere recusare).
#8 forma responsi non iudicata: DATA ante HEADERS; HEADERS finalia sine :status -> successus status 0.
#9 hpack_huffman_legere n*8/5 supra 2^28 circumvolvitur (per http2 inattingibile).
#10 apns configuratio portum cum non-cifris accipit.
#11 quaesitiones O(n) (petitiones nexus, tabula codificatoris).
#12 http2.h dicat eventus inter http2_recipere vocationes exhauriendos.

## Audit (2026-12-15)
verdict: still valid (#9 and #10 checked; others not)
evidence: since 2026-11-01 lib/http2.c, lib/http2_nexus.c, lib/hpack.c
  and include/http2.h were touched only by include-order and wall-clock
  commits (850eb31ab, 0520e1d55); lib/apns.c by 10a5e578a (apns_mittens).
  #10: lib/apns.c:95-103 adds port characters as digits with no check.
  #9: lib/hpack.c ~333 still computes n * VIII / V.
suggest: keep
