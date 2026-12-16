<!-- issue 00861 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# specula doc page says Linux inotify is not written; it is

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/specula.html (file change watcher)
platforms: documentation only
found by: inventory/out/L18.md, specula Notes and Unit summary finding 1

## What is wrong
The page says "On Linux and Android inotify isn't written yet, so
specula_creare returns NIHIL and the caller goes back to frequent
pulses." Since commit d03588e7e (2026-12-11) lib/specula_posix.c has a
real inotify watcher under `__linux__`; only other POSIX systems
keep the stub. The header is correct. (The worklog's line 21 says the
same old thing, but inside its dated first entry, superseded by the
2026-12-11 entry at line 27; that is history, not an error.)

## Where
- `docs/bibliothecae/specula.html:16` "On Linux and Android inotify isn&#x27;t written yet, so specula_creare returns NIHIL ..."
- `include/specula.h:12` ` * Android: inotify; posix aliud: specula_creare NIHIL, vocator ad` (correct)

## Why it matters
A reader on Linux will think file watching is unavailable and poll.

## Suggested fix
The page is generated from the ledger inventory of libraries (its
footer says edit the inventory, not the page): update that paragraph
to say kqueue on macOS/iOS, inotify on Linux/Android, stub elsewhere
(Windows included), and regenerate.

## How to verify
The regenerated page names inotify as present; grep for "isn't
written yet" finds nothing.
