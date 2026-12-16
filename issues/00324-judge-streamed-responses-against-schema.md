<!-- issue 00324 | source: tabularium 01M4WESG4BBBG1Q08SQ7ZMWPWN | written 2026-12-15 -->
# Schema check for streamed responses: judge the assembled message (not raw SSE) against the vates_responsum schema

slug: judge-streamed-responses-against-schema
tabularium id: 01M4WESG4BBBG1Q08SQ7ZMWPWN
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-14   last event: 2026-10-14
tags: vates, norma, herbarium, rivus
within: (none)

## Description
quaestio-rivus [the streaming question] R5 (2026-10-14):
_iudex_anthropic returns "" for Content-Type text/event-stream, so
streams are now never pressed as novelties [new response shapes
recorded in the herbarium]. vates_mittere_rivum [vates, the model
client: send streaming] already assembles a message of the non-stream
form (_collectorem_finire) before _legere: there norma_iudicare [judge
against the norm] could be called on it and the novelty explicitly
pressed into the herbarium (herbarium_premere). The first capture of a
real stream (model opus-5-5) also answers AUDIENDA [things to be heard]
2 of the spec (real events).

## Notes
(none)

## Original (Latin)
titulus: norma pro responsis per rivum: nuntium congregatum (non SSE crudum) contra schema vates_responsum iudicare

corpus: quaestio-rivus R5 (2026-10-14): _iudex_anthropic "" reddit pro Content-Type text/event-stream - rivi nunc numquam ut novitates premuntur. vates_mittere_rivum nuntium formae non-rivi iam congregat (_collectorem_finire) ante _legere: ibi norma_iudicare super eum vocari posset et novitas herbario explicite premi (herbarium_premere). Captura prima rivi veri (exemplar opus-5-5) etiam AUDIENDA 2 spec respondet (eventa vera).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/vates.c:1294-1320 _iudex_anthropic still returns "" for
  Content-Type text/event-stream ('norma rivorum postea (spec V)').
  After a stream, _collectorem_finire (lib/vates.c:945) calls _legere
  with a local `novitas` (lines 1024-1025) that is then dropped; no
  call to herbarium_premere (lib/herbarium.c:714) exists anywhere in
  lib/vates.c. Read at dd41b2c2e, not run.
suggest: keep
