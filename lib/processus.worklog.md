# processus — worklog

## 2026-07-24 — birth (villa V0)

Built because exploration found the house had **zero** process-spawn
capability: no `exec*` anywhere, no `popen`, no `posix_spawn`; every
shell-out was `system()`, and the only two `fork()` sites never exec.

A note on the premise that sent us looking: `systema_posix.h` is
silva's **parser lexicon** — a hand-written miniature header so
`examen` can judge fork/pipe code without false positives. It
declares `fork`/`pipe`/`waitpid` with real Darwin signatures and
implements nothing. "Covers process" meant the judge won't complain,
not that the house can spawn. Easy misread; worth the correction.

### Three design calls

**1. argv vector, never `/bin/sh`.** The entire shell-quoting class
is deleted at the root rather than defended against. This matters
most where a user types free text that becomes a command (villa's
arbitrary-command box). Section IV of the gate pins it: an argument
containing `spatium 'virgula' "duplex" ; rm -rf /` plus a newline
arrives at the child byte-identical.

**2. stdout and stderr captured SEPARATELY.** `system()` cannot do
this at all, and it's not cosmetic: ssh's diagnostics (BatchMode auth
refusal, ConnectTimeout) land on stderr while the remote command's
output lands on stdout. Merging them would corrupt every parse.

**3. A third pipe, FD_CLOEXEC, carrying exec's errno.** If exec
succeeds the pipe closes empty; if it fails the child writes errno.
This distinguishes "binary not found" from "the process ran and
exited 127" — which is load-bearing for villa specifically, because
**ssh itself exits 127 when the REMOTE command is missing.** Without
the third pipe, "ssh isn't installed" and "systemctl isn't on the
droplet" are the same result. Gate section VI pins both sides.

### Semantics worth remembering

`successus` means *spawned and reaped*, NOT *the command succeeded*.
A non-zero exit code is a successful result — the process ran and
answered. Callers check `codex_exitus` separately. Gate section II
pins this so nobody "fixes" it later.

### C89 / strict-flags find

`mora.tv_usec = (longus)(...)` fails under `-Wshorten-64-to-32`:
`tv_usec` is `__darwin_suseconds_t` = **int** on Darwin, while it's
`long` on other POSIX. The fix is to cast to the field's own type
(`integer`), not to a type guessed from the struct's general shape.
Same trap will bite anyone filling a `timeval` in this tree.

### Streaming is deliberately absent, not designed out

`processus_exsequi` collects-with-deadline over `select()` on two
pipes. That loop *is* the streaming loop with the callback elided, so
a later `processus_incipere`/`_legere`/`_finire` triple (for
`journalctl -f`) is a new entry point over the same internals rather
than a second implementation. Do not rewrite; extend.

Gate: `probationes/probatio_processus.c`, 33 asserts, fully offline
(/bin/echo, /bin/sh only — no network, no fixtures, no generated
binaries). Suite 103/103 after landing.

## 2026-07-24 (later) — villa V3.5: the incremental path

`processus_incipere` / `pulsare` / `metere` / `abrumpere`.
33 → **72 asserts**, suite 105/105.

The V0 entry above ends with "do not rewrite; extend" — that
instruction turned out to be exactly right and is what this entry
followed.

### Why it was needed

There are **no threads in this house**: zero `pthread` anywhere in
`lib/`. `reactor.h` is a single-threaded `poll()` loop that owns its
own run loop; `actor.h`/`cursus.h` are the entity layer, not
concurrency. So a vitrea app has one thread, and `processus_exsequi`
with `ConnectTimeout=5` freezes the window for five seconds on an
unreachable host.

The villa spec's mitigation — "probe work happens in the per-tick
slot, never inline in an internuntius handler" — does **not** fix
this. Moving a blocking call from the handler into the tick still
blocks the tick. It had to become genuinely non-blocking.

### Two paths, one loop

All loop state moved into `struct Processus`, and
`_ansam_pulsare(p, obstans)` performs **one** step.
`processus_exsequi` drives it with `obstans=VERUM` in a loop;
`processus_pulsare` calls it once with `obstans=FALSUM`.

