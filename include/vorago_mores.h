/* vorago_mores.h - MORES VORAGINIS: omnes numeri quibus foramen,
 * incrementum et oculus reguntur, uno loco
 *
 * Mensurae: metra, secundae, gradus angulorum.
 */

#ifndef VORAGO_MORES_H
#define VORAGO_MORES_H

/* <aedilis corpus="lib/vorago_mores.c"/> */

#include "latina.h"
#include "fauces.h"

nomen structura {
    FaucesMores fauces;       /* foramen et incrementum */
    /* res */
    f32 gravitas;             /* metra per secundam quadratam; plus
                               * quam vera: res celeriter cadunt */
    f32 volutatio;            /* resistentia volutationis, metra:
                               * saxa pulsa mox stant */
    /* iactus: quod ultimum devoratum est sursum redit */
    f32 iactus;               /* metra per secundam sursum; 0: campus
                               * iactum non habet */
    f32 iactus_maximus;       /* secundum solum, cum res alta petitur */
    /* oculus */
    f32 oculi_inclinatio;     /* deorsum */
    f32 oculi_campus;         /* angulus verticalis */
    f32 oculi_distantia;
    f32 oculi_distantia_radii;    /* insuper, per metrum radii */
    f32 oculi_celeritas;      /* sequendi, pars per secundam */
    f32 oculi_recessus;       /* recedendi, pars per secundam */
    /* sagitta (vorago_sagitta.h) */
    i32 sagittae_reliquae;    /* monstrat cum non plures restant; 0:
                               * numquam */
} VoragoMores;

VoragoMores
vorago_mores_ordinarii (vacuum);

#endif /* VORAGO_MORES_H */
