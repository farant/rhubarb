<!-- issue 00728 | source: audit of 2026-12-15 | written 2026-12-15 -->
# processus file head and header call the poll() loop a select() loop

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/processus (lib/processus_posix.c, include/processus.h)
platforms: all (documentation only)
found by: R10-lib-p-r.md F2

## What is wrong
The child-process loop in `processus_posix.c` was moved from
select() to poll() (hospitium v3 T9), but the file head and the
header still describe it as a select() loop. Only a short sleep
still calls `select(0, ...)`.

## Where
- `lib/processus_posix.c:3` " * Forma: pipe x III + fork + execvp + ansa select() super duas"
- `lib/processus_posix.c:13` " * eam SEMEL non-obstanter. Nullum exemplar alterum ansae select()"
- `include/processus.h:33` " * consulto, ne duo exemplaria ansae select() subtilis per tempus"
- `include/processus.h:234` " * Pulsus UNUS select() vocationem cum mora ZEPHYRI facit: quod"
- against: `lib/processus_posix.c:554` " * poll(), non select(): FD_SET musl intus signa permutat (-Wsign-"
- the one real select: `lib/processus_posix.c:216` "(vacuum)select(0, NIHIL, NIHIL, NIHIL, &tv);" (a sleep)

## Why it matters
A reader who trusts the head comment looks for FD_SET limits
(1024 descriptors) that the code was changed specifically to avoid.

## Suggested fix
Change "select()" to "poll()" in the four places above; leave the
sleep at :216, or say there that it is only a sleep.

## How to verify
`grep -n 'select' lib/processus_posix.c include/processus.h` shows only
the sleep and the comment explaining why poll() replaced select().