There is no second copy of the `select()` loop, deliberately — it is
subtle (EINTR, EAGAIN, partial reads, deadline arithmetic, the
CLOEXEC exec-errno pipe), and two copies of subtle code drift. Two
things prove the refactor faithful: the **original 33 asserts pass
unchanged**, and §IX asserts byte-equality of stdout, stderr, and
exit code between the two paths on one command.

### The subtlety that would have broken everything: `select() == 0`

In blocking mode that means *the deadline expired*. In pulse mode it
means *nothing is ready right now* — the most ordinary outcome there
is. Conflating them would time out every process on its first pulse.
So `obstans` is threaded into the *return handling*, not only into
the timeout computation.

### The bug the gate caught: abort waited for the child

`processus_abrumpere` on a `sleep 10` took the **full ten seconds**
(§XII failed on `r.mora_ms < 3000`; the suite ran 11.37s).

`_perficere` drained the pipes to EOF *before* checking `abruptus`
and sending SIGKILL — but EOF only arrives when the child exits, so
abort blocked on precisely the thing it exists to prevent. The
timeout path already carried `!p->tempus_excessum` in that drain
guard for the same reason; abort had simply never been added to it.
One-token fix; suite went 11.37s → 1.22s.

The shape generalises: the guard encodes "terminal condition known ⇒
don't drain," and a **new** terminal state was introduced without
joining the set the old ones belonged to. Nothing in the language
checks that, so when a state machine grows a state, audit every set
membership by hand.

### How the non-blocking claim is actually tested

§X spawns `sleep 0.3` (no output) and **counts pulses**. If a pulse
blocked, the loop runs once. It asserts `pulsus > 1000`, plus
`r.mora_ms > 100` so the child demonstrably ran. No wall-clock
assertion — pulse count measures the property directly and doesn't
go flaky on a loaded machine.

### Details worth keeping

- **`_fistulam_haurire` drains until EAGAIN**, bounded to 64 chunks
  (256 KiB) per pulse. One 4 KiB read per pulse would drag a large
  output across hundreds of ticks; unbounded draining lets a chatty
  child hold the pulse open forever — the very freeze being removed.
  §XV pushes ~93 KB through the pulse path.
- **Failed construction returns a valid handle**, not `NIHIL`, with
  the error latched and `perfectus` pre-set, so callers have one code
  path. `NIHIL` comes back only when there is no arena to allocate
  from.
- **The exec-errno pipe is read only after reaping.** It is not
  `O_NONBLOCK`, and reading it while the child is alive and pre-exec
  would block. Making it non-blocking would be *worse*: `EAGAIN`
  would be indistinguishable from "exec succeeded," silently turning
  a failed exec into a reported success.
- **Pipes close before the reap**, as before — a child blocked
  writing into a full pipe with no reader would hold `waitpid`
  forever.

### Lexicon

`WNOHANG`/`WUNTRACED` added to `silva/fontes/systema_posix.h`,
verified against the real Darwin header (1 and 2). Worth checking: a
wrong `WNOHANG` would make `waitpid` block, and it would present as
"the incremental API doesn't work" rather than "a constant is wrong."

### Tooling gap found on the way

`./silva/examen.sh lib/processus_posix.c -posix` → **ACCIPE, 0
violations**. `mcp__legati__diagnostica` on the same file → **REICE,
21 violations**. The `-posix` routing table lives only in
`.claude/hooks/examen-custos.sh`; the LSP surface never learned it,
so it judges platform files against the ISO lexicon alone and emits
a wall of red on a clean file. Filed `01KYBAG1MJ`; the fix is one
data file both surfaces read.

## 2026-07-24 (V4a scaffolding) — two defects the stub could never show

Building villa's shell app and pointing it at the **real** droplet
exposed two bugs that every fixture-driven test had passed over.
72 → **81 assertions**.

### 1. A grandchild holding the pipe means EOF never comes

`ssh -o ControlPersist` forks a background master that **inherits our
stdout and stderr**. Our command finishes, our child exits — and the
pipes stay open forever because the master holds the write ends.
`processus` waited for an EOF that would never arrive.

Villa hung indefinitely against the real server while the stub
passed cleanly, because the stub has no master to fork. That is the
precise shape of a green gate over broken reality.

The fix is a reframe: **an open pipe means "someone holds the write
end," not "our child is still working."** So `_perficere` now tries a
non-blocking reap first; if the child is gone, it drains what's
buffered and finishes without waiting for EOF.

