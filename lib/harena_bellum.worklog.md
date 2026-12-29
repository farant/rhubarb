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

## 2026-12-29 - follow-up from the MacBook

- The longest frame in hidden runs (136 to 173 ms there, 73 to 76 ms on the
  mini) was the frame that wrote a `-capturae` PNG, which sat inside the timed
  part. `tools/harena.c` now leaves it out and prints which frame was slowest.
  Without screenshots: under 10 ms for the whole walk from floor 6 to 8.
- `-solum N` used to build an ordinary floor even where walking down gives a
  jump, minecart, hole or battlefield floor. `harena_descensus_locus` is now the
  one place that decides, for both. `-cubiculum` still means an ordinary floor.
