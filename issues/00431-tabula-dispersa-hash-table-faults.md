<!-- issue 00431 | source: tabularium 01M5AJV23BDC6YZE4NFJJMT4BG | written 2026-12-15 -->
# tabula_dispersa: four medium and three low-severity findings, seven proposed tests (library audit of 2026-10-18)

slug: tabula-dispersa-hash-table-faults
tabularium id: 01M5AJV23BDC6YZE4NFJJMT4BG
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, tabula_dispersa, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
tabula_dispersa is the house hash table. Several lines in the original
are cut short; "[breaks off]" marks each place.

Medium-severity findings (4):

- tabula_dispersa_inserere [insert] (via _tabula_dispersa_crescere
  [grow]) / tabula_dispersa_creare [create]: re-run: 'ALLOCATIO
  PISCINAE FRACTA: fixa (indigentia 4544)' [pool allocation failed:
  fixed pool (shortfall 4544)], probe exit 1. piscina.h says
  piscina_allocare is 'fata[lis', fatal; breaks off]
  (lib/tabula_dispersa.c:228)
- tabula_dispersa_inserere (update of an existing key): re-run: with
  the fixed pool the update ends the process ('ALLOCATIO PISCINAE
  FRACTA', exit 1). With a dynamic pool, my probe build/sonda/tabula_
  [breaks off] (lib/tabula_dispersa.c:355)
- tabula_dispersa_iterator_proximum [iterator next] (mutation during
  iteration): re-run: 16 yields, one original key yielded twice, none
  missed. positus_currens [current position] keeps the old index into
  the newly rehashed sloti [slots] array, [breaks off]
  (lib/tabula_dispersa.c:556)
- tabula_dispersa_invenire_literis / continet_literis [find / contains,
  by C string] always hash with FNV-1a (_friare_literis) and compare
  raw bytes, ignoring tabula->friatio [the table's hash function] and
  tabula->comparatio [its comparison function], so they miss keys in
  any table cre[ated with others; breaks off]
  (lib/tabula_dispersa.c:448)

Low-severity findings (3):

- tabula_dispersa_inserere / invenire / delere [insert / find /
  delete] (empty key): re-run: everything returns FALSUM and numerus
  [count] stays 0. The rejection is DELIBERATE:
  probationes/probatio_tabula_dispersa.c:401 asserts 'Clavis [key;
  breaks off] (lib/tabula_dispersa.c:349)
- tabula_dispersa_inserere (key ownership / duplicate insert): re-run:
  the key is borrowed (datum == scratch). After the mutation both
  'alpha' and 'omega' miss, while numerus stays 1 and the iterator
  yi[elds; breaks off] (lib/tabula_dispersa.c:370)
- tabula_dispersa_creare / _proxima_potentia_2 [next power of 2]:
  re-run: both give cap=16, mask 0xf. n-- then the bit smear gives
  0xFFFFFFFF, and n++ wraps to 0, so the minimum of 16 applies. The
  mapping is non-monotoni[c; breaks off] (lib/tabula_dispersa.c:69)

Proposed tests [probationes propositae] (7; cases that behave
correctly but are not tested):

- _invenire_slotum [find slot] (probe bound, lines 136-139): a table
  with no VACUUM [empty] slot: 12 occupied + 4 tombstones in cap 16,
  built with a custom slot-controlling friatio; look up [breaks off]
- tabula_dispersa_inserere / delere (tombstone reuse in a collision
  chain, lines 375-378): A, B, C all hashing to 0; delete B, look up C
  (it must be found past the tombstone), re-insert B (it must reuse the
  tomb[stone; breaks off]
- tabula_dispersa_invenire_literis / _aequalis_literis_chorda: keys
  with embedded NUL ('a' vs 'a\0b' vs 'a\0c'), prefixes ('ab' vs
  'abc'), high bytes 0xC3 0xA9 0xFF, cstr = NIHIL and [breaks off]
- tabula_friare_fnv1a / tabula_friare_multiplicatio [FNV-1a hash /
  multiplicative hash]: fixed oracle vectors: fnv1a ''=811c9dc5,
  'a'=e40c292c, 'foobar'=bf9cf968, 'a\0b'=10f3abd2, C3A974FF=a0135530;
  djb2 'a'=0[breaks off]
- tabula_dispersa_inserere (growth, many doublings):
  creare_chorda(p,1), then 70000 inserts (13 doublings); invenire each;
  iterate once and count duplicates; check hash_cach[e; breaks off]
- tabula_dispersa_invenire: a stored value NIHIL vs. a miss with
  *valor_out preset to 0x1234
- tabula_dispersa_creare (degenerate friatio): a constant hash
  0xFFFFFFF0 above capacity, across growth with 2000 inserts and 667
  deletes

Probes [sondae]: build/sonda/tabula_dispersa_*.c (run with
./tools/sonda.sh VIA). Report [relatio]:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: tabula_dispersa: 4 media, 3 humilia, 7 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (4):
- tabula_dispersa_inserere (via _tabula_dispersa_crescere) / tabula_dispersa_creare: Re-run: 'ALLOCATIO PISCINAE FRACTA: fixa (indigentia 4544)', SONDA exitus 1. piscina.h says piscina_allocare is 'fata (lib/tabula_dispersa.c:228)
- tabula_dispersa_inserere (update of an existing key): Re-run: with the fixed pool the update ends the process ('ALLOCATIO PISCINAE FRACTA', exitus 1). With a dynamic pool, my probe build/sonda/tabula_ (lib/tabula_dispersa.c:355)
- tabula_dispersa_iterator_proximum (mutation during iteration): Re-run: 16 yields, one original key yielded twice, none missed. positus_currens keeps the old index into the newly rehashed sloti array,  (lib/tabula_dispersa.c:556)
- tabula_dispersa_invenire_literis / continet_literis always hash with FNV-1a (_friare_literis) and compare raw bytes, ignoring tabula->friatio and tabula->comparatio, so they miss keys in any table cre (lib/tabula_dispersa.c:448)

HUMILIA (3):
- tabula_dispersa_inserere / invenire / delere (empty key): Re-run: everything returns FALSUM and numerus stays 0. The rejection is DELIBERATE: probationes/probatio_tabula_dispersa.c:401 asserts 'Clavis (lib/tabula_dispersa.c:349)
- tabula_dispersa_inserere (key ownership / duplicate insert): Re-run: the key is borrowed (datum == scratch). After the mutation both 'alpha' and 'omega' miss, while numerus stays 1 and the iterator yi (lib/tabula_dispersa.c:370)
- tabula_dispersa_creare / _proxima_potentia_2: Re-run: both give cap=16, mask 0xf. n-- then the bit smear gives 0xFFFFFFFF, and n++ wraps to 0, so the minimum of 16 applies. The mapping is non-monotoni (lib/tabula_dispersa.c:69)

PROBATIONES PROPOSITAE (7; casus recte se gerentes sed non probati):
- _invenire_slotum (probe bound, lines 136-139) - a table with no VACUUM slot: 12 occupied + 4 tombstones in cap 16, built with a custom slot-controlling friatio; look up
- tabula_dispersa_inserere / delere (tombstone reuse in a collision chain, lines 375-378) - A, B, C all hashing to 0; delete B, look up C (it must be found past the tombstone), re-insert B (it must reuse the tomb
- tabula_dispersa_invenire_literis / _aequalis_literis_chorda - keys with embedded NUL ('a' vs 'a\0b' vs 'a\0c'), prefixes ('ab' vs 'abc'), high bytes 0xC3 0xA9 0xFF, cstr = NIHIL and 
- tabula_friare_fnv1a / tabula_friare_multiplicatio - fixed oracle vectors: fnv1a ''=811c9dc5, 'a'=e40c292c, 'foobar'=bf9cf968, 'a\0b'=10f3abd2, C3A974FF=a0135530; djb2 'a'=0
- tabula_dispersa_inserere (growth, many doublings) - creare_chorda(p,1), then 70000 inserts (13 doublings); invenire each; iterate once and count duplicates; check hash_cach
- tabula_dispersa_invenire - stored value NIHIL vs. a miss with *valor_out preset to 0x1234
- tabula_dispersa_creare (degenerate friatio) - a constant hash 0xFFFFFFF0 above capacity, across growth with 2000 inserts and 667 deletes

Sondae: build/sonda/tabula_dispersa_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid (fourth finding checked; others not re-run)
evidence: lib/tabula_dispersa.c:453 tabula_dispersa_invenire_literis
  still hashes with friatio_fnv1a_literis and compares through
  _invenire_slotum_literis, ignoring tabula->friatio and
  tabula->comparatio; continet_literis (line 489) calls it. The
  growth, update and iteration findings were not re-checked; the
  comment at line 244 ("olim tabula_dispersa_inserere per slotum
  veterem") suggests the growth path has been touched since.
suggest: keep (re-run the probes for the other findings)
