/* circuli_dux.c - vide circuli_dux.h */

#include "circuli_dux.h"
#include "stereometria.h"

#include <math.h>

#define PROPE_INITIUM    19.0f     /* secunda una ante emissionem */
#define PROPE_FINEM      0.7f
#define LONGINQUUM       1.0e9f

interior f32
_spatium (
    constans UndaLusor* u,
          constans f32* p)
{
    f32 x = p[ZEPHYRUM] - u->x;
    f32 y = p[I] - u->y;
    f32 z = p[II] - u->z;

    redde (f32)sqrt((f64)(x * x + y * y + z * z));
}

interior vacuum
_onus_agere (
               CirculiDux* d,
    constans CirculiUndae* c,
       constans UndaLusor* u,
              MundusLusor* l)
{
    f32 s;

    si (d->sine_onere || c->saltus == d->saltus)
    {
        redde;
    }
    si (!d->onerat)
    {
        si (_spatium(u, c->emissionis_locus) < PROPE_INITIUM)
        {
            d->onerat              = VERUM;
            d->propius             = LONGINQUUM;
            l->corpus.salire_vult  = VERUM;
            l->saltus_manus        = VERUM;
        }
        redde;
    }
    s                = _spatium(u, c->emissionis_locus);
    l->saltus_manus  = VERUM;
    si (s < PROPE_FINEM || s > d->propius + 1.0f)
    {
        l->saltus_manus  = FALSUM;
        d->onerat        = FALSUM;
        d->saltus        = c->saltus;
    }
    d->propius = s < d->propius ? s : d->propius;
}

vacuum
circuli_dux_agere (
               CirculiDux* d,
    constans CirculiUndae* c,
       constans UndaLusor* u,
              MundusLusor* l)
{
    s32 k = circuli_undae_proximus(c);
    f64 o;
    f32 x;
    f32 z;
    f32 s;

    si (!u->vehitur)
    {
        d->onerat = FALSUM;
        redde;
    }
    l->manus_dextrorsum  = 0.0f;
    l->manus_sursum      = 0.0f;
    _onus_agere(d, c, u, l);
    si (k >= ZEPHYRUM && c->circuli[k].ordo + I != d->petitus)
    {
        d->petitus                  = c->circuli[k].ordo + I;
        d->petendi_locus[ZEPHYRUM]  = u->x;
        d->petendi_locus[I]         = u->y;
        d->petendi_locus[II]        = u->z;
    }
    si (k < ZEPHYRUM || u->volat
        || (d->mora > 0.0f && _spatium(u, d->petendi_locus)
            < d->mora * u->celeritas))
    {
        redde;
    }
    x = c->circuli[k].x - u->x;
    z = c->circuli[k].z - u->z;
    s = (f32)sqrt((f64)(x * x + z * z));
    /* supra caput (in rupe, sub aureo): recta pergit */
    si (s < 2.5f)
    {
        redde;
    }
    o                    = (f64)((l->oculus_liber
        ? l->oculi_gyrus : MUNDUS_GYRUS) * STEREOMETRIA_PI / 180.0f);
    l->manus_dextrorsum  = (x * (f32)cos(o) + z * (f32)sin(o)) / s;
    l->manus_sursum      = (x * (f32)sin(o) - z * (f32)cos(o)) / s;
}
