<!-- issue 00469 | source: tabularium 01M5CZKPHXDYCB0VQ8W315ZMK0 | written 2026-12-15 -->
# General identity components, with a thin per-app accounts layer

slug: general-identity-components-thin-accounts
tabularium id: 01M5CZKPHXDYCB0VQ8W315ZMK0
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-20   last event: 2026-10-20
tags: rationes, usores, sessiones, exemplar, extractio, mcp, nummaria,
  hospitium
within: family mcp server (region)
relates to: Remote MCP server with OAuth for Claude (web/Desktop/
  mobile): the finance app first, Lunch Money second (wanted, open)
gave rise to: Household identity: one 'domus' app (id.golden.earth,
  the others OAuth clients) or accounts per app - and the lifetime of
  key-vault backups (crypto-shredding) (question, open)
answered by:
  - ianua: specification written (quarta a4af9c14) - part I of wanted
    MK0: citizens, credentials, invitations, ianua (note)
  - Administration channel: MCP over a local channel (Unix socket;
    Windows AF_UNIX/pipe) - the CLI sends requests to the single
    writer, no delay (wanted, done)
  - ianua DONE: part I of wanted MK0 live on exemplar.golden.earth
    (citizens, credentials, invitations, ianua) (note)

## Description

General identity components (persons, credentials, invitations, OAuth
client, sealing + key vault, sealed volume; admission with userinfo) -
the apps' accounts layer thin; household-wide vs per-app still to be
decided.

Fran 2026-10-20 (after mcp-remotus T9, exemplar.golden.earth/mcp live).
PRINCIPLE: the general mechanisms (which rarely change) are separated
from the identity POLICY (one household identity vs accounts per app,
allowed credentials, backup lifetime) - the policy becomes a thin,
changeable layer, and both can even be tried. The accounts layer is
now in apps/exemplar/exemplar_nucleus.c (~800 lines) - to be extracted
from it, not copied.

COMPONENTS (each useful however identity is decided):
- custodia [guard] (EXISTS): argon2id password hashes, sessions, CSRF,
  Origin, rate limit.
- admissio [admission] (EXISTS, to be extended): userinfo or
  introspection per RFC 7662 (tokens stay opaque - JWT not needed
  inside the droplet).
- personae [persons] (NEW): a registry of persons as ORDINES [ordered
  records]: a stable ULID, display name, status, deletion. Never
  password hashes in the acts (exemplar now keeps the phc in
  usor.creatus / tessera.mutata [user created / password changed] - an
  append-only log keeps all old hashes for ever; to be corrected).
- credentialia [credentials] (NEW): a password (over custodia) now;
  passkeys (WebAuthn: CBOR, COSE, P-256 via BearSSL) later; a person
  may have several.
- invitationes [invitations] (NEW, small): single-use codes, expiry,
  hashes, who invited whom.
- OAuth client (NEW): the other side of admission - authorization code
  + PKCE as a CLIENT ('sign in with domus', or an external provider).
- sigillata [sealing] + key vault (NEW): a general seal/open API over
  BearSSL (AES-GCM / ChaCha20-Poly1305) + per-subject keys wrapped
  under a master key (beside the server secret); deleting the key =
  CRYPTOGRAPHIC DESTRUCTION (crypto-shredding).
- volumen [the house storage volume] (TO BE EXTENDED, optional): sealed
  acts per person + blob addressing by HMAC with the person's key
  (dedup within a person, no link between persons).

COMPOSITIONS: per-app = the app composes persons + credentials +
invitations + custodia itself; domus [household] = one app has all of
them + admission, the others only an OAuth client + custodia sessions.
Switching between them = the thin layer rewritten, no migration of the
machinery.

RULES: no component without a present consumer (most to be built with
the nummaria [finance] app); extract from live code where it exists
(persons, credentials, invitations from exemplar), API first where new
(sealing, OAuth client) - specification as for money.

CRYPTOGRAPHIC DESTRUCTION - cautions: the key vault is a single point
(lost = everything lost); vault backups must expire (the honest
promise: 'deleted once the last backup has expired'); plain copies
(indexes, caches, projections, probes, access logs) must be rebuildable
and purgeable; metadata (kinds, times, sizes) stays visible; secrets
already in the acts are not cured by destruction (passwords into
ordines, not acts).

TEST FIXTURE: exemplar's sections (iter [route], invitation, CSRF,
origin, rate limit, restore, redirect, revoke) to migrate to the
components' suites; exemplar then a thin consumer.

## Notes

(none; history: title and body changed on 2026-10-20)

