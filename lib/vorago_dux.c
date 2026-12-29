/* vorago_dux.c - vide vorago_dux.h */

#include "vorago_dux.h"
#include <math.h>

/* foramen tanto latius re sit ut recta cadat */
#define LAXITAS        1.12f
#define MORAE_MAXIMAE  D
#define MORAE_CIRCUM   CC

interior StereometriaVector
_locus (
    constans VoragoLudus* l,
                     i32  k)
{
    redde corpora_situs(l->mundus, l->corpora[k]).positio;
}

interior i32
_metam_eligere (
      constans VoragoDux* dux,
    constans VoragoLudus* l)
{
    f32 minima   = 1.0e30f;
    i32 optima   = ZEPHYRUM;
    f32 angusta  = 1.0e30f;
    i32 minor    = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
        f32 latitudo;
        f32 iter_x;
        f32 iter_z;

        si (   l->cibi[k].devoratus || (dux->vitata == k + I
            && l->reliquae > I))
        {
            perge;
        }
        latitudo  = vorago_rei_latitudo(l->campus, k);
        iter_x    = _locus(l, k).x - l->fauces.x;
        iter_z    = _locus(l, k).z - l->fauces.z;
        si (latitudo < angusta)
        {
            angusta  = latitudo;
            minor    = k + I;
        }
        si (   latitudo * LAXITAS < l->fauces.radius
            && iter_x * iter_x + iter_z * iter_z < minima)
        {
            minima = iter_x * iter_x + iter_z * iter_z;
            optima = k + I;
        }
    }
    redde optima ? optima : minor;
}

VoragoVoluntas
vorago_dux_voluntas (
               VoragoDux* dux,
    constans VoragoLudus* l)
{
        VoragoVoluntas v;
    StereometriaVector p;
                   f32 longitudo;

    v.x = 0.0f;
    v.z = 0.0f;
    si (l->reliquae == ZEPHYRUM)
    {
        redde v;
    }
    si (dux->meta && dux->morae > MORAE_MAXIMAE)
    {
        dux->vitata  = dux->meta;
        dux->meta    = ZEPHYRUM;
    }
    si (!dux->meta || l->cibi[dux->meta - I].devoratus)
    {
        dux->meta   = _metam_eligere(dux, l);
        dux->morae  = ZEPHYRUM;
    }
    dux->morae++;
    p = _locus(l, dux->meta - I);
    si (p.y < -0.3f)
    {
        /* iam cadit: ad proximam ne exspectes, sed noli eam premere */
        redde v;
    }
    si (dux->morae > MORAE_CIRCUM)
    {
        i32 pars  = dux->morae / XXX % IV;
        f32 d     = l->fauces.radius * 0.6f;

        p.x += pars == ZEPHYRUM ? d : pars == II ? -d : 0.0f;
        p.z += pars == I ? d : pars == III ? -d : 0.0f;
    }
    v.x        = (p.x - l->fauces.x) * 2.0f;
    v.z        = (p.z - l->fauces.z) * 2.0f;
    longitudo  = (f32)sqrt((f64)(v.x * v.x + v.z * v.z));
    si (longitudo > 1.0f)
    {
        v.x /= longitudo;
        v.z /= longitudo;
    }
    redde v;
}
