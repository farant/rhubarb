
## 2027-01-02: 0.3 s freezes whenever the player was hurt

- `ambulator_pugna_pictura_personam` hands out a white copy of the figure while
  a hit flashes. `harena_iactus_picturam_figurae` compared Statua pointers, took
  the copy for a new figure and measured it (290 ms, mushroom, Alienware), then
  measured the real one again when the flash ended. Every hit cost two freezes.
  Feet, face, hands and idle re-dressed themselves too (1.5 ms each).
- Now the walker keeps the plain figure until all of them have run and only then
  swaps in the white copy, and the bow compares `positiones`, as
  `pannus_lusoris` already did.
- The measuring itself, same result bit for bit on fox, raccoon, mushroom and
  rabbit (Mac mini): rabbit 47 -> 19 ms, mushroom 69 -> 28 ms. Rejected poses stop
  at once (penalties only grow), points outside a sphere round trunk, head and hat
  are skipped, and `sceletus` visits each triangle once for its 256 horizontal rays
  instead of every triangle for every ray.
- Same fight on the Alienware, before: 4 hearts lost, 10 frames near 300 ms. After:
  5 hearts lost, none.
