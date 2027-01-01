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

## 2026-12-31 - deeper battlefield: ally and ten bosses

- Asked for by Fran. The deeper battlefield (locus `BELLUM_ALTUM` in `harena_ordo`) calls `harena_bellum_altum_facere`: the
  crystal is not defended, ten bosses must fall. A plain battlefield runs the old path and
  draws nothing from the new `Sors`.
- Only ONE stone golem at a time: `harena_gigas_pictura` holds one picture of
  it, but one troll picture per slot. The second boss is always a troll then.
- A boss is a `Gigas` that is led (`ducitur`, `dux_x`, `dux_z`) along a lane
  until an athlete is near. East of the barrier it is always led, because the
  player cannot reach it there.
- The ally is athlete 1, so everything that reads `athletarum` sees two. What
  must know the difference asks `harena_descensus_commilito_adest`: the camera,
  the zoom, the HUD, the stairs. `_commilitonem_dimittere` puts `athletarum`
  back to one before the walk down.
- `commilito` knows nothing of this floor or of bosses; dodging boss attacks is
  added around it in `harena_bellum_commilito_velle`.

## 2026-12-31 - the ally's entrance (scene with a dialogue box)

The deeper battlefield opens with a scene (Fran: "chrono trigger / jrpg
like cut scene"). It lives inside the fixed step, so recordings and
seeds replay it. `harena_bellum_scaenam_gradi` runs instead of
`harena_bellum_gradi`: the creatures are taken out for one `pugna_gradi`
and put back, so nothing moves, spawns or shoots, and only the ally gets
a will. The presses that end the scene are marked as already held, or
the last "next" would also swing the weapon. `tutum` is cleared during
the scene because protected athletes blink, and a blink that lands on
the captured frame looks like a missing character. A second real player
joining ends the scene for good.

The portrait is the character's own model drawn into a viewport after
the text table (`harena_picturam_effigiem_pingere`). It is framed by the
box of everything hanging from the node "head"
(`statua_mensuram_rami_capere`), not by the head node alone: a giraffe's
head is far in front of its feet, and a hat is much wider than a face.

## 2026-12-31 - the next boss steps in from just outside the picture

Fran: less downtime after a kill. A new boss no longer starts at the top
of the lane (up to 20 s of walking) but at the first point of a lane,
walking upstream from the player, that the camera cannot see.
`harena_bellum_extra_visum` is the camera's own projection with its
numbers copied in (height 11.6, field 16 degrees, pitch 35 degrees,
16:9 plus a margin): the step must not read the real window, or a
recording made on one screen would play differently on another. If the
camera of these floors changes, change these numbers too. A corpse no
longer counts as present, and the new boss skips the rubble sleep and
gets up with its roar at once, which is the warning.
A new boss cannot be hurt until it is well inside the picture (or 9 s
have passed): towers and fire pools otherwise killed it at the edge, and
the gap the player felt stayed as long as before.
