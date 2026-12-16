<!-- issue 00471 | source: tabularium 01M5D2GHJ7WSH6P3RP54DKCQ2Z | written 2026-12-15 -->
# mcp-remotus: twelve minor findings left after the whole-branch review

slug: mcp-remote-twelve-minor-review-findings
tabularium id: 01M5D2GHJ7WSH6P3RP54DKCQ2Z
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-20   last event: 2026-10-20
tags: mcp-remotus, admissio, recensio, minora
within: family mcp server (region)

## Description

mcp-remotus [the remote MCP server]: 12 minor items after the review
of the whole branch (Origin order, DCR bounce, dead grants, DCR cap,
offline_access on the page, deferred slots, Retry-After, ...).

Review 2026-10-20 (e3259969^..09a88e65, 'ready with fixes', no
Critical); the three Important ones were fixed in the fix pass. Minor
items DEFERRED (indexes in project-specs/mcp-remotus-plan.md
'Whole-branch review'):
(1) the consent POST judges Origin after the parameters;
(2) open DCR [dynamic client registration]: a visitor who is not signed
    in is redirected to an attacker's registered URI with error= -
    judge redirects after sign-in;
(3) grants never expire, and /applicationes [applications] fills with
    dead 'Claude' entries (one per new connection) - prune grants
    without live tokens; client pruning ignores revoked ones;
(4) DCR without a cap on redirect_uris / body size (8 / 8 KB);
(5) offline_access has no line on the consent page;
(6) a deferred MCP call that is never answered holds its slot and
    piscina [arena] (no consumer in B);
(7) 429 without Retry-After;
(8) an acts line of unknown version skips the verified user;
(9) a huge page -> signed overflow in notas_enumerare [list notes];
(10) a SQLite write on every /mcp (usus_ultimus_ms [last used]) -
     throttle to 60 s;
(11) missing response_type -> invalid_request (RFC);
(12) the default base built by sprintf without a limit from -hospes
     [host].
(3) will be felt the most - before the nummaria [finance] app.

## Notes

(none)

## Original (Latin)

titulus: mcp-remotus: XII minora post recensionem totius rami (Origo ordine, rebotum DCR, concessiones mortuae, tectum DCR, offline_access in pagina, loci dilati, Retry-After, ...)

corpus: Recensio 2026-10-20 (e3259969^..09a88e65, 'ready with fixes', nullum Critical); tria Important in passu emendationis fixa. Minora DILATA (indices in project-specs/mcp-remotus-plan.md 'Whole-branch review'): (1) POST consensus Originem post parametra iudicat; (2) DCR apertum: visitator non intratus ad URI registratam hostis cum error= redirigitur - iudicia redirectionis post intrationem; (3) concessiones numquam expirant, /applicationes 'Claude' mortuis impletur (una per connexionem novam) - concessiones sine tesseris vivis putare, putatio clientium revocatas ignoret; (4) DCR sine tecto redirect_uris / corporis (VIII / VIII KB); (5) offline_access sine linea in pagina consensus; (6) vocatio MCP dilata numquam responsa locum et piscinam tenet (nullus consumptor in B); (7) 429 sine Retry-After; (8) linea actorum versionis ignotae usorem verificatum omittit; (9) pagina immensa -> superfluxus signatus in notas_enumerare; (10) scriptura SQLite per omnem /mcp (usus_ultimus_ms) - LX s frenare; (11) response_type absens -> invalid_request (RFC); (12) basis ordinaria sprintf sine limite ex -hospes. (3) maxime sentietur - ante app nummariam.

## Audit (2026-12-15)
verdict: still valid (spot-checked only)
evidence: project-specs/mcp-remotus-plan.md:214 'Whole-branch review'
  section exists. Item (7): no 'Retry-After' in lib/admissio.c or
  apps/exemplar/*.c (it appears only in horreum and nundinae clients).
  Item (10): exemplar still records usus_ultimus_ms
  (exemplar_nucleus.c:844); throttling not checked. Other items not
  checked one by one.
suggest: keep; a later pass should tick the twelve items one by one.
