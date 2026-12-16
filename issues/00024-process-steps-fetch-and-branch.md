<!-- issue 00024 | source: tabularium 01KXP1AWPGQAYWTVV8QSQCME7K | written 2026-12-15 -->
# Process steps fetch and branch (a pair over a context substrate)

slug: process-steps-fetch-and-branch
tabularium id: 01KXP1AWPGQAYWTVV8QSQCME7K
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-16   last event: 2026-07-16
tags: gesta, k3
within: facilitating development
blocked by / blocks / follows / relates to: none

## Description
E1 par 6: both steps read fields from the context thing: fetch reads
one attribute, branch dispatches on it (a forward jump within the same
run). The pair is indivisible: branch without fetch is useless. The
substrate for context flow is a decision of its own. fetch_into in the
oracle [the TypeScript reference implementation] is DEAD (never read).

## Notes
(none)

## Original (Latin)
Gradus fetch + ramus (par substrati contextūs)

E1 par 6: ambo lectiones camporum ex re contextūs sunt - fetch legit
attributum unum, ramus in eo dispensat (saltus antrorsum intra cursum
eundem). Par indivisibile: ramus sine fetch inutilis. Substratum
fluxūs contextūs = decisio propria. fetch_into in oraculo MORTUUM
(numquam lectum).

## Audit (2026-12-15)
verdict: still valid
evidence: the step engine in gesta/fontes/gesta.c (~6560-6720)
  dispatches on step species "porta", "opus" and "actio" only; no
  fetch or branch step. ("ramus" in gesta.c is a different thing: a
  branch of the store, gesta.c:1490.)
suggest: keep
