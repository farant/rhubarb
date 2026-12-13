# r2_gubernatio worklog

## 2026-12-09 - T6: the Cloudflare calls, with no network (aerarium-plan T6)

`include/r2_gubernatio.h` + `lib/r2_gubernatio.c`: builds the four
requests (read bucket, create bucket, read lock rules, set lock rule)
and reads the two kinds of answer. It sends nothing; T7's tool runs
the requests through an `HttpVectura`.

### The calls

Host `api.cloudflare.com`, prefix `/client/v4`:

- `GET  /accounts/<id>/r2/buckets/<name>`
- `POST /accounts/<id>/r2/buckets`, body
  `{"name","locationHint"?,"storageClass":"Standard"}`
- `GET  /accounts/<id>/r2/buckets/<name>/lock`
- `PUT  /accounts/<id>/r2/buckets/<name>/lock`, body
  `{"rules":[{"id":"aerarium-sera","enabled":true,"prefix":"",
  "condition":{"type":"Age","maxAgeSeconds":N}}]}` or
  `{"type":"Indefinite"}`

Headers: `Authorization: Bearer <token>`, `cf-r2-jurisdiction` (always
sent, also for `default`), `Content-Type: application/json` on the two
calls with a body.

### Read in Cloudflare's documentation, not yet seen live

Read 2026-12-08 and again 2026-12-09 (the API reference pages for R2
buckets and bucket locks). The plan's AUDIENDA said the two GET paths
were inferred; the reference pages do show them, as written above.
Still to be seen live in T8:

- The answer envelope `{"success","errors":[{"code","message"}],
  "messages","result"}`, with `result: null` on failure.
- Bucket fields `name`, `creation_date`, `location`, `jurisdiction`,
  `storage_class`. The reader needs only `name`; the other three may
  be absent (then empty). **Not known:** whether `location` comes back
  in lower case (`enam`) as the reference lists it, or upper case.
  T7 should compare it without regard to case, and should treat a
  different location as a remark and not a failure: `locationHint` is
  only a hint.
- An absent bucket answers 404 (error code 10006 in the examples seen).
  The reader treats ANY 404 on the bucket read as "absent". If the
  account id is wrong the create that follows fails too, so nothing
  wrong can be made.
- Lock rules: `result.rules` is documented as optional. Absent is read
  as an empty list. Whether a bucket with no rules answers `[]`, no
  `rules` field, or an error status is not known. A 404 on the lock
  read is a failure here (nothing is changed).
- Condition types are `Age` (`maxAgeSeconds`), `Date` (`date`) and
  `Indefinite`. The reference also lists jurisdictions `fedramp` and
  `fedramp-high`; this code refuses them.
- Bucket names: the reference says 3 to 64 characters, no hyphen first
  or last. This code allows 3 to 63 (the S3 rule), so every name it
  accepts is valid on both sides.

### Decisions

- **A fourth rule kind, `R2_SERA_ALIA`** (not in the plan's enum): a
  rule read back that this tool does not describe (`Date`, an unknown
  type, an `Age` that is not a whole number of days from 1 to 36500).
  Reading it does not fail; it simply never matches, so the tool will
  report a difference and change nothing. A reader that failed on an
  unknown rule kind would hide the bucket's real state.
- **`r2_sera_congruit` is the only gate before a PUT** (T7 must also
  send the PUT only when the list read back is empty): exactly one
  rule, enabled, empty prefix, same condition.
- **No request for DELETE exists in this file.** The mutation check
  swaps `HTTP_GET` for `HTTP_DELETE` and the method assertion fails.
- **The token.** It is checked before use: 1 to 4096 bytes, each
  0x21..0x7E, so it cannot carry a line break into the headers. It is
  copied into the caller's piscina inside the request (the house HTTP
  request takes C strings), so T7 must use a short-lived piscina for
  requests. The account id and bucket name are checked again in every
  builder, so nothing odd can reach the URL path.
- **Causes** are built only from the status and from Cloudflare's own
  error list, when the body is a JSON object: at most three errors,
  each message cut at 150 bytes, bytes outside printable ASCII shown
  as `?`. A body that is not JSON (an HTML error page) is never copied.
  The whole cause stays under 600 bytes.
  **Left for T7:** these readers never see the token, so they cannot
  strip it from a JSON error message that echoed it. `r2_condere` has
  the token and should replace any occurrence in its output lines
  before printing.
- **The description reader is strict**: unknown or repeated attribute,
  unknown element, stray text, repeated bucket name, missing or second
  `<sera>`, `dies` with a sign, a leading zero or more than 5 digits,
  `perpetua` with any value but `verum`, a second root element.
  `iurisdictio` is required (no silent default for something that
  cannot be undone); `locus` may be absent.
