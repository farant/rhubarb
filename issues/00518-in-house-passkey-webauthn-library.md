<!-- issue 00518 | source: tabularium 01M5XKNB6CKXC34FR4NGEJG8JN | written 2026-12-15 -->
# Passkeys (WebAuthn): an in-house library for sign-in

slug: in-house-passkey-webauthn-library
tabularium id: 01M5XKNB6CKXC34FR4NGEJG8JN
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: identitas, ianua, mobilis, sync
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Fran 2026-10-26 (sync brainstorm): "i think we will want to implement a
passkey library at some point? that sounds like it might be the best
way to do sign-in these days." Server: verify WebAuthn registration and
assertions (CBOR/COSE parsing, ECDSA P-256 verification; ES256 signing
already exists for App Store Connect JWTs). ianua [the identity/sign-in
gateway] already plans passkeys as another credential kind
(ianua-spec.md:120-122, 266). Clients: iOS ASAuthorization (needs
associated domains / webcredentials), Android Credential Manager (JNI
from NativeActivity). A candidate mechanism for mobile sign-in in the
sync work (module 5).

## Notes
(none)

## Original (Latin)
titulus: claves transitus (passkeys / WebAuthn): bibliotheca domus pro introitu

corpus: Fran 2026-10-26 (sync brainstorm): "i think we will want to implement a passkey library at some point? that sounds like it might be the best way to do sign-in these days." Server: verify WebAuthn registration + assertions (CBOR/COSE parsing, ECDSA P-256 verify; ES256 signing already exists for App Store Connect JWTs). ianua already plans passkeys as another credential kind (ianua-spec.md:120-122, 266). Clients: iOS ASAuthorization (needs associated domains/webcredentials), Android Credential Manager (JNI from NativeActivity). Candidate mechanism for mobile sign-in in the sync work (module 5).

## Audit (2026-12-15)
verdict: still valid
evidence: no WebAuthn/passkey/CBOR/COSE code in lib/ or include/
  (grep finds the words only in project-specs: ianua-spec.md lines 37,
  121, 265; hospitium-v3-spec.md; communio-spec.md). Sign-in was built
  by email magic link instead (lib/epistula.c, communio phase 3).
suggest: keep
