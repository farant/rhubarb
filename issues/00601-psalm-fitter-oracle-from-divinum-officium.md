<!-- issue 00601 | source: tabularium 01M7BJCV3MFFW03NTP10B9KBRK | written 2026-12-15 -->
# psalmodia: use the Divinum Officium Latin-gabc psalter as a test oracle for the psalm-tone fitter

slug: psalm-fitter-oracle-from-divinum-officium
tabularium id: 01M7BJCV3MFFW03NTP10B9KBRK
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-13   last event: 2026-11-13
tags: psalmodia, oraculum
within: psalmodia: psalms set to the psalm tones - tone table, syllabae_latinae, the fitter (aptator) (tone + pointed text -> gabc) (parcum, parcatum: parked)
blocked by / blocks / follows / relates to: none

## Description
Divinum Officium (DO) has the files
web/www/horas/Latin-gabc/Psalterium/Psalmorum/<tone>/N-<ending>.gabc
(for example 1/104-1D.gabc, 8/104-8G.gabc, and the folders solemn/
and 4-alt/): every psalm is already set in the tones. Fetched at a
pinned commit (as tools/psalmi_arcessere.sh does), their notes could
be compared verse by verse against our fitter (aptator) - like the
psalmodia-oraculum gate [a test that checks our output against a
trusted reference] against GregoBase, but over the whole psalter.

Discrepancies to expect: their sources (Liber Antiphonarius 1949,
AM 1934) against our AR 1912; the <i>/<b> styles.

Signature: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: psalmodia: oraculum aptatoris ex Divinum Officium Latin-gabc (psalmi in omni tono iam gabc, MIT)

corpus: DO web/www/horas/Latin-gabc/Psalterium/Psalmorum/<tonus>/N-<terminatio>.gabc (e.g. 1/104-1D.gabc, 8/104-8G.gabc, solemn/, 4-alt/): psalmi omnes iam in tonis positi. Commissione fixa (ut tools/psalmi_arcessere.sh) arcessiti, notae per versum contra aptatorem nostrum conferri possunt - ut porta psalmodia-oraculum contra GregoBase, sed psalterio toto. Discrepantiae exspectandae: fontes eorum (Liber Antiphonarius 1949, AM 1934) contra AR 1912 nostrum; stili <i>/<b>.

## Audit (2026-12-15)
verdict: still valid
evidence: tools/psalmodia_oraculum.sh (the psalmodia-oraculum gate)
  still reads only the GregoBase corpus (build/gabc/bacor_v0.4);
  nothing fetches or compares DO's Latin-gabc Psalmorum files.
  tools/psalmi_arcessere.sh fetches DO psalm TEXTS at a pinned commit
  (the same pinning the ticket names). The idea is recorded as a "side
  find" in lib/psalmodia.worklog.md:438-440. DO gabc was used once by
  hand: probationes/probatio_psalmodia.c:1517-1518 checks Ps 104 in
  8 G against DO's 8/104-8G.gabc - one verse, not the whole psalter.
  The parent park (psalmodia) is parcatum, not closed.
suggest: keep
