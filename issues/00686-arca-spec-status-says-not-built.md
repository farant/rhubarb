<!-- issue 00686 | source: audit of 2026-12-15 | written 2026-12-15 -->
# arca-spec.md's status line still says "Not built"

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: project-specs/arca-spec.md
platforms: all (documentation)
found by: M08-storage-identity-commerce-time.md F15

## What is wrong

The status line of the arca spec (the sealed backup into a bucket)
reads "APPROVED 2026-12-01 ... Not built". Plans 1 and 2 (T1-T10) were
built on 2026-12-01 and 12-02: include/arca.h, arca_forma.h,
arca_phrasis.h and the rest exist, with bin/arca and its tests.

## Where

- `project-specs/arca-spec.md:3-4` "**Status: APPROVED 2026-12-01** (Fran: "i think the spec looks great"), after a section-by-section discussion. Not built."

## Why it matters

Readers (including the plan's map, which cited a spec line as evidence
that backup was absent) take the spec's status line as the truth about
the code.

## Suggested fix

Change the status to "Built 2026-12-01..02 (plans 1 and 2); open: the
timer, the recovery kit (I5), the locked-bucket 409 fault", pointing to
lib/arca.worklog.md.

## How to verify

Read the status line.
