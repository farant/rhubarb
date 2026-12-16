<!-- issue 00462 | source: tabularium 01M5BG6Y5BA4ZFQE3J8TR60XY8 | written 2026-12-15 -->
# html round trip broken: emit(parse(x)) != x for a mutated input

slug: html-round-trip-breaks-mutated-input
tabularium id: 01M5BG6Y5BA4ZFQE3J8TR60XY8
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-20   last event: 2026-10-20
tags: html, materia, rotundatio, totalitas, audit, bibliotheca
within: library audit 2026-10-18: confirmed bugs (critical + high) -
  probes in build/sonda/, full report in the artifact (parked work,
  parked)

## Description

The html round trip is broken: emit(parse(x)) != x for a mutated input
(same length, bytes from 297 on in a different order) - the promise
'emission == source for EVERY input' fails; probe
probationes/fixa/sondae_auditus/html_rotunda.c (780 bytes).

Found 2026-10-19 in the commit credo memoria T2:
probatio_html_totalitas read its mutation corpus from LIVE files
(among them briar's golden facies [faces]). The golden files were
regenerated with the credo closure (+2 lines memoria_processus) ->
the fixed mutation seeds (seed 3 over fragmenta.html) produce a new
input for which html_arbor_parsare + materia_scribere_nodum (bare
mode, HTML_REGISTRUM) return text of the SAME length but DIFFERENT from
byte 297 on (the order of content is changed: after
'<section ... id=regio-63>' the emission loses
'\n<pre class=fr-c><code>' and puts '<spanoclass=...' taken from
elsewhere). Minimal input (ddmin by lines): 780 bytes, blocks of
<pre><code><span..> with corrupted delimiters (0x9f in an attribute
value, '<\x90n', '</s{an>', '\xa1a' for '<a' etc). Similar small inputs
round-trip - a longer context is needed. Repro:
./tools/sonda.sh -nudus probationes/fixa/sondae_auditus/html_rotunda.c
[path] (minimal by default; html_rotunda_plena.html = the whole input
of 15 thousand). Fran's decision: the totality corpus DECOUPLED from
the live golden files (frozen copies
probationes/fixa/html/briar_facies_*_2026-10-19.html), the bug parked
here, to be repaired with the other library bugs (audit). When it is
repaired: add the minimal input as a fixed case in
probatio_html_totalitas (red before, green after), delete the probe.

## Notes

(none)

## Original (Latin)

titulus: html rotundatio fracta: emit(parse(x)) != x pro initu mutato (longitudo eadem, octeti ex CCXCVII ordine diverso) - promissum 'emissio == fons pro OMNI initu' fallit; sonda probationes/fixa/sondae_auditus/html_rotunda.c (DCCLXXX octeti)

corpus: Inventum 2026-10-19 in commissione credo memoria T2: probatio_html_totalitas corpus mutationum ex plagulis VIVIS legebat (inter alia aurea briar facies). Aurea cum clausura credo regenerata (+II lineae memoria_processus) -> semina mutationum fixa (semen III super fragmenta.html) initum novum gignunt cui html_arbor_parsare + materia_scribere_nodum (consilium nudum, HTML_REGISTRUM) textum EIUSDEM longitudinis sed ab octeto CCXCVII DIVERSUM reddunt (ordo contenti mutatus: post '<section ... id=regio-63>' emissio '\n<pre class=fr-c><code>' amittit et '<spanoclass=...' alibi sumptum ponit). Initus minimus (ddmin per lineas): DCCLXXX octeti, bloci <pre><code><span..> cum delimitatoribus corruptis (0x9f in valore attributi, '<\x90n', '</s{an>', '\xa1a' pro '<a' etc). Inputa parva similia rotundantur - contextus longior necessarius. Repro: ./tools/sonda.sh -nudus probationes/fixa/sondae_auditus/html_rotunda.c [via] (minima ordinaria; html_rotunda_plena.html = initus totus XV milium). Decisio Frani: corpus totalitatis ab aureis vivis DECOUPLATUM (copiae congelatae probationes/fixa/html/briar_facies_*_2026-10-19.html), vitium hic parcatum, reparandum cum ceteris vitiis bibliothecarum (audit). Cum reparatur: initum minimum ut casum fixum in probatio_html_totalitas addere (rubrum ante, viride post), sondam delere.

## Audit (2026-12-15)
verdict: still valid (not run)
evidence: the probe and inputs still exist:
  probationes/fixa/sondae_auditus/html_rotunda.c,
  html_rotunda_minima.html (780 B), html_rotunda_plena.html (15344 B).
  The decoupling is done: html/probationes/probatio_html_totalitas.c
  lines 61-68 read the frozen briar_facies_*_2026-10-19.html copies;
  probationes/fixa/html/FONTES.md:40-50 explains it and names this
  park. No fixed minimal case added to probatio_html_totalitas (the
  closing step) - so presumably unfixed; the probe was not run.
suggest: keep
