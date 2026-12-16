<!-- issue 00030 | source: tabularium 01KXP1C9271824FT857GC3D3QM | written 2026-12-15 -->
# The claimed status in process advancement (if claiming ever matters)

slug: claimed-status-in-step-engine
tabularium id: 01KXP1C9271824FT857GC3D3QM
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-16   last event: 2026-07-16
tags: gesta, k3
within: multi-user or worktree usage
blocked by / blocks / follows / relates to: none

## Description
E3: the claim lifecycle is DEAD in the live system (0 of 591 tasks
assigned). The status susceptum [claimed] remains legal, but nothing
dispatches on it. If multi-agent work produces real claiming, the step
engine should treat claimed steps differently (assigned in the task
step, paths per agent). No urgency.

## Notes
(none)

## Original (Latin)
Susceptum in provectione (si susceptio umquam refert)

E3: vita susceptionis in systemate vivo MORTUA (0/591 assignata) -
status susceptum legalis manet sed nihil in eo dispensat. Si
multi-agens susceptionem realem parit: motor gradus susceptos aliter
tractet (assignatum in opus-gradu, viae per agentem). Nulla urgentia.

## Audit (2026-12-15)
verdict: still valid
evidence: susceptum remains a legal state of the opus kind
  (gesta/fontes/tabularium.c:131-133) and is listed with pendens as
  open work (tabularium.c:8305, 9052), but the step engine in
  gesta/fontes/gesta.c never mentions susceptum. The 0/591 figure was
  not re-measured.
suggest: keep