Output larger than the pipe buffer would *block* the child, so
"reaped with data pending" implies the data already fits in the
buffer — a few drain passes collect it.

### 2. The deadline check had never once fired

Fixing (1) required the blocking drain to wake periodically and
re-check the child, so `_ansam_pulsare` took a **slice** parameter
instead of a boolean. That immediately broke the timeout test — and
the reason was sitting there the whole time:

```c
i64 reliquum = (i64)p->mora_maxima_ms - (_tempus_ms() - p->initium);
si (reliquum <= (i64)ZEPHYRUM)      /* never true */
```

**`i64` is unsigned in this house**, exactly like `i32`. `300 - 305`
wraps to ~1.8e19, so the guard never fired *once*, in any run, ever.

It was invisible because `select` used to be handed the entire
remaining time, so its own return-0 did the timing. The guard was
decoration over a mechanism that happened to work. Bounded slices
removed the cover, and the dead code became visible the moment it
was load-bearing.

Fixed with `s64` arithmetic. Worth generalising: **the i32-is-unsigned
trap has an i64 twin**, and it's nastier, because a wrapped `i64`
comparison isn't a crash or a warning — it's a branch that silently
never runs. Anywhere `a - b <= 0` is written on house integer types,
check the signedness of the type, not the plausibility of the values.

### The general lesson

Both bugs needed *real* ssh. The stub is honest about output shapes
and blind to process topology — no forked master, no lingering
grandchild, no cold-connection latency. Fixture gates prove parsing;
only contact with the real thing proves plumbing.

This is the argument for building the scaffolding before the UI:
these surfaced in a 400-line shell app, where the diagnosis was
cheap, instead of during interface work where they'd have looked
like rendering problems.

## 2026-07-30 — review pass (Fable 5): two deadline holes, one measured

Post-hoc review of the villa stack. Two findings in `_perficere`,
both in the family the V4a entry named (process topology):

