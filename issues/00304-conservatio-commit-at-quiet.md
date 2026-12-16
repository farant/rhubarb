<!-- issue 00304 | source: tabularium 01M4SY02ARXXM7Q7ZFWKYQNVSR | written 2026-12-15 -->
# conservatio: commit at quiet, not on every write

slug: conservatio-commit-at-quiet
tabularium id: 01M4SY02ARXXM7Q7ZFWKYQNVSR
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-13   last event: 2026-10-13
tags: (none)
within: (none)

## Description
(Written in English in the original.) Fran 2026-10-13: remember for
later, not now. After S8e (secunda [the second worktree] 036d303b +
S8e-3), a vicus focus write at 10 tabs costs about 93 us; about 41% of
that is the per-write SQLite commit in actarius_conservationis ->
volumen_plagulam_condere (WAL pwrite) for the one changed branch.

Option: mark changed branches dirty per write and commit them at quiet
(the Motus 'scriptura in quiete' [writing at quiet] rule) and in
dispensator_finire. Cost: a crash between a write and the next quiet
loses those writes.

Trigger to revisit: anything writing persistent state per mouse move,
or many writes per event. Numbers: rhubarb lib/conservatio.worklog.md
(S8e-3), lib/insula.worklog.md (S8d table, tools/insula_mensura.c).
The remaining gate cost (about 46%, text copy) belongs to the
persistent-tree arc, which is separate.

## Notes
(none)

## Original (Latin)
titulus: conservatio: commissio in quiete, non per scripturam

corpus: Fran 2026-10-13: remember for later, not now. After S8e (secunda 036d303b + S8e-3), a vicus focus write at 10 tabs costs ~93 us; ~41% of that is the per-write SQLite commit in actarius_conservationis -> volumen_plagulam_condere (WAL pwrite) for the one changed branch. Option: mark changed branches dirty per write and commit them at quiet (the Motus 'scriptura in quiete' rule) and in dispensator_finire. Cost: a crash between a write and the next quiet loses those writes. Trigger to revisit: anything writing persistent state per mouse move, or many writes per event. Numbers: rhubarb lib/conservatio.worklog.md (S8e-3), lib/insula.worklog.md (S8d table, tools/insula_mensura.c). Remaining gate cost (~46% text copy) belongs to the persistent-tree arc, separate.

## Audit (2026-12-15)
verdict: still valid
evidence: the option has not been taken - conservatio still writes on
  every write, but the path has changed: since 2026-10-20 (D1,
  lib/conservatio.worklog.md 'status into praesentia') lib/conservatio.c:148
  calls volumen_praesens_ponere, a single SQLite INSERT ... ON CONFLICT
  with no surrounding transaction (lib/volumen.c:1190-1212), not
  volumen_plagulam_condere. The ~93 us / ~41% figures predate that
  change. Read at dd41b2c2e, not run.
suggest: rewrite (name volumen_praesens_ponere as the per-write commit
  and say the cost figures are from before D1 and need re-measuring)
