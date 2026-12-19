<!-- issue 00665 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Linux and Windows port gates never compile md, css, html, xml, toml or half of materia

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: tools/linux/percursus.sh, porta_windows.sh; md, css, html, xml, toml, materia
platforms: Linux, Windows (unknown whether they build)
found by: R03-materia-parsers.md F2

## What is wrong

The port gates are the checks that the code compiles on other
systems. The Linux one (`porta_linux.sh`, which runs
`tools/linux/percursus.sh` in a container with gcc) and the Windows
one (`porta_windows.sh`, MSVC `cl /Zs`) both compile only `lib/*.c`
and `gesta/fontes/*.c`. The sources of the six parser folders (md,
css, html, xml, toml, and materia, the shared tree substrate) are not
in either loop. The Linux flags carry `-Imateria/fontes -Imd/fontes
-Ihtml/fontes -Ixml/fontes` only so that lib/ files can include their
headers.

Windows sees 7 of materia's 13 sources indirectly through the silva
bridge (materia_token, _nodus, _scribere, _arbor, _arbor_aequalitas,
_lexicon, _annotationes); materia_coctor, _diagnostica, _excusatio,
_exemplaria, _pictor and _sedes are never compiled there, though xml
and toml use _diagnostica and _pictor.

## Where

- `tools/linux/percursus.sh:25`
  `for f in lib/*.c gesta/fontes/*.c; do`
- `tools/linux/percursus.sh:19` (`FLAGS=... -Ixml/fontes -Imateria/fontes ... -Imd/fontes -Ihtml/fontes`)
- `porta_windows.sh:4-5`
  `# Soror portae Linux (porta_linux.sh): percursus lib/*.c +`
  `# gesta/fontes/*.c sub cl (syntaxis et typi soli, /Zs); ...`

## Why it matters

Whether these parsers build under gcc/glibc/musl or MSVC is simply
unknown, while the gates are green. Portability faults in them (see
the other issues from R03) would not be noticed until someone tries.

## Suggested fix

Add `materia/fontes md/fontes css/fontes html/fontes xml/fontes
toml/fontes` to both compile loops, and pin what breaks in the
existing expected-failure lists (`tools/windows/exspectata_msvc.txt`
and the Linux equivalent) with causes.

## How to verify

After the change, `porta_linux.sh` and `porta_windows.sh` list files
from all six folders in their summaries (`percursus_summa.tsv`).
