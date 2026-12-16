<!-- issue 00693 | source: audit of 2026-12-15 | written 2026-12-15 -->
# briar fragment ids accept `@`, the reserved template spelling, and the spec's rule differs from the code

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: briar/fontes/briar_contextus.c, project-specs/briar-spec.md
platforms: all
found by: R04-briar-crusta-tessera.md F6

## What is wrong

The spec says a fragment id is "non-empty, no whitespace". The code
(`_id_validum`, "id is valid") also rejects `>`, CR and LF, so the two
disagree. More important, it accepts `@`. Template fragments
(`<#@x p="@p">` defined, `<<#@x p="v">>` called) are reserved and not
yet decided (spec §9), yet today `<<#@x>>` alone on a line is read as
an ordinary reference to a fragment with id `@x`, and `<c! id="@x">`
defines one. A reserved spelling can thus gain a meaning before its
decision is made.

## Where

- `briar/fontes/briar_contextus.c:106-126` `_id_validum`:
  `si (_albus(c) || c == '>' || c == '\n' || c == '\r') redde FALSUM;`
- `briar/fontes/briar_contextus.c:79-90` the line reader stops the id
  only at '>' or whitespace
- `project-specs/briar-spec.md:370` "`id="x"`: non-empty, no
  whitespace."
- `briar/fontes/briar_contextus.h:24-26` lists template fragments
  `'<#@x>'` as reserved

## Why it matters

If a `.thistle` file starts using `@` ids, later adopting the template
design would break it. Spec and code also give different answers to
"is `a>b` a valid id?".

## Suggested fix

Refuse ids beginning with `@` until template fragments are decided
(with a message naming the reservation), and bring the spec sentence
into line with the code (no whitespace, `>`, CR or LF; no leading `@`).

## How to verify

Add refusal cases to `probatio_briar_contextus.c`: `<c! id="@x">` and
a line `<<#@x>>` should both be refused; the existing cases stay green.
