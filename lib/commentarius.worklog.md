# commentarius: worklog

## 2026-12-30: first version

The flight recorder for slow frames. Design notes that the header does
not carry:

- One lane per thread, passed explicitly. No thread-local storage and no
  globals: the lane pointer travels in the job context of `opifices`
  (`opificis_linea`) and inside `Pictrix`. A job therefore never shares
  data with the main thread because of the recorder; the ring of a lane
  has one writer, and the main thread reads it behind the write mark.
- Slow is relative to the usual frame (1.5 times, and at least 5 ms
  more), so a game held at 30 frames a second is not all red.
- The cause is the mark whose own time (without its children) exceeds
  its own usual time the most, not the longest mark. A wait for the
  display is a symptom: then the graphics card, large uploads and other
  programs are asked before the wait itself is blamed.
- Graphics card times arrive some frames late, in the card's own clock.
  They are stored as they came plus the moment the command was given;
  the reader shifts them so that no pass starts before its command. The
  position is therefore an upper bound of earliness, the lengths are
  exact. Passes overlap on Macs: the card time of a frame is the union.
- The file is plain text, one event per line, so that `grep` and `awk`
  work on it. Format: head of `lib/commentarius.c`.

### Own cost

- One mark (begin and end): 19 ns on the Mac mini, 42 ns on the Windows
  PC (measured while others were building); without a recorder
  (NULL line) 2 to 3 ns. Suite `commentarius`, section `sumptus`, prints it.
- A 40 s walk on the Mac mini (2237 frames, 37 marks per frame): the
  recorder's own part, judging frames and writing 0.7 MB, was 6.6
  microseconds per frame on average and 1.3 ms at most.
- macOS renews its load counters only about once a second. A sample
  whose total did not grow is skipped.

### Two corrections from the first real runs

- The first ten frames (a game loading) are not in the totals: they were
  always the longest and hid the real worst frame.
- Unmarked time stays "non notatum" also when other programs load the
  computer. The suite failed on a busy PC because the load was blamed;
  the load is a column of its own.

### The recorder caught itself (first PC recording, 2026-12-30)

One of five slow frames was blamed on "commentarius ipse", 17.8 ms.
Not the disk: 398 frames without a load reading took 1.1 ms at most.
The 29 captured frames with one took 1.6 ms on average, 17.8 at most:
GetSystemTimes / GetProcessTimes can block on a busy PC. The question
is now asked on a worker (commentarius_onus.c), one job at a time, four
times a second; the recorder itself never asks the system.

### Standing still is not working long (2026-12-30)

A flight on the PC while other programs used 80 % of it blamed the
character, the menu and the recorder in turn: Windows had taken the core
away while they happened to run. The main thread's own processor time is
now read once per frame (QueryThreadCycleTime, CLOCK_THREAD_CPUTIME_ID).
What is neither waiting nor processor time is "stetit". A slow frame that
mostly stood still while others used more than half of the computer is
blamed on them; the parts stay listed beside it. The rate of the Windows
counter is not documented, so it is measured once at the start (1 ms).

### The same flight after the correction (PC, 2026-12-30, 21:26)

2186 frames, 109 slow, on a PC others kept 51 to 94 % busy: 50 blamed on
other programs, 46 on the graphics card, 10 on collecting cliffs ("rupes
metere"), 3 on the rest. The recorder itself: 18 microseconds per frame
on average, 2.8 ms at most (before: 21 and 12, in the walk 17.8 at most).

## 2026-12-31 bin/commentarius did not answer -provenientia

The action in aedificatio.stml promises `provenientia="relatio"`, but the
tool's main never called `provenientia_respondere`. The tool built and
worked; only a fresh clone showed it: `clone_praeparare` stops at the first
broken action and leaves out everything behind it (44 targets here, and with
them five gates). muri_specimen had the same fault earlier. For a new tool:
the plagula comment, the include, the externus line and the call, all four.
