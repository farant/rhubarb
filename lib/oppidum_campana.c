/* oppidum_campana.c - vide oppidum_campana.h */

#include "oppidum_campana.h"
#include <math.h>

/* mensurae campanilis: eaedem in _ecclesiam (lib/oppidum_statua.c) */
#define FORNICIS_MEDIUM  1.025f     /* a medio frontis */
#define FORNICIS_LATUS   1.35f
#define FORNICIS_CAPUT   4.6f       /* supra basim */
#define BASIS            (-1.0f)    /* a culmine */
#define CRASSITUDO       0.9f       /* campanilis introrsum */

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)OPPIDUM_UNITAS;
}

b32
oppidum_campanam_locare (
    constans Oppidum* o,
                 i32  index,
      OppidumCampana* situs)
{
    constans OppidumAedificium* a = NIHIL;

    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;
    f32 longa;
    f32 intus_x;
    f32 intus_z;
    f32 intus_longa;
    f32 latus;
    s32 k;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        si (o->aedificia[k].genus == OPPIDUM_ECCLESIA)
        {
            a = &o->aedificia[k];
            frange;
        }
    }
    si (!a || index >= OPPIDI_CAMPANAE)
    {
        redde FALSUM;
    }
    k      = a->frons < ZEPHYRUM ? ZEPHYRUM : I;
    x0     = _f(a->x[k]);
    z0     = _f(a->z[k]);
    k      = a->frons < ZEPHYRUM ? III : II;
    x1     = _f(a->x[k]);
    z1     = _f(a->z[k]);
    longa  = (f32)sqrt((f64)((x1 - x0) * (x1 - x0) + (z1 - z0) * (z1
        - z0)));
    si (!(longa > 0.0f))
    {
        redde FALSUM;
    }
    situs->d_x  = (x1 - x0) / longa;
    situs->d_z  = (z1 - z0) / longa;
    latus       = index == ZEPHYRUM ? -FORNICIS_MEDIUM : FORNICIS_MEDIUM;
    situs->x    = (x0 + x1) * 0.5f;
    situs->z    = (z0 + z1) * 0.5f;
    /* in media crassitudine: a fronte ad medium ecclesiae */
    intus_x      = (_f(a->x[ZEPHYRUM]) + _f(a->x[I]) + _f(a->x[II])
        + _f(a->x[III])) * 0.25f - situs->x;
    intus_z      = (_f(a->z[ZEPHYRUM]) + _f(a->z[I]) + _f(a->z[II])
        + _f(a->z[III])) * 0.25f - situs->z;
    intus_longa  = (f32)sqrt((f64)(intus_x * intus_x + intus_z
        * intus_z));
    si (!(intus_longa > 0.0f))
    {
        redde FALSUM;
    }
    situs->x         += situs->d_x * latus + intus_x / intus_longa
        * CRASSITUDO * 0.5f;
    situs->z         += situs->d_z * latus + intus_z / intus_longa
        * CRASSITUDO * 0.5f;
    situs->y         = _f(a->cornix) + _f(a->fastigium) + BASIS
        + FORNICIS_CAPUT;
    situs->latitudo  = FORNICIS_LATUS;
    situs->altitudo  = FORNICIS_CAPUT;
    redde VERUM;
}
