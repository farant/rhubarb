/*
 * moderamen_intentum.h - lectio moderaminis -> quid lusor velit
 *
 * Functiones PURAE inter moderamen (quod de ludo nihil scit) et ludum
 * (qui de bullis nihil scire debet). Lectio ANTE per zonam mortuam
 * transire debet (moderamen_zona.h); hic zona non adhibetur.
 *
 * INTENTUM: directio schirmi, longitudo 0 .. 1. Baculus sinister
 * gradatim; crux (d-pad) plena vi et baculum vincit, diagonales
 * eiusdem longitudinis ac rectae. Bullae cruris oppositae se tollunt.
 *
 * ACTIONES: bullae nominatae quas lectio nova premit et prior non
 * premebat - ictus, non status tentus. Vocans notitiam QUAMQUE anuli
 * per eas ducat, ne ictus intra quadrum unum pereat.
 */

#ifndef MODERAMEN_INTENTUM_H
#define MODERAMEN_INTENTUM_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/moderamen_intentum.c"/> */

#include "latina.h"
#include "moderamen.h"

nomen structura {
    f32 dextrorsum;   /* -1 .. 1 */
    f32 sursum;       /* -1 .. 1; sursum positivum */
} ModeramenIntentum;

/* vexilla actionum */
#define MODERAMEN_ACTIO_AGERE    I     /* bulla infera: A, crux */
#define MODERAMEN_ACTIO_REDIRE   II    /* bulla dextra: B, circulus */
#define MODERAMEN_ACTIO_INDEX    IV    /* initium: menu, options */
#define MODERAMEN_ACTIO_PRIOR    VIII  /* umerus sinister: LB, L1 */
#define MODERAMEN_ACTIO_PROXIMA  XVI   /* umerus dexter: RB, R1 */
#define MODERAMEN_ACTIO_MODUS    XXXII /* bulla supera: Y, triangulum */
#define MODERAMEN_ACTIO_VISUS    LXIV  /* bulla sinistra: X, quadratum */

/* Directio ex quattuor partibus tentis (crux, aut claves sagittarum):
 * longitudo 0 aut 1 */
ModeramenIntentum
moderamen_intentum_ex_partibus (
    b32 dextra,
    b32 sinistra,
    b32 sursum,
    b32 deorsum);

/* Lectio NIHIL: intentum nullum */
ModeramenIntentum
moderamen_intentum (
    constans ModeramenLectio* lectio);

/* Baculus DEXTER solus (oculus, visus): gradatim, crux nihil agit.
 * Lectio NIHIL: intentum nullum */
ModeramenIntentum
moderamen_intentum_dexter (
    constans ModeramenLectio* lectio);

/* Quadratum longitudinis: ad intenta comparanda */
f32
moderamen_intentum_vis (
    ModeramenIntentum intentum);

/* Redde: vexilla MODERAMEN_ACTIO_*; lectio prior NIHIL = nihil
 * pressum erat */
i32
moderamen_actiones (
    constans ModeramenLectio* prior,
    constans ModeramenLectio* nova);

#endif /* MODERAMEN_INTENTUM_H */
