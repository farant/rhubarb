# ambulator_praeda worklog

## 2026-12-29

Slimes and the golem of the overworld drop acorns with the dungeon's own rules
(`praeda.c`), with separate numbers in the settings module "praeda".

- The golem's acorns start 3.4 x its size in front of it, where its hearts
  land too; at its middle they would lie under the fallen rocks.
- `praeda.c` now lets an acorn bounce back from water, holes and cliffs. It
  used to keep its old height there and hang in the air over a river bank.
- The purse is written to disk when no acorn lies around any more or when the
  shown count fades (4 s), not once per acorn.
- Test spots (seed 7, `-orbis 256`): slimes at -1560,-480 (walk ahead 8 s); a
  golem at 107,1400 with `gigantes.pars` = 1, start at 128,1384. A golem never
  appears within 16 units of the start.
