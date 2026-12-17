<!-- issue 00488 | source: tabularium 01M5KAM5ATMEGGA7ZTFE577GAS | written 2026-12-15 -->
# Mobile apps: the house's own iOS + Android platform layer (house UI), headless store pipelines

slug: mobile-apps-ios-android-platform-layer
tabularium id: 01M5KAM5ATMEGGA7ZTFE577GAS
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: mobilis, ios, android, amazon, visio
other fields: natura = visio [a vision ticket]
within: none
contains (tickets that are within this one):
  - pictor: picture gallery - an "open..." dialog (choose a picture
    in the volume or make a new one), tablet and desktop (wanted,
    open)
  - testa B1: deferred minor review findings (M1-M12) + I2 to be
    tested on a tablet (parked, parcatum)
  - communio stage I: pictor pictures shared between house machines
    via the VPS, attributed actions, backup to R2, entry by magic
    link (wanted, open)
  - note: testa-ios C1 DONE: pictor on Fran's phone (iPhone 15 Pro
    Max, iOS 26.4)
  - note: testa-ios C1b DONE: photo from the library in pictor
    (phone)
  - note: testa-ios C1 + C1b IN MAIN 2026-10-24 (ff bd438fd7)
notes that respond to it:
  - Android spike 2026-10-22: NativeActivity C89 on the main thread
    only - works on the Fire 7 (API 30)
  - android-gradus (sub-project A) DONE 2026-10-23: house suites green
    on the Fire, tablet runner, Android machine identity
  - Mobile: own compositions over shared material; documents synced
    through the VPS server, each to its own view
  - testa B1 DONE 2026-10-23: application contract + macOS/Android
    shells; pictor on the Fire 7 and the C30 Pro
  - IN MAIN 2026-10-23 (ff ede64ea5): android-gradus, credo_volumen,
    testa B1 - merge 38 + cold build green
  - testa-ios C2 DONE: pictor in TestFlight (nundinae_apple +
    divulgare.sh)
blocked by / blocks / follows: none

## Description
Fran 2026-10-22: iOS apps for TestFlight / personal use first,
published apps later. The first iOS app is a hello world proving a
headless pipeline (build in rhubarb, sign, upload, TestFlight);
eventually a mobile client with its own view onto vicus data synced to
the remote server (the exemplar.golden.earth line).

Possibly our own UI + a "platform layer" for iOS and Android
(fenestra-style [like the house desktop window layer], handmade:
surface/pixel buffer, touch + stylus pressure, lifecycle/state save,
soft keyboard/IME, storage, net).

Android apps definitely: the first probably a drawing app based on
pictor [the house pixel-art drawing program]. The first real PUBLISHED
app on the Amazon Fire app store (Fire OS = Android without Google
services). Store APIs wanted: App Store Connect (ES256 JWT,
provisioning, TestFlight, versions, reports) and the Amazon Appstore
submission API.

## Notes
(none; see the linked notes above)

## Original (Latin)
titulus: Applicationes mobiles: stratum platformae proprium iOS + Android (UI domus), pipelines thesaurorum sine capite

corpus: Fran 2026-10-22: iOS apps for TestFlight / personal use first, published apps later. First iOS app = hello world proving a headless pipeline (build in rhubarb, sign, upload, TestFlight); eventually a mobile client with its own view onto vicus data synced to the remote server (exemplar.golden.earth line). Possibly our own UI + a 'platform layer' for iOS and Android (fenestra-style, handmade: surface/pixel buffer, touch + stylus pressure, lifecycle/state save, soft keyboard/IME, storage, net). Android apps definitely: first probably a drawing app based on pictor. First real PUBLISHED app on the Amazon Fire app store (Fire OS = Android without Google services). Store APIs wanted: App Store Connect (ES256 JWT, provisioning, TestFlight, versions, reports) and Amazon Appstore submission API.

## Audit (2026-12-15)
verdict: partly done
evidence: the platform layer and the iOS pipeline exist: lib/testa.c,
  lib/testa_android.c, lib/testa_ios.m, tools/ios/, and
  tools/nundinae_apple.c (App Store Connect / TestFlight; the linked
  notes record pictor in TestFlight). No Amazon Appstore submission
  code was found (searched lib, tools, include for amazon appstore /
  nundinae_amazon). The wish is a vision ticket with sub-tickets still
  open (pinacotheca tablet runs, communio stage I).
suggest: keep (as the umbrella; consider noting in it what is built:
  testa, iOS/TestFlight pipeline; what remains: Amazon store)
