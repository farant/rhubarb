<!-- issue 00446 | source: tabularium 01M5AQR3GK340HY1EDGKEWKVNA | written 2026-12-15 -->
# Remote MCP server with OAuth for Claude (web, Desktop, mobile): the household-finance app first, Lunch Money as the second step

slug: remote-mcp-oauth-finance-app
tabularium id: 01M5AQR3GK340HY1EDGKEWKVNA
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-20
tags: mcp, oauth, remotus, hospitium, lunch-money, nummaria, smaragda,
  fiducia
within: family mcp server (status not given)
relates to [respondet-ad, answers to]:
  - this answers "Online forum: Amanda + MCP OAuth on mobile"
    (parcatum, parked)
  - answered by "Money library (C89): how to represent an amount -
    s64 with an exponent and a currency, or a bignum for crypto;
    rounding modes; splitting without losing cents" (clausum, closed)
  - answered by "General identity components (persons, credentials,
    invitations, OAuth client, sealed values + key store, sealed
    volume; admissio with userinfo): a thin accounts layer for apps;
    to decide whether house-wide or per app" (apertum, open)

## Description
Fran, 2026-10-19 (while the merge of the quarta [fourth worktree] was
running): a house MCP server on top of hospitium v3 [the house web
server] in smaragda, reachable through OAuth from Claude (claude.ai,
Desktop, mobile: the same infrastructure, egress 160.79.104.0/21).
ORDER FROM FRAN: first the whole MCP layer plus our own
finance/budgeting app (deployed, reachable through Claude), THEN Lunch
Money as the second step. A house C89 money library is proposed (see
the design question). This continues the note of 2026-08-03: 'OAuth
MCP from a VPS -> a finance/budgeting MCP is the driving need'.

LUNCH MONEY (researched 10-19): API v2 (OpenAPI 3.0.2 spec v2.11.1 at
https://lunchmoney.dev/v2/openapi, YAML about 500 KB), base
https://api.lunchmoney.dev/v2, ONLY personal tokens (Authorization:
Bearer), NO third-party OAuth. So our server is itself the
authorization server, and the LM token is a server secret (a raw file,
mode 0600, as for oceanus [the house DigitalOcean client]). About 65
routes: me, summary, categories, tags, transactions (CRUD + group +
split + attachments), manual_accounts, plaid_accounts (+fetch),
crypto, balance_history, recurring_items, budgets. Limit 100 requests
per minute per IP, 429 + Retry-After. Mock: mock.lunchmoney.dev/v2.
Amounts as strings (guide 'Amounts & Balances').

GAPS IN THE HOUSE (in order of what blocks what):
1. LINUX TRUST [fiducia, the certificate trust store]:
   lib/fiducia_posix.c refuses everything (NONDUM, not yet), so
   neither api.lunchmoney.dev nor Claude's CIMD [client ID metadata
   document] can be read from a droplet. fiducia_linux:
   /etc/ssl/certs/ca-certificates.crt -> BearSSL trust anchors
   (br_pem_decoder + x509_minimal). A PREREQUISITE of everything.
2. NO SHARED MCP LIBRARY: initialize/tools/list/tools/call written by
   hand twice (officina/instrumenta/legatus.c,
   gesta/fontes/tabularium.c). Core: a tool table with inputSchema,
   results with isError; transports beneath (stdio via tabellarius
   lines; HTTP new).
3. STREAMABLE HTTP TRANSPORT over hospitium: POST /mcp, JSON response
   (SSE not needed), 202 for notifications, 405 for GET/DELETE,
   Origin, MCP-Protocol-Version. TWO ERAS: spec 2026-07-28 removed
   initialize and sessions (_meta per request, mirrored headers
   Mcp-Method/Mcp-Name, -32020 HeaderMismatch); Claude's docs still
   cite 2025-11-25 (auth 03-26/06-18). So the initialize era FIRST,
   then the new era on the same core.
