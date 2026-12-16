<!-- issue 00729 | source: audit of 2026-12-15 | written 2026-12-15 -->
# processus_vivus on POSIX reports every pid dead when /bin/ps is absent

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: guess
area: lib/processus_posix.c
platforms: Linux (minimal containers without procps)
found by: R10-lib-p-r.md F11

## What is wrong
The POSIX liveness check runs `/bin/ps -o etime= -p PID` as a child.
Any failure, including /bin/ps being absent, returns FALSUM (not
alive). On a minimal Linux image without procps every process would
read as dead, silently.

## Where
- `lib/processus_posix.c:1486` "argumenta[0]    = \"/bin/ps\";"
- `lib/processus_posix.c:1492-1497` "r = processus_exsequi(argumenta, V * M, piscina);" ... "si (!r.successus || r.codex_exitus != ZEPHYRUM) { redde FALSUM; }"
- `include/processus.h:191` admits the choice ("nullum sysctl")

## Why it matters
Callers that treat "not alive" as "stale, clean up" could remove the
records of live sessions on such a host.

## Suggested fix
At least say in the header that absence of ps reads as "dead". Better:
tell "ps missing" (exec failed) apart from "pid absent" and report the
first loudly; on Linux /proc/<pid>/stat gives the same answer without
a child.

## How to verify
In a container without /bin/ps, call processus_vivus on the current
pid; it should not report FALSUM silently.

## Further instances

From X2-outside-programs.md F4 (I-X2): the caller that suffers is
`tools/mensor.c:2078`
`si (!processus_vivus(r->custos, &natus, piscina))` /
`{` / `redde CURSUS_VITA_MORTUA;` - mensor (the run-accounting tool)
would declare a live custodian process dead when /bin/ps cannot run.
In lib/processus_posix.c:1493-1497 the comment
`/* ps: processus absens = exitus I, effusio vacua */` covers exit 1,
but `!r.successus` (ps did not run at all) takes the same `redde
FALSUM;`. Fix: return a third answer ("unknown") when !r.successus,
and have mensor map it to CURSUS_VITA_IGNOTA.
