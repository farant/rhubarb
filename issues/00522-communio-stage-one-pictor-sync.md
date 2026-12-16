<!-- issue 00522 | source: tabularium 01M5XPQMGHR5A14GXZCB9GRTKH | written 2026-12-15 -->
# communio stage I: pictor pictures synced between the household's machines through the VPS, an act log as truth, backup in R2, magic-link sign-in

slug: communio-stage-one-pictor-sync
tabularium id: 01M5XPQMGHR5A14GXZCB9GRTKH
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-28
tags: communio, sync, mobilis, identitas
within: Mobile applications: our own platform layer for iOS + Android
  (home UI), headless asset pipelines (desideratum, apertum = open)
within (link dissolved, solutum): testa-ios C2 DONE: pictor in
  TestFlight (nundinae_apple + divulgare.sh) (nota, no status)
blocked by / blocks / follows / relates to: (none)

## Description
The spec project-specs/communio-spec.md was APPROVED 2026-10-26
(042ffd98, in quarta). A general sync layer [communio], with pictor
[the drawing app] as the first client: the act log is the truth
(volumen [the local database file] + immutable encrypted segments in
Cloudflare R2), a replica id per volume, one person per device,
lost-device adoption, a space 'familia' (Fran + Amanda), magic-link
sign-in to an allowlisted email (Resend behind an email-platform API),
iOS HTTPS via a URLSession host service (exempt export answer), a
trusted server + envelope-encrypted backups, soft deletes +
crypto-shredding. 11 modules. Later milestones: notifications/push,
conflict rules per kind of data, widgets over MCP, chat, guests. Long
horizon: a private federated internet.

## Notes
- 2026-10-27: Phase 1 (local foundation: replica ULID, (hora, replica)
  identity [time, replica], seq_originis, volumen_actum_importare,
  communio_transferre, historia_aperire_alienam + historia_sequi,
  pictor foreign documents) IN MAIN 2026-10-27 at 1eb7fd9a
  (fast-forward from quarta on Fran's word; fusio_probare [merge test]
  29 gates + frigida [cold build]). Next: phase 2 plan (server act store
  + protocol), carrying the deferred minors M1-M9 (spec VI) and the
  own-replica rule for conspectus repertorium.
- 2026-10-27: Phase 1 deferred minors (final review, for phase 2): M1
  incremental historia_sequi assumes in-order arrival - guard vivi_prior
  + new == vivi before batched imports. M2 the future-bound check runs
  before idempotence (re-import after a stepped-back clock returns
  HORA_FUTURA). M3 import under a caller's transaction can leave a
  half-imported act - document the rollback duty in volumen.h. M4
  replica/via not validated on import (26 Crockford chars; reserve the
  aliena/ prefix) - do it at the network boundary. M5 64-hex scan:
  adjacent sigilla [seals/hashes], named-but-missing blobs not counted.
  M6 per-open UPDATE acta WHERE replica IS NULL scans fully - LIMIT 1
  probe first. M7 import allocates into the volumen arena on every call
  - notare/reficere [mark/reset] around it. M8 limes_superior own path
  uses COUNT not MAX(seq) (pre-existing). M9 no upgraded-volume fixture
  through communio_transferre. Also: every by-genus reader of an
  importing volume needs the own-replica rule (lib/conspectus.c
  repertorium ~1111-1125).
- 2026-10-27: Phase 2 (server act store + protocol) IN MAIN 2026-10-27
  at f7fcba7f (fast-forward from quarta on Fran's word; fusio_probare
  28 gates + frigida). Built: communio_forma (act JSON + M4 boundary
  validation), communio_servus (device registry by token DIGEST - the
  device mints its own token; 7 routes under /communio/; long-poll in 64
  fixed slots; the server announces its volume replica so clients reset
  cursors when it is replaced), communio_cliens (two lanes push/pull on
  the reactor, cursors in praesentia, one HTTP function for the phase-5
  URLSession swap), exemplar [the server] mounts it with its own
  communio.volumen + 4 admin tools, tools/communio.c
  (tessera/replica/currere, -semel, -creare). Final review (fable): 0
  critical, 6 important, all fixed; probatio_communio_servus now in
  probationes_veneni. Deferred minors in the plan-2 ledger copy: a
  single act > 1 MB is refused forever; the device list lacks revocatus
  [revoked]; one fsync per imported act; the pull body is parsed twice;
  a token copy in HttpPetitio survives a pool reset; status.error
  points at a live buffer; a LANE QUARANTINE wish (one persistently
  refused act stops everything behind it). Next: Task 8 live on the VPS
  with Fran (deploy, register via the admin channel, dry run with two
  scratch volumes, then the pictor volume), then phase 3 (email
  sign-in).
- 2026-10-27: Phase 2 LIVE 2026-10-27 (Task 8 with Fran): exemplar
  deployed to smaragda with communio (backup
  /var/lib/exemplar/exemplar.volumen.ante-communio); fran a member of
  "familia"; device "Macintosh" (main checkout pictor.volumen, 1
  picture / 11 strokes) pushed 13 acts over HTTPS; a scratch device
  pulled them; composite fingerprint equal (02aad7f4...); scratch
  device revoked -> 401. Spec VII in quarta e170d123 (docs; ff
  pending). Operational notes: deploy needs OrbStack running; the
  exemplar-admin MCP drops on every exemplar restart (reconnect /mcp).
  Next: phase 3 (email allowlist + magic links, Resend).
