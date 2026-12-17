<!-- issue 00868 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# tcp doc page names only tcp_posix.c and omits tcp_incipere, tcp_redintegrare and tcp_ex_fossa

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: docs/bibliothecae/tcp.html
platforms: documentation (the omission is of the Windows body)
found by: inventory/out/L20.md, section tcp (Notes)

## What is wrong
The tcp doc page says the implementation is lib/tcp_posix.c and links
only that file. Since 2026-12-11 there is also lib/tcp_windows.c
(1239 lines). The page also does not describe the non-blocking
connect (`tcp_incipere`, `tcp_incipere_perficere`), the same-descriptor
reconnect used by the TLS downgrade path (`tcp_redintegrare`, whose
Windows behaviour differs: the descriptor number changes and the caller
must re-register), or wrapping an existing socket (`tcp_ex_fossa`).

## Where
- `docs/bibliothecae/tcp.html:16` "TCP connections behind a
  platform-neutral header (implementation lib/tcp_posix.c)"
- `docs/bibliothecae/tcp.html:21` the Implementation row links only
  `lib/tcp_posix.c`
- `include/tcp.h:89` `tcp_incipere (`, `:98` `tcp_incipere_perficere (`,
  `:118` `tcp_redintegrare (`, `:127` `tcp_ex_fossa (`
- `lib/tcp_windows.c`

## Why it matters
Readers porting to Windows, or writing a reactor client, are told the
wrong file set and miss the functions they need. The Windows
difference in `tcp_redintegrare` is exactly the kind of thing the page
should carry.

## Suggested fix
Regenerate or edit the page: list both bodies, describe the four
functions, and note the Windows descriptor caveat.

## How to verify
Read the page against `include/tcp.h` and `ls lib/tcp_*.c`.
