/* vorago_mores.h - MORES VORAGINIS: omnes numeri quibus foramen,
 * incrementum et oculus reguntur, uno loco
 *
 * Mensurae: metra, secundae, gradus angulorum.
 */

#ifndef VORAGO_MORES_H
#define VORAGO_MORES_H

/* <aedilis corpus="lib/vorago_mores.c"/> */

#include "latina.h"

nomen structura {
    /* foramen */
    f32 radius_initialis;
    f32 incrementum;          /* area addita per volumen devoratum:
                               * metra quadrata per cubicum */
    f32 radii_celeritas;      /* pars differentiae per secundam qua
                               * radius ad novum it */
    f32 celeritas;            /* foraminis summa */
    f32 celeritas_radii;      /* insuper, per metrum radii */
    f32 acceleratio;
    /* res */
    f32 gravitas;             /* metra per secundam quadratam; plus
                               * quam vera: res celeriter cadunt */
    f32 volutatio;            /* resistentia volutationis, metra:
                               * saxa pulsa mox stant */
    /* oculus */
    f32 oculi_inclinatio;     /* deorsum */
    f32 oculi_campus;         /* angulus verticalis */
    f32 oculi_distantia;
    f32 oculi_distantia_radii;    /* insuper, per metrum radii */
    f32 oculi_celeritas;      /* sequendi, pars per secundam */
    f32 oculi_recessus;       /* recedendi, pars per secundam */
} VoragoMores;

VoragoMores
vorago_mores_ordinarii (vacuum);

#endif /* VORAGO_MORES_H */
