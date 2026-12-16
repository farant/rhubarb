<!-- issue 00051 | source: tabularium 01KY0P4ZC45Y8VYJZJBXH27H43 | written 2026-12-15 -->
# A CSS analyser and a shared selector engine

slug: css-analyser-shared-selector-engine
tabularium id: 01KY0P4ZC45Y8VYJZJBXH27H43
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-20   last event: 2026-08-27
tags: grammatica, visio, silva

## Description
A CSS parser — the easiest of the three (a regular grammar, simple
recovery rules). CONVERGENCE: a selector engine is already on silva's
horizon (the QC pseudos, the annotations vision's "CSS query" — see
the selector parked item). ONE selector engine, two domains: real CSS
+ silva queries. The theme layer also needs CSS variables — a CSS
parser could read / validate them.

## Notes
- 2026-08-18: the way is open: css_lexema shipped (2367a28, spec
  css-html-js) — the analyser will be built on top of the lexer (the
  css_arbor [CSS tree] step); the selector engine = a future decision
  named in the spec.
- 2026-08-27: 2026-08-27: the way to this wanted item has been
  MEASURED, and the finding is bigger than hoped. silva_quaestio
  (fontes/silva_quaestio.c, 1833 lines) has ZERO SILVA_LEX_ references
  and names itself in its header 'a CSS-like selector engine over
  silva trees ... kind-tag (registry-driven)': descendant, '>', '+',
  '~', ',', [attr], [attr^=], :pseudo(arg). SO the ONE selector engine
  this item asks for is ALREADY BUILT AND ALREADY NEUTRAL — not to be
  written, but to be USED.

  What remains: (i) a CSS tree to give it something to query — plan
  project-specs/css-arbor-spec.md, decision 01M12BC; (ii) a css_selector
  module of its own (decision D3) that turns the prelude into a
  selector tree; (iii) wiring the engine to CSS trees = a SEPARATE
  later piece, outside the scope of the present plan.

  The CSS / silva fit is NOT perfect: in CSS whitespace sometimes
  MEANS something (the descendant combinator 'a b'), which silva's
  trivia model never allows. The decided solution: a slot
  'combinator:token' that carries the whitespace token ITSELF —
  whitespace promoted into a slot becomes a VALUE, not trivia, so the
  single-owner invariant stays intact.

## Original (Latin)
titulus: analyzator CSS + machina selectorum communis

corpus: Parser CSS — facillimus trium (grammatica regularis, regulae recuperationis simplices). CONVERGENTIA: machina selectorum iam in horizonte silvae est (QC pseudos, visio annotationum "quaestio CSS" — parcum selector nota). Machina selectorum UNA, dominia duo: CSS verum + quaestiones silvae. Etiam stratum thematum CSS variabiles eget — parser CSS ea legere/validare posset.

## Audit (2026-12-15)
verdict: partly done
evidence: steps (i) and (ii) of the 2026-08-27 note are built:
  css/fontes/css_arbor.c/.h and css/fontes/css_selector.c/.h (header:
  "Arbor selectorum (spec par. V, B9) ... COMBINATOR super folia
  servata (B2)"). Step (iii), wiring silva_quaestio to CSS trees, is
  not: no css/fontes/*.c references silva_quaestio.
suggest: rewrite — narrow to step (iii), running the silva_quaestio
  selector engine over CSS trees
