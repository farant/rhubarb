<!-- issue 00115 | source: tabularium 01KZWKAC1S4E05QDBSSH2M28RT | written 2026-12-15 -->
# The http.c client ignores Content-Length and reads until the connection closes

slug: http-client-ignores-content-length
tabularium id: 01KZWKAC1S4E05QDBSSH2M28RT
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-13   last event: 2026-09-27
tags: (none recorded; see the record note below)
within: none
blocked by / blocks / follows / relates to: none

Record note: the stored body ends with a stray `</corpus>` and a
`<parameter name="tags">` fragment holding "http,tcp,manus,cliens",
and the tags field is null: the tags were evidently swallowed into the
body when the ticket was filed.

## Description
FOUND while manus was being built (2026-08-13): not the cause of a
fault, but a real limit.

The client's receive loop in lib/http.c ends like this:

    fac { n = tcp_recipere(...); ... } dum (n > 0);

[a do { ... } while (n > 0) loop.] That is: it reads UNTIL THE
CONNECTION CLOSES. Content-Length is ignored entirely, as is the end
of a 'chunked' body.

WHY IT DOES NOT BITE TODAY: _construere_petitio ALWAYS sends
'Connection: close' (no condition). So every well-behaved server
closes, and the loop ends. Our own requests always come back.

WHY IT IS STILL A DEFECT:
- The client CANNOT use a PERSISTENT connection. HTTP/1.1 keeps it
  alive by default; so every request needs a new connection (in manus's
  polling loop that happens ten times over).
- A server that IGNORES 'Connection: close' (it is allowed to keep the
  connection alive if it wishes, especially through a proxy) will block
  our client until the full timeout. The symptom will be a 'timeout'
  against a healthy server: the worst kind, because it points the
  finger at the server.

REMEDY: after the headers are parsed, if Content-Length is present,
read that many body bytes and stop. If 'chunked', read by chunks.
Otherwise (as now) read until close.

CAUTION: lib/http.c is used by villa and others; the change deserves
its own test (a fixture with Content-Length + a fixture without).

NOT URGENT: nothing is broken today. But 'timeout against a healthy
server' is a fault that eats hours when it finally happens.

## Notes
- 2026-09-27: Part solved in efe5ddb4 (2026-09-26, lapide bugs
  015-016): Content-Length now JUDGES: a body shorter than promised =
  HTTP_ERROR_IO 'Corpus truncatum: Content-Length N, recepti M' [body
  truncated: Content-Length N, received M]; chunked without the final
  '0' = an error; HEAD / 1xx / 204 / 304 exempt. Reading until the
  connection closes REMAINS (the request always sends 'Connection:
  close', so it is legitimate); what is left = stop reading once
  Content-Length is met (needed only if keep-alive comes to the
  client). The real cause of the truncations was tls_recipere
  (WouldBlock 0 -> 'closed').

## Original (Latin)
titulus:

    http.c cliens Content-Length neglegit: legit donec connexio claudatur

corpus (exactly as stored):

INVENTUM dum manus aedificatur (2026-08-13), non causa vitii sed limes verus.

Gyrus receptionis clientis in lib/http.c terminatur sic:

    fac { n = tcp_recipere(...); ... } dum (n > 0);

Id est: legit DONEC CONNEXIO CLAUDATUR. Content-Length prorsus neglegitur, sicut et corporis terminus 'chunked'.

CUR HODIE NON MORDET: _construere_petitio 'Connection: close' SEMPER mittit (nulla condicione). Ergo servus quisque morem gerens claudit, et gyrus terminatur. Petitiones nostrae ipsae semper redeunt.

CUR TAMEN VITIUM EST:
- Cliens connexione PERSISTENTI uti NON POTEST. HTTP/1.1 ex more vivam servat; ergo quaeque petitio nexum novum poscit (in ansa pulsationis manus id decies fit).
- Servus qui 'Connection: close' NEGLEGIT (licitum ei est vivam servare si vult, praesertim per procuratorem) clientem nostrum usque ad terminum plenum obstruet. Symptoma erit 'timeout' contra servum sanum - genus pessimum, quia in servum digitum intendit.

REMEDIUM: post capita parsata, si Content-Length adest, ad tot octetos corporis lege et desine. Si 'chunked', per frusta. Aliter (ut nunc) usque ad clausuram.

CAVE: lib/http.c a villa et aliis adhibetur; mutatio probationem propriam meretur (fixum cum Content-Length + fixum sine).

NON URGET: nihil hodie fractum est. Sed 'terminus contra servum sanum' vitium est quod horas edit cum tandem accidat.</corpus>
<parameter name="tags">http,tcp,manus,cliens

## Audit (2026-12-15)
verdict: partly done
evidence: http_exsequi (lib/http.c:1328) still reads with
  fac { ... } dum (n > 0); at lib/http.c:1379-1418, i.e. until the
  connection closes, and _construere_petitio still always sends
  'Connection: close' (lib/http.c:455-456). The truncation check from
  the 2026-09-27 note is present (lib/http.c:1197-1210, 'Corpus
  truncatum: Content-Length'). Separately, an incremental response
  reader now exists (lib/http.c:780-792, states LECTOR_LONGITUDO for
  Content-Length, LECTOR_CLAUSURA, and chunked states), but the main
  http_exsequi loop does not stop once Content-Length is met.
suggest: keep, narrowed to: make http_exsequi stop at Content-Length
  (perhaps by using the incremental reader); needed only if the client
  ever sends keep-alive
