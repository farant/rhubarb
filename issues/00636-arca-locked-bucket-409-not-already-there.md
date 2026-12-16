<!-- issue 00636 | source: audit of 2026-12-15 | written 2026-12-15 -->
# arca treats only 412, not a locked bucket's 409, as "already there", so a re-put fails the sealing run

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: likely
area: lib/horreum.c, lib/arca_situla.c (arca, the sealed backup into a bucket)
platforms: all; shows only against a real bucket with a lock rule (Cloudflare R2)
found by: M08-storage-identity-commerce-time.md F2

## What is wrong

arca writes each sealed object with a create-only PUT (`If-None-Match`).
When the object is already in the bucket, it expects the storage
client horreum to return `HORREUM_CONDITIO` (the "precondition failed"
error kind), and treats that as "already there, carry on".

horreum maps only HTTP 412 / `PreconditionFailed` (and 304) to
`HORREUM_CONDITIO`. Cloudflare's bucket-lock documentation says the lock
check runs before `If-None-Match`, so in a locked bucket a create-only
PUT of an existing object answers 409 `ObjectLockedByBucketPolicy`.
That 409 falls through to `HORREUM_MALUM` (generic error), and arca's
bucket layer arca_situla fails.

The arca worklog recorded this on 2026-12-08 from the documentation,
not from a probe, and no later entry closes it. Nothing in either file
mentions 409 or ObjectLocked.

## Where

- `lib/horreum.c:2108` `si (chorda_aequalis_literis(codex, "PreconditionFailed"))`
- `lib/horreum.c:2116` `si (status == CDXII || status == CCCIV)` (412 or 304 -> `HORREUM_CONDITIO`)
- `lib/arca_situla.c:1154` `si (!bene && e.genus == HORREUM_CONDITIO)`
- `lib/arca_situla.c:1325` `si (!bene && !magnum && e.genus == HORREUM_CONDITIO)`
- `lib/arca.worklog.md`, heading "2026-12-08 — a locked bucket answers
  409, not 412 (found in documentation, not yet probed)": "So on the real
  (locked) bucket, re-putting a small blob or keyring object that exists
  - a crash between blob and segment, or the same blob in two volumina -
  would fail the sealing run for good."
- `grep -n '409\|ObjectLocked' lib/horreum.c lib/arca_situla.c` prints nothing.

## Why it matters

The real backup bucket is locked (that is its purpose). A crash between
writing a blob and writing its segment, or one blob shared by two
volumes, leaves an object that every later run will try to re-put. Each
such run would then fail, so backups stop until someone intervenes. The
test double (simulacrum) has no lock, so no test sees this.

## Suggested fix

First probe it on the one-day-lock test bucket, as the worklog plans.
Then either map 409 with code `ObjectLockedByBucketPolicy` to
`HORREUM_CONDITIO` in horreum's error mapping (only that code, not
every 409), or have arca_situla HEAD the object before each create-only
PUT. Add a simulacrum mode that answers 409 for existing objects so a
test covers it. The same worklog entry notes that a locked bucket also
refuses completing multipart uploads begun before a rule change; check
that path too.

## How to verify

Against the locked test bucket: seal once, then seal again after
deleting the local record of one sealed blob, so arca re-puts an
existing object. Before the fix the run fails with a generic error;
after it, the run completes and reports the object as already there.
