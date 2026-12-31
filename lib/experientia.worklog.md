# experientia worklog

## 2026-12-31: levels instead of a point per boss

Fran: "at a certain point you kill bosses almost instantly but then you're
getting three skill points for three trolls ... an xp bar/level system".

- **The level is not saved.** Level = `artes.merita + 1`, and `merita` (points
  earned) was already in every save. So an old character starts at the level its
  points deserve, no migration runs, and nothing can be awarded twice. The only
  new saved number is `possessiones.experientia` (step XII): XP collected
  towards the NEXT level. An older build keeps the level and ignores the rest.
- XP is stored per level, not as a total. Changing the table therefore never
  takes a level away; it only changes how far the next one is.
- The skill line (`artes 2 ...`) did not change. Reading it resets everything in
  `Artes`, so the XP is read AFTER it.
- Deaths are read from the fight's `PUGNA_EVENTUS_MORITUR` events, once per step
  after ALL damage: an acorn kills after the purse step, so counting in
  `harena_merces_post` would miss it. A big slime splits without dying, its two
  halves count. Golems and trolls are foreign creatures without such an event
  and are counted where they fall.
- Not counted: slimes run over in the race and jumped on in the side view (they
  come back), and the bosses of the halls where nobody can die.
- XP is saved on a new level and when the bar goes away (4 s after the last
  kill), not on every kill.

### Pace, measured

Computer player, 6 seeds, floors 1 to 12 with default numbers, hearts refilled
when low (it is no fair player, but it walks and fights like one):
about 12.5 minutes for 12 floors, about 350 small enemies, 1 golem, 6 trolls.
Small enemies per floor: 14, 0, 23, 50, 0, 38, 65, 0, 40, 80, 0, 40.

With 5 XP for a small enemy, 100 for a boss, and 60 + 40 (n - 1) from level n to
n + 1, those 12 floors give about 2450 XP. Totals: level 5 = 480,
level 10 = 1980, level 20 = 7980, level 30 = 17980. At level 20 a troll is an
eighth of a level, at level 37 (the highest of Fran's characters) a fifteenth.

## 2026-12-31: swarm floors

Measured with the computer player (seed 3, floor 10): one swarm is about
5000 monsters in 400 seconds, 1775 of them in the first 200. One XP each
would be six levels at level 18, so every FIFTH monster gives 1
(`TURBAE_PARS` in harena_descensus.c, `artes.experientia.turba`): about
1000 XP a swarm. The count is the swarm's own `turba->victi`, not the
death events: 14 of 5041 deaths had no event of their own in the step.
In the deeper warzone every fifth small boss counts as a boss.
