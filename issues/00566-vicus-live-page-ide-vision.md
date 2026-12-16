<!-- issue 00566 | source: tabularium 01M6F0SY0YDY9DA8HAS3N8XSFG | written 2026-12-15 -->
# vicus page IDE: program on the left (scriba), the running app on the right, hot reload with no 'run'; a HyperCard analogue shares the same base

slug: vicus-live-page-ide-vision
tabularium id: 01M6F0SY0YDY9DA8HAS3N8XSFG
kind: wanted (natura: visio, a vision)
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-02   last event: 2026-11-02
tags: officina, vicus, ide, hypercard, briar, visio
within: region "IDE"

## Description
Fran, 2026-11-02 (brainstorm, secunda worktree): "a repl where you are
writing a program on the left and basically creating an 'app' in the
right"; "hot reload / updates automatically"; first use: small
experiments with persistence. A HyperCard analogue later (here or as
its own proposal).

Claude's reading (conjecture, not decided): the common base = a
running program that owns a page and saved data; the IDE = base + a
code page; HyperCard = base + cards edited directly, with scripts
behind them. Tools: silva parses, officina (the little machine,
machinula) interprets - the new work = the hosting (a page to paint
on, keys/mouse, a place for data). Fran: the briar mode (.thistle:
prose + STML + <c!>) should be considered as the form of the left page.

DIRECTION: Fran prefers to build lasting libraries first (the
interpreter's gaps / aarch64 compilation), then experiment with the
parts.

## Notes
(none)

## Original (Latin)
titulus: vicus IDE paginata: programma sinistra (scriba), app currens dextra, renovatio calida sine 'curre'; HyperCard analogon basem communem partitur

corpus: Franus 2026-11-02 (brainstorm, secunda): "a repl where you are writing a program on the left and basically creating an 'app' in the right"; "hot reload / updates automatically"; usus primus: experimenta parva cum persistentia. HyperCard analogon postea (hic aut proprium propositum). Lectio Claudii (coniectura, non decisa): basis communis = programma currens quod paginam et data servata possidet; IDE = basis + pagina codicis; HyperCard = basis + chartae directe editae, scripta post eas. Instrumentum: silva parsat, officina (machinula) interpretatur - opus novum = hospitium (pagina pingendi, claves/mus, locus datorum). Modalitas briar (.thistle: prosa + STML + <c!>) ut forma paginae sinistrae consideranda (Franus). DIRECTIO: Franus mavult primum bibliothecas perennes aedificare (lacunae interpretis / compilatio aarch64), deinde cum partibus experiri.

## Audit (2026-12-15)
verdict: still valid
evidence: no spec or code after 2026-11-02 mentions a HyperCard
  analogue or hot-reloading page IDE for vicus (grep of project-specs/,
  lib/, include/, tools/ for hypercard / hot reload / renovatio calida
  finds only older specs: lapifex-spec-v2.md, charta-spec.md,
  applicationes-brainstorm.md, all last changed 2026-10-08). Fran's
  stated direction defers it.
suggest: keep (vision)
