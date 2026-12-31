/* oppidum_caminus.c - vide oppidum_caminus.h */

#include "oppidum_caminus.h"
#include "fixus.h"

#define RIVUS_CAMINI  71u

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)OPPIDUM_UNITAS;
}

b32
oppidum_caminum_locare (
    constans OppidumAedificium* a,
                OppidumCaminus* situs)
{
    f32 pars;
    f32 x;
    f32 z;
    f32 medium_x;
    f32 medium_z;

    si (!a || !situs || !a->caminus)
    {
        redde FALSUM;
    }
    /* in declivi superiore: a muro superiore paene ad medium */
    pars      = 0.25f + 0.5f * (f32)fixus_fortuitum(I, RIVUS_CAMINI,
        a->semen) / (f32)FIXUS_UNUM;
    x         = _f(a->x[ZEPHYRUM]) + (_f(a->x[I]) - _f(a->x[ZEPHYRUM]))
        * pars;
    z         = _f(a->z[ZEPHYRUM]) + (_f(a->z[I]) - _f(a->z[ZEPHYRUM]))
        * pars;
    medium_x  = (_f(a->x[ZEPHYRUM]) + _f(a->x[I]) + _f(a->x[II])
        + _f(a->x[III])) * 0.25f;
    medium_z  = (_f(a->z[ZEPHYRUM]) + _f(a->z[I]) + _f(a->z[II])
        + _f(a->z[III])) * 0.25f;

    situs->x      = x + (medium_x - x) * 0.45f;
    situs->z      = z + (medium_z - z) * 0.45f;
    situs->pes    = _f(a->cornix);
    situs->caput  = situs->pes + _f(a->fastigium) + 1.5f;
    situs->os     = situs->caput + 0.25f;
    redde VERUM;
}
