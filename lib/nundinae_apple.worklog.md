# nundinae_apple worklog

## 2026-10-24 - first live contact with App Store Connect (C2 T1-T2)

- **Agreements block everything:** with a valid token every call answered
  `403 FORBIDDEN.REQUIRED_AGREEMENTS_MISSING_OR_EXPIRED` until the account
  holder accepted Apple's updated agreement; acceptance took a few minutes
  to reach the API. `-status` (cheapest GET) names it and exits 3; every
  verb prints the same hint (Fran: "control plane").
- **Tester into a new internal group:** Fran's wife already existed as a
  beta tester (`inviteType EMAIL`, from Prunifex's internal group "golden
  earth"). Adding that tester record to pictor's new internal group with
  `POST /v1/betaGroups/{id}/relationships/betaTesters` answered `409
  STATE_ERROR "Tester(s) cannot be assigned"`. `POST /v1/betaTesters`
  with `email` + the `betaGroups` relationship worked (she shows once in
  the group). `nundinae_apple_tester` tries the relationship first and
  falls back to that on 409. Her user: role ADMIN, allAppsVisible.
- **Distribution identity:** RSA 2048 + PKCS#10 (CN "rhubarb nundinae");
  Apple's certificate comes back with displayName = the account name
  ("Francis Arant"). Key as PKCS#1 PEM ("BEGIN RSA PRIVATE KEY") imports
  with `security import <file> -k login.keychain-db -t priv -f openssl
  -T /usr/bin/codesign`; the certificate (DER) with plain `security
  import`; the pair shows in `find-identity -v -p codesigning` by SHA-1.
  No keychain dialog appeared during import (codesign may still ask once
  at first signing).
- Profile names must be unique per team: "rhubarb <app> App Store
  <certificate serial>".
- `-quaerere </v1/...>` (GET only, pretty JSON) was the tool that found
  the tester problem - keep it as the first diagnostic.

## 2026-10-24 - C2 T4: Build Uploads live

- **Commit checksum:** `PATCH /v1/buildUploadFiles/{id}` with
  `sourceFileChecksums {file:{MD5, lowercase hex}, composite:{same}}`
  -> 409 ENTITY_ERROR.ATTRIBUTE.INVALID ("... is not a valid value for
  the attribute 'sourceFileChecksums'"). Accepted: `file` only, hex
  UPPERCASE (matches the `entityTag` Apple shows on the upload operation
  after the PUT, e.g. `40196EC3...`). Apple fills `composite` itself.
  Both changes went in together, so which one mattered is not proven;
  the uploaded-file record (`-quaerere /v1/buildUploadFiles/<id>`) shows
  the entityTag = the MD5 of what arrived - a good check that the bytes
  are intact before blaming the checksum.
- **Stale binary trap (cost build numbers 2 and 3):** `./compile_tools.sh
  nundinae_apple` links whatever `build/*.o` exists - it does NOT
  recompile a changed lib/ file. The library edits never reached
  bin/nundinae_apple; tries 2 and 3 sent try 1's body. Check:
  `strings <bin> | grep <a string you removed>`. app.sh now builds the
  CLI via `bin/aedilis tools/nundinae_apple.c` + its struere.sh (mtime
  tracked, ~1 s when unchanged, installs nothing).
- **Build numbers:** failed uploads (buildUploads that never finished)
  still consume their cfBundleVersion; `-proxima` counts them (Review
  Focus 2 confirmed live: 1 failed -> proxima 2). Builds 1-3 of pictor
  1.0 are dead uploads; 4 was the first committed one.
- **cryptographia prefixes:** plan said "aes"; narrowed to `aes_` /
  `aesctr` because Latin words start with "aes" (aestimatio, aestas) -
  a false hit would block a publish. Test pins `lib/aestimatio.c` clean.
  Only `O` and `V` lines of `aedilis --partes` are judged (headers don't
  link).
- **Xar is segmented**: never pass `xar_obtinere(x, 0)` as a C array
  (SIGBUS in `-cryptographia` at 73 entries) - copy to a flat array.
- **Distribution signing:** entitlements = the App Store profile's
  minus `get-task-allow` and minus `keychain-access-groups` (wildcard
  `TEAM.*`, unused): application-identifier, team-identifier,
  beta-reports-active. DT* keys from xcodebuild/xcrun/sw_vers;
  DTXcode for 27.1 = "2710".

## 2026-10-25 - C2 T5: TestFlight, first publish

- **First publish:** pictor 1.0 (5), commit 38ab4dcf, upload -> VALID in
  ~12 min (48 polls of 15 s), notes set (500 bytes), build added to
  Familia. Fran's wife went NOT_INVITED -> INVITED by Apple itself the
  moment the build joined the internal group, before our check ran - so
  the explicit `betaTesterInvitations` path did not fire. It stays as
  the safety net (and `-invitare` resends by hand).
- **Builds with notes:** `GET /v1/builds?filter[app]=..&sort=-uploadedDate
  &include=betaBuildLocalizations&fields[betaBuildLocalizations]=locale,
  whatsNew` - localization ids under data[].relationships, bodies in
  `included`. A new build has no localization: POST
  `/v1/betaBuildLocalizations` (locale en-US + build relationship);
  an existing one is PATCHed.
- **Adding a build to a group:** `POST /v1/betaGroups/{id}/relationships/
  builds` with `{"data":[{"type":"builds","id":..}]}` (204).
- **Testing `divulgare.sh` with a fake HOME:** git loses the global
  ignore (`~/.config/git/ignore`, found via HOME) and the untracked
  `.claude/settings.local.json` makes the tree "dirty". Set
  `XDG_CONFIG_HOME=$HOME/.config GIT_CONFIG_GLOBAL=$HOME/.gitconfig`
  (real values) alongside the fake HOME.
- Never edit `divulgare.sh` while a publish runs: bash reads the script
  as it goes.

## 2026-10-31 - ES256 signing moved to tessera_es256 (http2-plan T10)

`nundinae_apple_tesseram_facere` keeps its identifier checks and its JSON (header with typ, claims with exp and aud) and calls `tessera_es256_facere` for the signing. BearSSL's ECDSA uses RFC 6979 deterministic nonces, so `probatio_tessera_es256` proves the token is byte-identical to the core called with the same JSON; this suite's own token test (parts, claims, signature verification, truncated key) passes unchanged. The new `tessera_apns_facere` builds Apple's push token ({"alg":"ES256","kid"} / {"iss","iat"}).

## 2026-11-03 - pulsus-plan T11 step 0: development profile for push

- Phone installs (`app.sh -tabula`) used the Xcode wildcard profile `Q5WC9FQ3J2.*` with a hand-written entitlements file. Wildcard profiles cannot carry capabilities, so there was no `aps-environment` and `registerForRemoteNotifications` could never succeed.
- New: `nundinae_apple -evolutio <app>` reuses an ACTIVE IOS_APP_DEVELOPMENT profile for earth.golden.<app>, or creates one with the latest DEVELOPMENT/IOS_DEVELOPMENT certificate and every ENABLED iOS iPhone/iPad. It writes `~/.rhubarb/ios/profila/earth.golden.<app>.evolutio.mobileprovision`.
- `tools/ios/communia.sh ios_profilum_proprium` prefers that file when it is valid for the connected phone, else falls back to the wildcard. `app.sh` copies `aps-environment` from the chosen profile into the entitlements.
- A device registered after the profile was made is NOT added: the ACTIVE profile is reused and app.sh falls back to the wildcard (no push) with a stderr hint. Never delete; a fresh profile would need the old one to stop being ACTIVE.
- Names: changing an App ID's capabilities turns its existing profiles INVALID, and -parare would then create a replacement under the same name. New profiles (App Store and Development) now carry " YYYY-MM-DD" so names never collide; lookup is by type + state, never by name.
- Pure parts tested with fixtures (certificatum_evolutionis, apparatus_legere, diploma_invenire, diploma_corpus); the App Store create path now builds its body through diploma_corpus too.

## 2027-01-01 - new phone, new development certificate

- `-inscribere <udid> <name>` registers a phone. Profiles made before it do
  not list it. After accepting a new licence agreement Apple answers GETs
  before POSTs: retry the same call for a few minutes.
- A profile may outlive its certificate (profile 2028-01-02, certificate
  2027-01-27). Count on the EARLIER date.
- `-renovare` makes a development certificate beside the old one; Apple
  allows two. First try: Apple created it, but the reader knew only
  DISTRIBUTION, called the reply unknown, and the key was deleted, which
  made the certificate useless. Now the reader takes the kind, and a key is
  deleted only if Apple REFUSED the request.
- `-evolutio` reuses a profile only if it holds the newest certificate, and
  the certificate id is part of a new profile's name.
- `-revocare <id> <serial>` removes a certificate whose key is NOT in this
  keychain; id and serial must both match. Used once, for the useless one
  above. It cannot be undone.
- The new certificate's name is "Apple Development: Created via API";
  its key is `~/.rhubarb/ios/evolutio.2027.clavis` (0600) and in the
  keychain. Certificate and game profiles end 2028-01-02.
