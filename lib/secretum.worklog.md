# secretum worklog

## 2026-12-12 - one module for secret files

Fran chose the first option: on Windows a secret file is protected
by its access list, set when the file is made and checked when it is
read.

Why a module: the same raw code (open new with owner-only mode, read
and refuse a file that others can read) was written out in seven
places. Two of them, the sync client and the server guard, kept
sixty-nine tests from building on Windows. Those two now call the
module. The other five still carry their own copy and can move
later.

POSIX: the old code, collected. One change: the write is always
forced to disk; the sync client did not do that before.

Windows: three owners are allowed - the user of the process, the
system account and the administrators group. The last two are like
root on POSIX, which can read everything. The file is made with a
list of exactly those three, cut off from what the folder would
hand down. That matters on the second disk of this machine, where a
folder gives every signed-in user access to new files. On read the
list is read back and every allowing entry is checked; an entry for
anyone else, handed down or not, refuses the file. A missing list
means open to all and is refused. A link is not followed.

The list is set twice on purpose: once in the call that makes the
file and once right after, before the first byte is written, so the
protection does not hang on how the first call treats the flag.

Tested on Windows: a file the module wrote reads back; the same
file, after everyone was given read access with the system tool, is
refused and nothing of it is returned.

Not done: no check of who owns the file, on either system; the POSIX
code never had one.

## 2026-12-12 - the other four copies moved

arca_anulus, horreum, oceanus and tessera_es256 now read their
secret files through this module; arca_anulus writes through it too.
Their messages are unchanged, so on Windows the "too open" message
still names chmod, which does not exist there. Only the copy in
tools/nundinae_apple.c is left.

arca_anulus replaces the old key ring file by writing a new one and
moving it over the old. The C runtime's rename refuses to replace an
existing file on Windows, so that one line uses the Windows move
call there. The access list of the new file travels with it.
