<!-- issue 00444 | source: tabularium 01M5AJYEEXZ1CGJ0B68AWF7P8M | written 2026-12-15 -->
# widget: one medium and one low-severity finding (library audit of 2026-10-18)

slug: widget-click-focus-ignores-scale
tabularium id: 01M5AJYEEXZ1CGJ0B68AWF7P8M
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, widget, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Medium-severity findings (1):

- Click-to-focus turns mouse pixels into cells with a fixed 6x8
  (scale I [1]), but manager_widget_reddere [the widget manager's
  render] passes the caller's scala [scale] to the widgets, which draw
  cells at VI*scala x VIII*scala [6*scale x 8*scale] (pagina.c:178,
  schir[the text breaks off here in the original] (lib/widget.c:247-251:
  character_latitudo = VI; ... click_y_char = (i32)eventus->datum.mus.y
  / (VIII);)

Low-severity findings (1):

- When the focused widget does not consume Shift-Tab, the manager
  moves focus FORWARD, because it tests only clavis [key] ==
  CLAVIS_TABULA [Tab] and never looks at modificantes [modifiers].
  (lib/widget.c:308-314: si (eventus_ad_widget.datum.clavis.clavis ==
  CLAVIS_TABULA) { manager_widget_focus_proximum(manager); redde VERUM;
  } [if the key is Tab, focus the next widget and return true])

Probes [sondae]: build/sonda/widget_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: widget: 1 media, 1 humilia (audit 2026-10-18)

corpus:
MEDIA (1):
- Click-to-focus turns mouse pixels into cells with a fixed 6x8 (scale I), but manager_widget_reddere passes the caller's scala to widgets, which draw cells at VI*scala x VIII*scala (pagina.c:178, schir (lib/widget.c:247-251 character_latitudo = VI; ... click_y_char = (i32)eventus->datum.mus.y / (VIII);)

HUMILIA (1):
- When the focused widget does not consume Shift-Tab, the manager moves focus FORWARD, because it tests only clavis == CLAVIS_TABULA and never looks at modificantes. (lib/widget.c:308-314 si (eventus_ad_widget.datum.clavis.clavis == CLAVIS_TABULA) { manager_widget_focus_proximum(manager); redde VERUM; })

Sondae: build/sonda/widget_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/widget.c:251 still divides the mouse y by a fixed VIII
  ("8 pixels per character height"); lines 308-314 still move focus
  forward on CLAVIS_TABULA without looking at the modifiers.
suggest: keep
