<!-- issue 00721 | source: audit of 2026-12-15 | written 2026-12-15 -->
# xml and toml gold scripts run python3 and xmllint from PATH, not the declared paths

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: xml (aurum_silvestre), toml (tomllib_aurum.sh)
platforms: all; Windows has no declared path at all
found by: R03-materia-parsers.md F7

## What is wrong

The build actions that regenerate the gold files (expected outputs
from outside programs) declare their tools as inputs
(`genus="instrumentum"`): `/opt/homebrew/bin/python3` (Linux
`/usr/bin/python3`) and `/usr/bin/xmllint`. The build system keys the
action on those paths. But the scripts call `python3` and `xmllint`
by bare name from PATH. If PATH finds a different Python or xmllint,
the gold changes while the action's key does not. No Windows path is
declared.

Also, `toml/tomllib_aurum.sh` runs its Python harness without `-I`,
against the rule in xml/CLAUDE.md that harnesses reading untrusted
files run with `python3 -I`; xml uses `-I -B`.

## Where

- `xml/aedificatio.stml:23-24`
  `<ingressus genus="instrumentum" via="/opt/homebrew/bin/python3" linux="/usr/bin/python3"/>`
  `<ingressus genus="instrumentum" via="/usr/bin/xmllint"/>`
- `toml/aedificatio.stml:31` (same python3 line)
- `xml/instrumenta/expat_aurum.py:39`
  `return subprocess.run(['xmllint', '--noout', '--nonet', via],`
- `toml/tomllib_aurum.sh:32`
  `| python3 "$HARNESS" -aurum "$FIXA/toml-test/tests"`
- `xml/CLAUDE.md:118` "Harnesses read untrusted files: run them with `python3 -I`"

## Why it matters

The point of declaring tools is that a changed tool changes the key
and forces regeneration; here it can silently not. Without `-I` a
planted module beside the harness could run.

## Suggested fix

Have the scripts call the declared path (pass it in from the action,
or resolve the same way both places), or declare `python3` by lookup.
Add `-I -B` to the python3 calls in `toml/tomllib_aurum.sh`.

## How to verify

`grep -n python3 toml/tomllib_aurum.sh` shows `-I -B`; with a second
python3 earlier in PATH, the action either uses the declared one or
its key changes.