4. OAUTH 2.1 SERVER: /.well-known/oauth-protected-resource (RFC 9728;
   resource = the URL exactly as entered in Claude; only
   authorization_servers[0] is read),
   /.well-known/oauth-authorization-server (RFC 8414: S256,
   token_endpoint_auth_methods 'none',
   client_id_metadata_document_supported,
   authorization_response_iss_parameter_supported, offline_access),
   401 + WWW-Authenticate Bearer resource_metadata/scope (Claude starts
   sign-in ONLY on a 401), /authorize (consent through custodia [the
   house login guard]; exact redirect
   https://claude.ai/api/mcp/auth_callback + loopback on any port for
   Claude Code; code single-use, short-lived, bound to PKCE and
   resource; iss returned), /token (form-urlencoded, under 10 s; S256
   verifier; opaque tokens stored as digests in volumen [the house
   file store], audience-bound; refresh rotated; invalid_grant),
   client identity: DCR (/register JSON) first, CIMD second (beware
   SSRF; needs gap 1) (spec 2026-07-28 deprecates DCR). 403
   insufficient_scope for the write scope.
5. PRIMITIVES: base64url without padding (base64.h has only the
   standard alphabet); an optional YAML reader (schemas can be written
   by hand).
6. LUNCH MONEY CLIENT: typed, on top of http + json, a local rate
   limiter + Retry-After, exact decimal money.
7. SECRET + DEPLOY: the LM token never in logs or errors; a subdomain
   via oceanus, an nginx template.

SOURCES: https://claude.com/docs/connectors/building/authentication,
https://modelcontextprotocol.io/specification/2026-07-28/basic/authorization,
.../basic/transports/streamable-http,
https://lunchmoney.dev/v2/rate-limits

## Notes
- 2026-10-20: SUB-PROJECT B (mcp-remotus) COMPLETE AND LIVE at
  https://exemplar.golden.earth/mcp; spec
  project-specs/mcp-remotus-spec.md (IMPLETUM, fulfilled), plan
  ...-plan.md T1-T9 (R1-R20), commits e3259969..09a88e65 plus the T9
  closure in quarta (not yet in main). Gaps 2-5 of the list above are
  CLOSED: lib/mcp_servus (core + stdio), lib/mcp_servus_http
  (Streamable HTTP, 401/403, PRM, version 2026 -> 400 -32022, to which
  both Claude Code AND claude.ai fall back), lib/admissio (RFC 8414,
  DCR gated/pruned, consent, PKCE, rotation, revocation of the token
  family, digested tokens), base64url. Fran connected through
  claude.ai, read notes and added some; Claude Code tested locally.
  Remaining: gap 1 (fiducia_linux) and gap 6 (Lunch Money client) =
  sub-project D; the finance app = C (before it: identity components
  ...MK0, question ...XWG). To watch live: Amanda, live revocation,
  refresh after an hour.

## Original (Latin)
titulus: Servus MCP remotus cum OAuth pro Claudio (web/Desktop/mobilis): app nummaria primum, Lunch Money secundo gradu

corpus:
Franus 2026-10-19 (dum fusio quartae currit): servus MCP domus super hospitium v3 in smaragda, per OAuth a Claudio (claude.ai, Desktop, mobilis - eadem infrastructura, egressus 160.79.104.0/21) accessibilis. ORDO A FRANO: primum strata MCP tota + app nummaria/budgeting propria (deploy, accessio per Claudium), DEINDE Lunch Money ut gradus secundus. Bibliotheca pecuniae C89 propria proposita (vide quaestionem consilii). Continuat notam 2026-08-03 'OAuth MCP e VPS -> nummarium/budgeting MCP = necessitas pellens'.

