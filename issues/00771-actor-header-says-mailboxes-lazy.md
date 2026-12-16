<!-- issue 00771 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# actor.h says mailboxes are allocated lazily, which actor does not do; capsa_tollere shifts the whole queue on every pop

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/actor.h, lib/actor.c (first-generation message and mailbox types)
platforms: all
found by: inventory/out/L01.md, actor, Notes

## What is wrong

1. The header's statement of principles says mailboxes (Capsa) are
   allocated lazily, on the first message. actor itself has no such
   behaviour: `capsa_creare` makes a mailbox when called. The laziness
   lives in its caller cursus, which calls `capsa_creare` when it
   first needs one. The sentence describes cursus, not this library.
2. `capsa_tollere` (pop the first message, FIFO) moves every remaining
   message down one slot, so each pop costs time in proportion to the
   queue's length and draining a queue of n messages costs n squared.

## Where

- `include/actor.h:21` ` * - Capsae allocantur pigre (cum primo nuntio)`
- `lib/cursus.c:30` `capsa = capsa_creare(cursus->piscina, entitas_id);`
  (where the laziness really is)
- `lib/actor.c:584-598` `/* Movere omnes alios unum locum */` then a
  loop `per (i = I; i < numerus; i++)` copying each slot to the one
  before

## Why it matters

The header misleads a reader about what the library does. The pop is
harmless for the small queues of today, but a busy mailbox (a tick
message per frame piling up behind a slow actor) would degrade
quadratically. actor is the older generation of the actor design; if
it is frozen, the comment fix alone is enough.

## Suggested fix

Change the header line to say that the caller decides when to create a
mailbox (cursus does so on the first message). For the pop, keep a
head index in Capsa and advance it, compacting only when the head
passes half the array; or note the cost in the header if actor is not
meant to grow.

## How to verify

Read the header against lib/actor.c. For the pop, a test that pushes
and pops 100,000 messages should run in linear time (time it against
10,000).
