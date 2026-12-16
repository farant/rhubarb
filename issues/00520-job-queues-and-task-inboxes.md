<!-- issue 00520 | source: tabularium 01M5XKNH2K135EX4M7WBDVDGS7 | written 2026-12-15 -->
# Job queues and task inboxes, as a project of their own after sync

slug: job-queues-and-task-inboxes
tabularium id: 01M5XKNH2K135EX4M7WBDVDGS7
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-27   last event: 2026-10-27
tags: servus, sync
within: (none)
blocked by / blocks / follows / relates to: (none)

## Description
Fran 2026-10-26: "job queues, task inboxes all that stuff will be a
whole other thing but i think there's plenty for us to get done here
first." Reconnaissance: the reactor has only in-process jobs/timers
(include/reactor.h); there is no durable, retried queue (for push, S3
uploads, Claude jobs in chat). A separate project after the sync
milestones.

## Notes
(none)

## Original (Latin)
titulus: ordines operum et capsae mandatorum (job queues, task inboxes) - incepto suo, post sync

corpus: Fran 2026-10-26: "job queues, task inboxes all that stuff will be a whole other thing but i think there's plenty for us to get done here first." Recon: reactor has only in-process jobs/timers (include/reactor.h); no durable retried queue (push, S3 uploads, Claude jobs in chat). Separate project after the sync milestones.

## Audit (2026-12-15)
verdict: still valid
evidence: no durable job-queue library found in lib/ (searched names
  for queue/ordo operum; lib/negotia.c is a project/feature tracker,
  lib/eventus_cauda.c an in-memory event queue). Not looked at in
  depth beyond names and headers.
suggest: keep (deliberately deferred until after sync)
