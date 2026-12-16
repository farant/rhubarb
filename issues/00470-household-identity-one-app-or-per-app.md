<!-- issue 00470 | source: tabularium 01M5D0DVKMFD7JCJD3PTRKZXWG | written 2026-12-15 -->
# Household identity: one 'domus' app, or accounts per app - and how long key-vault backups live

slug: household-identity-one-app-or-per-app
tabularium id: 01M5D0DVKMFD7JCJD3PTRKZXWG
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-20   last event: 2026-10-20
tags: identitas, domus, oauth, destructio-cryptographica, rationes,
  consilium
within: family mcp server (region)
born of: General identity components, with a thin per-app accounts
  layer (wanted, open)
other fields: natura [nature] = consilium [policy]

## Description

Household identity: one 'domus' [household] app (id.golden.earth, the
others OAuth clients) or accounts per app - and the lifetime of the
key vault's backups (crypto-shredding).

Fran 2026-10-20 leans towards ONE identity ('no need to create and
remember a new account for every app'), but acknowledges a high chance
of change - so the general components first (...MK0), and this
decision stays a thin layer, and both can be tried. Domus: a person
signs in once, apps via OAuth/userinfo (extended admission), consent
can be skipped for household apps (Claude keeps consent). Per-app:
simpler while there are 2-3 apps, but many passwords. A middle
proposal: accounts per app with a stable person ULID, so that moving to
domus later is possible without migrating data.

SECOND QUESTION (forced by crypto-shredding): how long the key vault's
backups live (e.g. 30 days) - the promise of deletion depends on it.

To be decided with the nummaria [finance] app (the first consumer).

## Notes

(none)

## Original (Latin)

titulus: Identitas domus: app 'domus' una (id.golden.earth, ceterae clientes OAuth) an rationes per app - et vita copiarum arcae clavium (destructio cryptographica)

corpus: Franus 2026-10-20 inclinat ad identitatem UNAM ('non necesse rationem novam omni app creare et meminisse'), sed probabilitatem mutationis altam agnoscit - ergo componentes generales primum (…MK0), haec decisio stratum tenue manet et utrumque tentari potest. Domus: persona semel intrat, apps per OAuth/userinfo (admissio extensa), consensus pro apps domus omitti potest (Claude consensum retinet). Per-app: simplicius dum apps II-III, sed tesserae multae. Medium propositum: rationes per app cum ULID personae stabili, ut postea ad domum transire sine migratione datorum liceat.
QUAESTIO SECUNDA (a destructione cryptographica coacta): quamdiu copiae arcae clavium vivant (e.g. XXX dies) - promissio deletionis inde pendet.
Decernenda cum app nummaria (consumptor primus).

## Audit (2026-12-15)
verdict: cannot tell
evidence: no decision on household-vs-per-app identity or backup
  lifetime in decreta.json (searched titles for identitas, domus,
  oauth, destructio). Code has per-app pieces (cives/ianua in an app's
  own volume, include/cives.h:4-6) and arca for sealing; whether the
  nummaria app has forced the choice was not found.
suggest: keep (a question for Fran).
