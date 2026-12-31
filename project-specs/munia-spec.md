# munia: what the places of a village are for

Status: first slice (well and bakery in the hill town), December 2026.

## The idea

A village looks lived in when its things are where they are for a reason.
So the reason comes first and the look comes last:

1. **What a place is** (`munia.h`) is plain data: what it needs, what it
   gives, where it wants to stand, which parts it has, who stands where and
   does what with which tool, and which traces the work leaves (soot, ash,
   damp ground).
2. **Where it can stand** comes from the village (`oppidum_munia.h` for the
   hill town): house fronts with a door on the lane, the free square, and how
   far each is from the square, the well, a crossing, a gate.
3. **How it looks** is a style (`oppidum_munia_statua.h`): it says how much
   room each part takes and draws it.

`munia` includes neither of the other two. A badger farmstead or a crow
quarter is a new pair of (2) and (3); (1) stays the same.

## The flow of goods

It is worked out once, from the seed, when the village is made. Every need of
every place must have a source. If no place gives it, a place that does is
added when there is a spot for it; otherwise the good comes from outside,
through the gate. Single loaves are never counted.

    well    gives water
    bakery  needs flour, firewood, water     gives bread, ash
    smithy  needs charcoal, iron, water      gives ironware
    tavern  needs wine, bread, water, wood   gives meals
    farm    needs water                      gives eggs, firewood

In the hill town today flour, charcoal, iron and wine come from outside, and
firewood from the farm when there is one. In about one
town in fifty no house front is long enough for the oven; there bread comes
from outside too (4 of the first 200 seeds).

**Errands** fall out of the flow: every link from a place to another, or to a
house, is something somebody carries, with a start, an end, a tool and an
hour. The villagers read them.

## Change during play

Fran, 2026-12-30: very likely the flow will change during play at some point;
whether that is "physics" or discrete logic is not decided. So nothing uses it
yet, and both ways stay open:

- **State is a value, and anybody may set it.** A place is on or off
  (`munia_accendere`), a good comes from outside or not (`munia_aliunde`).
  `munia` never asks who set it: a rule, a quest, or a bridge that really fell.
- **Everything else follows from it.** Whether a place works, whether a link
  flows, which errands are due and which parts are seen (`munia_pars_apparet`)
  are computed from the state and are never set by hand.
- **Routes get the same form when they come.** A route (bridge, gate, lane) is
  open or shut, and a link flows only if its route is open. Not built: today
  "from outside" is one switch for each good.
- **Saving.** The plan comes from the seed again, so a save needs only the
  switches: one for each place, one for each good, later one for each route.
  Not built.

## Rules a style must keep

- Parts stand on the ground and keep the lane open: two people can still pass.
- Nothing stands before a door, on stairs or under an arch.
- Every work spot is reachable from the walkways.

`oppidum_munia_iudicare` counts breaches; it is zero for 200 seeds.

## Next

Villagers doing the work.

## Hours and smoke

| Place | Works | Fire |
|---|---|---|
| bakery | 4:00 to 13:00 | 3:00 to 9:30 |
| smithy | 7:00 to 12:00, 13:30 to 18:00 | the same |
| tavern | 10:30 to 14:30, 17:00 to 23:00 | 10:30 to 14:00, 17:00 to 22:00 |
| well, farm | daylight | none |
| homes | | everyone toward evening, starting between 16:30 and 18:30 for 2.5 to 4 hours; about half also at noon, a third at dawn |

`munia_laborat(genus, minute)`, `munia_ignis(place, minute)` and
`munia_focus(seed, minute)` answer this. A place that has stopped has no fire,
so its chimney goes cold too.
