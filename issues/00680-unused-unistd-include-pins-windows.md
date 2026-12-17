<!-- issue 00680 | source: audit of 2026-12-15 | written 2026-12-15 -->
# manus.c and nundinae_apple.c are kept off Windows by unistd.h includes they do not use

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/manus.c (test "hand" into a live app), lib/nundinae_apple.c (App Store Connect client), tools/windows
platforms: Windows (MSVC)
found by: R09-lib-m-o.md F2

## What is wrong
Both files are on the MSVC expected-failure list as
"caput abest: unistd.h" (header missing), yet neither calls any
function from unistd.h (script over comment-stripped source found no
call; a grep for read/write/close/sleep/usleep/getpid/access/unlink
finds none). nundinae_apple.c also includes <fcntl.h> and <sys/stat.h>
and uses nothing from them. The only POSIX call either file makes is
nanosleep. manus.c already includes fenestra_tempus.h, which offers
fenestra_dormire (a sleep with a Windows variant).

## Where
- `lib/manus.c:14` `#include <unistd.h>`
- `lib/manus.c:133-148` `_quiescere`, sleeping with `(vacuum)nanosleep(&ts, NIHIL);`
- `lib/nundinae_apple.c:22-28` includes `<fcntl.h>`, `<sys/stat.h>`, `<unistd.h>`
- `lib/nundinae_apple.c:491` and `:2304` `(vacuum)nanosleep(...)`
- `tools/windows/exspectata_msvc.txt:19` `lib/manus.c	caput abest: unistd.h`
- `tools/windows/exspectata_msvc.txt:24` `lib/nundinae_apple.c	caput abest: unistd.h`

## Why it matters
Two units are excluded from the Windows build for no real reason, and
the pin list hides that: it looks like a genuine POSIX dependency.

## Suggested fix
Drop the unused includes; sleep through fenestra_dormire (note it
takes microseconds as i32) instead of nanosleep; then remove the two
lines from exspectata_msvc.txt.

## How to verify
Run the Windows porta (the MSVC syntax check): both files should pass
without their pins. On macOS and Linux their tests should still pass.
