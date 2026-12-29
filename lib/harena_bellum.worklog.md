# harena_bellum

## 2026-12-29 first version

- The kit (`trames`, `caterva`, `turres`, `propositum`) knows nothing of the
  dungeon, so a real tower defence level can use it later.
- Thrown sporelings must be `irata`, or towers ignore them
  (`missilia_hostem_quaerere`) and they walk at 0.6 speed.
- A led creature (`ducitur`) never attacks. `caterva` switches it off when a
  standing player at about the same height comes near, and on again when the
  player is far. Standing on a ridge is therefore safe from new attackers.
- `missilia_hostem_quaerere` refuses targets more than 1.8 above or below. The
  towers search from their platform height, not from the muzzle.
- No `PUGNA_EVENTUS_EXPLODIT` for mortar hits: it would shake the camera all
  the time and wake the element rules. The picture draws its own ring.
- The powers (acorns, elements, shop) read a `HarenaHypogeum`. `facies` is an
  empty one: no rooms, no boxes. So walls of this floor do not block what those
  modules test with `linea_patet`; flights themselves use `PugnaTerra`.
- Money: enemies never end, so coins are cut to a third and stop after about 40
  (`BELLI_NUMMI` in `harena_descensus.c`).
