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
