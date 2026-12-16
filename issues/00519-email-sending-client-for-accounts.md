<!-- issue 00519 | source: tabularium 01M5XKNEEY1TNESHJCBVW1RKQR | written 2026-12-15 -->
# An email-sending client (perhaps Cloudflare) for account management

slug: email-sending-client-for-accounts
tabularium id: 01M5XKNEEY1TNESHJCBVW1RKQR
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: ianua, epistula, sync
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Fran 2026-10-26: "if cloudflare has a good free tier for sending emails
we might want to implement a client for that for whatever kinds of
email things we might need for user account management, etc". First
step: verify what Cloudflare's free tier actually offers for SENDING
(not checked yet). Uses: invitations, sign-in/recovery, a fallback for
notifications. Server-side; the reactor HTTP client and TLS already
exist.

## Notes
(none)

## Original (Latin)
titulus: cliens epistularum (email) - fortasse Cloudflare - pro administratione rationum

corpus: Fran 2026-10-26: "if cloudflare has a good free tier for sending emails we might want to implement a client for that for whatever kinds of email things we might need for user account management, etc". First step: verify what Cloudflare's free tier actually offers for SENDING (not checked yet). Uses: invitations, sign-in/recovery, notifications fallback. Server-side; reactor HTTP client + TLS exist.

## Audit (2026-12-15)
verdict: already done
evidence: lib/epistula.c ("API domus epistularum: provisores resend et
  fictus", communio-plan-3 T2) with include/epistula.h; RESEND_BASIS
  https://api.resend.com at line 18. Built with Resend rather than
  Cloudflare; lib/epistula.worklog.md line 7: "Adding Cloudflare or
  SMTP later = one more row." Phase 3 email sign-in is in main (see
  communio stage I ticket notes).
suggest: close (Cloudflare as a second provider, if still wanted,
  would be a new small ticket)
