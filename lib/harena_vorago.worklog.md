# harena_vorago worklog

## 2026-12-28

- Two physics worlds. Table things are computed four times larger than
  drawn, because `corpora` is tuned for things of 0.1 to 10 units and a coin
  at real size would be too small. Only `harena_vorago_rei_situs` and
  `harena_vorago_foramen` convert to world units.
- A perforable material is cut inside the hole circle at every height. So
  the table has a perforable twin that is drawn only while the hole is in
  the table; the floor under it is cut too, but the cloth hides it.
- The hole on the table is clamped against eight half planes, so its circle
  never cuts the edge of the cloth. In the room only a third of the radius
  is kept inside, otherwise things in the corners could not be reached.
- Monsters are ordinary `pugna` creatures until the floor under them is
  gone; then a body takes over and their position is copied from it.
- It cannot be lost. The automatic player finishes 12 of 12 seeds in 40 to
  48 seconds; final radius about 2 on the table (table units) and 3 to 4 in
  the room. The big table needs about 2.6 in the room.
- `v0` pictures: the shaft must be black below about 3.4 radii, because
  sunlight outside the range of the shadow map showed as a grey patch.
- No sacred objects or signs among the things the hole eats: no crosses, no
  chalices, no altar things. The books carry a plain gold ring.
