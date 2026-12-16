<!-- issue 00281 | source: tabularium 01M4E3KH59K28QNPAC8BCDF4G1 | written 2026-12-15 -->
# fabrica: the TRUE seam as a library (include/fabrica_sutura_vera.h + lib/) - after H4 (tools/fabrica_sutura.c)

slug: fabrica-true-seam-as-library
tabularium id: 01M4E3KH59K28QNPAC8BCDF4G1
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-08
tags: fabrica, sutura, bibliotheca, fabrica-6, H4
within: (none)
blocked by / blocks / follows / relates to:
- answers (respondet-ad): Fabrica as a tool: evidence model, primitives from the code, a vocabulary of steps, plug-in chassis, layered volumes (apertum, open)

## Description
2026-10-08, fabrica-6 H4 (option B, Fran: 'file B for later'). H4
splits the true seam [sutura vera = the real-world implementation of
fabrica's I/O seam] inside tools/ (fabrica_sutura.c for disk/processes/
snapshots, fabrica_memoria.c for build/fabrica.db, fabrica_ansae.c for
the step handles; header tools/fabrica_sutura.h, prefix suturae_). A
real library (the principle 'house tools as libraries', fabrica vision)
asks for design: state today in globals (maximum threads, extra
directories, binary path, lazy steps) -> a context structure; the
handles print the 'agitur' [in progress] lines themselves (human/
machine) -> an output option or callback; the seam's data = memory
today. Gain: the true seam in C tests over a temporary tree, a future
resident fabrica, other tools. Part of the vision conversation (par.
VII).

## Notes
(none)

## Original (Latin)
titulus: fabrica: sutura VERA ut bibliotheca (include/fabrica_sutura_vera.h + lib/) - post H4 (tools/fabrica_sutura.c)

corpus: 2026-10-08, fabrica-6 H4 (optio B, Franus: 'file B for later'). H4 suturam veram intra tools/ dividit (fabrica_sutura.c disci/processuum/photographiae, fabrica_memoria.c build/fabrica.db, fabrica_ansae.c ansae graduum; caput tools/fabrica_sutura.h, praefixum suturae_). Bibliotheca vera (principium 'instrumenta domus ut bibliothecae', visio fabricae) designum petit: status hodie in globalibus (fila maxima, directoria extra, via binarii, gradus pigri) -> contextus structura; ansae lineas 'agitur' ipsae imprimunt (humana/machina) -> optio effusionis aut callback; datum suturae = memoria hodie. Lucrum: sutura vera in probationibus C super arborem temporariam, residens fabricae futurus, instrumenta alia. Pars colloquii visionis (par. VII).

## Audit (2026-12-15)
verdict: still valid
evidence: tools/fabrica_sutura.c, fabrica_sutura.h, fabrica_memoria.c,
  fabrica_ansae.c still live in tools/; no
  include/fabrica_sutura_vera.h or lib/fabrica_sutura*; state still in
  globals (tools/fabrica_sutura.c:770 `i32 suturae_fila_maxima = I;`).
suggest: keep
