<!-- issue 00350 | source: tabularium 01M52HCPSS9F8G46805WWM3G2R | written 2026-12-15 -->
# tls13: client identity (mTLS) through a signer callback, the key never in the engine

slug: tls13-client-identity-mtls-signer
tabularium id: 01M52HCPSS9F8G46805WWM3G2R
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-16   last event: 2026-10-16
tags: tls, tls13, fiducia, mtls
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
A real client certificate in answer to a CertificateRequest (RFC 8446
4.4.2-4.4.3): the tls13 engine accepts the client's chain and a
SIGNER callback (mirroring the trust callback) - the private key is
never in the engine; on macOS a SecIdentity from the Keychain
(SecKeyCreateSignature; Secure Enclave, PIV/CAC card via
CryptoTokenKit).

Uses: mTLS between our servers, bank/cloud APIs, institutional gates.

Status 2026-10-16: tls13 T5 (R17, with Fran's agreement) answers a
CertificateRequest WITHOUT an identity (an empty Certificate, no
CertificateVerify) - a server set to 'optional' admits it; one set to
'required' sends a named alert 116.

This wanted item is the next step when something demands mTLS; RFC
8448 §6 gives a byte-for-byte oracle (the client's Certificate +
CertificateVerify with the RFC's RSA key).

Anchored to: project-specs/tls13-plan.md, lib/tls13.c.

## Notes
(none)

## Original (Latin)
titulus: tls13: identitas clientis (mTLS) - reditus subscriptoris,
clavis numquam in machina

corpus: Clientis certificatum verum ad CertificateRequest (RFC 8446
4.4.2-4.4.3): machina tls13 catenam clientis et reditum SUBSCRIPTORIS
accipit (speculum reditus fiducia) - clavis privata numquam in
machina; in macOS SecIdentity e Keychain (SecKeyCreateSignature;
Secure Enclave, carta PIV/CAC per CryptoTokenKit). Usus: mTLS inter
servos nostros, API argentariae/nubium, portae institutionum. Status
2026-10-16: tls13 T5 (R17, Frani consensus) CertificateRequest SINE
identitate respondet (Certificate vacuum, sine CertificateVerify) -
servus 'optional' admittit, 'required' alerta 116 nominata. Hoc
desideratum = gradus sequens cum aliquid mTLS postulat; RFC 8448 §6
dat oraculum octetim (Certificate + CertificateVerify clientis cum
clave RSA RFC).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/tls13.c:903-905, _petitionem: "CertificateRequest ...
  respondetur sine identitate (tls13-plan R17)" [answered without an
  identity]; no signer callback in include/tls13.h.
suggest: keep
