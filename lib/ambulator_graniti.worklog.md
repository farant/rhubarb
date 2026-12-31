# ambulator_graniti worklog

## 2026-12-31 - places in tools/ambulator.c

For the split of that file. All follow the slate forms (see
lib/ambulator_schisti.worklog.md), a second and third set beside them:

- includes, field `graniti` (sets `formae` = domes and spires, `strues` =
  tors, each with its own worker), ALIENA_MAXIMA;
- _graniti_parare (called where _schisti_parare is) and the curare
  function, which now asks all three sets;
- the list of foreign works (aliena): two more loops;
- world start: sedes and ambulator_schisti_omnia for both sets;
- each frame: ambulator_schisti_procul_curare for both sets;
- summary: _formas_notare "graniti" and "struum";
- scene: _formas_procul_addere for both sets;
- end: ambulator_schisti_finire for both sets.

## 2026-12-31 - tors

Crests come from the small hill they stand on, but the ground under the
footprint can rise above that hill. A tor now rises with its ground (9
units above the highest point under it); only a footprint that falls more
than 16 units, or a tor over 50, is refused. The highest stack is up to a
third lower than asked, because blocks have random thickness.

Fallen blocks that would lie lower than the foot of the tor are left out:
the figure is cut flat there and they would hang in the air (found by the
gap test at -680 -88).

The reference file probationes/fixa/mundi_vestigia.txt was written anew:
only the 13 lines of `res/acus_graniti` differ, because that generator got
its groups of spires in 49116a846. Nothing of the old island changed.
