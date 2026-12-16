<!-- issue 00876 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# uuid.h's example names UUID_NAMESPACE_DNS, which is defined nowhere

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/uuid.h
platforms: all
found by: inventory/out/L21.md, section uuid (Missing, third item: the stale example, not the missing feature)

## What is wrong
The parameter note for `uuidv5_creare` gives "e.g., UUID_NAMESPACE_DNS"
as the namespace argument. No such macro or constant exists anywhere in
the repository, so the example cannot be followed as written; a caller
must type the RFC 4122 Appendix C namespace string by hand.

## Where
- `include/uuid.h:58` ` * namespace:   Chorda UUID namespace (e.g., UUID_NAMESPACE_DNS)`
- `grep -rn UUID_NAMESPACE_DNS`: only that line

## Why it matters
A header example that does not compile sends the reader looking for a
definition that is not there. Small.

## Suggested fix
Either define the four standard namespaces (DNS, URL, OID, X.500) as
string macros in uuid.h, or change the example to a literal UUID
string.

## How to verify
`grep -rn UUID_NAMESPACE_DNS` finds a definition, or the example no
longer names it.
