<!-- issue 00160 | source: tabularium 01M1NBEVM0EF01EDKK8E0E7CJG | written 2026-12-15 -->
# md: CommonMark oracle — classes of the 54 remaining examples (pinned at 1270/1324)

slug: commonmark-oracle-remaining-example-classes
tabularium id: 01M1NBEVM0EF01EDKK8E0E7CJG
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-04   last event: 2026-09-16
tags: md, oraculum, commonmark, polire
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

After B3 (fd2aa566) the gate probatio_md_oraculum is pinned [pinna = a
recorded score that may only move one way] at 1270/1324, only rising.
54 remain:
(a) GFM 0.29 emphasis, 10 — expectations of the spec version, not
defects;
(b) tabs after container markers, 4 (#5, 6, 7, 9) — column arithmetic
in the line form, annoying but instructive;
(c) Unicode space/punctuation classes + case folding in labels, 5
(#353, 354, 540, 206, 548) — a table of Unicode classes;
(d) multi-line link titles/descriptions, 3 (#196, 208, 541);
(e) the full HTML5 entity table, 1 (#25) — mechanical, ~2,100 entities
to vendor and generate, the cheapest gain;
(f) the GFM autolink extension 5, tagfilter 1, '\|' in a table code
span 1 — features, not defects;
(g) raw html comment #625, bare autolinks in the core #608/611 (a GFM
choice).

Recommended order: (e) entity table, (b) tabs, (d), (c); (a) and (f)
deliberately skipped unless a consumer asks. Tools:
silva.oraculum(n) gives all failures and the raw example; ORACULUM_*
by hand.

## Notes

- 2026-09-15: Found by html H10 (2026-09-15, probatio_html_md): md
  passes through raw an HTML block with a NON-ASCII tag name
  ('<if⟨condition⟩>' ... '</if⟨⟩>' in sabaw.md); CommonMark requires an
  ASCII tag name (letters, digits, hyphen), so by the spec the line is
  a paragraph and the angle brackets should be escaped to '&lt;'. A
  polishing class: recognising HTML blocks / inline raw HTML — ASCII
  names only. Effect: the html parser finds one defect in the output
  (a close without a match), pinned MALA_EXSPECTATA [expected defects]
  in probatio_html_md; when md is fixed the pin goes red and is
  promoted to zero.
- 2026-09-16: Entity table DONE 2026-09-15 (html O2b-4):
  lib/entitates_html (a table of 2,231 GENERATED from Python's
  html.entities, tools/entitates_html_generare.sh -probare; binary
  search + HTML5 decoder) shared by md and html. md_decoctum dropped
  its table of 57 and keeps the CommonMark rule (name with ';' exact);
  the decode buffer is length*2 (formerly +4: '&nGt;' 5 -> 6 bytes = a
  latent overflow). md oracle 1270 -> only 1272: it was "the cheapest",
  the gain small — the remaining classes (tables/tabs) are larger. The
  computus gold was regenerated (memory columns used/idle/peak, because
  of the buffer).

## Original (Latin)

titulus: md: oraculum CommonMark - classes LIV exemplorum restantium (pinna 1270/1324)

corpus: Post B3 (fd2aa566) porta probatio_md_oraculum 1270/1324 pinnata, solum ascendens. Restant LIV: (a) GFM 0.29 emphasis X - exspectationes versionis spec, non vitia; (b) tabuli post marcas continentium IV (#5,6,7,9) - arithmetica columnarum in forma linearum, molesta sed instructiva; (c) classes Unicode spatii/interpunctionis + plicatio litterarum in titulis V (#353,354,540,206,548) - tabula classium Unicode; (d) tituli/descriptiones nexuum multilineae III (#196,208,541); (e) tabula entium HTML5 plena I (#25) - mechanica, ~MMC entia vendenda et generanda, lucrum vilissimum; (f) extensio autonexuum GFM V, tagfilter I, '\|' in verbatim tabulae I - facultates, non vitia; (g) commentum html crudum #625, autonexus nudi in nucleo #608/611 (electio GFM). Ordo commendatus: (e) tabula entium, (b) tabuli, (d), (c); (a) et (f) consulto omissa nisi consumptor poscat. Instrumenta: silva.oraculum(n) fracturas omnes et exemplum crudum dat; ORACULUM_* manu.

## Audit (2026-12-15)
verdict: partly done
evidence: class (e) is done (the 2026-09-16 note);
  md/probationes/probatio_md_oraculum.c:36 `#define PINNA_PRAETERITA
  1272` — still 1272, so no other class has been closed since. The
  non-ASCII HTML tag-name case is still pinned:
  html/probationes/probatio_html_md.c:55-63 MALA_EXSPECTATA holds a 1
  for sabaw.md.
suggest: rewrite — drop (e) and list the remaining 52, with the
  non-ASCII tag-name class added
