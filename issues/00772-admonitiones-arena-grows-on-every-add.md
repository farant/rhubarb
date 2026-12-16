<!-- issue 00772 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# admonitiones copies every notification into a session-long arena and never reclaims it

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/admonitiones.c (the notification list)
platforms: all
found by: inventory/out/L01.md, admonitiones, Notes

## What is wrong

admonitiones (the capped, newest-first notification list that vicus
shows in its notification centre and toasts) copies seven strings of
every notification it accepts (id, source, title, body, kind, action,
argument) into the list's own arena (piscina, the house arena
allocator). When the list is over its maximum it drops the oldest
entry only by truncating the array (Xar); the strings that entry owned
stay in the arena. The arena is the session's, so the list's memory
grows with every notification ever added, not with the cap.

A second, smaller fault follows from the same design: duplicates are
refused only against entries still held, so an id that was evicted can
be added again and shows as a new, unread notification.

## Where

- `lib/admonitiones.c:75-81` `nova.id = copia(x->id, a->piscina);`
  and six more `copia(...)` lines (copia is `chorda_transcribere` into
  the arena)
- `lib/admonitiones.c:96-99` `si (xar_numerus(a->elementa) > a->maximum)`
  / `xar_truncare(a->elementa, a->maximum);` (eviction frees nothing)
- `lib/admonitiones.c:55-62` duplicate check loops over held entries
  only
- `lib/vicus_applicatio.c:6809-6810` `admonitiones_creare(piscina, CC)`
  and `admonitiones_creare(piscina, XVI)` (two lists on vicus's
  long-lived arena)

## Why it matters

vicus is meant to run for days. Every Claude session event the
follower turns into a notification (lib/admonitiones_visus.c:138) adds
a few hundred bytes that are never returned, so memory rises without
bound in a long session, though slowly. The re-appearing id is a
correctness nit: a re-emitted event long after eviction would ring
again.

## Suggested fix

Give each entry fixed-size inline storage, or keep a free list of
evicted entries' string buffers and reuse them; or give the list its
own arena and compact it (copy the held entries into a fresh arena)
when the dead bytes exceed, say, the live bytes. For the duplicate
case, keep a small ring of recently evicted ids, or accept the
behaviour and say so in include/admonitiones.h.

## How to verify

Add a test that creates a list with maximum 4 and adds 10,000
distinct notifications, measuring the arena's used size
(piscina's usage counter) before and after: it should stay bounded.
