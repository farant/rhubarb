<!-- issue 00481 | source: tabularium 01M5FMDHBJH9ZDFATBFX93Y7QV | written 2026-12-15 -->
# Formatter breaks long lines inside a subscript or inside a ternary condition

slug: formatter-breaks-inside-subscripts-and-ternaries
tabularium id: 01M5FMDHBJH9ZDFATBFX93Y7QV
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: formator, silva
within: none
blocked by / blocks / follows / relates to: none

## Description
The formatter (formator) breaks a long line INSIDE a subscript and
inside a ternary condition, e.g. `w[i\n - XVI]` and
`numerus[(i\n >= IV ? ...)]`.

The horreum T1 commit (2026-10-21, in the worktree quarta) formatted
the whole of lib/friatio.c ("FORMATTED before judgment"):
- `w[i - III] ^ ... ^ w[i - XVI]` became `w[i\n            - XVI]`;
- `ctx->numerus[(i >= IV ? ZEPHYRUM : I)]` became
  `numerus[(i\n            >= IV ...`;
- `(III - (i & III))` was broken after `III`.

The code stays correct (tests green), but it reads worse than a 73-80
column line would. Expected: break at the HIGHEST-level operator
outside brackets/subscripts (before an outer `^` or `+`), never inside
`[...]` or `(... ? ...)` if an outer break point exists. Examples are
in lib/friatio.c (the SHA1 transform, sha256_finire).

## Notes
(none)

## Original (Latin)
titulus: formator: lineam longam frangit INTRA subscriptum et intra condicionem ternariam ('w[i\n - XVI]', 'numerus[(i\n >= IV ? ...)]')

corpus: Commissio horreum T1 (2026-10-21, quarta) lib/friatio.c totum formavit ('FORMATA ante iudicium'): 'w[i - III] ^ ... ^ w[i - XVI]' -> 'w[i\n            - XVI]'; 'ctx->numerus[(i >= IV ? ZEPHYRUM : I)]' -> 'numerus[(i\n            >= IV ...'; '(III - (i & III))' fractum post 'III'. Codex rectus manet (probationes virides), sed lectio peior quam linea 73-80 columnarum. Exspectatum: fractio ad operatorem SUMMI gradus extra uncos/subscripta (ante '^' aut '+' externum), numquam intra '[...]' aut '(... ? ...)' si locus externus exstat. Exempla in lib/friatio.c (SHA1 transformatio, sha256_finire).

## Audit (2026-12-15)
verdict: still valid
evidence: lib/friatio.c (rhubarb at dd41b2c2e) still shows the breaks:
  145-146 `w[i - XIV] ^ w[i` / `- XVI], I);`; 278-280
  `ctx->numerus[(i` / `>= IV ? ZEPHYRUM : I)]`; the same at 412-413
  (`- XV]) + w[i - XVI];`) and 521-523. Formator itself not checked.
suggest: keep
