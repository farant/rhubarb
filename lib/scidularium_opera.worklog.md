# scidularium_opera

## 2027-01-02

Why it exists: on Fran's PC the first opening of the binders in the
walker stalled the picture for about 4 s in all (single frames up to
1.7 s), and two frames of 75 to 96 ms in each fight run are most likely
the next card's picture being read. All of it ran on the game's own
thread. On the mini the covers were the worst part (0.7 to 1.5 s per
binder).

How it works now: the game thread reads the file, a worker decodes, cuts
and shrinks it, the game thread puts the text on the card and uploads the
texture, at most one result per call. Results are taken in the order they
were sent, because tables, papers and covers are numbered by arrival.

Traps:
- `flatura_crc32` builds its table on first use. Two workers doing that
  at once would race, so `scidularium_opera_initiare` does it first.
- Finished results keep their decoded pictures until they are taken. Only
  6 are allowed to wait while a binder loads (`OPERA_SIMUL`). On the mini
  the peak memory of one run with the binder opened was 2.9 GiB, against
  2.6 GiB before the change.
- A card can be picked up before its picture is ready. The message on the
  screen then waits for the picture (`adest`).

Numbers, mini, one run each, 1280x720, first opening: before, 11 frames
4.5 s over the usual time, worst 1.4 s; after, none over 25 ms.

Robot runs (`-passus`) step a made-up clock as fast as they can, so 30
game seconds pass in a few real ones. With workers the binder then never
got ready in time and looked hung. Those runs load on the game thread
(`passus.activus`), like the ground does. While a binder loads, the
workers run at normal level (`opifices_summittere`), since the player is
only looking at the waiting line.

## 2027-01-02, PC

First opening, one hidden run each, before and after: worst frame
1717 ms -> 48.5 ms, time over the usual 3944 ms -> about 70 ms. The two
~90 ms frames after a won card ("castra" in the log) are gone in both
fight runs. Fights still have ten frames of ~290 ms in 40 s under
"scaenam implere"; the build without cards (basis) has the same ten, so
they do not come from here.
