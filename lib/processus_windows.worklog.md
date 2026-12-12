# processus_windows worklog

## 2026-12-12 - child processes on Windows

Fran chose the plan: port the library, and convert the library's own
test so that it starts itself as its child instead of a shell
("okay, great! yes that sounds good").

The file follows processus_posix.c function for function, in the same
order, so the two can be read side by side. The loop, the time limit,
the memory guard and the order of steps at the end are the same code.
What differs is listed here.

**One command line, not a vector.** Windows hands a child one string
and the child's C runtime splits it. The house promise is "no shell,
arguments arrive intact", so each argument is quoted by the rules that
runtime uses to split: bare when it has no space, tab, newline or
quote and is not empty; otherwise inside quotes, with backslashes
doubled only where they come before a quote or before the closing
quote. The program name is always quoted and may not hold a quote
itself. The test section "argumenta dura" pins this with an empty
argument, trailing backslashes, quotes, a tab and shell characters.

**Batch files are refused.** A .bat or .cmd is run by the command
interpreter, which reads the same string by other rules; quoting for
the C runtime is a known way to get a command injected there. The
start fails with the EXEC error and a message.

**Program search is done here.** The system's own search looks in the
caller's program folder and the current folder before PATH, and uses
the parent's PATH. The house contract says the child's PATH and
nothing else. So the library finds the full path itself (trying the
name as given, then with .exe) and hands that to the system, which
then searches nothing. No PATH at all means the system folder. A
relative name with a separator is taken against the child's folder,
as on POSIX where the folder change comes before the start.

**Only three handles are passed on.** Sockets on Windows can be
inherited by default, so a child would quietly get the parent's open
connections. The start call is given an explicit list: the write ends
of the two pipes and the null device for input. On POSIX the child
gets the parent's input; here it reads nothing.

**Own group is a job object** set to kill everything in it when its
last handle closes. Time limit, memory limit and abort end the whole
tree. If the parent itself dies, Ctrl-C included, the tree goes with
it, so the signal guard of the POSIX file has no counterpart here.
Leftovers are found by reading the job's list of process ids and
skipping the child's own id; counting active processes could still
count the child for a moment after it ended.

**Waiting.** Pipes of this kind cannot be waited on. A step looks at
both pipes without blocking; when nothing is there and the caller
allowed a wait, it waits on the child's process handle in slices of
5 ms, which ends at once when the child exits. A pulse with zero wait
never blocks, which is the point of the step-by-step path.

**Not there on Windows.** No signal numbers: the result's signal is
always zero. Replacing the running program in place does not exist:
`processus_transformare` returns false, which its contract already
allows. "Is process N alive" opens the process and reads its start
time; a process that cannot be opened, a protected system one too,
counts as not alive.

**Error wording.** Missing program, missing folder and "not a
program" use the C runtime's text for the matching error number, so
callers and tests see the same words as on POSIX ("No such file or
directory").

**Copied, not shared.** The error-name table and the parser for the
elapsed-time text of `ps` are copied from the POSIX file unchanged.
A shared third file would have meant touching six hand-written source
lists for about ninety lines of pure code.

**The test.** probatio_processus.c used /bin/sh, echo, env, pwd and dd
to make a child behave in some way. It now starts its own program
with "--infans" and a mode (print, exit with a code, sleep, flood,
close its pipes, leave a grandchild, print folder or environment or
id, take memory). One test, same assertions, on every system. The
check that process 1 is old is POSIX only. First run on Windows:
31 of 31 sections, then 8 of 8 repeats.

Not done: a child's exact environment is passed as given, so a child
that needs the system root variable must be given it; long paths
above about a thousand characters are refused; the terminal tests
and the callers that start a shell are untouched.
