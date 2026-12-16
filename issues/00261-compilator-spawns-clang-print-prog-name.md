<!-- issue 00261 | source: tabularium 01M41GT7PBG14QZA57932HHD43 | written 2026-12-15 -->
# compilator: 'clang -print-prog-name' is spawned on every call (~14 ms, half of a cache hit)

slug: compilator-spawns-clang-print-prog-name
tabularium id: 01M41GT7PBG14QZA57932HHD43
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-03   last event: 2026-10-13
tags: fabrica, compilator, celeritas
within: (none)
blocked by / blocks / follows / relates to: (none)
anchored to: tools/compilator.c

## Description
Measured 2026-10-03 (migration of compile_tests.sh): a bin/compilator
[the caching compiler wrapper] hit takes ~29 ms wall, of which ~14 ms is
the process '/usr/bin/clang -print-prog-name=clang' that
_identitas_compilatoris [compiler identity] spawns on EVERY call (the
store's memory avoids only the 257 MiB seal, not the fork). .m sources
~147 ms (SDK headers sealed via the depfile). The root runner (225
objects) serially +6.7 s warm; xargs -P FILA [threads] hides it (8.5 s
against 7.4 s for the old one). Probable remedy:
cursor_instrumenta_parare [runner: prepare tools] computes the true
path once and exports it (e.g. FABRICA_CLANG_VERUM), the compilator
only stat()s it - the same key (the same path in memory), so the store
does not go cold. All clients (toml, css, crusta, nexus, root) gain.

## Notes
- 2026-10-13: Partly done (runners to gradus T3b): in ONE process
  (bin/fabrica) the clang identity is now memoised once -
  lib/compilator.c _identitas_compilatoris (content via the store) and
  tools/fabrica_sutura.c _identitas (metadata, entry identitas_clang):
  formerly 31 calls in css 'probare -vis', now 2 constant (fabrica smoke
  test 49). Remaining: the bin/compilator CLI (compile_tests.sh via
  xargs, generation-II runners) one call per process = per compilation;
  as runners migrate to gradus, this path shrinks.

## Original (Latin)
titulus: compilator: 'clang -print-prog-name' per vocationem (~14 ms, dimidium hit)

corpus: Mensura 2026-10-03 (migratio compile_tests.sh): hit bin/compilator ~29 ms murus, quorum ~14 ms est processus '/usr/bin/clang -print-prog-name=clang' quem _identitas_compilatoris OMNI vocatione iacit (memoria thesauri solum sigillum CCLVII MiB vitat, non furcam). Fontes .m ~147 ms (capita SDK depfile sigillata). Cursor radicis (CCXXV obiecta) seriatim +6.7 s calidus; xargs -P FILA id celat (8.5 s contra 7.4 s veteris). Remedium probabile: cursor_instrumenta_parare viam veram semel computat et exportat (e.g. FABRICA_CLANG_VERUM), compilator eam stat() solum - clavis eadem (via eadem in memoria), ergo thesaurus non frigescit. Omnes clientes (toml, css, crusta, nexus, radix) lucrantur.

## Audit (2026-12-15)
verdict: already done
evidence: tools/cursor_communis.sh:57-73 computes clang's true path once per run and exports COMPILATOR_CLANG_VERUM, which lib/compilator.c reads (compilator_clang_verum); lib/compilator.c:285-300 memoises the identity per process. Timing not re-measured.
suggest: close
