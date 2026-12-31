# fumarium worklog

## 2026-12-31 - first version

- Smoke uses the same soft puffs as the waterfall mist (`StatuaVapor`), so there is no new shader. They are always white under the light of the scene; darker smoke (charcoal) would need a colour per puff in `vapor.umbrator`.
- First numbers (few, fast, strongly blown puffs) looked like comets. What made plumes: more puffs with less cover each, half the wind of the mist, slower pull towards the wind, longer life.
- The library does not know what burns when. Hours are in `munia` (`munia_ignis`, `munia_focus`), the link chimney - place - hour in `ambulator_fumaria`.
- Oven and forge have hoods that go back into the wall, no flue outside. So `oppidum_munia_occupare` gives the house of every place with a fire a chimney, and the smoke comes out there.
- Position of a chimney: `oppidum_caminus`, used by the town model and the smoke, so they cannot drift apart.
