<!-- issue 00803 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# entitas.h's proprietas_definitiones cache field is set to NULL and never used

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: include/entitas.h, lib/entitas.c
platforms: all
found by: inventory/out/L06.md, section entitas, Notes

## What is wrong

`Entitas` has a member `proprietas_definitiones`, commented as a cache
of property definitions. lib/entitas.c sets it to NIHIL when an entity
is made, and nothing anywhere in the tree reads or fills it; schema
validation (entitas_repositorium) looks definitions up each time.

## Where

- `include/entitas.h:91` `Xar* proprietas_definitiones;   /* Cache: Xar de Entitas* (ProprietasDefinitio) */`
- `lib/entitas.c:420` `entitas->proprietas_definitiones = NIHIL;`
- whole-tree grep finds no other use

## Why it matters

A reader takes it for a working cache; it is a pointer of dead weight
in every entity.

## Suggested fix

Remove the member (and the assignment), or implement the cache in
entitas_repositorium_proprietas_definitio_invenire.

## How to verify

grep for `proprietas_definitiones` finds nothing, or finds a reader.
