<!-- issue 00632 | source: tabularium 01M9YFSS4G6H1CPG8B0H7ZRSF6 | written 2026-12-15 -->
# Header audit 2026-12-15: 15 code faults + 25 false header promises, for Fran to review

slug: header-audit-findings-for-review
tabularium id: 01M9YFSS4G6H1CPG8B0H7ZRSF6
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-12-16 (UTC; 2026-12-15 local)   last event: same
tags: auditus-capitum, documentatio, capita
anchored to: project-specs/auditus-capitum-2026-12-15.md
within: none
blocked by / blocks / follows / relates to: none linked

## Description
Five read-only Opus 5.5 agents compared 31 headers with their code
(foundation, data formats, network, image/sound/git,
storage/process/credo). Findings in
project-specs/auditus-capitum-2026-12-15.md:
- section A = 15 real bugs (nuntium length wrap, tcp_mittere_omnia
  spins on a stalled peer, piscina_potesne_allocare ignores
  alignment, argumenta_conari_parsere exits, flatura maximum is not a
  maximum, base64 padding, stml label tabs, git sha256 substring,
  http 431, router truncation, credo fixtures over 16, ...);
- section B = about 25 comments that promise what the code does not
  do;
- section C = notes from the Q&A writers.
Only A1 (nuntium) was re-checked by the main session; the rest is
each agent's reading, graded certain/likely. Nothing was changed:
Fran reviews headers. Each line needs a decision: fix the comment,
fix the code, or leave it. 11 headers came back clean.

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: auditus capitum 2026-12-15: XV vitia codicis + XXV promissa capitum falsa, Frano recensenda

corpus: Five read-only Opus 5.5 agents compared 31 headers with their code (foundation, data formats, network, image/sound/git, storage/process/credo). Findings in project-specs/auditus-capitum-2026-12-15.md: section A = 15 real bugs (nuntium length wrap, tcp_mittere_omnia spins on a stalled peer, piscina_potesne_allocare ignores alignment, argumenta_conari_parsere exits, flatura maximum is not a maximum, base64 padding, stml label tabs, git sha256 substring, http 431, router truncation, credo fixtures over 16, ...); section B = about 25 comments that promise what the code does not do; section C = notes from the Q&A writers. Only A1 (nuntium) was re-checked by the main session; the rest is each agent's reading, graded certain/likely. Nothing was changed: Fran reviews headers. Each line needs a decision: fix the comment, fix the code, or leave it. 11 headers came back clean.

## Audit (2026-12-15)
verdict: still valid (awaiting Fran's review)
evidence: project-specs/auditus-capitum-2026-12-15.md is not in this
  checkout (dd41b2c2e, committed before the ticket), so the list
  itself could not be read. Two of its items were checked and still
  show in the code: A1 nuntium length wrap (lib/nuntium.c:134, 709,
  549-554) and the selectio chain fault (lib/selectio.c:1318-1379,
  its own ticket 01M9YG4X).
suggest: keep; consider splitting each section A bug into its own
  ticket as A1 and D1-D3 were
