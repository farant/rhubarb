# heros_alopex worklog

## 2027-01-01

- Cloth from the kit works on the open long coat unchanged (about 270 to 320 us per frame step). The scarf end is still stiff on HEROIS_FOCALE; artus will extend the one-axis-per-joint cloth to an open strip.
- The sweater's back (z < -0.05) is painted in the coat lining colour, so no pink shows through the tail split.
- Hood fur: the ring plus two crowns of points (_villos_cuculli). centra lie far behind or in front of the ring, otherwise the winding comes out wrong.
- Two longer-idle moves are drafted as an `idle` gestus of 3.2 s (preview only). They wait here until the kit has its own element for them. Brushing snow off the sleeve:

```
  <gestus titulus="idle">
    <nota tempus="0.0" pars="truncus" v="1 -2 1.5 0"/>
    <nota tempus="0.5" pars="truncus" v="5 8 1 0"/>
    <nota tempus="1.9" pars="truncus" v="7 10 1 0"/>
    <nota tempus="2.5" pars="truncus" v="2 0 1 0"/>
    <nota tempus="0.0" pars="caput" v="-1 0 -4 0"/>
    <nota tempus="0.5" pars="caput" v="14 -16 -3 0"/>
    <nota tempus="1.9" pars="caput" v="16 -14 -2 0"/>
    <nota tempus="2.3" pars="caput" v="-4 6 4 0"/>
    <nota tempus="0.0" pars="manus_sin" v="0.52 1.70 0.20 -10"/>
    <nota tempus="0.5" pars="manus_sin" v="-0.14 2.24 0.56 10"/>
    <nota tempus="0.75" pars="manus_sin" v="0.00 2.04 0.80 10"/>
    <nota tempus="1.0" pars="manus_sin" v="-0.14 2.24 0.56 10"/>
    <nota tempus="1.25" pars="manus_sin" v="0.00 2.04 0.80 10"/>
    <nota tempus="1.5" pars="manus_sin" v="-0.14 2.24 0.56 10"/>
    <nota tempus="1.75" pars="manus_sin" v="0.12 1.98 0.82 10"/>
    <nota tempus="2.3" pars="manus_sin" v="0.52 1.70 0.20 -10"/>
    <nota tempus="0.0" pars="manus_dex" v="-0.62 1.72 0.26 20"/>
    <nota tempus="0.45" pars="manus_dex" v="-0.24 1.84 0.58 0"/>
    <nota tempus="1.9" pars="manus_dex" v="-0.24 1.84 0.58 0"/>
    <nota tempus="2.1" pars="manus_dex" v="-0.50 1.66 0.50 20"/>
    <nota tempus="2.5" pars="manus_dex" v="-0.62 1.72 0.26 20"/>
  </gestus>
```

Tugging the scarf tighter, with a shiver:

```
  <gestus titulus="idle">
    <nota tempus="0.0" pars="truncus" v="1 -2 1.5 0"/>
    <nota tempus="0.6" pars="truncus" v="4 0 0 0"/>
    <nota tempus="1.0" pars="truncus" v="9 0 0 0"/>
    <nota tempus="2.2" pars="truncus" v="8 0 0 0"/>
    <nota tempus="2.8" pars="truncus" v="2 -2 1 0"/>
    <nota tempus="0.0" pars="caput" v="-1 0 -4 0"/>
    <nota tempus="0.5" pars="caput" v="-8 0 0 0"/>
    <nota tempus="1.0" pars="caput" v="12 0 0 0"/>
    <nota tempus="1.3" pars="caput" v="12 5 0 0"/>
    <nota tempus="1.45" pars="caput" v="12 -5 0 0"/>
    <nota tempus="1.6" pars="caput" v="12 5 0 0"/>
    <nota tempus="1.75" pars="caput" v="12 -5 0 0"/>
    <nota tempus="1.9" pars="caput" v="12 0 0 0"/>
    <nota tempus="2.7" pars="caput" v="-2 4 -3 0"/>
    <nota tempus="0.0" pars="manus_sin" v="0.52 1.70 0.20 -10"/>
    <nota tempus="0.5" pars="manus_sin" v="0.16 2.42 0.62 0"/>
    <nota tempus="1.0" pars="manus_sin" v="0.34 2.34 0.62 0"/>
    <nota tempus="2.1" pars="manus_sin" v="0.32 2.34 0.62 0"/>
    <nota tempus="2.8" pars="manus_sin" v="0.52 1.70 0.20 -10"/>
    <nota tempus="0.0" pars="manus_dex" v="-0.62 1.72 0.26 20"/>
    <nota tempus="0.5" pars="manus_dex" v="-0.16 2.42 0.62 0"/>
    <nota tempus="1.0" pars="manus_dex" v="-0.34 2.34 0.62 0"/>
    <nota tempus="2.1" pars="manus_dex" v="-0.32 2.34 0.62 0"/>
    <nota tempus="2.8" pars="manus_dex" v="-0.62 1.72 0.26 20"/>
  </gestus>
```

