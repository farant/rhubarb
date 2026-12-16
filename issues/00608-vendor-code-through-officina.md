<!-- issue 00608 | source: tabularium 01M7DZE7P5X5KQMCS84R045AZH | written 2026-12-15 -->
# Run vendor code (sqlite, bearssl) through the officina: lowering and VM first, then the native back end

slug: vendor-code-through-officina
tabularium id: 01M7DZE7P5X5KQMCS84R045AZH
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-14   last event: 2026-11-14
tags: officina, vendor, sqlite, bearssl, m5b
within: compiler (a regio, i.e. an area of the codebase)
blocked by / blocks / follows / relates to: none linked (cited by
  "officina M5b section III" as desideratum 01M7DZE7)

## Description
Fran 2026-11-14 (M5b interview, B4): "ideally we'd like to be able to
run vendor code through but it's okay if that's its own scope as a
project." Today the cursor's world leaves out headers whose closure
touches vendor source (132 left out: sqlite 58, bearssl 38). After
credo runs in the machinula (M5b section I), 84 root suites stop at
volumen_temporarium (the temporary volume, built on sqlite) and 8 at
hospitium_creare (bearssl) - these are the measure of this proposal.

Ways: (a) the vendor's C through the silva [the C front end/parser]
and the lowering like house code (sqlite3.c is big: the 4 MiB size
limit in bibliothecae.c; non-house C); (b) the vendor compiled for
the host, its API bound as builtins. Not in M5b's scope; M5b only
softens the omission rule (a header is left out when it is the
vendor's OWN implementation).

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: codex vendoris (sqlite, bearssl) per officinam: demissio et machinula, deinde dorsum nativum

corpus: Franus 2026-11-14 (interrogatio M5b, B4): "ideally we'd like to be able to run vendor code through but it's okay if that's its own scope as a project." Hodie mundus cursoris capita omittit quorum clausura fontem vendoris tangit (132 omissa: sqlite 58, bearssl 38). Post credo in machinula (M5b sectio I) LXXXIV suitae radicis in volumen_temporarium sistunt (volumen super sqlite) et VIII in hospitium_creare (bearssl) - hae sunt mensura huius propositi. Viae: (a) C vendoris per silvam et demissionem ut codicem domus (sqlite3.c magnus: limes mensurae IV MiB in bibliothecae.c, C non-domesticum); (b) vendor hospiti compilatus, API eius ut aedificata ligata. Non in scopo M5b; M5b solum regulam omissionis mollit (caput omittitur cum implementatio IPSIUS vendoris est).

## Audit (2026-12-15)
verdict: still valid (figures out of date)
evidence: the section II REPORT (officina/phase-log.md:7221-7341,
  2026-12-12) still lists vendor code as the biggest red class: 112
  suites (sqlite3 103, BearSSL 9, "ledger 01M7DZE7"), and 1,066 native
  refusals from vendor names (sqlite3 839, BearSSL 227). The ticket's
  figures (84 suites at volumen_temporarium, 8 at hospitium_creare)
  are from section I. No work on running vendor code was found.
suggest: keep; optionally refresh the figures from the section II
  REPORT
