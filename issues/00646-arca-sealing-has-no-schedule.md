<!-- issue 00646 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Nothing runs arca on a schedule: no timer, unit or deploy script seals the volumen

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: arca (bin/arca, tools/arca_*.sh, project-specs/arca-spec.md)
platforms: all
found by: M08-storage-identity-commerce-time.md F2

## What is wrong

The backup tool `bin/arca` (seal, snapshot, restore, verify, ...) is
built, but nothing runs it. The spec says sealing is driven "by a
timer: acts as segments, blobs once each, a snapshot weekly", yet no
timer, launchd plist, systemd unit, cron line or deploy script exists.
The only scripts naming `bin/arca` build it (`tools/arca_struere.sh`)
or smoke-test it (`tools/arca_fumus.sh`). The spec lists "the timer"
among live steps each waiting on Fran's go, so this is pending rather
than forgotten, but until it is done backups happen only when someone
types the command.

Also open from the same worklog: "I5 (kit, spec II.4) not built", the
recovery kit; `init` prints the arca id and the phrase only.

## Where

- `project-specs/arca-spec.md:19` "by a timer: acts as segments, blobs once each, a snapshot weekly."
- `project-specs/arca-spec.md:360` "Live steps, each on Fran's go: the R2 smoke run; the timer and the ..."
- `lib/arca.worklog.md` item 6: "I5 (kit, spec II.4) not built."
- Search: files naming `bin/arca` are only project-specs/arca-plan-2.md,
  aedificatio.stml, tools/arca_fumus.sh, tools/arca_struere.sh and the
  two worklogs.

## Why it matters

A backup that is not run on a schedule silently stops protecting new
data. Nothing reports how old the last seal is, so the gap would be
found only at restore time.

## Suggested fix

When Fran gives the go: add the timer (launchd on the Mac mini, or a
systemd timer on the server that holds the volumen) that runs
`bin/arca seal` and the weekly `snapshot`, and have `bin/arca status`
report the age of the last successful seal so a check or the shell can
warn when it is stale. Build the recovery kit (I5) in the same pass.
Fix the 409 fault first (issue arca-locked-bucket-409-not-already-there),
or the scheduled runs will fail on the real bucket.

## How to verify

After installing the timer, wait one period and run `bin/arca status`:
it should show a seal newer than the period. Stop the timer and check
that status reports the seal as stale.
