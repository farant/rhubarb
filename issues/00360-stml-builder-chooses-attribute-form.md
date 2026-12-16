<!-- issue 00360 | source: tabularium 01M5632WXV7WMM451PV8F149VW | written 2026-12-15 -->
# stml: a writer-builder that picks the attribute form itself (raw inline, or <@a=> if the value has '"' or is long)

slug: stml-builder-chooses-attribute-form
tabularium id: 01M5632WXV7WMM451PV8F149VW
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-17   last event: 2026-10-17 (linked notes later)
tags: (none)
within: (none)
blocked by / blocks / follows / relates to:
  - answered by note: "imago_photographica T7: a second case -
    stml_attributum_addere with '"' writes a broken document; the
    record works around it with %XX"
  - answered by note: "stml: a value with '"' is now <@titulus=>
    (d2d1ca1cd) - wanted item partly fulfilled, the long value remains"

## Description
Fran 2026-10-17 (consilium S5c1): inline attribute values are RAW ('"'
cannot be represented); the attribute element <@a=>..</> is text
(entities resolved, '"' allowed; stml-reference section 5.3).
Hand-made writers (pythonica _consilium_formae, tools that compose
plan/build documents) have to choose the form themselves and get it
wrong (silva.py already refuses '"').

Wanted: an STML builder (in C, with a thin Python door) that writes an
attribute inline if it is safe, otherwise as an attribute element, and
escapes the text - so that no hand-written writer has to look after
quoting.

First consumer: the plan documents (S5c2, commands with 'sh -c').

## Notes
(none)

## Original (Latin)
titulus: stml: aedificator scriptoris qui formam attributi sponte
eligit (inline crudum aut <@a=> si '"' aut valor longus)

corpus: Franus 2026-10-17 (consilium S5c1): valores attributorum
inline CRUDI sunt ('"' irrepraesentabilis), elementum attributi
<@a=>..</> textus est (entia soluta, '"' licet; stml-reference par.
5.3). Scriptores manu facti (pythonica _consilium_formae, tools qui
documenta consilii/aedificationis componunt) formam ipsi eligere
debent et errant (silva.py iam '"' recusat). Desideratum: aedificator
STML (C, cum ianua pythonica tenui) qui attributum scribit inline si
tutum, aliter ut elementum attributi, et textum effugit - nemo
scriptor manu citationes curat. Consumptor primus: documenta consilii
(S5c2, mandata cum 'sh -c').

## Audit (2026-12-15)
verdict: partly done
evidence: commit d2d1ca1cd (2026-12-03): "stml: stml_attributum_addere
  (_chorda) valorem cum '\"' in forma elementi attributi <@titulus=>
  ponit" [a value containing '"' is now written as an attribute
  element]. Long values are not handled (per the linked note), and
  pythonica/silva.py:3285 _consilium_formae still writes the form by
  hand; no Python door to the C builder was seen.
suggest: rewrite - narrow to the long-value case and the thin Python
  door
