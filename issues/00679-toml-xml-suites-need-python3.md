<!-- issue 00679 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The toml and xml test suites run python3 through their post actions

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: toml/, xml/, tools/entitates_html_generare.sh, tools/imago_profilum_tabulae.sh
platforms: any host without CPython 3.11+ on PATH (Windows by default)
found by: X1-shell-triage.md F6

## What is wrong

The toml suite's fabrica action `probationes_toml` has
`<post actio="toml_aurum_silvestre"/>`, whose command is
`toml/tomllib_aurum.sh`, which pipes into `python3` (the standard
library's `tomllib` is the reference parser). The xml suite has the
same shape: `xml_aurum_silvestre` runs `xml/aurum_silvestre.sh`, which
runs Python with expat and xmllint. Two more fabrica actions also run
python3 (`tools/entitates_html_generare.sh:32`,
`tools/imago_profilum_tabulae.sh:39`). So Python is a test-time
dependency of two suites, which nothing in the Windows notes says.

## Where

- `toml/aedificatio.stml:45-48`
  `<actio titulus="probationes_toml" genus="iudicium">` ...
  `<post actio="toml_aurum_silvestre"/>`
- `toml/tomllib_aurum.sh:22-34`, e.g.
  `| python3 "$HARNESS" -aurum "$FIXA/toml-test/tests"`
- `xml/aedificatio.stml:15-29`, including
  `<ingressus genus="instrumentum" via="/opt/homebrew/bin/python3" linux="/usr/bin/python3"/>`
  and `via="/usr/bin/xmllint"` (no Windows path declared)
- `xml/aurum_silvestre.sh:22`
  `python3 -I -B "$RADIX/xml/instrumenta/expat_aurum.py" \`

## Why it matters

On a host without python3 (and xmllint) the two suites cannot finish,
or, depending on how the post action fails, may pass without the
wild-corpus comparison. R03-materia-parsers.md separately notes that
the declared instrument paths and the PATH lookup disagree.

## Suggested fix

Either regenerate the wild gold files only when stale and commit them
(so the suites read data, not run Python), or say plainly in the
Windows notes that Python 3.11+ and xmllint are test-time
dependencies of toml and xml. Declare a Windows instrument path or
look the program up the same way the script does.

## How to verify

On a host with python3 removed from PATH, run
`bin/fabrica probare probationes_toml` and `probationes_xml`: they
should either pass from committed gold files or fail with a message
naming python3, never pass silently.
