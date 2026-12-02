# arca - a volumen sealed into a bucket (spec)

**Status: APPROVED 2026-12-01** (Fran: "i think the spec looks great"),
after a section-by-section discussion. Not built. Written in quarta from
`../rhubarb-plan/briefs/backup-revised-spec.md` (the decisions there
are Fran's, 2026-12-01) and from the code at 6ac2f4d7a. `arca` and the
other new names are working names (section VII).

Goal: **the server is never the only home of a household's records,
and a household can be set up again from a bucket and a small kit.**

A toolbox over a plain volumen and a bucket, with one blessed path.
The pieces take a volumen and a bucket scope, never a server or an
app.

## I. The blessed path

- A household has one server. Its volumina are sealed into one bucket
  by a timer: acts as segments, blobs once each, a snapshot weekly.
- A lost device is replaced by signing in and syncing.
- A lost server is rebuilt from the bucket with the recovery kit. The
  rebuilt volumen keeps its replica id and gets a new **incarnation
  id**; devices see the new id and resync from zero.
- The promise covers every act and every blob. Tables an app keeps
  beside its acts come back only as of the last snapshot.
- Live session state never enters the act log.
- This code never overwrites or deletes anything in the bucket.

Rulings changed, to be recorded in `communio-spec.md` with the plan:
D8 "acts of replica R, from N to M" becomes "acts of this volumen in
its own order"; D8b's separate key records become a wrapped key in
every object's header.

## II. Units

| Unit | Header | Depends on |
|---|---|---|
| Cipher | `aead.h` | vendored BearSSL |
| Sealed object format | `arca_forma.h` | aead, anulus |
| Keyring and phrase | `arca_anulus.h` | aead, sigillum, moneta, argon2id |
| Volumen side | `arca_volumen.h` | volumen, scrinium |
| Sealer, restore, verify | `arca.h` | all above, horreum_cliens |
| Tool | `tools/arca.c` | arca |

### II.1 `aead.h` - ChaCha20-Poly1305 (RFC 8439)

```c
#define AEAD_CLAVIS  XXXII
#define AEAD_VECTOR  XII
#define AEAD_SIGNUM  XVI

/* in loco; signum scribitur */
vacuum aead_sigillare (constans i8* clavis, constans i8* vector,
    constans i8* aad, i32 aad_n, i8* data, i32 n, i8* signum);

/* in loco; FALSUM si signum non congruit - data tunc nulla fiunt */
b32 aead_aperire (constans i8* clavis, constans i8* vector,
    constans i8* aad, i32 aad_n, i8* data, i32 n,
    constans i8* signum);
```

`lib/tls13_recordum.c` calls these for its ChaCha20 suite and loses
its private copy. Tag comparison is constant time.

### II.2 Random bytes: `moneta_octeti_fortuiti`

Already in the house (`include/moneta.h`): bytes from `/dev/urandom`
with no fallback; FALSUM leaves the output untouched and the caller
refuses. Every key, vector and salt here comes from it. (The draft
proposed a new `fortuita.h`; amended 2026-12-01 when this was found.)

### II.3 The sealed object format

One format for every object. All integers big-endian.

```
caput (LXXVI octeti)
  0  IV    "ARCA"
  4  I     forma = 1
  5  I     genus: 1 segmentum, 2 imago, 3 massa, 4 anulus
  6  II    0
  8  IV    numerus magistrae (genus 4: 0)
 12  IV    mensura frusti plani = 1048576
 genera 1-3:
 16  XII   vector involucri (fortuitus)
 28  XXXII clavis obiecti involuta
 60  XVI   signum involucri
 genus 4:
 16  XXXII sal (fortuitus)
 48  IV    m_cost_kib
 52  IV    t_cost
 56  IV    lanae
 60  IV    versio (n in claves/<n>, >= 1)
 64  XII   0
corpus
  frusta: quodque = planum sigillatum + signum (XVI)
```

- **Object key**: 32 random bytes per object, never reused.
- **Wrap** (kinds 1-3): `aead_sigillare` with the master's wrapping
  key, the random vector, and associated data = header bytes 0..15
  followed by the object's bucket name. An object copied to another
  name does not open.
- **Chunks**: every chunk but the last holds exactly 1 MiB of plain
  bytes. Chunk `i` uses vector = seven zero bytes, `i` as four bytes,
  then one byte that is 1 for the last chunk and 0 otherwise.
  Associated data = the 76 header bytes. An empty object is one last
  chunk of zero bytes. A missing, repeated, reordered or cut-off chunk
  fails to open.
- **Kind 4** has no wrapped key: its object key is Argon2id (the
  house `argon2id.h`, as `custodia` uses for passwords) of the
  canonical phrase and the salt, 32 bytes out, with the parameters in
  the header: 65536 KiB, 3 passes, 1 lane. (The draft said PBKDF2,
  which would have been new code; amended 2026-12-01.)

`arca_forma.h` gives a sealer and an opener that work chunk by chunk
(one chunk of memory each), so callers stream.

Added after the plan-1 review (2026-12-01):
- **An opened object is whole only if `arca_aperire_finire` says
  so.** The library cannot know which chunk is the last; the caller
  says, and must derive that from the object's byte length, never
  from a short read. An object cut after a full chunk opens every
  chunk it still has; only `finire` reports the cut.
- **An exact multiple of 1 MiB has two valid sealed sizes**: with the
  last full chunk marked last, or followed by an empty last chunk (a
  streaming sealer that learns of the end late). Nothing may infer
  the plain size from the object size.
- The entry points that take randomness or a salt as an argument are
  for tests and golden files only. Production code calls the variants
  that draw it, and draws fresh bytes on every retry.
- When reading a kind-4 header the Argon2id parameters must lie in
  8192..262144 KiB, 1..8 passes, 1..4 lanes. These are reader limits,
  not format: the arena ends the process when memory runs out, so a
  hostile header must not be able to ask for more than a small server
  has.

### II.4 Keyring, phrase, kit

The keyring is a small text, the same in the sealed bucket object and
in the server's 0600 file:

```
arca-anulus 1
arca <ULID arcae>
nomina <LXIV hex>
magistra 1 <LXIV hex>
magistra 2 <LXIV hex>
```

- Masters are independent random 32-byte secrets. New objects use the
  highest number. The ring only grows.
- Wrapping key of master `n` = HMAC-SHA256(master, "arca/involucrum/1").
- Blob name = hex of HMAC-SHA256(naming secret, "arca/massa/1:" +
  the blob's SHA-256 in hex). The naming secret never changes.
- The keyring is stored in the bucket as `claves/<n>` (kind 4),
  `n` counting up; the highest opens with the current phrase.
- **Each keyring object carries its own `n` inside the sealed
  header** (Fran 2026-12-01, after the review). The reader passes the
  number from the object's name and a mismatch is refused, so
  `claves/1` copied over `claves/9` does not open as version 9 and a
  restore cannot be handed an older ring unnoticed.
- **Phrase** (Fran 2026-12-01): generated, never chosen; shown once
  at `init` and at `phrase`. Never stored on the server. Form:
  eight Crockford characters in two groups, then five words, e.g.
  `7KQ2-M9TA arca flumen nidus porta vesper`.
  - Characters 1-7 are random (35 bits); the eighth is a check over
    the other seven and the five words, so a mistyped phrase is
    refused before the slow derivation runs.
  - Words come from a house list of 256 Latin words (8 bits each, 40
    bits), each with different first three letters. The list is a
    file in the repository; Fran reads it before it is used. It is
    part of the format: changing it needs a new format number.
  - 75 random bits in all.
  - Reading a phrase is forgiving. Among the eight characters:
    case, spaces and hyphens ignored; O read as 0, I and L as 1.
    After them: words separated by white space only (a hyphen or
    punctuation between words is refused), case ignored, and a word
    accepted from three letters up if what was typed is a prefix of
    the list word. What is derived from is the canonical form: the eight
    characters in capitals, a space, the words in full and lower
    case, single spaces.
- **Kit**: a printable text holding the bucket address and name, the
  read-only credential, the arca's id and the phrase.

### II.4a What an arca is (Fran 2026-12-01)

An arca is the thing that has **one keyring, one recovery kit and one
operator**. Its id is one ULID made at `init`, written in the keyring
and on the kit, and the top of the bucket layout. It is not a secret
and nothing reads meaning into it.

- A household has one arca today. Several arcae can share a bucket.
- A private internet (plan ARC 7.4.1.1, 8.1, 8.3) is a volumen, or a
  few, inside an arca - not the arca itself. Nested internets of one
  family on one server are several volumina in one arca.
- Whoever holds the kit opens every volumen in the arca. This is the
  trusted-server model of D8b: the operator can read all it hosts. An
  internet that must stay closed to that kit needs its own arca.
- Left to the federation work: whether an internet is named by a
  public key; a master per volumen inside one keyring (the header's
  master number already allows it); moving a volumen to another arca
  (a re-seal, since blob names depend on the naming secret).

### II.5 Bucket layout

```
<arca>/claves/<n>
<arca>/massae/<nomen massae>
<arca>/<replica>/acta/<incarnatio>/<k>-<M>-<B>
<arca>/<replica>/imagines/<incarnatio>/<M>-<B>
```

- `<arca>` is the arca's own id (section II.4a).
- `<replica>` is the volumen's replica id: stable across restores.
- `<incarnatio>` is a ULID, so the greatest is the newest.
- `k` counts segments from 1 with no gaps. `M` is the `seq` of the
  last act covered so far; `B` is the row number of the last blob
  covered so far. Numbers are zero-padded so names sort in order.
- A segment may add blobs and no acts, or acts and no blobs.

### II.6 Segment plaintext

Lines of JSON, keys in the order written here, numbers as decimal
strings, one `\n` after each line:

```
{"arca":"segmentum","forma":"1","replica":R,"incarnatio":I,
 "k":k,"ab":N,"ad":M,"massae_ab":B0,"massae_ad":B}
{"seq":..,"momentum":..,"genus":..,"datum":..,"hora":..,
 "machina":..,"replica":..,"basis_hora":..,"basis_machina":..,
 "basis_replica":..,"seq_originis":..}        (unum per actum)
{"massae":[{"sigillum":hex,"mensura":n}, ...]}  (ordine tabulae)
```

(The first line is one line; it is wrapped here.) A segment holds at
most 10000 acts and 8 MiB of plain text; a long backlog gives several
segments in one run. Same acts in, same bytes out.

### II.7 `arca_volumen.h` - what touches the file

These work through `volumen_scrinium` and know volumen's tables; that
knowledge is pinned by tests against a volumen made the normal way.

- `arca_volumen_incarnatio`: the incarnation id, kept in `praesentia`
  under `volumen/incarnatio`; absent means the replica id.
- `arca_volumen_massae_post`: blobs after a row number, in table
  order, with hash and size.
- `arca_volumen_imaginem_scribere`: the snapshot. A new file, built
  inside one read transaction: every table, index, view and trigger
  from its stored definition, all rows copied, except that each blob
  row keeps its hash with empty content. Returns `M` and `B`.
- `arca_volumen_actum_restituere`: writes one act back verbatim with
  its own `seq`, which must be the next number, and applies its file
  effect as the original volumen did (own acts at their path, foreign
  ones under `aliena/<replica>/`). Blob rows named by the act must
  exist already.
- `arca_volumen_massam_supplere`: fills an empty blob row from a
  file after checking its SHA-256 against the row's hash.
- `arca_volumen_incarnationem_novare`: writes a fresh incarnation id.

One change outside the toolbox: `communio_servus` answers `servus`
with the incarnation id where it sends the replica id today.

### II.8 Sealing one volumen

1. Find the stream's end. The local record `<volumen>.arca` (text:
   incarnation, `k`, `M`, `B`) is trusted only if the bucket listing
   agrees; otherwise the listing decides. A gap in `k` is an error.
2. If the incarnation has no snapshot yet, take one first.
3. In one read transaction, read acts after `M` and blobs after `B`.
4. Upload each new blob under its keyed name unless a HEAD shows it
   is there. Blobs above 8 MiB go multipart, eight chunks to a part.
5. Upload the segment create-only. "Already exists" counts as done.
6. Write the local record.

A segment in the bucket therefore means its blobs are there. A kill
at any point leaves a state the next run completes. Nothing new means
no upload.

### II.9 Restore

Into a path that must not exist; built beside it and renamed at the
end. A restore that is interrupted starts over.

1. Open the newest keyring version with the phrase, or read the
   server's keyring file.
2. Choose the incarnation (the newest unless one is named). Take its
   newest snapshot; if none, start from an empty volumen with the
   stream's replica id.
3. Apply every segment with `M` beyond the snapshot's, skipping acts
   at or below it, creating empty blob rows before acts need them.
4. Fetch every listed blob, check its hash, fill its row.
5. Write a new incarnation id.

### II.10 Verify and status

- `verify` (listing): `k` is unbroken for the newest incarnation and
  every blob named by its snapshot and segments has an object.
  `-specimen N` also downloads N random objects, opens them and
  checks blob hashes. `-acta` rebuilds the acts into a scratch
  directory and compares with the live volumen.
- `status`: age of the newest segment and snapshot per volumen. It
  needs only the read-only credential.

### II.11 The tool

`arca init | seal | snapshot | restore | verify | status | rotate |
phrase`. Exit 0 done, 1 failed, 2 misuse. One result line per run on
standard output; no secret in any output. A profile names the horreum
profile, the keyring file and the volumina to seal.

## III. Tests (done when)

All against `probationes/horreum_simulacrum.h`, no network.

- **aead**: RFC 8439 vectors; a flipped bit in ciphertext, tag or
  associated data refused; TLS suites unchanged.
- **forma**: round trip at 0, 1, 1 MiB - 1, 1 MiB, 1 MiB + 1 and
  several MiB; a dropped, repeated, reordered or cut-off chunk, a
  renamed object, a wrong master and a changed header byte each
  refused; one chunk of memory at a time.
- **anulus**: an object sealed under master 1 opens after master 2
  is added and after the phrase changes; the old phrase does not open
  the new keyring version; a keyring file not 0600 is refused; a
  phrase with one wrong character or word fails its check; every
  forgiving spelling of a phrase gives the same key; the word list
  has 256 entries with 256 different first three letters.
- **sealer**: a second run uploads nothing; without the local record
  the same names and plain bytes result; a fault injected at each
  step is completed by the next run; a blob larger than memory budget
  seals within one part of memory (measured against a transport that
  discards bytes).
- **snapshot**: holds every table of the source, an app's own table
  included; blob contents empty; taken while a writer appends.
- **restore**: acts equal the source (identity, bytes, order,
  numbers); the file manifest equals; blobs equal by hash; snapshot
  plus segments equals segments alone; a second restore gives a
  different incarnation and the same replica id; a device in the
  sync test rig resyncs against the restored server and an act it
  pushed after the last seal is on the server again.
- **verify**: a deleted object, an altered one and a gap in `k` are
  each reported by name.

One smoke script against a real R2 bucket, run only on Fran's word.

## IV. Requirements across units

- No secret in any log line, error, object name or URL; keys are
  wiped from memory after use where the code owns the buffer.
- The sealer only reads the volumen.
- C89, house conventions, no new dependency.

## V. Order of work

- **Plan 1** (`arca-plan-1.md`): aead, forma, anulus. Useful alone, and it
  fixes the on-bucket format.
- **Plan 2**: arca_volumen, sealer, snapshot, restore, verify, the
  tool, the `servus` line in communio_servus.
- Live steps, each on Fran's go: the R2 smoke run; the timer and the
  household's `init` on the server.

## VI. Not in this spec

Second provider copy; pruning; re-sealing under a new master;
redaction and crypto-shredding exercised; rebuilding app tables from
acts; padding or opaque names; compression; resumable restore; a
local S3 server library; push notification on failure; the catalog of
horreum-spec II.7 (the local record overlaps it).

## VII. Open, for Fran

Settled 2026-12-01: the names `arca` and `aead`; the phrase
form; the arca's id (II.4a).

1. **The word list**: 256 Latin words, to be drafted in plan 1 and
   read by Fran.
2. The R2 bucket, its two credentials and its lock rule; where kit
   copies live. None blocks plan 1.

## AUDIENDA (not verified while writing)

- That multipart completion can be made create-only on R2; the spec
  uses a HEAD before a blob upload instead and relies on the bucket
  lock to refuse an overwrite.
- `seq` density and act identities on the live server volumina (only
  three local volumina were checked).
- That copying tables by their stored definitions reproduces every
  table the server has (no virtual tables were looked for).
- How long a full resync takes on a phone with the real log.
- Argon2id at 64 MiB was not timed on the server (1 GB of memory).
- The bucket lock's 409 was read in Cloudflare's documentation, not
  probed.
