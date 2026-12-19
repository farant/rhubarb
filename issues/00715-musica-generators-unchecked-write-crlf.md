<!-- issue 00715 | source: audit of 2026-12-15 | written 2026-12-15 -->
# musica generators promise byte-for-byte output but nothing checks it, and they write in text mode (CRLF on Windows)

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: musica/fontes (ave.py, primus.py, nata_lux.py), musica/unitas.stml
platforms: Windows (line endings); all (unchecked promise)
found by: R05-gesta-oracula-oratio-musica.md F14

## What is wrong

musica's unit description promises that its generators write "eadem
output byte pro byte quae in libro stat" (the same output, byte for
byte, as stands in the book, i.e. carmina.stml). Two problems:

1. Nothing checks it. No script or gate under tools/ or pythonica/
   runs ave.py, primus.py or nata_lux.py and compares their output
   with carmina.stml.
2. They open the output with `open(path, 'w')`, Python text mode,
   which writes CRLF line endings on Windows. The repository keeps
   files byte-exact (.gitattributes: Git never converts line endings),
   so output generated on Windows would differ from the book.

## Where

- `musica/fontes/ave.py:22` `open(sys.argv[1], 'w').write(`
- `musica/fontes/primus.py:84` `open(sys.argv[1], 'w').write(carmen('primus', COMMENTARIUM))`
- `musica/fontes/nata_lux.py:165` `open(sys.argv[2], 'w').write(COMMENTARIUM + CARMEN % (INSTRUMENTA,`
- `musica/unitas.stml:2` the "byte pro byte" promise
- `grep -rln 'primus\.py\|nata_lux\.py\|ave\.py' tools pythonica *.sh` returns nothing

## Why it matters

A generator could drift from the committed chant and no one would
know; on Windows it would drift on every run.

## Suggested fix

Open output with `open(path, 'w', newline='\n')` (or binary mode with
encoded bytes). Optionally add a small gate that runs each generator
into a temporary file and diffs it with its part of carmina.stml
(carmina.stml:621, 641, 680).

## How to verify

Run each generator and diff its output with the matching part of
carmina.stml: no difference. On Windows, the output has LF endings
only (`file` or a byte count).
