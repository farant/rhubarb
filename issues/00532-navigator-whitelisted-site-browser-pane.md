<!-- issue 00532 | source: tabularium 01M5Z1Y795167YDQERB889DGG4 | written 2026-12-15 -->
# navigator: a browser pane in vicus for whitelisted sites (Wikipedia first), pages not scrolls, saved articles

slug: navigator-whitelisted-site-browser-pane
tabularium id: 01M5Z1Y795167YDQERB889DGG4
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: navigator, vicus, interret, wikipedia, lector
other fields: natura = visio (a vision)
anchored to: project-specs/navigator-spec.md
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Fran 2026-10-27. A separate browser pane (not part of lector [the
reader]) for a whitelist of sites done well, starting with Wikipedia.
Reader-view style: per-site adapters turn content into our own
document model and one consistent paginated layout in our elements (no
site CSS/JS). Bookmarks Yahoo-style, drill down by root domain. Opened
articles are saved; a refresh keeps a new version only if a content
diff shows real change. Pictures later, in fixed boxes with palette +
dithering; a lector-like sentence reader later. Reuse lector parts by
pulling them into shared component libraries where it fits; divergence
is fine. Spec draft: project-specs/navigator-spec.md (in secunda), with
open questions in section IX.

## Notes
(none)

## Original (Latin)
titulus: navigator: latus navigatoris in vico - situs albi (Wikipedia primum), paginae non volumina, articuli servati

corpus: Fran 2026-10-27. A separate browser pane (not part of lector) for a whitelist of sites done well, starting with Wikipedia. Reader-view style: per-site adapters turn content into our own document model and one consistent paginated layout in our elements (no site CSS/JS). Bookmarks Yahoo-style, drill down by root domain. Opened articles are saved; a refresh keeps a new version only if a content diff shows real change. Pictures later in fixed boxes with palette + dithering; a lector-like sentence reader later. Reuse lector parts by pulling them into shared component libraries where it fits; divergence fine. Spec draft: project-specs/navigator-spec.md (secunda), with open questions in section IX.

## Audit (2026-12-15)
verdict: partly done
evidence: navigator is built: lib/navigator.c, navigator_bibliotheca.c,
  navigator_paginae.c, navigator_petitio.c, navigator_entitatum.c with
  worklogs. project-specs/navigator-spec.md section VIII marks N1, N2,
  N3 (all steps through N3.5b), N4 (except maybe N4.4) and N6 DONE
  2026-10-27..29; N3.6 (refresh/versions), N5 (pictures, dithered) and
  N7 (notes overview) have no DONE mark. Section IX still has two open
  questions (infobox layout, notes-overview thumbnails).
suggest: rewrite: retitle to the remaining phases (N3.6, N5, N7) or
  close and file those separately
