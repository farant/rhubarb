<!-- issue 00071 | source: tabularium 01KYAMMMF58FZDX981X0KZJA7H | written 2026-12-15 -->
# Arca: a household secrets daemon (encrypted at rest, unlocked like ssh-agent)

slug: arca-household-secrets-daemon
tabularium id: 01KYAMMMF58FZDX981X0KZJA7H
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-24   last event: 2026-10-08
tags: visio, tcp, instrumenta, apps
within: secret management (regio)
blocked by / blocks / follows / relates to:
  - follows: optchat + vates: endless conversation (Taelin's OptChat) in C89 over measured API credits [parked work, parcatum = parked] (01M4CKDZ9HMQSSQG8GCX5ESQM6)

## Description

From the villa conversation (2026-07-24, Fran): "have a daemon running and let me as a user be able to store secrets probably encrypted at rest (maybe there is a password i would have to type to load them into memory? kind of like ssh with password plus sshd?) this way i could store stuff like access tokens that could then be used across multiple projects (or could be scoped to particular projects) - slightly inspired by sops". DESIGNED: (1) a PRIVATE store outside git, encrypted at rest - the crypto already explored 2026-07-20 in the wanted ticket 01KY0P5GG9: Monocypher XChaCha20-Poly1305 + Argon2 ("secrets" named there explicitly, before the need); (2) a per-project MANIFEST OF REQUIREMENTS, COMMITTABLE (not secret!): "this project needs a DigitalOcean token with these capabilities, a Cloudflare token with these permissions" - public requirements, never values; solves "does this machine have what this project needs?" and the setup of a new machine; (3) an ssh-agent-style lock: a passphrase once per session, secrets decrypted in memory, served over a unix socket, optional re-lock on idle; (4) access: any local process, scoped by name (Fran: "not concerned about claude chasing after secrets adversarially"). A NAMED FUTURE: an OPAQUE mode - Claude USES a secret without SEEING it (last-moment substitution + output scrubbing), so an agent can deploy without the token entering the context. SEQUENCE: villa first (no secrets in v1), then arca with the providers' API as the first real consumer.

## Notes

- 2026-10-08: FRAN'S ADDITIONS 2026-10-07 (the optchat/vates conversation): (1) ENCRYPTED IN THE REPOSITORY, sops-style - names in the clear (readable diffs), each value AEAD (XChaCha20-Poly1305) with the key path as associated data (swapping between names impossible), one MAC over the file (silent deletion/reordering impossible); git = backup + machine sync for free. This amends the earlier design (store OUTSIDE git). (2) UNLOCK BY AN SSH KEY WITHOUT TOUCHING THE PRIVATE KEY (villa doctrine): ssh-agent only signs; signatures are deterministic (ed25519 RFC 8032; rsa-sha2-256 PKCS#1 v1.5) -> the agent signs a fixed challenge 'arca-v1:<store id>', BLAKE2b(signature) = KEK [key-encryption key]. A dedicated key ~/.ssh/arca (ed25519) is advised (Fran has only id_rsa; rotating the login key does not break arca); never to be sent through agent forwarding (a hostile host could sign the challenge). (3) A PASSPHRASE 'at certain moments': Argon2id -> a SECOND RECIPIENT (a recovery path if the ssh key is lost) and optionally a second factor for high-value values; the daemon holds the DEK [data-encryption key] per session. (4) CRYPTO: Monocypher alone suffices (XChaCha20-Poly1305, Argon2, BLAKE2b); BearSSL only for an age-style RSA wrap (adding without unlocking) - rejected, because it needs to touch the private key. (5) THE CLAUDE SIDE (the OPAQUE mode made concrete, in order of strength): in-process consumption (optchat -> arca socket -> vates; never env/argv/plain file - the 09-23 incident would have been prevented); a peer guard in the daemon (LOCAL_PEERPID, the parent chain; a 'not for agents' secret is refused if Claude Code is an ancestor - caveat: a session's '!' commands are descendants too); a PreToolUse hook against plain output. PostToolUse redaction NOT VERIFIED - to be checked first in the plugin-authoring docs. ORDER DECIDED (Fran via AskUserQuestion): vates -> optchat v1 (key in ~/.rhubarb/anthropic.clavis 0600, outside all repositories, read in-process) -> arca (its own spec) with vates/optchat as the first real consumer. Seam: vates_anthropic_aperire takes the key FROM THE CALLER, never reads the environment.

## Original (Latin)

titulus: Arca: daemon secretorum domesticus (cifrata quiescens, sera ut ssh-agent)

corpus:

Ex colloquio villae (2026-07-24, Fran): "have a daemon running and let me as a user be able to store secrets probably encrypted at rest (maybe there is a password i would have to type to load them into memory? kind of like ssh with password plus sshd?) this way i could store stuff like access tokens that could then be used across multiple projects (or could be scoped to particular projects) - slightly inspired by sops". DESIGNATA: (1) conservatorium PRIVATUM extra git, cifratum quiescens - crypto iam explorata 2026-07-20 in desiderato 01KY0P5GG9: Monocypher XChaCha20-Poly1305 + Argon2 ("secreta" ibi nominata expresse, ante necessitatem); (2) MANIFESTUM REQUISITORUM per proiectum, COMMITTIBILE (non secretum!): "hoc proiectum poscit tessera DigitalOcean cum his facultatibus, tessera Cloudflare cum his permissionibus" - requisita publica, valores numquam; solvit "habetne haec machina quod hoc proiectum poscit?" et apparatum machinae novae; (3) sera more ssh-agent: tessera semel per sessionem, secreta decifrata in memoria, per fossam unix ministrata, re-seratio otiosa optionalis; (4) accessus: processus localis quilibet, per nomen scopatus (Fran: "not concerned about claude chasing after secrets adversarially"). FUTURUM NOMINATUM: modus OPACUS - Claude secreto UTITUR sine eo VIDENDO (substitutio ultimo momento + purgatio effusionis), ut agens deployare possit sine tessera in contextum intrante. SEQUENTIA: villa prima (nulla secreta v1), deinde arca cum API provisoris ut consumptore primo vero.

## Audit (2026-12-15)

verdict: still valid (name now taken)
evidence: no secrets daemon found. The name 'arca' has since been
  given to a different, approved thing: project-specs/arca-spec.md:1
  "arca - a volumen sealed into a bucket" (backup, approved
  2026-12-01) and lib/arca*.c / include/arca.h implement it. The
  step before arca is in: lib/vates.c exists and
  lib/vicus_quaestio_interna.c:63, :91 reads the key from
  $HOME/.rhubarb/anthropic.clavis; lib/secretum_posix.c gives 0600 /
  O_NOFOLLOW secret files; lib/aead.c, argon2id.c, blake2b.c exist
  (the crypto the design names). No optchat found in lib/ or apps/.
suggest: rewrite - rename the secrets daemon (arca now means the
  bucket backup) and note that vates and the secret-file and crypto
  units are in place.
