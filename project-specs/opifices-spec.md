# OPIFICES — worker threads with strict hand-off

*Born 2026-12-22. Fran, on the stutter while clad cliffs load (one
chunk's rock is ~180 ms on the frame): "i guess i would consider just
implementing some kind of threading library if we can figure out a
good interface / hand-off between main thread and worker thread";
and: "we might want the threading library to be a standalone module
in the sense that it's not just tailored to this application, but
obviously supporting whatever this application needs it to".*

**Status: steps 1-4 BUILT 2026-12-22 (see "Built" at the end);
steps 5-6 not. Design ANSWERED by Fran 2026-12-22 (section IX). Names, numbers and the design are Claude's proposal with
Fran's answers applied; section X lists what is not verified.**

Depends on: `piscina.h` (arenas). First consumer: the chunk store
(`terrenum_tesserae.h`, rock cladding of `terrenum_moles.h`).

## I. Intent

The house has no threads today, and code leans on that (the Mac
executable-memory layer says "domus sine filis"). This spec adds
them in ONE shape only: a job is handed to a worker, the worker
computes with memory nobody else touches, and the finished result is
handed back. There is no shared mutable state in the interface, so
the caller never takes a lock and never sees one.

Two libraries:

- **`stamen.h`** — the platform layer: a thread, a lock, a wake-up
  signal, a core count. Small, one implementation file per platform
  (`stamen_posix.c` for Mac and Linux, `stamen_windows.c`), like
  `processus_*` and `fenestra_tempus_*`. Used directly by almost
  nobody.
- **`opifices.h`** — the job queue on top, platform-free C89. This is
  what applications use.

("filum" is already the house's I/O channel library, so the thread
is not called that.)

Not in scope: parallel loops over shared arrays, lock-free
structures, thread-local storage, async I/O, a scheduler with
priorities, jobs that start jobs. Each can be asked for later; none
is needed by the first consumer.

## II. The rules (what makes it safe)

**R1. A job is a function plus a COPY of its input.** The input is a
plain block of bytes copied at submit time. Pointers inside it are
allowed only to data that is immutable for the life of the job; the
caller promises that, the library cannot check it.

**R2. A job gets its own arena.** The library creates a `Piscina` for
the job; the function allocates its result there. Arenas are not
thread-safe and are never shared: one owner at a time.

**R3. Ownership moves once, at collect.** When the caller collects a
finished job it receives the result pointer and the arena. From then
on the arena is the caller's (to keep, or to destroy).

**R4. The caller only polls.** No callback ever runs on a worker
thread in the caller's code. "Is it done?" is a non-blocking question
asked from the owning thread; a blocking wait exists for tools and
tests.

**R5. One owning thread per queue.** Submit, poll, collect and
destroy are called from the thread that created the queue. The
library asserts this in debug builds.

**R6. A job function may call only libraries on the allowed list**
(section VI). A library gets on the list by being read for hidden
shared state, not by being assumed clean.

**R7. Zero workers is a valid queue.** With no workers, a job runs on
the calling thread at submit time. Same results, no threads: this is
the deterministic mode for tests, for debugging, and for a platform
where threads are not wanted.

**R8. Same result whichever thread runs it.** A job must be a pure
function of its input. The library does nothing to enforce this; the
tests of each consumer do (built with 0 workers and with N workers,
results byte-identical).

## III. Interface sketch — opifices.h

```c
nomen structura Opifices Opifices;

/* opus: functio pura. @ingressus: copia data in opifices_mittere.
 * @piscina: piscina operis PROPRIA, in qua exitus allocatur.
 * @contextus: opificis_abruptum(contextus) VERUM reddit postquam
 *            opus abiectum est; opus tum desinere potest (NIHIL
 *            reddens). Interrogatio seram capit: non in ansa intima.
 * Redde: exitus (in piscina), aut NIHIL si defecit */
nomen structura OpificisContextus OpificisContextus;

nomen vacuum* (*OpificisOpus)(
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus);

b32  opificis_abruptum (constans OpificisContextus* contextus);

nomen i32 OpificisTessera;      /* 0 = nulla */

nomen enumeratio {
    OPIFICIS_IGNOTUM = 0,       /* tessera prava aut iam messa */
    OPIFICIS_EXSPECTAT,
    OPIFICIS_LABORAT,
    OPIFICIS_PARATUM,
    OPIFICIS_DEFECIT            /* opus NIHIL reddidit */
} OpificisStatus;

/* @operarii: 0 = sine filis (R7); -1 = quot nuclei minus unus,
 * non plus quam OPIFICES_OPERARII_MAXIMI (VIII) */
Opifices*        opifices_creare   (s32 operarii, Piscina* piscina);
/* opera currentia finiuntur, exspectantia abiciuntur, fila
 * iunguntur; piscinae operum non messorum destruuntur */
vacuum           opifices_destruere(Opifices* o);

/* ingressus COPIATUR (magnitudo octeti). @piscinae_magnitudo:
 * alveus primus piscinae operis. Redde: 0 si recusatum */
OpificisTessera  opifices_mittere  (Opifices* o, OpificisOpus opus,
                     constans vacuum* ingressus,
                     memoriae_index magnitudo,
                     memoriae_index piscinae_magnitudo);

OpificisStatus   opifices_status   (Opifices* o, OpificisTessera t);

/* opus PARATUM aut quod DEFECIT metitur: *exitus et *piscina
 * vocanti traduntur (R3); tessera post hoc IGNOTA.
 * Redde: FALSUM si nondum finitum aut tessera prava */
b32              opifices_metere   (Opifices* o, OpificisTessera t,
                     vacuum** exitus, Piscina** piscina);

/* abicere: exspectans numquam curret; currens signum abruptionis
 * accipit et exitus eius destruetur. Tessera statim IGNOTA */
vacuum           opifices_abicere  (Opifices* o, OpificisTessera t);

/* usque ad @ms exspectat donec tessera finita sit (0 = sine fine).
 * Pro instrumentis et probationibus, non pro quadris */
b32              opifices_exspectare(Opifices* o, OpificisTessera t,
                     s64 ms);

nomen structura {
    i32 operarii;
    i32 exspectantia;
    i32 laborantia;
    i32 parata;                 /* finita, nondum messa */
    i32 missa;                  /* ab initio */
    i32 abiecta;                /* ab initio */
} OpificesNumeri;

vacuum           opifices_numeri   (constans Opifices* o,
                     OpificesNumeri* numeri);
```

Notes on the shape:

- It mirrors the process library's incremental path
  (`processus_incipere` / `pulsare` / `metere`): start, ask, collect.
- **Order:** first in, first out. No priorities. A consumer that
  cares about order (nearest chunk first) keeps few jobs in flight
  and chooses what to submit next itself.
- **Cancel is cooperative.** A running job is never killed; it sees
  the flag if it looks, and its result is thrown away either way.
- **Bounded:** the queue has a fixed capacity given by the library
  (proposed 256 tickets); submit refuses beyond it.
- A ticket is an index plus a generation, so a stale ticket reads as
  `OPIFICIS_IGNOTUM` and never as someone else's job.

## IV. Interface sketch — stamen.h

```c
nomen structura Stamen       Stamen;        /* filum exsecutionis */
nomen structura StamenSera   StamenSera;    /* exclusio mutua */
nomen structura StamenSignum StamenSignum;  /* expergefactio */

nomen vacuum (*StamenFunctio)(vacuum* ctx);

Stamen*  stamen_incipere (StamenFunctio f, vacuum* ctx);
vacuum   stamen_iungere  (Stamen* s);          /* exspectat finem */
b32      stamen_idem     (constans Stamen* s); /* vocans = hoc? */

StamenSera*  stamen_sera_creare    (vacuum);
vacuum       stamen_sera_destruere (StamenSera* s);
vacuum       stamen_sera_claudere  (StamenSera* s);
vacuum       stamen_sera_aperire   (StamenSera* s);

StamenSignum* stamen_signum_creare    (vacuum);
vacuum        stamen_signum_destruere (StamenSignum* s);
/* sera clausa intrat, clausa redit; @ms 0 = sine fine.
 * Redde: FALSUM si tempus exiit */
b32           stamen_signum_exspectare(StamenSignum* s,
                  StamenSera* sera, s64 ms);
vacuum        stamen_signum_excitare  (StamenSignum* s);  /* unum */
vacuum        stamen_signum_omnes     (StamenSignum* s);

i32  stamen_nuclei (vacuum);     /* saltem I */
```

- POSIX: `pthread_create`, `pthread_mutex_t`, `pthread_cond_t`,
  `sysconf(_SC_NPROCESSORS_ONLN)`.
- Windows: `CreateThread`, `CRITICAL_SECTION`, `CONDITION_VARIABLE`,
  `GetSystemInfo`.
- No atomics and no unlocked reads. Everything shared inside
  `opifices.c` is read and written under one lock, the cancel flag
  included: the job asks through `opificis_abruptum`, which takes
  the lock. (Fran left this to Claude: "whatever you think is most
  practical/robust". A bare `volatilis` word would be a data race in
  the letter of the standard and noise for the thread sanitizer.)
- These objects come from `malloc`, not from an arena: their
  lifetime is the queue's, and an arena is single-owner.

## V. What the first consumer needs

The chunk store today builds one ground chunk (~12 ms) or one rock
cladding (~180 ms, worst ~530) inside `terrenum_tesserae_curare`, on
the frame. With a queue:

- **Job input:** the region (seed, biome, formula: plain data, copied),
  chunk indices, the cladding settings.
- **Job output:** the mesh (triangle corners) in the job's arena. The
  conversion to a `Statua`, the GPU upload and the walk table stay on
  the owning thread at collect time; whether the `Statua` build can
  also move into the job is section VI's question about
  `statua_structor`.
- **Per frame:** collect whatever is done (bounded number per frame,
  since each collect ends in an upload), then submit the nearest
  unbuilt chunks until K are in flight (K = workers).
- **Leaving a chunk's range:** cancel its ticket.
- **Result:** the frame pays for collect and upload only; several
  chunks build at once.

The same queue would serve, without change to the library: baking a
boulder's texture atlas, generating a surface tile, decoding an
image, building any procedural asset for the preview worlds.

## VI. The audit — which libraries may run inside a job

A library is allowed inside a job when it has been read and found to
have: no writable static or global data; no lazily-initialised
tables; no use of a shared arena; no calls into libraries not on the
list. C runtime `malloc`/`free` are thread-safe on all three
platforms and need no entry.

First pass for the rock build (a grep for file-scope and
function-scope statics, 2026-12-22 — a grep, NOT the reading this
rule asks for):

| Library | Found | State |
|---|---|---|
| `piscina` | no global registry, no statics; `malloc` per block | candidate |
| `terrenum_moles` | none | candidate |
| `solidum` | none | candidate |
| `granitum_iuncturae` | none | candidate |
| `terrenum` (height, noise) | none | candidate |
| `stereometria` | none | candidate |
| `statua_structor`, `statua` | none | candidate |

Known NOT allowed without work: `internamentum` (shared table),
`filum`/`lectiones` (I/O channel), `pictrix` and everything that
talks to the GPU, `credo` assertions (the test library's bookkeeping
is single-threaded: assert on the owning thread, after collect),
`memoria_exsecutabilis` and so the interpreter, anything that forks
(`processus`) while workers exist on POSIX.

The list lives in the header of `opifices.h` and grows one audited
library at a time.

## VII. Testing

- `probatio_stamen`: a thread runs and joins; two threads increment
  under a lock and the total is exact; a signal wakes a waiter; a
  timed wait times out; core count at least 1.
- `probatio_opifices`: with 0, 1 and 4 workers — results identical;
  input is copied (caller's block changed after submit); arena
  ownership moves (caller destroys it, no leak, no double free);
  stale ticket is unknown; cancel before start never runs; cancel
  while running is seen and the result is not delivered; capacity
  refusal; destroy with jobs in every state; a job that returns NIHIL
  is `DEFECIT`; a thousand small jobs all come back.
- **Thread sanitizer gate** on Mac and Ubuntu (`-fsanitize=thread`)
  for these two suites and for each consumer's suite. The house
  already runs address-sanitizer builds (`tools/sonda.sh`); this is
  the same idea with a different flag.
- Each consumer: 0 workers versus N workers, byte-identical output.
- Deliberate breakages as usual (lock removed around the queue, input
  not copied, generation not checked, cancel ignored).

Honest limit: tests and a sanitizer catch races that happen in a
run. R6's reading of each library is what covers the rest.

## VIII. Steps

1. `stamen` on the three platforms with its suite. Build flags
   (`-pthread` on Linux; MSVC runtime choice checked).
2. `opifices` with its suite, including the 0-worker mode, and the
   sanitizer gate.
3. Audit of the rock build's libraries by reading (section VI),
   recorded in the header.
4. Chunk store: rock cladding through the queue; walker option keeps
   working with 0 workers. Measure frame times while loading, before
   and after.
5. Ground chunks through the queue too.
6. Other consumers as they come up (boulder set at startup, surface
   tiles).

Independent of this spec and worth doing first or alongside: making
the rock build cheaper (coarser grid far from the player, less work
per block), since a shorter job helps with or without threads.

## IX. Questions for Fran — ANSWERED 2026-12-22

Fran: "i think those names are good, cores minus one seems reasonable
or fixed small number, whichever you think, that sounds good for
priorities. for #4 whatever you think is most practical/robust. i
think we can skip for ios and android for now. and i think threads
only through out worker library makes sense as long as possible".

Applied: (1) names stand; (2) cores minus one, capped at 8 (Claude's
choice of the two); (3) no priorities; (4) locked function (Claude's
choice); (5) iOS and Android run with 0 workers, `stamen` is not
ported there yet; (6) HOUSE RULE: threads only through `opifices`,
for as long as possible - direct use of `stamen` elsewhere needs a
reason given to Fran first.

The questions as asked:

1. **Names:** `opifices` (workers) for the queue and `stamen` (warp
   thread) for the platform layer?
2. **Default worker count:** cores minus one, capped (at 8?), or a
   fixed small number?
3. **No priorities, consumer keeps few jobs in flight:** acceptable,
   or should the queue reorder (nearest first) itself?
4. **Cancel flag read without a lock** (one `volatilis` word) or
   through a locked function?
5. **Mobile:** should iOS and Android builds get real workers from
   the start, or run with 0 workers until someone needs them?
6. **House doctrine:** "no threads" is written into at least one
   library comment and the shared notes. Is the new rule "threads
   only through opifices", with direct use of `stamen` needing a
   reason?

## X. Not verified

- Nothing here has been compiled.
- The audit table is a grep, not a reading.
- Whether clang's thread sanitizer runs on the Mac mini's toolchain
  and in WSL has not been tried.
- Whether the test library tolerates a suite that starts threads
  (its crash and hang guards) has not been checked.
- Whether the Windows build scripts need a flag for the threaded C
  runtime has not been checked.
- The claim that collect-plus-upload fits in a frame is a guess until
  step 4 measures it.

## XI. Built (2026-12-22)

Steps 1-4 of section VIII.

- `include/stamen.h`, `lib/stamen_posix.c`, `lib/stamen_windows.c`,
  suite `probatio_stamen`.
- `include/opifices.h`, `lib/opifices.c`, suite `probatio_opifices`.
- `tools/fila_sanitare.sh`: builds the given suites with
  `-fsanitize=thread` and fails on any report (Mac and Linux; MSVC
  has no thread sanitizer).
- The audit (step 3) is the library index in `opifices.h`.
- Chunk store: `terrenum_tesserae_opifices_ponere`; the walker makes
  a queue for `-vestita` (option `-operarii N`, 0 = build on the
  frame as before, default cores minus one).

Where the code differs from the sketches above:

- `stamen_currens()` returns the calling thread's id; there is no
  `stamen_idem`.
- A call from a thread that is not the owner is REFUSED in every
  build (returns 0 / FALSUM / IGNOTUM), not only asserted in debug.
- `opifices_numeri` takes a non-const queue (it locks).
- A queue lets as many rock jobs wait as it has workers (at least
  one); the store picks the next chunk itself when one finishes, so
  the nearest-first order follows the walker.
- The walker builds its first walk window on the frame, as before,
  and hands rock to the queue only after that.