LUNCH MONEY (investigatum 10-19): API v2 (spec OpenAPI 3.0.2 v2.11.1 ad https://lunchmoney.dev/v2/openapi, YAML ~500 KB), basis https://api.lunchmoney.dev/v2, SOLUM tesserae personales (Authorization: Bearer), NULLUM OAuth tertiis - ergo servus noster ipse server auctorizationis est, tessera LM secretum servi (cruda 0600, ut oceanus). ~65 viae: me, summary, categories, tags, transactions (CRUD + group + split + attachments), manual_accounts, plaid_accounts (+fetch), crypto, balance_history, recurring_items, budgets. Limes 100 petitiones/min per IP, 429 + Retry-After. Mock: mock.lunchmoney.dev/v2. Pecuniae ut chordae (guide 'Amounts & Balances').

LACUNAE DOMUS (ordine impedimenti):
1. FIDUCIA LINUX: lib/fiducia_posix.c omnia recusat (NONDUM) - nec api.lunchmoney.dev nec CIMD Claudii ex droplet legi possunt. fiducia_linux: /etc/ssl/certs/ca-certificates.crt -> ancorae BearSSL (br_pem_decoder + x509_minimal). PRAEREQUISITUM omnium.
2. BIBLIOTHECA MCP COMMUNIS nulla: initialize/tools/list/tools/call bis manu scripta (officina/instrumenta/legatus.c, gesta/fontes/tabularium.c). Nucleus: tabula instrumentorum cum inputSchema, resultata cum isError; vecturae subter (stdio per tabellarius lineas; HTTP novum).
3. VECTURA STREAMABLE HTTP super hospitium: POST /mcp, responsum JSON (SSE non necessarium), 202 pro nuntiationibus, 405 GET/DELETE, Origo, MCP-Protocol-Version. AERAE DUAE: spec 2026-07-28 initialize et sessiones delevit (_meta per petitionem, capita Mcp-Method/Mcp-Name speculata, -32020 HeaderMismatch); documenta Claudii adhuc 2025-11-25 citant (auth 03-26/06-18) - aera initialize PRIMUM, aera nova super eundem nucleum.
4. SERVER OAUTH 2.1: /.well-known/oauth-protected-resource (RFC 9728; resource = URL exacte ut in Claudio, authorization_servers[0] solum legitur), /.well-known/oauth-authorization-server (RFC 8414: S256, token_endpoint_auth_methods 'none', client_id_metadata_document_supported, authorization_response_iss_parameter_supported, offline_access), 401 + WWW-Authenticate Bearer resource_metadata/scope (Claudius signum SOLUM in 401 incipit), /authorize (consensus per custodia; redirect exactus https://claude.ai/api/mcp/auth_callback + loopback quolibet portu pro Claude Code; codex semel, brevis, PKCE + resource ligatus; iss redditur), /token (form-urlencoded, <10 s; verifier S256; tesserae opacae ut digesta in volumen, audientia ligata; refresh rotatum; invalid_grant), identitas clientis: DCR (/register JSON) primum, CIMD (SSRF cavendum, eget 1) secundo (spec 2026-07-28 DCR deprecat). 403 insufficient_scope pro scopo scriptionis.
5. PRIMITIVA: base64url sine impletione (base64.h solum norma); lector YAML optionalis (schemata manu scribi possunt).
6. CLIENS LUNCH MONEY: typatus super http + json, limitator localis + Retry-After, pecunia decimalis accurata.
7. SECRETUM + DEPLOY: tessera LM numquam in actis/erroribus; subdominium per oceanus, exemplar nginx.

FONTES: https://claude.com/docs/connectors/building/authentication, https://modelcontextprotocol.io/specification/2026-07-28/basic/authorization, .../basic/transports/streamable-http, https://lunchmoney.dev/v2/rate-limits

## Audit (2026-12-15)
verdict: partly done
evidence: gaps 2-5 are closed per the 2026-10-20 note, and the files
  exist: lib/mcp_servus.c, lib/mcp_servus_http.c,
  lib/mcp_servus_canalis.c, lib/admissio.c. Gap 1 looks closed too:
  lib/fiducia_posix.c no longer refuses everything; it reads
  /etc/ssl/certs/ca-certificates.crt (lines 23, 118), and
  tools/linux/fiducia_vivum.sh exists. Gap 6: no Lunch Money client
  found (the only lib/include files mentioning lunchmoney are
  lib/pecunia.c, its .stml and worklog, and include/pecunia.h, which
  is the money library). The household-finance app (sub-project C)
  was not looked for beyond that.
suggest: rewrite (narrow to what remains: the Lunch Money client and
  the finance app; record gaps 1-5 as done)
