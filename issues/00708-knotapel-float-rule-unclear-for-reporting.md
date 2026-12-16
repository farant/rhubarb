<!-- issue 00708 | source: audit of 2026-12-15 | written 2026-12-15 -->
# knotapel's no-floating-point guidance has no stated exemption and is not followed by the exact audits

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: knotapel/CLAUDE.md, knotapel/demo_117..125
platforms: all
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F8

## What is wrong

knotapel/CLAUDE.md asks the team lead to "100% avoid floating point"
because float artifacts have crept into results. The exact-audit
demos D117 to D125 nonetheless declare many doubles and call the
math library (D117: 21 lines with `double`, D119: 72, D125: 59, by
`grep -cw double`). Much of this is likely the replay of the original
float code being audited, plus timing and reports; the audit did not
trace whether any double reaches a decision. The guidance states no
exemption, so a reader cannot tell a permitted use from a breach.

## Where

- `knotapel/CLAUDE.md:22` `- for team lead: it might be worthwhile to just 100% avoid floating point, occasionally we have artifacts in results that are from floating point, ...`
- `knotapel/demo_119_*/main.c` (72 lines with `double`), likewise D117-D125.

## Why it matters

The rule exists to keep float artifacts out of exact claims. Without
saying where floats are allowed, the exact audits cannot be checked
against it, and a float that does reach a comparison would not stand
out.

## Suggested fix

Say in CLAUDE.md that floats are allowed for reports, timing and the
replay of audited float code, never for a decision or a comparison
that a claim rests on; then check each exact-audit demo against that.

## How to verify

Read the amended line, and for each of D117-D125 confirm that no
double feeds an `if`, a sort key or a count that a KC claim cites.