1. **MEASURED — the hard deadline dies with the pipes.** A child
that closes stdout+stderr and keeps running defeats `mora_maxima`
entirely: `sh -c 'exec >&- 2>&-; sleep 3'` under
`processus_exsequi(…, 500)` returned after **3009 ms** with
`successus=1, error=0`. The deadline check lives inside
`_ansam_pulsare`, which early-returns when both pipes are closed;
the final blocking `_reficere(VERUM)` has no deadline. The pulse
path spins CURRIT forever in the same topology. `processus.h`
promises the opposite ("terminus durus … etiam si vocator tarde
pulsat"; metere "terminus adhuc valet"). Mirror image of the
ControlPersist bug: that was pipes-open-child-dead; this is
pipes-closed-child-alive.

2. **By inspection — kill-after-reap at the deadline boundary.**
Step-1 reap succeeds (child finished in time), then a post-reap
drain pulse trips `tempus_excessum` → `kill(SIGKILL)` on the
already-reaped pid (pid-reuse hazard) and the result misreports
ERROR_TEMPUS for a run that completed within the deadline. Window
is ms-narrow.

**Both fixed same day.** The deadline computation moved into
`_terminum_reliquum` (single source; returns a large sentinel when
no deadline is set OR the child is already reaped — a reaped child
can no longer time out, which kills finding 2's misreport
structurally). `_perficere` now (a) checks the deadline directly at
its tail, where pipes no longer matter, (b) guards the SIGKILL with
`!p->messus`, and (c) replaces the unbounded final blocking
`waitpid` with a WNOHANG poll in ≤10 ms slices while the deadline
watches (`_dormire_ms` = empty select). Re-measured after the fix:
same probe returns in **500 ms** with ERROR_TEMPUS. Pinned as
probatio_processus §XX (blocking) and §XXI (incremental) — the
mirror images of §XVII/§XVIII.

## 2026-07-28 — processus_transformare (exec-self)

Added for legatus renovare (01KY4185QN): the process BECOMES the
named program via execvp — same PID, open fds carried across. This
is the seam for residents renewing themselves over a live stdio
pipe (tabulariumd is the obvious future second consumer). Contract:
never returns on success; FALSUM on failure so callers treat a
failed exec as non-fatal (log and keep serving). Documented caveat:
bytes already read into userspace FILE* buffers die at exec —
callers must run unbuffered input (_IONBF); kernel-pipe bytes
survive. Success path is untestable in-process (it would replace
the test runner) — failure paths in probatio_processus XIX, success
proven end-to-end in probatio_officina_renovatio III.

## 2026-08-03 - sonda musl (Linux arc): FD_SET interna libc, non codex noster

Sonda alpine 3.20 / musl 1.2.5 / gcc 13.2: processus_posix.c quattuor
sedes (319, 327, 375, 379 - FD_SET/FD_ISSET) sub -Wsign-conversion
cadunt, NULLO macrone sanabiles. Codex domus innocens: macro FD_SET
musl fd signatum in computationem 'unsigned long' trahit
((fd)/(8*sizeof(long))); implementationes Darwin et glibc idem munus
sine querella praestant. Genus quartum inventorum: STREPITUS
INTERNORUM MACRONUM LIBC - fons idem, vexilla eadem, libc alia,
verdictum aliud. Optiones posteriores: sutura macro domus cum casto,
aut tolera, aut vexilla laxata per-platformam. CONSULTO non sanatum
(stratum diagnosticum ante emendationes - decretum Franis).

## 2026-10-17 - select() -> poll() (hospitium v3 T9, Linux/musl)

- `_ansam_pulsare` now polls the stdout/stderr pipes with `poll()`.
  Cause: musl's FD_SET/FD_ISSET macros divide an int fd by
  `8*sizeof(long)`, which -Wsign-conversion turns into an error under
  -Werror; select() also cannot watch fds >= FD_SETSIZE (1024). The
  reactor already uses poll, so one I/O-wait idiom for the house.
- POLLHUP/POLLERR are treated like POLLIN: the drain function reads,
  sees EOF/error and closes the side - same outcome as select marking
  the fd readable on a closed pipe.
- Child-side `write(errno)` before `_exit`: value assigned to a
  variable (glibc _FORTIFY_SOURCE warn_unused_result).

## 2026-10-20 - memory ceiling for a child (credo memoria T5)

`ProcessusOptiones.memoria_maxima` (bytes, 0 = none) and
`PROCESSUS_ERROR_MEMORIA`, appended after IO so no value renumbers. The
footprint comes from `memoria_processus_legere(pid)` (proc_pid_rusage,
compressed pages included), throttled to one read per 20 ms because a
chatty child makes poll return immediately. Read sites mirror the time
limit's: before poll in `_ansam_pulsare` (an early return like
tempus_excessum), the "no pipes" check in `_perficere`, and the
blocking WNOHANG reap loop. That loop used to run only with a time
limit; now a memory limit alone enables it, otherwise a child that
closed its pipes and kept allocating would be waited on forever. Kill
and result reuse the time-limit path (`occisus`, partial output kept).

Name clash avoided: `memoria_fracta` already meant "our piscina is
exhausted" (an IO error). The new flag is `memoria_excessa`, and
both are commented.

Caller audit: only lib/mensura_contextus.c memset its options. Adding
a field to a struct that callers fill by hand makes every such caller
read garbage, a random limit. fabrica_ansae.c and four
probatio_processus sections now memset, and the header says to.

Test child: `/bin/dd if=/dev/zero of=/dev/null bs=256m count=N`
allocates and fills a 256 MiB buffer (footprint 257 MiB per
/usr/bin/time -l), and count=400 runs it about 5 s. Core POSIX, offline,
no perl. Under 64 MiB it died within one poll step (section 179 ms).

## 2026-10-26 grex_proprius: process groups + leftover reaping