- Hood: HEROIS_CUCULLUS carries it down, HEROIS_PILLEUS carries it up (part alopex.pilleus), heros_cucullum_ponere picks one. The part is not in heroes/arctic_fox.stml yet: without the switch both hoods would be drawn.
- Hood move, drafted as an `idle` gestus (preview only). Pulling up: swap at 0.57 s, done at 1.35 s. Pulling down: the same backwards.

```
  <gestus titulus="idle">
    <nota tempus="0.0" pars="truncus" v="1 -2 1.5 0"/>
    <nota tempus="0.4" pars="truncus" v="-3 0 0 0"/>
    <nota tempus="0.65" pars="truncus" v="8 0 0 0"/>
    <nota tempus="1.3" pars="truncus" v="2 -2 1 0"/>
    <nota tempus="0.0" pars="caput" v="-1 0 -4 0"/>
    <nota tempus="0.4" pars="caput" v="4 0 0 0"/>
    <nota tempus="0.6" pars="caput" v="18 0 0 0"/>
    <nota tempus="0.9" pars="caput" v="10 0 0 0"/>
    <nota tempus="1.3" pars="caput" v="-4 0 -2 0"/>
    <nota tempus="0.0" pars="manus_sin" v="0.52 1.70 0.20 -10"/>
    <nota tempus="0.4" pars="manus_sin" v="0.74 2.92 -0.12 0"/>
    <nota tempus="0.6" pars="manus_sin" v="0.68 3.06 0.22 0"/>
    <nota tempus="0.75" pars="manus_sin" v="0.60 2.84 0.48 0"/>
    <nota tempus="0.95" pars="manus_sin" v="0.58 2.70 0.50 0"/>
    <nota tempus="1.35" pars="manus_sin" v="0.52 1.70 0.20 -10"/>
    <nota tempus="0.0" pars="manus_dex" v="-0.62 1.72 0.26 20"/>
    <nota tempus="0.4" pars="manus_dex" v="-0.74 2.92 -0.12 0"/>
    <nota tempus="0.6" pars="manus_dex" v="-0.68 3.06 0.22 0"/>
    <nota tempus="0.75" pars="manus_dex" v="-0.60 2.84 0.48 0"/>
    <nota tempus="0.95" pars="manus_dex" v="-0.58 2.70 0.50 0"/>
    <nota tempus="1.35" pars="manus_dex" v="-0.62 1.72 0.26 20"/>
  </gestus>
```

## 2027-01-01 - in the game

- The hood: `ornatus_lusoris` (command wheel) owns the choice, button and save;
  `cucullus_lusoris` only draws it and plays the `iussu_cucullum_*` move.
- The path in FIGURAE and PERSONAE must be `statuae/<titulus>.glb`, because the
  game builds the path from the title. The persona title is `arctic-fox`
  (option, save, ORNATUS table), the figure title `arctic_fox`.