- Additions to the plan's structs: `titulus` in `R2SitulaStatus` (so
  T7 can check the answer names the bucket it asked for) and
  `identitas` in `R2Regula` (for T7's warning lines).

### Evidence

- `probatio_r2_gubernatio.c`: 8 sections, 774 assertions, 0.2 s. Seen
  failing first at link (no library file).
- Mutation plants: 92 planted in `lib/r2_gubernatio.c`, 92 red (each
  named a failing assertion). Three pairs first covered each other
  or were equivalent; the tests were tightened before the run (exact
  cause endings, a `dies` value that wraps 32 bits into range, a
  status 300 and 199 with a good body).
- A fact worth keeping: `36500 * 86400 = 3 153 600 000` fits the
  house's unsigned `i32`, but not a signed 32-bit integer. The body is
  built from `s64`.

## 2026-12-09 - T7: the whole run and the tool `bin/r2_situla`

`r2_condere` (in `lib/r2_gubernatio.c`) is the whole behaviour of both
verbs. `lib/r2_instrumentum.c` holds the tool's own logic (arguments,
reading the description, reading the token from a descriptor) and
`tools/r2_situla.c` is only `principale`, which passes descriptor 0 and
the ordinary HTTP transport and prints the two text buffers. Same
split as `bin/aerarium` (T5), for the same reason: the test calls the
tool's logic in its own process with a scripted transport, so it
cannot pass against a stale binary and can never reach the network.

### What one bucket costs in requests

- nothing to do: read bucket, read lock (2 GET)
- bucket exists, no rule: GET, GET, PUT, then both read again (5)
- bucket absent: GET, POST, GET, PUT, GET, GET (6)

After any change both are read again and the line is printed from
what was read back, not from what was sent.

### Decisions

- **The lock PUT is sent in exactly one case:** `condere`, and the
  rule list just read is empty. Any non-empty list is left alone; if
  it does not match, the line says `ALIA`, a warning shows described
  and found, exit 1. The run goes on to the next bucket (a difference
  is not a failure).
- **A failure stops the run** (transport error, bad status, answer
  that cannot be read, an answer naming another bucket, a bucket gone
  after its own creation). Buckets later in the description are not
  touched. Lines already printed stay.
- **A rule set but not read back** (the server said yes and the list
  is still empty) is a difference: line `sera nulla`, exit 1.
- **Location** is compared without regard to case and a different one
  is only a remark; a different jurisdiction or storage class is a
  difference (exit 1), nothing is changed.
- **The token never reaches output.** Every line and warning passes
  through one function that replaces the token with `[signum]`, turns
  bytes outside printable ASCII into `?` and cuts at 800 bytes. This
  closes the gap noted in T6 (a JSON error message that echoes the
  token).
- **Exit codes of the tool:** 0 all as described; 1 a difference or a
  failure (also an unreadable or bad description); 2 misuse (argument
  count, unknown verb, token empty, over 4096 bytes, or with a
  character outside 0x21..0x7E). On 2 and on a bad description no
  request is sent. The description is read before the token.
- The token is read to the end of input into a stack buffer that is
  zeroed before return; surrounding white space is dropped. It is
  also copied into each request inside the tool's piscina, which dies
  with the process. `RLIMIT_CORE` is set to 0 first.
- `r2_responsum_successus` was added for the PUT answer: status 2xx
  and `success: true`, `result` not looked at (its shape for this
  call is not documented clearly, and the read-back is the real
  check).

### The scripted world in the test

`probatio_r2_gubernatio.c` has a small in-memory Cloudflare
(`Mundus`): buckets with a location, a jurisdiction and the lock
result as JSON text; it records every request; it answers 403 to any
request whose `Authorization` header is not exactly the test token;
it can inject one fault (method + path ending + status + body, after
skipping N matches), break the transport, ignore a PUT, or lie about
a bucket's name or storage class. Created buckets report their
location in upper case on purpose.

A trap met while writing it: the house `i32` is unsigned, so
`saltus-- <= 0` wrapped and silenced the fault for every later run on
the same world. Count down only when above zero.

### Evidence

- 15 sections, 1191 assertions, 0.2 s; seen failing first at link.
- Mutation plants: 37 in the two library files (26 in `r2_condere`
  and its helpers, 11 in the tool logic), 37 red. Among them: the
  lock PUT sent although rules exist; `inspicere` creating or
  setting; the token not stripped from output; the run going on after
  a failure. Listing the targets first showed seven untested paths;
  tests were added for each before the run, and two redundant bits of
  code were removed.
- Every run in the test also asserts: no DELETE, no unknown method,
  the right token on every request, the token in no output; and for
  `inspicere`, no POST and no PUT.
- By hand: `printf '' | bin/r2_situla inspicere /dev/null` prints
  "descriptio legi nequit aut vacua est", exit 1; `bin/r2_situla`
  alone prints usage, exit 2. Neither touches the network.
- Not verified: any real call (T8); TLS to `api.cloudflare.com` under
  the house trust store.

## 2026-12-12 - T8, first live try: two findings before any request

Fran made the vault, stored the token and ran
`aerarium aperire cloudflare-r2-admin -- r2_situla inspicere ...`.
The vault opened and started the tool; the tool refused the token
before sending anything (exit 2). Nothing reached Cloudflare.