Why: vicus test suites were blamed (radix snapshot, "scripsit extra
vestigium") for writes to probatio_vicus_admonitiones.tsv. Cause: the
admonitiones test exited with an async `~/.bin/mensor quaestio currentes`
still pending (colloquia_visus had no teardown). The orphan inherited
admonitiones' FABRICA_LECTIONES and kept writing P (/bin/ps) and S
(~/.rhubarb/mensurae.volumen) lines into that trace while claves and
commutatio ran later. It surfaced after the main merge because the
reinstalled mensor now emits P and VFS S lines.

Fix A (here): `ProcessusOptiones.grex_proprius`. Child does setpgid(0,0)
first; parent also setpgid(pid,pid) (race-free either way). After the
leader is reaped, `killpg(pid, 0) == 0` means members survive -> SIGKILL
the group and set `resultus.relicti`. Timeout/memory/abort kill the
group via `_occidere`. A small registry (`_greges[XVI]`) plus
SIGINT/SIGTERM/SIGHUP handlers kill live groups if the parent itself is
interrupted, then restore the prior action and re-raise.

fabrica (`suturae_in_area_currere`) turns it on for every member and
prints `fabrica: MONITUM <argv0>: processus post exitum relicti` - a
warning, not a failure: leftovers no longer pollute later traces.

Gotcha in the test: after SIGKILL the grandchild is a zombie until init
reaps it, and kill(pid,0) still succeeds on a zombie - wait for reaping
(up to 2 s) before asserting it is gone.

Side finding: older sections of probatio_processus itself leave
`sleep 30` x2 and `sleep 3` x2 behind - the new MONITUM correctly names
it (parked).

## 2026-12-09 introitus + effusio_hereditata (aerarium-plan T4)

Why: `aerarium aperire T -- mandatum` hands a secret to a command as
the whole of its standard input and lets the command print straight to
the terminal. Two fields at the END of `ProcessusOptiones` (callers
memset the struct, so nobody else changes).

`introitus` (chorda): the child's stdin is a pipe; the bytes are
written from the shared loop (`_ansam_pulsare` polls the write end for
POLLOUT, non-blocking) and the pipe is closed when all are written.
The bytes are NOT copied (they may be a secret); `Processus` keeps the
caller's pointer, which is safe because options exist only on the
blocking call. `effusio_hereditata`: the capture pipes are not created
and the child keeps the parent's stdout and stderr.

- **SIGPIPE**: a child that does not read (or exits early) makes the
  parent's write fail with EPIPE, and by default kills the parent with
  SIGPIPE first. `_introitum_scribere` sets SIG_IGN around the write
  only and restores the previous disposition (the house has no
  threads, so a process-wide change for the length of a write is
  safe). EPIPE is not an error: the pipe is closed and the run goes on.
- **Ruling: the limit is 1 MiB, not the plan's 65536.** Found by the
  plants: with 65536 the tests could not tell a correct implementation
  from one without the SIGPIPE guard or with a blocking write, because
  64 KiB always fits an empty pipe in ONE write, before the child has
  done anything. Above the pipe capacity the first write is partial
  and both paths are real. (In the field they were reachable anyway:
  macOS falls back to 16 KiB pipes under pipe-memory pressure.)
- `_fistulae_apertae` (capture pipes OR pending input) replaces the
  four `ef_apertus || er_apertus` tests in `_perficere`: with
  inherited output there are no capture pipes, and the loop must still
  run until the input is delivered.
- Plants (`build/plantae_aerarium/plantae_t4.py`): the blocking-write
  mutant DEADLOCKS the test (parent stuck in write, `cat` stuck on a
  full output pipe; the run's timeout cannot fire inside a blocked
  write) - it had to be killed by hand. That is the bug the
  non-blocking write prevents. Green and kept: closing on EPIPE (the
  reap closes it a moment later; without it the loop spins on POLLERR
  until then).
- examen: `POLLNVAL` is not in the lexicon; not needed, left out.

## 2026-12-14 - merge with the Windows port: the two new options are POSIX-only for now

Main gained `lib/processus_windows.c` and a restructured
`probatio_processus.c` (the test runs itself as the child, no shell)
while the aerarium branch was open. Merged by taking main's test and
re-adding sections XXX-XXXV (`introitus`, `effusio_hereditata`) under
`#ifndef _WIN32`: they redirect the test's own descriptors and run
`cat` / `sh`.

**Debt:** `processus_windows.c` does not implement `introitus` or
`effusio_hereditata`. The fields sit at the end of
`ProcessusOptiones`, so Windows callers compile and the options are
silently ignored there. The only user today is `aerarium aperire`,
which is POSIX-only anyway (it reads the phrase from `/dev/tty`). When
Windows needs them: implement, or refuse a non-NIHIL `introitus` with
`PROCESSUS_ERROR_ARGUMENTA`, and convert the six sections to
self-child modes so they run everywhere.
