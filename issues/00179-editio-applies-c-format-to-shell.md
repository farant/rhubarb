<!-- issue 00179 | source: tabularium 01M2KTVFG0S0S3YQJN7PE9KJ8N | written 2026-12-15 -->
# pythonica: silva.Editio applies the C form (width 72) to a .sh file and breaks bash

slug: editio-applies-c-format-to-shell
tabularium id: 01M2KTVFG0S0S3YQJN7PE9KJ8N
kind: question
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-16   last event: 2026-09-16
tags: pythonica, editio, formator, sh, vitium
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description

2026-09-15, O2b-4: silva.Editio('md/compile_probationes.sh').replace
(...) inserted one line, but applicare() with 'forma: scripta' [form:
written] reflowed the whole file — split long bash lines ('if [ ... ]
|| [ ... ]; then', 'echo "..." >&2') at 72 bytes, '||' onto a new line
— 'syntax error near unexpected token ||' (line 99). The assertion
f.sana [is healthy] was false (changed: substantive sh) BUT the file had
already been written. Remedy: git checkout + perl. An Editio on plain
text (sh/md/html) must never apply the C form; or applicare() must not
write when the form changes substance. Signature Fable 5.1.

## Notes

(none)

## Original (Latin)

titulus: pythonica: silva.Editio in plagula .sh formam C (longitudo LXXII) applicat et bash frangit

corpus: 2026-09-15, O2b-4: silva.Editio('md/compile_probationes.sh').replace(...) lineam unam inseruit, sed applicare() 'forma: scripta' totam plagulam reflexit - lineas bash longas ('if [ ... ] || [ ... ]; then', 'echo "..." >&2') ad LXXII octetos scidit, '||' in lineam novam - 'syntax error near unexpected token ||' (linea 99). Assertio f.sana falsa (mutata: substantiva sh) SED plagula iam scripta erat. Remedium: git checkout + perl. Editio textus plani (sh/md/html) formam C numquam applicare debet; aut applicare() scribere non debet cum forma substantiva mutat. Signatura Fable 5.1.

## Audit (2026-12-15)
verdict: still valid (likely)
evidence: formare() (pythonica/silva.py:6983-6991) runs
  ./silva/formator.sh on any path with no extension check;
  Editio._formare (844) and applicare (862-880) call it whenever
  forma=True. No .sh/.md guard was found in either. Not run.
suggest: keep
