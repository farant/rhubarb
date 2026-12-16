<!-- issue 00712 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Tests needing tmux or openssl fail as ordinary failures instead of a named not-run

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: probationes (vicus, multiplexor, tls, fiducia, apns tests)
platforms: any machine without tmux or openssl (fresh Linux images, Windows)
found by: X2-outside-programs.md F2

## What is wrong

When tmux or openssl is absent, the tests that need them do not say
"NIHIL CURSUM: tmux deest" and exit 2, as the house rule and the go
tests do. They fail an ordinary assertion instead, so a missing tool
looks like a broken library. (This is the opposite fault to the
class issue tests-pass-after-judging-nothing: there absence becomes a
pass, here it becomes an unexplained failure.)

## Where

- `probationes/probatio_vicus_saltus.c:122-132`: the setup looks for
  the tmux binary in a fixed list and, if none is found,
  `si (!s->binarium[ZEPHYRUM])` / `{` / `redde;` - returns quietly
  with the world unprepared; then line 411
  `CREDO_NECESSE(s && s->paratus);` fails. The same shape is in
  probatio_multiplexor.c (around lines 197, 277) and
  probatio_vicus_comites_terminale.c (per X2 F-A; not re-read).
- `probationes/fixa/tls/generare.sh:39-41`: with no openssl,
  `[ -n "$OSSL" ] || { echo "tls_fixa: openssl deest" >&2; exit 1; }`
  (exit 1, not 2); then `probationes/probatio_tls_servus.c:87`
  `CREDO_NECESSE(pr.successus && pr.codex_exitus == ZEPHYRUM);`
  fails. About fifteen tests call generare.sh (probatio_tls_*,
  probatio_fiducia*, probatio_apns_*, probatio_http2_nexus,
  probatio_exemplar_applicatio).

## Why it matters

On a machine without these tools the failure list grows by a dozen
or more tests that are not broken; whoever reads it must open each
to learn the cause. The Windows and Linux bring-up counts ("the same
24 as before") are harder to read when missing tools and real faults
look the same.

## Suggested fix

Give each of these tests an up-front presence check that prints
"NIHIL CURSUM: tmux deest" (or openssl) and returns 2 from
principale. Have generare.sh exit 2 when openssl is absent, and have
the callers turn generare.sh's exit 2 into their own exit 2.

## How to verify

With tmux and openssl off PATH (and /opt/homebrew/bin hidden), run
probatio_vicus_saltus and probatio_tls_servus: today they fail; after
the fix they exit 2 with the named line.
