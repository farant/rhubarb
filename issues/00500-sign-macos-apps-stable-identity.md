<!-- issue 00500 | source: tabularium 01M5NRCNF5K63AKN6DXPPGDVQ5 | written 2026-12-15 -->
# House macOS apps to be signed with a stable Apple Development identity (TCC grants kept across builds)

slug: sign-macos-apps-stable-identity
tabularium id: 01M5NRCNF5K63AKN6DXPPGDVQ5
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-24   last event: 2026-10-24
tags: macos, tcc, signatura, applicationes
within: none
blocked by / blocks / follows / relates to: none

## Description
Fran 2026-10-23 asked whether newer macOS will make file-editing apps
impossible / bring constant permission prompts. Answer: TCC [macOS
privacy permission] grants attach to the requesting app, keyed on its
code signature; house apps are ad-hoc signed, so each rebuild looks
like a new app and grants can be lost.

Fix: sign the house macOS apps (pictor, scriba, vicus, terminale,
mensor_ui...) with the stable "Apple Development: Francis Arant"
identity in the build (C1 testa-ios builds the codesign step).

Also: CLI tools inherit the responsible terminal's grants (Full Disk
Access once on terminale; an argument for vicus as the complete
shell); keep app data outside Desktop/Documents/Downloads
(~/.rhubarb, ~/Library/Application Support). Self-built binaries carry
no quarantine flag, so Gatekeeper never blocks them.

## Notes
(none)

## Original (Latin)
titulus: Applicationes macOS domus signandae identitate Apple Development stabili (concessiones TCC trans aedificationes servantur)

corpus: Fran 2026-10-23 asked whether newer macOS will make file-editing apps impossible / constant permission prompts. Answer: TCC grants attach to the requesting app keyed on its code signature; house apps are ad-hoc signed, so each rebuild looks like a new app and grants can be lost. Fix: sign house macOS apps (pictor, scriba, vicus, terminale, mensor_ui...) with the stable "Apple Development: Francis Arant" identity in the build (C1 testa-ios builds the codesign step). Also: CLI tools inherit the responsible terminal's grants (Full Disk Access once on terminale; argument for vicus as the complete shell); keep app data outside Desktop/Documents/Downloads (~/.rhubarb, ~/Library/Application Support). Self-built binaries carry no quarantine flag, so Gatekeeper never blocks them.

## Audit (2026-12-15)
verdict: still valid (likely)
evidence: codesign appears only in tools/ios/app.sh,
  tools/ios/communia.sh and tools/nundinae_apple.c (iOS / keychain).
  No codesign step and no "Apple Development" identity found for the
  macOS app bundles (lib/fasciculum.c builds bundles; its `identitas`
  is the bundle identifier, not a signing identity). Not run on a Mac.
suggest: keep
