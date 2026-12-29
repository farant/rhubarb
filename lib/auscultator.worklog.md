# auscultator worklog

## 2026-12-25 - born: local query port for the walker

Fran, after I could not tell where he stood in the laptop walker:
"lets update the walker as well so there is a way for you to query
position and stuff like that ... i don't think we necessarily want to
log it constantly but maybe some kind of ipc thing?" Design agreed:
loopback-only TCP port, polled once per frame, no threads; port number
written once to a file; one text line in, text out, close.

A once-a-second position file (`build/ambulator/locus.txt`) existed
for an hour before this and was removed in the same change.

Decisions:
- The library knows no commands. The walker owns the words (`locus`,
  `status`, `castella`, `imago NAME.png`).
- Client is the walker binary itself (`bin/ambulator -rogare WORD`),
  not a second tool: no extra build script or provenance record. It
  must be the only argument and is handled before normal option
  parsing, so it needs no `-volumen`.
- `imago` takes a bare file name (letters, digits, `_ - .`, ending
  `.png`) and always writes into `build/ambulator/`: any local process
  can reach the port, so it must not be able to write a PNG anywhere.
- All commands only read. Commands that change the game (move, set
  hour) are deferred and would sit behind a start-up flag.
- Two arenas: one for the server and the struct, one emptied after
  every connection, so a long session does not grow.
- `tcp_mittere_omnia` on a non-blocking socket can spin (audit A2), so
  the connection is set blocking just before the answer is sent.

Test note: the first test waited 1000 polls with half a line sent and
"failed" - the library had correctly dropped the silent client after
its patience of 300 polls. The test was wrong, not the library.

Not tested: `auscultator_rogare` against a live server inside the
suite (it blocks, and the suite is one process); it is exercised by
hand through the walker. Its failure paths are in the suite.

## 2026-12-26: a second walker in the same folder

The second one overwrote the port file and deleted it on exit; the
first still ran, but `-rogare` said nobody answered. The file now has
the process id on its second line, and `auscultator_tenens` says who
holds it: the process must be alive AND its port must accept a
connection. Either alone is not enough, since both numbers are reused
after a crash. A file without a second line (older build) counts as
left over.

`auscultator_creare` still overwrites, so a program that wants the old
behaviour has it. Two programs that start in the same instant can both
see nobody; the later one then wins, as before.
