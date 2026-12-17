<!-- issue 00240 | source: tabularium 01M3NC8KWWKPZZWKG30SPXMFV8 | written 2026-12-15 -->
# piscina: a new block is sized from the PREVIOUS block's offset (necessaria + initia) - over-allocation?

slug: piscina-new-block-oversized-from-old-offset
tabularium id: 01M3NC8KWWKPZZWKG30SPXMFV8
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-29   last event: 2026-09-29
tags: piscina, memoria, mensura
within: none
anchored to: lib/piscina.c
blocked by / blocks / follows / relates to: born of (natum-de):
  "html_arbor: segmented Xar read as a flat table (_acervum_reponere
  with novi)" (parked work, clausum = closed)

## Description
[piscina = the memory arena; alveus = a block of the arena.]

lib/piscina.c _allocare_interna (l.145-176): when a request does not
fit, `necessaria = ordinatus_offset + mensura` [needed = aligned offset
+ size] is computed against the CURRENT (full) block, and a new dynamic
block is sized `mensura_alvei_initia * II` [initial block size x 2], or
`necessaria + initia` when necessaria exceeds that. So the new block's
capacity includes the OLD block's fill: each new block has spare room
about the size of the previous block's usage. The comment says
"alveus ad mensuram petitionis (+ basis)" [a block the size of the
request (+ base)] - i.e. the REQUEST size was intended. Evidence: in a
piscina created with initia 16, two consecutive 64-byte Xar segments
landed contiguous (p4 == p0 + 64) during an html parse, 2026-09-28
(...11BN). Effects to measure before touching: (1) memory overhead of
real piscinae (maximus_usus [peak use] vs the sum of capacities) on big
workloads (stml.c, silva, html corpus); (2) whether anything depends on
the accidental headroom. Fix candidate: size the new block by
`mensura + ordinatio + initia`. lib/piscina owes every gate - Fran
decides whether and when.

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: piscina: alveus novus ex offset alvei PRIORIS mensuratur (necessaria + initia) - superallocatio?

corpus: lib/piscina.c _allocare_interna (l.145-176): when a request does not fit, `necessaria = ordinatus_offset + mensura` is computed against the CURRENT (full) block, and a new dynamic block is sized `mensura_alvei_initia * II`, or `necessaria + initia` when necessaria exceeds that. So the new block's capacity includes the OLD block's fill: each new block has spare room about the size of the previous block's usage. The comment says "alveus ad mensuram petitionis (+ basis)" - i.e. the REQUEST size was intended. Evidence: in a piscina created with initia 16, two consecutive 64-byte Xar segments landed contiguous (p4 == p0 + 64) during an html parse, 2026-09-28 (…11BN). Effects to measure before touching: (1) memory overhead of real piscinae (maximus_usus vs sum of capacities) on big workloads (stml.c, silva, html corpus); (2) whether anything depends on the accidental headroom. Fix candidate: size by `mensura + ordinatio + initia` for the new block. lib/piscina owes every gate - Fran decides whether and when.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/piscina.c:222-262 (now around these lines, not 145-176):
  `necessaria` is still taken from the current, full block's offset
  (:216, :229), and a new block is sized `mensura_alvei_initia * II`
  or `necessaria + mensura_alvei_initia` (:240-262), so the old
  block's fill still counts toward the new block's size. The comment
  at :245 still says 'alveus ad mensuram petitionis (+ basis)'.
suggest: keep (Fran decides whether and when; measure first)