1. **`aerarium` printed its own usage text after the command exited
   with code 2.** Its dispatcher printed usage whenever the result
   equalled its own "misuse" code, and `aperire` returns the command's
   code. Fixed in `lib/aerarium_instrumentum.c`: usage is printed at
   the misuse sites themselves; test "codex infantis" now runs
   `exit 2` and asserts no usage text (seen failing first).
2. **The refusal did not say why.** One message covered empty, too
   long and bad character. `r2_situla` now names the case, and for a
   bad character gives the token's length, the position, and the kind
   (space, tab, ESC, control, non-ASCII). No byte of the token is
   printed. The stored secret was 39 bytes, so the likely cause is a
   stray character from the paste (possibly bracketed-paste markers,
   since the vault reads the terminal with echo off).

Open question for the vault: should `aerarium ponere` warn (not
refuse) when a typed secret contains ESC or other control characters?
A secret is arbitrary bytes by design, but from a terminal a control
character is almost always a paste accident.

## 2026-12-12 - T8 step 2: first real answer from Cloudflare

After the token was stored again (from the clipboard through a file
with `ponere -ex-filo ... -renovare`; the first stored value was not
the token: 39 bytes with a space at position 13), the read-only run
printed:

    r2 arca-proba: abest
    r2 arca-proba: abest locus - iurisdictio - sera nulla

Seen live for the first time:
- TLS to `api.cloudflare.com` verifies under the house trust store.
- The token (53 bytes, so the newer prefixed form) is accepted in
  `Authorization: Bearer`.
- An absent bucket is read as absent (so the answer was a 404).
One request was sent (GET bucket); nothing was created.

Practical notes: a long command pasted into the terminal broke in
two once (the tool printed its usage); `~/.rhubarb/r2/inspicere.sh`
now holds the read-only command with full paths. Pasting a secret at
the echo-off prompt is fragile; the clipboard-to-file route worked.

Still not seen live: creating a bucket, the case of `location`, the
answer for a bucket with no lock rules, the PUT answer.

## 2026-12-12 - T8 step 3: the test bucket made live

On Fran's word ("yes, lets go for it"), `condere` against the real
account, test bucket only:

    r2 arca-proba: creata locus enam iurisdictio default sera dies 1

and `inspicere` right after:

    r2 arca-proba: iam aderat locus enam iurisdictio default sera dies 1

No warning line in either run, exit 0 both times. So, live and as the
documentation said, with no code change needed:
- create bucket (POST) and its answer;
- a new bucket's lock list reads as empty (the PUT was sent, which
  only happens for an empty list);
- set lock rule (PUT) and its answer;
- the rule reads back as one enabled `Age` rule of 86400 seconds with
  an empty prefix (it matched, otherwise the line would say `ALIA`);
- the bucket answer carries location and jurisdiction; the location
  matched the hint (no remark was printed). Its letter case is not
  visible in the output, which lowers it; not needed.

Not exercised live: `Indefinite`, a jurisdiction other than default,
an existing bucket with a foreign rule (tested offline only).

The bucket `arca-proba` now exists with a 1-day lock. The tool never
deletes; removing it is a dashboard action for Fran.

## 2026-12-12 - whole-branch review: two fixes

A fresh reviewer read the branch (no critical finding). Two important
findings in this library, both reproduced by the reviewer with a fake
transport and both now pinned by tests that were seen failing first:

1. **A missing `rules` field was read as an empty list**
   (`r2_responsum_serae`), and `r2_condere` then sent the PUT, which
   replaces the whole list. An answer with the rules under any other
   field name would have had real rules overwritten. Now only
   `"rules":[]` is empty; a missing field falls into the existing
   "rules non tabulatum" refusal and nothing is sent. The earlier test
   that pinned "result without rules -> rule is set" was wrong and is
   replaced by its opposite.
   **Consequence to watch:** if a rule-less bucket really answers with
   no `rules` field, `condere` now stops right after creating a bucket
   (bucket present, no rule, cause printed). A second throwaway bucket
   will show which it is.
2. **A token cut in half survived the output filter.** Readers cut
   Cloudflare's message at 150 bytes (a rule prefix at 32, and
   `locus` is lower-cased) before `_emittere` replaced the token, so a
   token straddling the cut came through in part. `_mittere` now
   replaces the token in the response BODY before any reader sees it.
   Lesson: a filter on output must run before anything that can
   truncate or transform the text, not after.

Deferred minors are listed in the plan ("Whole-branch review").

## 2026-12-12 - live check after the review fix

`condere` with a second throwaway bucket in the description, with the
stricter reader (61c0631e7):

    r2 arca-proba: iam aderat locus enam iurisdictio default sera dies 1
    r2 arca-proba-2: creata locus enam iurisdictio default sera dies 1

So a bucket with no lock rules answers with an explicit empty list
(`"rules":[]`): the tool only sends the PUT for that shape now, and it
was sent. The open question from the review is closed; no reader
change was needed. Two throwaway buckets exist on the account
(`arca-proba`, `arca-proba-2`), each with a 1-day lock.
