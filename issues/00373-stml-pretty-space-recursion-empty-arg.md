<!-- issue 00373 | source: tabularium 01M56KRZYHN5E3STJH57FTMYRC | written 2026-12-15 -->
# stml + stml_macros: pretty-printing loses the space between inline elements; unbounded recursion; an empty template argument p='' dereferences NULL

slug: stml-pretty-space-recursion-empty-arg
tabularium id: 01M56KRZYHN5E3STJH57FTMYRC
kind: parked work
status: parcatum (parked)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-18   last event: 2026-10-18
tags: audit, stml, stml_macros, alta
anchored to: lib/stml.c, lib/stml_macros.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
[high] stml_scribere (pretty) / stml_textus_fluxus [text flow]:
'<p>one <b>two</b>three</>' read back gives 'one twothree' - the space
between inline elements is lost, and since it is a fixed point the
loss persists (lib/stml.c:8854-8869).

[high] stml_legere/scribere/duplicare [read/write/copy]: unbounded
recursion, SIGSEGV at 10^5 levels of nesting (elements, captures,
fragments; stml.c:2344/3169/8092).

[high] stml_macros: an empty inline template argument (p='') with &@p;
in text or an attribute -> a NIHIL [NULL] dereference
(lib/stml_macros.c:1827 _chordam_substituere).

And from the FAQ (medium, in the report): v="" an empty value is lost
(internamentum [interning] gives NIHIL); an unquoted value stops
without error at the first foreign character; farcimen [the stuffing/
raw-content form] deletes comments; raw '</T' closes too early.

## Notes
(none)

## Original (Latin)
titulus: stml + stml_macros: pretty spatium inter inline amittit (fluxus mutatur, punctum fixum); recursio sine limite (SEGV 10^5); argumentum templi vacuum p='' NIHIL dereferentia

corpus: [high] stml_scribere (pretty) / stml_textus_fluxus: '<p>one <b>two</b>three</>' relectum 'one twothree' - spatium inter elementa inline amittitur, et punctum fixum est ergo amissio manet (lib/stml.c:8854-8869).
[high] stml_legere/scribere/duplicare: recursio sine limite, SIGSEGV ad 10^5 nidos (elementa, capturae, fragmenta; stml.c:2344/3169/8092).
[high] stml_macros: argumentum templi inline vacuum (p='') cum &@p; in textu aut attributo -> NIHIL dereferentia (lib/stml_macros.c:1827 _chordam_substituere).
Et ex FAQ (medium, in relatione): v="" valor vacuus amittitur (internamentum NIHIL), valor sine quotis ad primum characterem alienum sine vitio sistit, farcimen commenta delet, crudum '</T' ante tempus clauditur.

## Audit (2026-12-15)
verdict: cannot tell
evidence: rhubarb dd41b2c2e. The cited lines have moved (stml.c is
  much longer; 8854-8869 is now attribute writing, stml_textus_fluxus
  is at lib/stml.c:5671). No recursion-depth guard found in lib/stml.c
  (grep for a maximum depth found only the raw-content scan at
  lib/stml.c:916-939). _chordam_substituere (lib/stml_macros.c:1786)
  still appends *proiectio.valor without a NIHIL check when the
  argument is present; whether an empty p='' still interns to NIHIL
  was not traced. No probe was run.
suggest: keep; rewrite with current line numbers after re-running
  the three probes
