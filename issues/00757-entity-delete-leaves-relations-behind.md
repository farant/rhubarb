<!-- issue 00757 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Deleting an entity in entitas_repositorium_impl leaves its relations and back-references in place

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: sure
area: lib/entitas_repositorium_impl.c (first-generation entity repository)
platforms: all
found by: inventory/out/L06.md, sections entitas_repositorium_impl (Notes) and entitas_repositorium (Missing: cascade)

## What is wrong

`_impl_entitas_delere` writes the delete event and then removes the
entity from the id table, nothing else. Relations whose origin or
destination is the deleted entity stay in the relation table and in
the inverse index (target id -> incoming relations). Replay of the
event (`EVENTUS_DELERE_ENTITAS`) does the same single removal, so the
state is the same after reopening.

## Where

- `lib/entitas_repositorium_impl.c:1055` `_impl_entitas_delere (`
- `lib/entitas_repositorium_impl.c:1086` `redde tabula_dispersa_delere(data->entitates, *id);` (the only change in memory)
- `lib/entitas_repositorium_impl.c:1535-1536` replay: `casus EVENTUS_DELERE_ENTITAS:` / `redde tabula_dispersa_delere(data->entitates, *id_internatum);`
- `lib/entitas_repositorium_impl.c:634-655` `_impl_capere_relationes_ad` still returns the dangling list from `relationes_inversae`

## Why it matters

After a delete, `capere_relationes_ad` and `capere_relatio` still
return relations naming an id that no longer resolves, and
`capere_entitates_relatae` on a surviving entity meets a target it
cannot find. Callers of the repository (22 files, among them layout,
servitium, tractator, sputnik_interpres) must each guard against it.

## Suggested fix

Decide the rule (cascade, or refuse while relations exist). For
cascade: emit a relation-delete event for every relation to or from
the entity before the entity's own event, so the log alone replays
to the same state, and remove them from both tables.

## How to verify

Add a section to probatio_entitas_repositorium: create A and B, relate
A to B, delete B; `capere_relationes_ad(B)` must be empty and A's
relation gone, both live and after reopening from the log.
