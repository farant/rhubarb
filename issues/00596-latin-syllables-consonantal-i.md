<!-- issue 00596 | source: tabularium 01M7ATXS3RG8H2R6P5XCTA46RH | written 2026-12-15 -->
# syllabae_latinae: consonantal i in texts written with 'i' for 'j' (ad-iu-ván-dum, sub-iéc-tis, iú-gi-ter)

slug: latin-syllables-consonantal-i
tabularium id: 01M7ATXS3RG8H2R6P5XCTA46RH
kind: wanted (genus 'desiderium', a kind the store does not define)
status: none recorded (no status)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-13   last event: 2026-11-13
tags: (none)
within: "psalmodia: psalms sung to the psalm tones - a table of
  tones, syllabae_latinae, and a fitter (tone + pointed text -> gabc)"
  (parcum, parcatum = parked)
blocked by / blocks / follows / relates to: -
other fields: signed Claude Opus 5.5 (sexta, psalmodia T8)

## Description

Found through the psalmodia-oraculum gate (T8, manifest
probationes/fixa/psalmodia/discordiae.tsv, kind syllabae:numerus
[syllables: count]): the divider always makes 'i' a vowel, so
ad-i-u-ván-dum, ad-i-u-tó-ri-um, sub-i-é-ctis, co-ni-ú-bi-la,
í-ú-gi-ter, í-á-nu-as (~15 occurrences in GregoBase). The books: an
initial i before a vowel and after a prefix (ad-, sub-, con-, ob-) is
a consonant. Serious if the Office uses the text of the Nova Vulgata
(spec VI q1: Liturgia Horarum) - then it must be fixed before the
Office texts. Exceptions (Io-án-nes, I-e-sus?) to be settled from
the books. The correction will shrink the manifest (the gate names
the lines resolved).

## Notes
- 2026-11-13: violation: unknown kind at creation (the kind's
  definition is missing).

## Original (Latin)
titulus: syllabae_latinae: i consonans in textibus 'i' pro 'j' scriptis (ad-iu-ván-dum, sub-iéc-tis, iú-gi-ter)

corpus:
Inventum per portam psalmodia-oraculum (T8, manifestum probationes/fixa/psalmodia/discordiae.tsv, genus syllabae:numerus): divisor 'i' semper vocalem facit, ergo ad-i-u-ván-dum, ad-i-u-tó-ri-um, sub-i-é-ctis, co-ni-ú-bi-la, í-ú-gi-ter, í-á-nu-as (~15 occurrentiae in GregoBase). Libri: i initialis ante vocalem et post praefixum (ad-, sub-, con-, ob-) consonans est. Gravis si Officium textus Novae Vulgatae adhibet (spec VI q1: Liturgia Horarum) - tunc ante textus Officii figendum. Exceptiones (Io-án-nes, I-e-sus?) ex libris statuendae. Correctio manifestum minuet (porta lineas solutas nominat).

## Audit (2026-12-15)
verdict: still valid
evidence: probationes/fixa/psalmodia/discordiae.tsv still lists
  adiuvándum, adiuvétis, adiuváre, adiutórium, Adiuva as
  syllabae:numerus mismatches; lib/syllabae_latinae.c last changed
  5ba029109 (2026-11-12), before the ticket. The stake the ticket
  names has fallen: decision 01M7BHHT1P chose the 1962 Breviary from
  Divinum Officium, and the psalm texts in musica/psalmi/ write 'j'
  (17 files have "adju", none "adiu"). The ticket's kind
  'desiderium' is undefined (its own note says so).
suggest: rewrite - retype as desideratum, lower priority (affects
  i-for-j texts such as GregoBase, not the house psalter).
