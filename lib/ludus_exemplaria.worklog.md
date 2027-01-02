# ludus_exemplaria - worklog

## 2027-01-02: why it is built this way

- Backups lie beside the save. `NAME.ante-N` existed already: the copy
  made once when a newer save step opens an older save. `NAME.tuta-N` is
  the regular copy, N is the time of the last write in ms. `NAME.prior-N`
  is a save the player put away and is never offered.
- Whether a file is a backup is decided by its exact name (digits only, no
  leading zero, a regular file). Only files of that kind are ever deleted.
- A damaged file is COPIED to `NAME.laesa-YYYYMMDD-N` and compared byte by
  byte, and only then does the checked backup replace it with one rename.
  Moving the damaged file away first would leave an empty slot if the game
  died in between, and an empty slot offers "New character".
- sqlite leaves `-wal`, `-shm` and lock files beside whatever it opens. So
  a backup is never opened in place: it is checked in `NAME.probandum`,
  which is deleted.
- The `-wal` of a damaged save belongs to the damaged file. It is copied
  with it, and removed before the rename: sqlite must never join it to the
  backup.
- A save from a newer version, another game's save, and one that another
  game holds are not damaged. Nothing is offered for them.
- When a save is put away its backups go with it. Otherwise a new character
  in the same slot would be offered the old character's backup.
- On a full disk sqlite cannot open even a healthy save, and that used to
  count as damaged. `ludus_servatus` now checks whether it can write 64 KB
  beside the file before it says LAESUS; if not, the answer is INACCESSUS
  and no backup is offered.

## 2027-01-02: the platformer and the hole game ask too

- The library still asks nothing. Each game has its own question, because
  each has its own keys: the platformer asks in its slot list (Space or A,
  Esc or B), the hole game with two large buttons before the level list, so
  a finger works too.
- The hole game has one file and no slots, so "No" means playing without
  it. A line at the top then says "Not saving: ..." for the whole run. The
  platformer needs no such line: a damaged slot cannot be entered.
- The hole game opens its file with a fresh settings table each time. The
  table of the failed attempt must not be used again after a restore.
- `saltator -rogare "redde 1"` (or 0) answers the platformer's question, so
  a script can test it.
