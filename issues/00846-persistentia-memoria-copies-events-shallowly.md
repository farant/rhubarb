<!-- issue 00846 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# persistentia_memoria copies events shallowly though its comment says the event may be temporary

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: lib/persistentia_memoria.c
platforms: all
found by: inventory/out/L14.md, section persistentia_memoria (Notes)

## What is wrong
persistentia_memoria is the in-memory event store used by tests and
entitas_repositorium. When an event is written it is copied into the
store's pool "because the event may be temporary", but the copy is a
struct assignment: the `chorda*` (string) pointers inside the event
(entity id and kind, key, value, relation ids, note) are not copied.
If a caller builds an event from temporary strings, the stored event
points at freed or reused memory. Callers so far appear to pass
interned strings; that was not checked for all of them.

## Where
- `lib/persistentia_memoria.c:42` `/* Copiare eventum ad piscinam (eventum potest esse temporarium) */`
- `lib/persistentia_memoria.c:50` `*copia = *eventum;`
- `include/persistentia.h:66-91` the `chorda*` members of `Eventum`

## Why it matters
The comment promises a safety the code does not give. The memory
store is the one tests use, so a test could pass while reading
dangling strings, or the file store (persistentia_nuntium, which does
serialize) and the memory store could disagree.

## Suggested fix
Either copy each string into the pool (`chorda_transcribere` or
interning) during the write, or change the comment to state that
the strings must outlive the store and check the callers.

## How to verify
A test that writes an event built from a pool it then destroys, and
reads it back, passes under ASan.
