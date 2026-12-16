<!-- issue 00880 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# vigilia.h says 'macOS ex decreto'; the body has Linux and Windows branches, and the doc page omits the silence policy

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/vigilia.h, docs/bibliothecae/vigilia.html (staleness watch for resident processes)
platforms: documentation
found by: inventory/out/L22.md, section vigilia (platforms, Notes); unit summary finding 4

## What is wrong
The header ends its overview with "SUTURA POSIX (stat/sys-stat.h) -
macOS ex decreto" (POSIX seam, macOS by decree). The body has three
branches for the nanosecond mtime: `__linux__` (`st_mtim`), `_WIN32`
(through lectiones, 100 ns FILETIME) and macOS (`st_mtimespec`). The
doc page (a one-paragraph stub) also says nothing of the acknowledge-
to-silence policy (`vigilia_tacere`, `vigilia_cautio_dicenda`) that the
resident servers rely on, nor of the Linux and Windows branches.

## Where
- `include/vigilia.h:38` ` * SUTURA POSIX (stat/sys-stat.h) - macOS ex decreto. */`
- `lib/vigilia.c:55` `#ifdef __linux__`, `:59` `#elif defined(_WIN32)`,
  `:75` `st_mtimespec`
- `include/vigilia.h:142` `vigilia_tacere (`, `:152` `vigilia_cautio_dicenda (`;
  0 mentions in `docs/bibliothecae/vigilia.html`

## Why it matters
vigilia is used by tabularium, legatus and examen; someone deciding
whether those residents can run on Linux or Windows is told no by the
header when the code says yes.

## Suggested fix
Replace "macOS ex decreto" with the three branches; add a paragraph on
the silence policy to the doc page.

## How to verify
Read the header line and the page against `lib/vigilia.c:50-80`.
