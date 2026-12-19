<!-- issue 00872 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Tool header comments and usage texts omit verbs and flags the code has (CLASS)

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: tools/ (several programs)
platforms: all
found by: audits/2026-12-15/inventory/out/D15.md (sections aedilis, briar, capsula_generare, diagnostica, fabrica; Unit summary item 5) and D16.md (sections mensor, natura_canones, natura_examen, natura_quaesitor, silex, icones_instrumentum; Unit summary item 2)

## What is wrong

In many tools the head comment, which is the only manual, describes
an older program. Instances (each checked against the code):

- aedilis: the head says "Phasis A" and gives only
  `<fons.c> [--varians]`; the code takes 23 long options
  (`--currere`, `--thesaurus`, `--radices`, `--clavis-thesauri`,
  `--partes`, `--obiecta` ...).
- briar: the head omits `-visio`, `-html`, `-bibliothecae`,
  `-dialectus`, `-mutationes`, which the help text `_auxilium` lists.
- capsula_generare: the head shows the old `[libri] files = [...]`
  table form; the code reads root-level `<section>_files` keys.
- diagnostica: the head names .sh/.css/.html; the code also handles
  .c/.h.
- fabrica: the head omits the verbs sanare, purgare, causae, legentes
  and census, all dispatched in main.
- mensor: the usage text omits `curare`, `interventio notare`,
  `cursus acta` and `-ui`.
- natura_canones: the head's usage lists -index, -inspicere, -radix;
  -modulus, -totum and -semina appear only in the error message.
- natura_examen: -sedes, -angustatio, -corpus are only in the code.
- natura_quaesitor (bin/natura): the head lists four verbs; census and
  relationes are only in the usage function.
- silex: the head lists seven verbs; differentia, partes and iudicare
  are missing (the unknown-verb message lists them).
- icones_instrumentum: `-conferre` is in the usage text, not the head.

## Where

- `tools/aedilis.c:1` `/* aedilis.c - AEDILIS CLI (bin/aedilis) - Phasis A`; `:7` ` * Usus: bin/aedilis <fons.c> [--varians <verbum[,verbum...]>]`
- `tools/briar.c:7`-`:15` (flag list without -visio etc.); help at `tools/briar.c:232`-`:246`
- `tools/capsula_generare.c:9` ` *   [libri]`; `:10` ` *   files = ["assets/books/pattern.txt"]`; reader at `:788`-`:817`
- `tools/diagnostica.c:5` ` * Suffixum clientem eligit (.sh crusta, .css css, .html/.htm html) -`; `:812` `alioquin si (_suffixum(via, ".c") || _suffixum(via, ".h"))`
- `tools/fabrica.c:3932`-`:3956` (sanare, purgare, causae, legentes, census), absent from the head (`:1`-`:30`)
- `tools/mensor.c:4092` `_usus (vacuum)`; curare dispatched at `:1024`
- `tools/natura_canones.c:10`-`:12` usage
- `tools/natura_examen.c:1`-`:31` head
- `tools/natura_quaesitor.c:4`-`:10` head
- `tools/silex.c:2` ` * excudere. Verba: novum, ui (sine argumentis = ui), status,`; `:1657`
- `tools/icones_instrumentum.c:3`-`:10` head

## Why it matters

The head comment is what a reader (or a doc generator) trusts; it
hides most of what several daily tools can do.

## Suggested fix

Make each tool's usage function the single flag list and have the
head comment point to it (`prog -h`) rather than repeat it; or bring
each head up to date. A gate could compare the verbs a main dispatches
with those its usage text names.

## How to verify

For each tool, every verb/flag string compared in main appears in its
usage text, and the head comment either matches or defers to it.