## Original (Latin)

titulus: Componentes identitatis generales (personae, credentialia, invitationes, cliens OAuth, sigillata + clavium arca, volumen sigillatum; admissio cum userinfo) - stratum rationum app tenue; domus an per-app decernendum

corpus: Franus 2026-10-20 (post mcp-remotus T9, exemplar.golden.earth/mcp vivum). PRINCIPIUM: mechanismi generales (raro mutantur) separati a CONSILIO identitatis (domus unum vs rationes per app, credentialia licita, vita copiarum) - consilium stratum tenue fit, mutabile, etiam utrumque tentari potest. Stratum rationum nunc in apps/exemplar/exemplar_nucleus.c (~DCCC lineae) - ex eo extrahendum, non copiandum.

COMPONENTES (quisque utilis quocumque modo identitas decernatur):
- custodia (EXSTAT): tesserae verbi argon2id, sessiones, CSRF, Origo, frenum.
- admissio (EXSTAT, extendenda): userinfo aut introspectio RFC 7662 (tesserae opacae manent - JWT non necessarium intra dropletum).
- personae (NOVA): registrum personarum ut ORDINES: ULID stabilis, nomen ostensum, status, deletio. Numquam tesserae in actis (exemplar nunc phc in usor.creatus/tessera.mutata servat - log solum-appende omnia digesta antiqua in perpetuum tenet; corrigendum).
- credentialia (NOVA): tessera verbi (super custodia) nunc; passkeys (WebAuthn: CBOR, COSE, P-256 per BearSSL) postea; persona plura habere potest.
- invitationes (NOVA, parva): codices semel utendi, expiratio, digesta, quis quem invitavit.
- cliens OAuth (NOVUS): pars altera admissionis - authorization code + PKCE ut CLIENS ('intra per domus', aut provisor externus).
- sigillata + arca clavium (NOVA): API generalis sigillare/aperire super BearSSL (AES-GCM / ChaCha20-Poly1305) + claves per subiectum involutae sub clave principali (iuxta secretum servi); clavem delere = DESTRUCTIO CRYPTOGRAPHICA (crypto-shredding).
- volumen (EXTENDENDUM, optione): acta sigillata per personam + inscriptio massarum per HMAC clavis personae (dedup intra personam, nulla nexus inter personas).

COMPOSITIONES: per-app = app personae + credentialia + invitationes + custodia ipsa componit; domus = app una ea omnia + admissio, ceterae solum cliens OAuth + sessiones custodiae. Mutatio inter eas = stratum tenue rescriptum, nulla migratio machinae.

REGULAE: nullus componens sine consumptore praesenti (plerique cum app nummaria aedificandi); extrahere ex codice vivo ubi exstat (personae, credentialia, invitationes ex exemplar), API primum ubi novus (sigillata, cliens OAuth) - specificatio ut pecunia.

DESTRUCTIO CRYPTOGRAPHICA - cautiones: arca clavium punctum singulare (amissa = omnia amissa); copiae arcae expirare debent (promissio honesta: 'deletum cum copia ultima expiravit'); exemplaria plana (indices, caches, proiectiones, sonda, acta accessus) rebuildabilia et purganda; metadata (genera, tempora, mensurae) manent visibilia; secreta iam in actis destructio non sanat (tesserae in ordines, non acta).

FIXURA PROBATIONIS: sectiones exemplaris (iter, invitatio, CSRF, origo, frenum, restitutio, redire, revocare) ad suitas componentium migrandae; exemplar deinde consumptor tenuis.

## Audit (2026-12-15)
verdict: partly done
evidence: built since: include/cives.h, credentialia.h, invitationes.h,
  ianua.h (all added 2026-10-20, 'ianua T1-T4'), admissio.h (OAuth 2.1
  server), aead.h (ChaCha20-Poly1305 over BearSSL) and arca*.h
  (volume sealed into a bucket, per-object wrapped keys,
  arca_forma.h:15-38; added 2026-12-02). Not found: an OAuth CLIENT
  (no PKCE/code_challenge outside admissio), userinfo/introspection
  (grep in lib/admissio.c: nothing). apps/exemplar/exemplar_nucleus.c
  still reads usor.creatus / tessera.mutata acts with phc
  (1014-1040), apparently as a legacy reader - not checked whether new
  acts still carry hashes. include/personae.h is the contacts library,
  not this 'personae'.
suggest: rewrite: mark part I (cives, credentialia, invitationes,
  ianua) and sealing (aead, arca) done; leave OAuth client, userinfo,
  and purging old hashes from the acts.
