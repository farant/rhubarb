<!-- issue 00383 | source: tabularium 01M5AJCVKJXG4T7YFR3MXTC22W | written 2026-12-15 -->
# canon: two medium findings (audit 2026-10-18)

slug: canon-unicitas-super-registry-slice
tabularium id: 01M5AJCVKJXG4T7YFR3MXTC22W
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, canon, media
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
canon is the document-rules (schema) library. MEDIUM (2):
- A unicitas [uniqueness] rule with super='*' or
  super='parens/titulus' gets past the load guard
  (_attributum_declaratum accepts '*' as any element and strips
  'parens/'). canon_iudicare [judge/validate] then compares the super
  token [text cut off in the ticket] (lib/canon.c:4054-4065 (unicitas
  loop, chorda_aequalis(*n->titulus, **t)))
- canon_registrum_quaerere [look up in the registry] is documented as
  returning the path 'ex piscina' [from the pool], but it returns a
  slice that points into the catalogus text. The slice is not
  NUL-terminated and lives only as long as the cat [cut off]
  (include/canon.h:344-345 vs lib/canon.c canon_registrum_quaerere
  'redde via;' (via = chorda_praecidere(campi.elementa[I])))

Probes: build/sonda/canon_*.c (./tools/sonda.sh VIA). Report:
https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: canon: 2 media (audit 2026-10-18)

corpus: MEDIA (2):
- A unicitas rule with super='*' or super='parens/titulus' gets past the load guard (_attributum_declaratum accepts '*' as any element and strips 'parens/'). canon_iudicare then compares the super token (lib/canon.c:4054-4065 (unicitas loop, chorda_aequalis(*n->titulus, **t)))
- canon_registrum_quaerere is documented as returning the path 'ex piscina', but it returns a slice that points into the catalogus text. The slice is not NUL-terminated and lives only as long as the cat (include/canon.h:344-345 vs lib/canon.c canon_registrum_quaerere 'redde via;' (via = chorda_praecidere(campi.elementa[I])))

Sondae: build/sonda/canon_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: rhubarb dd41b2c2e. The unicitas check (now lib/canon.c:
  4053-4065) still compares each node's title with the raw super
  token by chorda_aequalis, with no handling of '*' or of a
  'parens/titulus' form. include/canon.h:345 still documents the
  result as 'via canonis (ex piscina)', while canon_registrum_quaerere
  (lib/canon.c:4718, ~4764-4767) still returns a chorda_praecidere
  slice of the catalogus text. Load guard (_attributum_declaratum)
  not re-read. Not re-run.
suggest: keep; update line numbers
