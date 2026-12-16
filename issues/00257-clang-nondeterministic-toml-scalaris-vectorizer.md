<!-- issue 00257 | source: tabularium 01M3ZXPNM80E8Y7S7VR41ACYVJ | written 2026-12-15 -->
# Apple clang 16 is non-deterministic on toml/fontes/toml_scalaris.c (loop vectorizer)

slug: clang-nondeterministic-toml-scalaris-vectorizer
tabularium id: 01M3ZXPNM80E8Y7S7VR41ACYVJ
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-03   last event: 2026-10-03
tags: clang, determinismus, fabrica, toml, thesaurus
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Found 2026-10-02 by the T5 toml oracle (fabrica plan 2). House flags
(tools/vexilla.sh, -O2 -g ...), plain clang, same args, same cwd: 10
compiles of toml/fontes/toml_scalaris.c -> 4 distinct objects (3 bytes
differ in one NEON instruction's register encoding). -MD irrelevant.
-fno-slp-vectorize: still 5 distinct; -fno-vectorize (loop vectorizer
off): 1 distinct in 10. Scan of the 45 toml-closure sources: only this
file; the 194 lib/*.c matched plain clang once each (not a repeat-run
scan). Consequences: (1) spec 2 XII.2 'objects deterministic' holds per
file, not universally; (2) the store [thesaurus, the content store]
serves one valid output, fine; (3) tools/toml_oraculum.sh classifies
such a discord by re-compiling 5x with plain clang and names it 'clang
NON DETERMINISTICUS' instead of failing - a real store bug on this one
file would be masked. Options for Fran: add -fno-vectorize house-wide
(every object changes, perf cost unmeasured), a per-file flag for
toml_scalaris.c, or accept + keep the classification. Possibly worth a
repeat-run determinism scan of all lib/*.c.

## Notes
(none)

## Original (Latin)
titulus: Apple clang 16 non-deterministic on toml/fontes/toml_scalaris.c (loop vectorizer)

corpus: Found 2026-10-02 by the T5 toml oracle (fabrica plan 2). House flags (tools/vexilla.sh, -O2 -g ...), plain clang, same args, same cwd: 10 compiles of toml/fontes/toml_scalaris.c -> 4 distinct objects (3 bytes differ in one NEON instruction's register encoding). -MD irrelevant. -fno-slp-vectorize: still 5 distinct; -fno-vectorize (loop vectorizer off): 1 distinct in 10. Scan of the 45 toml-closure sources: only this file; the 194 lib/*.c matched plain clang once each (not a repeat-run scan). Consequences: (1) spec 2 XII.2 'objects deterministic' holds per file, not universally; (2) the store serves one valid output, fine; (3) tools/toml_oraculum.sh classifies such a discord by re-compiling 5x with plain clang and names it 'clang NON DETERMINISTICUS' instead of failing - a real store bug on this one file would be masked. Options for Fran: add -fno-vectorize house-wide (every object changes, perf cost unmeasured), per-file flag for toml_scalaris.c, or accept + keep the classification. Possibly worth a repeat-run determinism scan of all lib/*.c.

## Audit (2026-12-15)
verdict: out of date
evidence: tools/toml_oraculum.sh, which did the masking reclassification, no longer exists; tools/vexilla.sh has no -fno-vectorize, so the choice for Fran was not taken. Clang behaviour not re-measured.
suggest: rewrite: drop the toml_oraculum.sh consequence, keep the question of -fno-vectorize
