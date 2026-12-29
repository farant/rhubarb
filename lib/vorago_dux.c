/* vorago_dux.c - vide vorago_dux.h */

#include "vorago_dux.h"
#include <math.h>

/* foramen tanto latius re sit ut recta cadat */
#define LAXITAS        1.12f
#define MORAE_MAXIMAE  D
#define MORAE_CIRCUM   CC
#define PENDENS_MAXIMA CL
#define ALTUM          0.1f

interior i32
_metam_eligere (
      constans VoragoDux* dux,
    constans VoragoLudus* l)
{
    f32 minima      = 1.0e30f;
    i32 optima      = ZEPHYRUM;
    f32 angusta     = 1.0e30f;
    i32 minor       = ZEPHYRUM;
    b32 minor_alta  = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < l->campus->numerus; k++)
    {
                       f32 latitudo;
        StereometriaVector p;
                       b32 alta;

        si (   l->cibi[k].devoratus || (dux->vitata == k + I
            && l->reliquae > I))
        {
            perge;
        }
        latitudo  = vorago_rei_ambitus(l->campus, k);
        p         = vorago_ludus_rei_locus(l, k);
        /* quod in altero stat, cum eo cadet */
        alta  = p.y > latitudo + ALTUM;
        p.x   -= l->fauces.x;
        p.z   -= l->fauces.z;
        si (alta && angusta < 1.0e29f)
        {
            perge;
        }
        si (latitudo < angusta || (minor_alta && !alta))
        {
            angusta     = latitudo;
            minor       = k + I;
            minor_alta  = alta;
        }
        si (   !alta && latitudo * LAXITAS < l->fauces.radius
            && p.x * p.x + p.z * p.z < minima)
        {
            minima = p.x * p.x + p.z * p.z;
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

    v.x      = 0.0f;
    v.z      = 0.0f;
    v.iacit  = FALSUM;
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
        dux->meta     = _metam_eligere(dux, l);
        dux->morae    = ZEPHYRUM;
        dux->pendens  = ZEPHYRUM;
    }
    dux->morae++;
    p = vorago_ludus_rei_locus(l, dux->meta - I);
    si (p.y < -0.3f)
    {
        /* iam cadit: ad proximam ne exspectes, sed noli eam premere;
         * quae in ore haeret, foramine moto solvitur */
        si (dux->pendens < PENDENS_MAXIMA)
        {
            dux->pendens++;
            redde v;
        }
    }
    alioquin
    {
        dux->pendens = ZEPHYRUM;
    }
    si (dux->morae > MORAE_CIRCUM || dux->pendens >= PENDENS_MAXIMA)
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
