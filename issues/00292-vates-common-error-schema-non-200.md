<!-- issue 00292 | source: tabularium 01M4GZPBGS7G1YWT4BHS6FG776 | written 2026-12-15 -->
# herbarium/vates: a common error schema (erratum) - judge non-200 responses against the envelope shape, do not press them all

slug: vates-common-error-schema-non-200
tabularium id: 01M4GZPBGS7G1YWT4BHS6FG776
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-09   last event: 2026-10-09
tags: herbarium, vates, norma, optchat
within: optchat + vates: an endless conversation (Taelin's OptChat) in C89 on metered API credits (parcatum, parked)

## Description
Today _iudex_anthropic (lib/vates.c) presses [i.e. captures into the
herbarium as a specimen] every status != 200 ('unexpected status');
optchat will see 429/529 in ordinary use and will fill the stack.
Anthropic has one error envelope across all endpoints: {type:"error",
error:{type, message}, request_id?}. Proposal: a norma [schema]
'erratum' [error] (per host, not per endpoint) that the judge applies to
non-200 - a known shape = not pressed, an unknown one = pressed.
Related (not to be built yet, YAGNI): (1) SSE streaming = another
norma, the discriminator in the events' 'type'; (2) another endpoint
(count_tokens, models, batches) -> a bin/norma '-via /v1/messages'
filter (the endpoint is already in the specimen metadata,
lib/herbarium.c:338) or the endpoint in the kind key. The full shape
key = host x method+endpoint x status class x streaming; today host =
the stack, status = a CLI filter, endpoint = implicit (vates calls one
endpoint). Arose in the conversation of 2026-10-09 (Fran: 'schema keyed
to endpoints?').

## Notes
(none)

## Original (Latin)
titulus: herbarium/vates: norma erroris communis (erratum) - responsa non-200 contra figuram involucri iudicare, non omnia premere

corpus: Hodie _iudex_anthropic (lib/vates.c) omne status != 200 premit ('status inexspectatus'); optchat 429/529 in usu ordinario videbit et acervum implebit. Anthropic involucrum erroris unum habet per omnes vias: {type:"error", error:{type, message}, request_id?}. Propositum: norma 'erratum' (per hospitem, non per viam) quam iudex in non-200 applicat - figura nota = non premitur, ignota = premitur. Cognata (nondum aedificanda, YAGNI): (1) streaming SSE = norma altera, discrimen in 'type' eventuum; (2) via altera (count_tokens, models, batches) -> bin/norma '-via /v1/messages' filtrum (via iam in metadatis speciminis, lib/herbarium.c:338) aut via in clave generis. Clavis plena figurae = hospes x methodus+via x classis status x streaming; hodie hospes = acervus, status = filtrum CLI, via = implicita (vates unam viam vocat). Ortum colloquio 2026-10-09 (Franus: 'schema keyed to endpoints?').

## Audit (2026-12-15)
verdict: still valid
evidence: lib/vates.c:1305-1307 still presses every non-200: `si
  (responsum->status != CC)` ... "status inexspectatus: %u". No
  'erratum' norma; the only norma file is lib/vates_responsum.norma.
suggest: keep
