<!-- issue 00219 | source: tabularium 01M37DFC16XF6TZA8W0GEASJWN | written 2026-12-15 -->
# Two residents writing to one tree at once: a DEFERRED BEGIN can give a spurious SQLITE_BUSY_SNAPSHOT refusal

slug: tabularium-deferred-begin-busy-snapshot
tabularium id: 01M37DFC16XF6TZA8W0GEASJWN
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-23   last event: 2026-09-23
tags: tabularium, concurrentia, sqlite, probationes, regio-tabularii
within: multi-user or worktree usage (region)
blocked by / blocks / follows / relates to: none

## Description
Title as filed: two residents writing simultaneously in the same tree:
BEGIN is DEFERRED - in WAL, SQLITE_BUSY_SNAPSHOT comes immediately
(busy_timeout does not cover it) -> a spurious refused write? A test
born red, then BEGIN IMMEDIATE.

Found 2026-09-23 answering Fran ('does anything let multiple writers
not collide?'). Every Claude session spawns its own stdio tabularium
resident (.mcp.json), so two sessions in one tree = two processes on
one sqlite db + one jsonl.

What holds (read, not tested): WAL + busy_timeout 5000
(lib/scrinium.c:48-49); one BEGIN..COMMIT per batch; seq from INSERT
inside the transaction; the jsonl line appended BEFORE COMMIT under the
write lock (gesta.c:2632-2690) - so writes serialize, seq stays dense,
log order = db order.

Suspected gap: BEGIN is DEFERRED (scrinium.c:285/340) and the batch
validates by reading first; if the other resident commits between that
read snapshot and the lock upgrade, WAL returns SQLITE_BUSY_SNAPSHOT
immediately - a loud but SPURIOUS refusal.

Plan: a probatio [test] with two residents writing concurrently, born
red; fix = BEGIN IMMEDIATE (validation then runs under the write lock).
Worktrees are a different problem (separate db + log per tree):
01M1QH11NA.

Signed: Opus 5.5.

## Notes
(none)

## Original (Latin)
titulus: duo residentes eodem arbore simul scribentes: BEGIN DIFFERTUR - in WAL SQLITE_BUSY_SNAPSHOT statim (busy_timeout non tegit) -> scriptura spuria recusata? probatio nata rubra, deinde BEGIN IMMEDIATE

corpus: Found 2026-09-23 answering Fran ('does anything let multiple writers not collide?'). Every Claude session spawns its own stdio tabularii resident (.mcp.json), so two sessions in one tree = two processes on one sqlite db + one jsonl. What holds (read, not tested): WAL + busy_timeout 5000 (lib/scrinium.c:48-49); one BEGIN..COMMIT per batch; seq from INSERT inside the transaction; jsonl line appended BEFORE COMMIT under the write lock (gesta.c:2632-2690) - so writes serialize, seq stays dense, log order = db order. Suspected gap: BEGIN is DEFERRED (scrinium.c:285/340) and the batch validates by reading first; if the other resident commits between that read snapshot and the lock upgrade, WAL returns SQLITE_BUSY_SNAPSHOT immediately - a loud but SPURIOUS refusal. Plan: probatio with two residents writing concurrently, born red; fix = BEGIN IMMEDIATE (validation then runs under the write lock). Worktrees are a different problem (separate db + log per tree): 01M1QH11NA.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/scrinium.c:640 scrinium_incipere still executes plain
  "BEGIN" (deferred), also :695; WAL and busy_timeout 5000 are now at
  :391-392 (not :48-49). No BEGIN IMMEDIATE or SQLITE_BUSY_SNAPSHOT
  handling found in lib/ or gesta/, and no two-resident test found.
suggest: keep (refresh the line numbers)
