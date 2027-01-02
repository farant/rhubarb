# heros_suricata worklog

## 2027-01-01 first version

Shape from Fran's turnaround, colors from Fran's painting (bold orange and
black). Not in any game yet.

- **No builder function**: unlike the earlier animals this one exists only as
  parts plus heroes/meerkat.stml.
- **Trousers are stiff**, one closed tube on the thigh and one on the shin.
  The shin tube starts narrower inside the thigh and comes out at the same
  width, or a ring shows at the knee. The character tools thread turns them
  into cloth later (rhubarb-nuntii.md, 13:29).
- **Whistle and cord** hang on HEROIS_FOCALE with the hinge moved to the
  neck, so the scarf pendulum of heros_motus swings them.
- **Feet** are deliberately short: the shared moves assume the common foot,
  and the salamander's long toes sank into the ground.

## 2027-01-01, the long instrument is a telescope

Fran's prompt for the concept art settles it: a very long brass telescope, a lookout on tiptoe.
Two bodies, one part `telescopium`: full length on HEROIS_BACULUM (narrow eyepiece at the hand, wide
end as the striking tip, 1.62 long like the fox's staff, so every shared attack fits), pushed
together on HEROIS_BACULUM_SARCINAE, across the small of the back between hood and tail. The moves
already swap the two. The idle is the sheet's own `<gestus>`: heel height for a tiptoe is
0.18 cos g + 0.36 sin g for the ankle (32 degrees: 0.34); `truncus` and `baculum` turn together so
the eyepiece stays at the eye.

The pocket seams are painted only on the hips (P_BRACAE); the leg tubes are P_TUBUS without seams,
because a patch of seam colour showed where thigh and hip meet.

Same day: the telescope became one golden cone with brass rings, radius 0.04 to 0.16, as in the
orange painting (the first version had four stepped brass tubes). Test stage: 0 problems with the
stepped version.

Same day, after Fran asked for "flavor" moves when idle longer: the plain idle is now the common one,
leaning on the telescope with its wide end on the ground, as in the painting. The tiptoe look becomes
a long-idle move once the kit has them; until then its notes are only here:

    pelvis 0: 0 .02 .01   .5/2.6: 0 .14 .03     truncus 0: 0 -12 0   1.6: -3 14 0
    manus_dex -.22 2.95 .55 -60   manus_sin .60 1.74 .10 0
    pes_sin/dex x +-.25, 0: y .21 grad 6   .5/2.6: y .34 grad 32
    baculum 0: -.21 .03 .98 1   1.6: .24 .08 .97 1    volutio, caput 0

## 2027-01-01 - into the game, trousers as cloth

- The game has no heroes folder beside it, so the sheets travel in the
  binary: tools/heroes_infigere.sh writes lib/heroes_infixi.c. Run it
  again after every change of a sheet.
- Each trouser leg is one tube on HEROIS_LACINIA_*, hip to hem, so
  heros_pannus moves it. The rings near the knee are 0.08 apart; with
  fewer the knee pokes through.
- heros_theatrum then reports about six "shin goes right through the
  clothes" (somersault, sit, get_up, ledge_climb, wall_lunge_up). It
  measures the stiff tube, not the cloth. The pictures of somersault,
  sit and get_up show no leg through the cloth.

## 2027-01-01 - two long-idle moves

- "speculatur" and "sibilat" are `<otium>` elements in heroes/meerkat.stml.
- The common idle plants the staff (baculum mode 2), the telescope look
  needs mode 1. A mode change is not blended, so the move itself begins
  and ends with the direction of the planted staff (-0.05 -0.99 0.09).
- Whistle at the mouth: focale 0 0.13 0.99. Steeper than that it goes
  through the face.
