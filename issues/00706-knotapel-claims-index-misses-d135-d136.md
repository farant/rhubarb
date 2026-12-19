<!-- issue 00706 | source: audit of 2026-12-15 | written 2026-12-15 -->
# knotapel claims.md has no entry for demos 135 and 136

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: knotapel/claims.md
platforms: all
found by: audits/2026-12-15/R06-knotapel-archivum-vendor.md F9

## What is wrong

knotapel/CLAUDE.md calls claims.md "the live claims index" and says
every audit updates it in the same commit. D126 to D134 and D137 are
cited in it; D135 (singlet ranks) and D136 (TL braid closures) are
not cited at all, though both have a findings.md, a main.c and a
snapshot. Neither findings.md mentions claims.md or a KC address.

## Where

- `knotapel/CLAUDE.md:20` `- current status lives in \`claims.md\` (the live claims index: ...) ... every audit updates claims.md in the same commit as its correction notes`
- `grep -cE 'D13[56]|Demo 13[56]' knotapel/claims.md` gives 0
- `knotapel/demo_135_singlet_ranks/findings.md`, `knotapel/demo_136_tl_braid_closures/findings.md`

## Why it matters

If D135 and D136 produced claims, the index that is meant to hold the
current status misses them; if they did not, nothing records that, so
a reader cannot tell an omission from a null result.

## Suggested fix

Add KC lines for D135 and D136, or one line saying they carry no
claim and why.

## How to verify

`grep -nE 'D13[56]' knotapel/claims.md` returns the new lines.
