<!-- issue 00475 | source: tabularium 01M5EAXSRRGMZ90TXFX5YS34Z7 | written 2026-12-15 -->
# silva: the #error directive is unknown - misleading message in an active branch

slug: silva-error-directive-misleading-message
tabularium id: 01M5EAXSRRGMZ90TXFX5YS34Z7
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: silva, examen, praeprocessor, sexta
anchored to: silva/fontes/silva_expandere.c
links: none

## Description

silva [the house C toolchain]: the #error directive is unknown - in an
active branch it says 'lexema # quod grammatica hic non accipit'
[token # which the grammar does not accept here] instead of '#error
attingitur: nuntius' [#error reached: message].

2026-10-21 sexta [the sixth worktree] (sonus S3): _directivae_genus
[directive kind] (silva/fontes/silva_expandere.c) knows
define/undef/include/if*/elif/endif/pragma/line, NOT error (nor
warning) -> SILVA_DIR_IGNOTA [unknown directive] -> the grammar refuses
the token '#'. In an INACTIVE branch it is correctly skipped (tested:
#if 0 / #error / #endif = ACCIPE [accept]). In an ACTIVE branch the
REICE [reject] verdict is right (a compiler would also stop) but the
message is misleading: it should be '#error attingitur: <message>' (a
named violation). No house file uses #error yet (git grep empty), so
it stayed hidden. Remedy: SILVA_DIR_ERROR in _directivae_genus + a
diagnostic of its own in an active branch; a test with an active and an
inactive branch.

## Notes

(none)

## Original (Latin)

titulus: silva: directivum #error ignotum - in ramo activo 'lexema # quod grammatica hic non accipit' pro '#error attingitur: nuntius'

corpus: 2026-10-21 sexta (sonus S3): _directivae_genus (silva/fontes/silva_expandere.c) define/undef/include/if*/elif/endif/pragma/line novit, NON error (nec warning) -> SILVA_DIR_IGNOTA -> grammatica lexema '#' recusat. In ramo INACTIVO recte praeteritur (probatum: #if 0 / #error / #endif = ACCIPE). In ramo ACTIVO verdictum REICE rectum est (compilator quoque sisteret) sed nuntius fallax: debet esse '#error attingitur: <nuntius>' (violatio nominata). Nulla plagula domus #error adhuc utitur (git grep vacuum), ideo latuit. Remedium: SILVA_DIR_ERROR in _directivae_genus + diagnosticum proprium in ramo activo; probatio cum ramo activo et inactivo.

## Audit (2026-12-15)
verdict: still valid
evidence: silva/fontes/silva_expandere.c:340-353 - the directive kinds
  end in SILVA_DIR_IGNOTA with the comment '/* alia (error/...) */'; no
  SILVA_DIR_ERROR; _directivae_genus returns SILVA_DIR_IGNOTA at 558
  and 596. Not run.
suggest: keep
