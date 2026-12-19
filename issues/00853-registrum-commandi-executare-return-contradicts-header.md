<!-- issue 00853 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# registrum_commandi_executare returns the command's result, not found-and-run as its header says

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: lib/registrum_commandi.c (first-generation $command registry)
platforms: all
found by: inventory/out/L17.md, registrum_commandi Notes

## What is wrong
The header says the function returns VERUM (true) "if command found
and executed". The body returns FALSUM (false) for an unknown name
and otherwise returns whatever the command itself returned. So a
command that runs and reports failure is indistinguishable from a
missing command. An audit probe already exists for this
(probationes/fixa/sondae_auditus/registrum_commandi_r1.c) but no issue
or fix followed.

## Where
- `include/registrum_commandi.h:125` ` * Returns: VERUM if command found and executed, FALSUM otherwise`
- `lib/registrum_commandi.c:102` `        redde FALSUM;  /* Command not found */`
- `lib/registrum_commandi.c:111` `    redde command->executare(ctx);`
- callers ignore the result: `lib/layout.c:120`, `lib/layout.c:281`, `lib/schirmata.c:226`

## Why it matters
Any caller that wants to say "unknown command" will say it for a
command that merely failed. Low, because today's callers ignore the
result.

## Suggested fix
Either change the header to say what the function does, or return a
three-way result (not found / ran and failed / ran and succeeded).

## How to verify
Run the existing probe registrum_commandi_r1.c: it prints the two
cases; after the fix they differ (or the header matches the output).
