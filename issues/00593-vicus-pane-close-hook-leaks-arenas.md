<!-- issue 00593 | source: tabularium 01M72W9CG0FYDTA76ZY9H2M01Z | written 2026-12-15 -->
# vicus: a closed pane releases nothing - a close hook is needed for panes with their own arenas (statuae)

slug: vicus-pane-close-hook-leaks-arenas
tabularium id: 01M72W9CG0FYDTA76ZY9H2M01Z
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-10   last event: 2026-11-10
tags: vicus, statuae, memoria
within: -
blocked by / blocks / follows / relates to: -
other fields: natura = consilium (a design proposal); signed Fable 5.2

## Description

Found in statuae T9 (2026-11-10). A vicus [UI shell] pane kind has
only 'montare' [mount] and 'describere' [describe] (include/vicus.h
VicusGenus). latus_montare (lib/vicus.c:355) allocates the montation
in the vicus arena; when a pane leaves the stack (vicus_acervo_redire
truncates the Xar) nothing is called. Panes that keep their own
arenas therefore leak them when closed and reopened: the statuae
pane has three (index, model, frame) - a few MB normally, 30-50 MB if
exemplaria ran (its arena is ~29 MB at 360x451). statuae_dimittere
exists and frees them but vicus never calls it. A pane that stays in
the stack is reused, not remounted, so the leak is per
close-and-reopen. Options: (a) add an optional 'dimittere' [release]
to VicusGenus / VicusFacies, called wherever a latus [pane] is
dropped (acervo_redire, stack truncation, tab close, app exit); (b)
keep the house pattern (everything in the vicus arena) and make
statuae allocate its frame from a bounded, reused block; (c) accept
for now. Shared interface, so Fran's decision.

## Notes
(none)

## Original (Latin)
titulus: vicus: latus clausum nihil dimittit - uncus clausurae pro lateribus cum piscinis propriis (statuae)

corpus:
Found in statuae T9 (2026-11-10). A vicus pane kind has only 'montare' and 'describere' (include/vicus.h VicusGenus). latus_montare (lib/vicus.c:355) allocates the montation in the vicus arena; when a pane leaves the stack (vicus_acervo_redire truncates the Xar) nothing is called. Panes that keep their own arenas therefore leak them when closed and reopened: the statuae pane has three (index, model, frame) - a few MB normally, 30-50 MB if exemplaria ran (its arena is ~29 MB at 360x451). statuae_dimittere exists and frees them but vicus never calls it. A pane that stays in the stack is reused, not remounted, so the leak is per close-and-reopen. Options: (a) add an optional 'dimittere' to VicusGenus / VicusFacies, called wherever a latus is dropped (acervo_redire, stack truncation, tab close, app exit); (b) keep the house pattern (everything in the vicus arena) and make statuae allocate its frame from a bounded, reused block; (c) accept for now. Shared interface, so Fran's decision.

## Audit (2026-12-15)
verdict: still valid
evidence: include/vicus.h:218-224 VicusGenus is still titulus,
  mensura, montare, describere, ctx - no dimittere; VicusFacies
  gained focus_amissus (mundus-plan T1) but no release hook.
  statuae_dimittere (lib/statuae.c:1538) has no caller in lib/ or
  apps/.
suggest: keep (Fran's decision among a/b/c).
