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

## 2026-12-31 - workers one step below the caller

Fran noticed dropped frames on the new island. The flight recorder put
about half of the lost time on the frame timer: the game's thread was
ready but woke 10-30 ms late, with 6.7 of 7 workers busy. All threads
had the same priority. The land has cores minus one workers and each
of the two castle queues one, so up to 9 workers share 8 logical
processors with the game.

Same turning flight, hidden window, 8 logical processors, two
alternating rounds, frames over 25 ms in 45 s:

    as before                               177   95
    timer throttling opt-out                151   94
    high resolution waitable timer          133  103
    active wait for the last 2 ms            92  117
    workers THREAD_PRIORITY_BELOW_NORMAL     33   28

Only the priority stands outside the spread between the rounds. The
timer variants were dropped.

A queue raises its workers while its owner sleeps in
opifices_exspectare or opifices_destruere: loading must not get slower
when other programs are busy. An owner that only polls says so with
opifices_summittere(o, FALSUM).

Mac: nothing changed (stamen_posix.c answers FALSUM). A plain pthread
already runs below the main thread there. Measured on an M2, hidden,
two alternating rounds, frames over 25 ms, flight and run:

    as it is (no class)         49 34    22 21
    QOS_CLASS_UTILITY           34 21    18 15
    QOS_CLASS_USER_INITIATED   100 86    45 16

Utility overlaps with today and may move work to the efficiency cores,
so ground could appear later; not taken. Linux: not measured.

## 2027-01-01 - measured again with the granite: priority AND searches

Split version c6b102338 against the same with lower worker priority and
the place searches on workers (quaestio_operis), new island, granite on,
hidden, 60 Hz, one drive of about 65 s per round. Rule and discards were
written down before looking at any number. Sum over the valid rounds,
frames of 19 ms and more / 35 ms and more / over 25 ms:

    route (rounds)      today            with both
    running (2 3 4)     255 / 22 / 71     98 / 4 / 15
    walking (1 2 4)     107 / 15 / 34     76 / 7 / 17
    flying (1 2 4 5 6)   46 /  7 / 18     43 / 7 / 18

Running and walking gain, flying is equal. Rounds differ much among
themselves (running with both: 8, 18, 72), so a single round says little.
Longest frame: 82 ms today, 51 ms with both.
Discarded: running 1 (own suite overlapped), walking 3 (a compiler),
flying 3 (a compiler, a game), flying 7 (another walker and a build).
Caves, camps, stones, nests, castles: each cell gives the same answer and
is found at the same distance (mean difference below one unit).

Earlier, before the granite, same comparison in frames of 19 ms and more:
flying 452 -> 117, running 101 -> 48, walking 70 -> 15.
