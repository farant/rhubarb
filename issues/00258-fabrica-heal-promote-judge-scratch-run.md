<!-- issue 00258 | source: tabularium 01M401V0DA991ZWV52SCH9XZQG | written 2026-12-15 -->
# fabrica: heal by promoting the judge's scratch regeneration (1 run instead of 3)?

slug: fabrica-heal-promote-judge-scratch-run
tabularium id: 01M401V0DA991ZWV52SCH9XZQG
kind: question
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-03   last event: 2026-10-03
tags: fabrica, sanare, consilium
other fields: natura = consilium (a design decision)
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Today a regeneratio-strategy generator runs THREE times per heal
[sanare]: into scratch to decide stale, in place to heal, into scratch
again as the post-check. Run 1 already produced the exact bytes the
heal writes; promoting it (atomic copy of declared outputs into the
tree) would make heal one run + a byte comparison (19-snippet heal
~109 s -> ~40 s with parallel prefetch). Semantic change: sound only if
a generator's judge-mode run (FABRICA_SCRIPTURA set) has the same
effects as its in-place run, incl. side files (build/fabrica/clausurae
manifests). Needs an oracle first (heal the 19 snippets both ways,
compare the whole tree). Arguably slice 3: fabrica moves from 'runs
your recipe' toward 'fabrica writes the artifact'. For Fran.

## Notes
(none)

## Original (Latin)
titulus: fabrica: heal by promoting the judge's scratch regeneration (1 run instead of 3)?

corpus: Today a regeneratio-strategy generator runs THREE times per heal: into scratch to decide stale, in place to heal, into scratch again as the post-check. Run 1 already produced the exact bytes the heal writes; promoting it (atomic copy of declared outputs into the tree) would make heal one run + a byte comparison (19-snippet heal ~109 s -> ~40 s with parallel prefetch). Semantic change: sound only if a generator's judge-mode run (FABRICA_SCRIPTURA set) has the same effects as its in-place run, incl. side files (build/fabrica/clausurae manifests). Needs an oracle first (heal the 19 snippets both ways, compare the whole tree). Arguably slice 3: fabrica moves from 'runs your recipe' toward 'fabrica writes the artifact'. For Fran.

## Audit (2026-12-15)
verdict: cannot tell
evidence: The heal path in tools/fabrica*.c was not read.
suggest: keep
