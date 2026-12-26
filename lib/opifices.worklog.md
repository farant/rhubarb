# opifices / stamen worklog

## 2026-12-22 - first build (spec steps 1-4)

Built from project-specs/opifices-spec.md (Fran's answers in its
section IX). Files: include/stamen.h, lib/stamen_posix.c,
lib/stamen_windows.c, include/opifices.h, lib/opifices.c,
tools/fila_sanitare.sh.

Design as built: one lock for the whole queue, two signals (`labor`
wakes workers, `finis` wakes the owner in opifices_exspectare), a
ring of waiting slot indices (first in, first out), 256 slots. A
ticket is generation * 256 + slot index, so a ticket from a slot's
earlier use is unknown. The job runs outside the lock; its arena is
created by the thread that runs it; the input copy is freed by that
thread when the job returns.

Differences from the spec's sketch (also listed in its section XI):
calls from a thread other than the creator are refused in every build
(the spec said debug assert); stamen_currens instead of stamen_idem.

Things that bit:

- `magnitudo` is the house macro for sizeof. A parameter with that
  name compiles nowhere. Parameter is `octeti`.
- The first version of the "foreign thread is refused" test called
  opifices_destruere from the foreign thread too. With the owner
  check planted out, that destroy joined the workers while a job
  slept on the test's gate: the test hung instead of failing. The
  foreign thread no longer calls destroy. A planted breakage that
  hangs is a test design fault, not a pass.
- gcc/clang: `status = -I` into an unsigned field is a sign
  conversion error; MSVC lets it through.

Thread sanitizer gate (Ubuntu, clang): stamen and opifices suites
clean; with the lock removed from the test's counter the gate goes
red. The sanitizer sees only races that happen in the run; rule R6
(libraries read before a job may call them) covers the rest.

Chunk store as first consumer (lib/terrenum_tesserae.c): the rock
mesh is the job; model build, shared textures and the walk table stay
on the caller's thread at collect. Same bytes with no queue, 0, 1 and
3 workers (suite section "opifices"). The walk window waits for
pending jobs of its chunks. Measured in the walker on Windows (seed 7,
121 chunks, no key presses, 30 s): on the frame, 89 rock frames, mean
36 ms, longest 98 ms; with 7 workers all rock arrived during the 104
ground-chunk frames (ground frames mean 15.8 -> 17.7 ms, longest 47
-> 44 ms). The ground chunk build is now the longest hitch: spec
step 5.

Not done: ground chunks through the queue; boulder set at startup
through the queue (4.7 s for 8 forms, on the main thread); Mac run of
the sanitizer gate; nothing was measured while walking.
