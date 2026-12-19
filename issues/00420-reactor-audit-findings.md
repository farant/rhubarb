<!-- issue 00420 | source: tabularium 01M5AJQZVV7BTCT9PZ6NP54DX4 | written 2026-12-15 -->
# reactor: two medium findings (library audit of 2026-10-18)

slug: reactor-audit-findings
tabularium id: 01M5AJQZVV7BTCT9PZ6NP54DX4
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, reactor, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
reactor is the event loop (poll-based I/O and timers).

MEDIUM (2):
- reactor_currere [run] busy-spins at full CPU when no fd is
  registered and no timer is active. reactor_poll returns 0 without
  calling poll(), so the 1000 ms wait in reactor_currere never happens.
  This also c... (cut off in the original). (lib/reactor.c:618)
- The header says reactor_timer_adicere [add a timer] returns 'Timer ID
  (>= 0) vel -1 si error' ('timer id (>= 0), or -1 on error'), but
  ReactorTimerId is the unsigned i32 and the error value is 0xFFFFFFFFu
  (REACTOR_TIMER_ERROR). A '>= 0' success check (cut off in the
  original; is always true). (include/reactor.h:139 against
  lib/reactor.c:515, 531)

Probes [sondae]: build/sonda/reactor_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: reactor: 2 media (audit 2026-10-18)

corpus: MEDIA (2):
- reactor_currere busy-spins at full CPU when no fd is registered and no timer is active. reactor_poll returns 0 without calling poll(), so the 1000 ms wait in reactor_currere never happens. This also c (lib/reactor.c:618)
- The header says reactor_timer_adicere returns 'Timer ID (>= 0) vel -1 si error', but ReactorTimerId is the unsigned i32 and the error value is 0xFFFFFFFFu (REACTOR_TIMER_ERROR). A '>= 0' success check (include/reactor.h:139 vs lib/reactor.c:515,531)

Sondae: build/sonda/reactor_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid
evidence: lib/reactor.c (4 commits since) reactor_poll (:815) still
  `redde 0;` without waiting when no fd, timer or job is active (the
  2026-10-26 change counts active timers, not the high-water mark, but
  keeps the early return), and reactor_currere still loops
  `reactor_poll(reactor, M)` with no sleep, so it spins. include/
  reactor.h:153 still "Timer ID (>= 0) vel -1 si error". Not run.
suggest: keep (update line references)
