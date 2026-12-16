<!-- issue 00349 | source: tabularium 01M51K6DQXDG4DBR215GCKD0W2 | written 2026-12-15 -->
# pictor: vicus starts slowly because opening a picture replays its whole history

slug: pictor-slow-vicus-start-history-replay
tabularium id: 01M51K6DQXDG4DBR215GCKD0W2
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-16   last event: 2026-10-16
tags: (none)
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
2026-10-16 (worktree secunda, colloquia T6b): launching vicus [the
house desktop/terminal app] takes 9-13 s; 'sample' shows about 89% in
vicus_aperire -> pictorem_montare -> pictor_documentum_aperire ->
historia_aperire -> proicere_ad -> proiectio_applicare -> verrere ->
sigillum_imprimere -> delineare_pixelum: opening a picture REPLAYS its
whole brush history pixel by pixel, at mount time, for a tab that is
not even visible.

Ideas: mount pictor [the paint program] documents lazily (the first
time the pane is shown), and/or keep a rendered checkpoint so opening
does not replay everything.

Side effect fixed separately in secunda (T6b): restored tmux terminals
now wait until vicus answers before attaching (tmux treats query
replies later than 5 s as typed keys).

Belongs to the pictor line, not colloquia.

## Notes
(none)

## Original (Latin)
titulus: pictor: initium vici tardum (historia tota replicatur)

corpus: 2026-10-16 (secunda, colloquia T6b): launching vicus takes
9-13 s; 'sample' shows ~89% in vicus_aperire -> pictorem_montare ->
pictor_documentum_aperire -> historia_aperire -> proicere_ad ->
proiectio_applicare -> verrere -> sigillum_imprimere ->
delineare_pixelum: opening a picture REPLAYS its whole brush history
pixel by pixel, at mount time, for a tab that is not even visible.
Ideas: mount pictor documents lazily (first time the pane is shown),
and/or keep a rendered checkpoint so opening does not replay
everything. Side effect fixed separately in secunda (T6b): restored
tmux terminals now wait until vicus answers before attaching (tmux
treats query replies later than 5 s as typed keys). Belongs to the
pictor line, not colloquia.

## Audit (2026-12-15)
verdict: cannot tell
evidence: lib/vicus_applicatio.c:1559-1600, pictorem_montare, still
  calls pictor_montare at mount time; no lazy path was seen for
  pictor (other shared volumes are opened lazily, 'pigre', e.g.
  2396-2446). pictor documents have had history checkpoints since
  before the ticket (lib/pictor_documentum.c:1605-1609, from
  f9a66947a, 2026-10-08), so the replay seen may be from the last
  checkpoint on. vicus's start time was not measured.
suggest: keep (re-measure the start before working on it)
