/* baculus_digiti.h - BACULUS SUB DIGITO: digitus unus in vitro regit
 *
 * Baculus natat: ubi digitus tangit, ibi medium est. Tractus a medio
 * directionem et vim dat (0 .. 1). Ultra radium medium digitum
 * sequitur, ergo versura statim valet et digitus numquam e baculo
 * exit. Ictus brevis sine tractu PULSUS est, non directio: eum solvere
 * reddit (ludus eligit quid agat).
 *
 * Purus: coordinatae et tempora a vocatore dantur (puncta fenestrae,
 * eventus_h: x dextrorsum, y deorsum). Eventum muris veri (indicator
 * ZEPHYRUM) vocator praeterit.
 *
 * USUS:
 *   baculus_digiti_initiare(&b);
 *   per eventum: baculus_digiti_deprimere / movere / solvere
 *   per gradum:  baculus_digiti_legere(&b, &dextrorsum, &deorsum);
 */

#ifndef BACULUS_DIGITI_H
#define BACULUS_DIGITI_H

#include "latina.h"

/* puncta: circiter CLXIII per unciam in telephono */
#define BACULUS_DIGITI_RADIUS     52.0f  /* vis plena: ~VIII mm */
#define BACULUS_DIGITI_MORTUUM    5.0f   /* digitus tremit */
#define BACULUS_DIGITI_PULSUS     12.0f  /* tractus maximus pulsus */
#define BACULUS_DIGITI_PULSUS_MS  250

nomen structura {
    b32 tentus;
    b32 tractus;        /* ultra BACULUS_DIGITI_PULSUS motus */
    s32 indicator;      /* digitus qui tenet */
    s64 initium;
    f32 origo_x;        /* ubi tetigit */
    f32 origo_y;
    f32 medium_x;
    f32 medium_y;
    f32 x;
    f32 y;
} BaculusDigiti;

vacuum
baculus_digiti_initiare (
    BaculusDigiti* b);

/* FALSUM si digitus alius iam tenet */
b32
baculus_digiti_deprimere (
    BaculusDigiti* b,
              s32  indicator,
              f32  x,
              f32  y,
              s64  tempus);

/* digitus alienus neglegitur */
vacuum
baculus_digiti_movere (
    BaculusDigiti* b,
              s32  indicator,
              f32  x,
              f32  y);

/* VERUM si PULSUS fuit: brevis et sine tractu. Tactus abruptus (extra
 * fenestram solutus) pulsus non est, quia longe movet. */
b32
baculus_digiti_solvere (
    BaculusDigiti* b,
              s32  indicator,
              f32  x,
              f32  y,
              s64  tempus);

/* -1 .. 1 per axem, longitudo <= 1; (0, 0) si nemo tenet */
vacuum
baculus_digiti_legere (
    constans BaculusDigiti* b,
                       f32* dextrorsum,
                       f32* deorsum);

#endif /* BACULUS_DIGITI_H */
