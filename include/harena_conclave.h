/* harena_conclave.h - CONCLAVE primum, manu factum: mensura et
 * columnae. Eadem pugnae et picturae dantur */
#ifndef HARENA_CONCLAVE_H
#define HARENA_CONCLAVE_H

/* <aedilis corpus="lib/harena_conclave.c"/> */

#include "latina.h"
#include "pugna.h"

#define HARENAE_LATITUDO     16.0f
#define HARENAE_PROFUNDITAS  14.0f

nomen structura {
    f32 x;
    f32 z;
    f32 latus;
} HarenaColumna;

/* series constans; @numerus impletur */
constans HarenaColumna*
harena_conclavis_columnae (
    i32* numerus);

/* pugnam novam in conclavi incipere */
vacuum
harena_conclave_incipere (
                  Pugna* pugna,
    constans PugnaMores* mores,
                    i32  athletarum,
                    i64  semen);

#endif /* HARENA_CONCLAVE_H */
