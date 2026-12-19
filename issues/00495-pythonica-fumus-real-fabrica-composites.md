<!-- issue 00495 | source: tabularium 01M5N6A2PR44W00Z8HYR1VXWK8 | written 2026-12-15 -->
# pythonica and fabrica-fumus as real fabrica composites (per-section members), for consistency

slug: pythonica-fumus-real-fabrica-composites
tabularium id: 01M5N6A2PR44W00Z8HYR1VXWK8
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-23   last event: 2026-10-23
tags: fabrica, pythonica, fabrica-fumus, compositum, portae
within: none
born of (natum-de): decision "gate reruns: receipts scoped to owed
  coverage (A, shadow first), then fabrica composites gate by gate
  (B)" (decretum 01M5MWJZETPNHW7SKJGHDC4A8Z)
blocked by / blocks / follows / relates to: none

## Description
[pythonica = the Python test gate; fabrica-fumus = the build system's
smoke-test gate; fabrica = the house build system.]

Fran 2026-10-23: "at some point it will be worthwhile to do a real
fabrica migration just for consistency's sake". Started instead with
option 1: split each gate into a hermetic part and a live-tree part,
using translatio receptorum [carrying over receipts] (decision
…DC4A8Z).

The real migration needs:
- a fabrica composite kind for script members, beside probationes_c;
- pythonica's 60 top-level groups restructured into a section table
  (like credo v2's CredoSectio), each runnable alone;
- fabrica_fumus.sh cases made independently runnable;
- declared inputs for Python members (Python reads are not traced).

It gains per-section memoization on EVERY pass, first pass and commits
included. Option 1's hermetic/live tags are the first cut of member
boundaries.

## Notes
- 2026-10-23: Option 1 is done in worktree quinta, splitting each gate
  into a hermetic part and a live part, using the observed reads:
  - 92bc1033: pythonica (pura [pure] 197 s) + pythonica-arboris
    [tree] (72 s); checks 597 = 597.
  - 0dfa3ae2: fabrica-fumus (pura 46 s, reads 16 tracked files) +
    fabrica-fumus-vivus [live] (21 s; cases VI VII VIII XI XXXIII XLI
    + the live half of XLVII).
  The real composite migration (this wish) stays open; the split tags
  are the first cut of member boundaries.

## Original (Latin)
titulus: pythonica and fabrica-fumus as real fabrica composites (per-section members), for consistency

corpus: Fran 2026-10-23: "at some point it will be worthwhile to do a real fabrica migration just for consistency's sake". Started instead with option 1: split each gate into a hermetic part and a live-tree part, using translatio receptorum (decretum …DC4A8Z).

The real migration needs:
- a fabrica composite kind for script members, beside probationes_c;
- pythonica's 60 top-level groups restructured into a section table (like credo v2's CredoSectio), each runnable alone;
- fabrica_fumus.sh cases made independently runnable;
- declared inputs for Python members (Python reads are not traced).

It gains per-section memoization on EVERY pass, first pass and commits included. Option 1's hermetic/live tags are the first cut of member boundaries.

## Audit (2026-12-15)
verdict: still valid
evidence: the gates are still the option-1 split: pythonica/probare.sh
  (line 11 declares `<porta titulus="pythonica-arboris" ...>`,
  `-arboris` runs probatio_silva_arboris.py) and tools/fabrica_fumus.sh
  beside tools/fabrica_fumus_vivus.sh. No fabrica composite for
  pythonica or fabrica-fumus found in any aedificatio.stml.
suggest: keep