- 2026-10-27: Phase 3 status 2026-10-27: plan-3 T1-T7 + final review
  fixes committed in quarta (d4dbe8bb, waiting for the merge line).
  Resend sending domain golden.earth VERIFIED (us-east-1): DNS set by
  oceanus [the DigitalOcean DNS tool] - TXT resend._domainkey (DKIM),
  CNAME send -> send.forge.rmta.net, CNAME rsend ->
  rsend.forge.rmta.net (Resend's newer CNAME-based SPF, no MX needed),
  TXT _dmarc v=DMARC1; p=none; (old Mailgun records on mg.* left
  untouched). Finding: DigitalOcean stores CNAME targets WITHOUT the
  trailing dot (resolves correctly as absolute), so oceanus_assecurare
  reports MUTATUM [changed] on every rerun for CNAMEs sent with a dot -
  normalise a trailing dot when comparing hostname-valued types
  (CNAME/MX/NS). Long TXT values round-trip exactly (IDEM) - the T7
  open question is answered. Remaining for T8: secretum_mittere
  resend.clavis (on Fran's go), deploy from main after merge, allowlist
  both addresses, Fran's communio inscribere [registration].
- 2026-10-27: Phase 3 DEPLOYED 2026-10-27 23:07 from the quarta worktree
  at d4dbe8bb (Fran's new rule: exemplar deploys from a clean, gated
  worktree that contains main; main to be fast-forwarded to d4dbe8bb
  or a descendant when the merge slot opens). Backups on smaragda:
  exemplar.volumen.ante-epistulae, communio.volumen.ante-epistulae.
  resend.clavis present (0600 exemplar, sent by secretum_mittere,
  congruit [matches]); no 'deest' [missing] warning at start; CA bundle
  present; live checks: malformed intrare 400, unknown confirmation
  page 403.
- 2026-10-28: Phase 3 (email sign-in) IN MAIN 2026-10-27 at d6884bbf
  (fast-forward from quarta on Fran's word, after merging main 7dc70441
  in; fusio_probare 11 gates + frigida green; main healed 9 sanata / 0
  fracta / 0 reliqua [healed / broken / remaining]). Production runs
  d4dbe8bb (deployed from quarta earlier), an ancestor of main -
  production is back on main's line. Spec VIII written. Devices now:
  "Macintosh" (hand-registered) active; Probatio and "Macintosh
  (epistula)" revoked. Plan-3 deferred minors (final review): (1)
  epistula _vocatio_finis leaks a slot if reactor_timer_adicere fails;
  (2) epistula _hora_responsum does a memcpy of a mostly uninitialised
  buffer; (3) secretum_mittere leaves a 'differt' copy in place, and any
  ssh/sudo failure of 'test -e' reads as absent (add -o BatchMode=yes,
  distinguish exit codes); (4) oceanus prioritas 0 = not sent (MX
  priority 0 cannot be expressed); (5) the CLI on an existing token file
  should say 'delete FILE to mint a new token'; (6) the nginx access log
  / browser history keep the GET link (single use, 15 min, no longer
  state-changing); (7) test gaps: aditus_secretum memory loop reuses a
  device digest, conatus HTTP accepts 403 or 429; (8) exemplar prints
  two lines for a wide-mode key, a key >= 256 bytes fails silently; (9)
  the CLI keeps saying 'codex non valet' [code not valid] after the 5
  tries are spent; (10) communio_epistulam_permittere silently re-points
  an address allowlisted for another person (INSERT OR REPLACE). Also:
  oceanus CNAME trailing-dot normalisation (see the 22:56 note). Next:
  phase 5 (iPhone + pictor), phase 4 (R2 backups), 3b (device adoption,
  brainstorm first).

## Original (Latin)
titulus: communio gradus I: picturae pictoris inter machinas domus per VPS, actus attributi, tergum in R2, introitus per nexum magicum

corpus: Spec project-specs/communio-spec.md APPROBATUM 2026-10-26 (042ffd98, quarta). General sync layer with pictor as first client: act log is truth (volumen + immutable encrypted segments in Cloudflare R2), replica id per volume, one person per device, lost-device adoption, space 'familia' (Fran + Amanda), magic-link sign-in to allowlisted email (Resend behind an email platform API), iOS HTTPS via URLSession host service (exempt export answer), trusted server + envelope-encrypted backups, soft deletes + crypto-shredding. 11 modules. Later milestones: notifications/push, conflict rules per data kind, widgets over MCP, chat, guests. Long horizon: private federated internet.

## Audit (2026-12-15)
verdict: partly done
evidence: project-specs/communio-spec.md records phases 1, 2, 3 built
  (sections VI-VIII) and phase 5 (iPhone + pictor) built 2026-10-28/30
  into main f0c95d36, bc76aff9 (section X, line 560); lib/communio*.c,
  lib/communio_applicatio.c and lib/pictor_communio.c exist. Lines
  599-601 name what is next: phase 4 (backups, since 2026-12-01
  project-specs/arca-spec.md; lib/arca*.c and lib/r2_*.c exist, arca
  plan 2 under way) and 3b (device adoption), plus polish items.
suggest: rewrite: keep open only for phase 4 (arca backups) and 3b
  (device adoption), or close and let those two carry their own
  tickets
