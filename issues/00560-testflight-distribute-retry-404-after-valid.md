<!-- issue 00560 | source: tabularium 01M66J1J3DAXVJH7KJXVFWBXZT | written 2026-12-15 -->
# nundinae_apple -distribuere: 404 NOT_FOUND on 'builds' right after VALID; retry with a delay

slug: testflight-distribute-retry-404-after-valid
tabularium id: 01M66J1J3DAXVJH7KJXVFWBXZT
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-30   last event: 2026-10-30
tags: ios, nundinae_apple, testflight
anchored to: lib/nundinae_apple.c, tools/ios/divulgare.sh

## Description
2026-10-30, pictor build 7: divulgare.sh (the publish script) ->
VALID, then POST /v1/betaGroups/<group>/relationships/builds returned
404 'There is no resource of type builds with id ...' (twice,
immediately). GET /v1/builds/<id> was VALID and buildBetaDetail
READY_FOR_BETA_TESTING already at that time. After about 30 s (written
XXX in Roman numerals) the same call succeeded (group: build 7 in
Familia). Apple does not see the relationship at once after VALID.
Remedy: in nundinae_apple (the App Store Connect client) -distribuere
(distribute), retry a 404 on this call a few times with a delay (30 s)
before reporting failure.

## Notes
(none)

## Original (Latin)
titulus: nundinae_apple -distribuere: 404 NOT_FOUND 'builds' statim post VALID - iterare cum mora

corpus: 2026-10-30, pictor aedificatio 7: divulgare.sh -> VALID, deinde POST /v1/betaGroups/<grex>/relationships/builds 404 'There is no resource of type builds with id ...' (bis, statim). GET /v1/builds/<id> VALID et buildBetaDetail READY_FOR_BETA_TESTING iam tum. Post ~XXX s eadem vocatio prospere (grex: aedificatio 7 in Familia). Apple post VALID relationem non statim videt. Remedium: -distribuere 404 in hac vocatione aliquoties cum mora (XXX s) iterare antequam fractum nuntiet.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/nundinae_apple.c:185-195, nundinae_apple_iterandum,
  retries only GET, and only on network failure, 429 or 5xx;
  nundinae_apple_gregi_addere (lib/nundinae_apple.c:2882-2895) is a
  POST with no retry; tools/nundinae_apple.c:988-996 reports failure at
  once.
suggest: keep
