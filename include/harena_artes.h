/* harena_artes.h - ARTES IN HYPOGEO: qui concursus modo facti sint
 *
 * Eventus missilium et elementorum legit et concursus (artes.h) in
 * libro notat; nihil in pugna mutat, ergo cursum eundem non turbat.
 *
 * USUS, post gradum quemque:
 *   harena_artes_gradi(&h, &artes, &d->iactus.missilia,
 *       &d->elementa.leges);
 *   si (h.novus_restat) ... artes_concursus_titulus(h.novus)
 */
#ifndef HARENA_ARTES_H
#define HARENA_ARTES_H

/* <aedilis corpus="lib/harena_artes.c"/> */

#include "latina.h"
#include "artes.h"
#include "missilia.h"
#include "pugna.h"
#include "pugna_elementa.h"

#define HARENA_ARTES_NUNTIUS  CC     /* gradus quibus novus monstratur */

nomen structura {
               i32 fractae[II];      /* gradus fracturarum priorum */
               i32 receptae[PUGNA_ATHLETAE][II];
               i32 passus;
    ArtesConcursus novus;            /* ultimum inventus */
               i32 novus_restat;     /* gradus; 0: nihil */
} HarenaArtes;

vacuum
harena_artes_incipere (
    HarenaArtes* h);

vacuum
harena_artes_gradi (
               HarenaArtes* h,
                     Artes* artes,
         constans Missilia* m,
    constans PugnaElementa* e);

#endif /* HARENA_ARTES_H */
