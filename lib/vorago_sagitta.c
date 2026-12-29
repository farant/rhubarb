/* vorago_sagitta.c - vide vorago_sagitta.h */

#include "vorago_sagitta.h"
#include <math.h>

#define PI            3.14159265f
/* pars radii rei quae in pictura esse debet ut videri dicatur */
#define PARS_VISA     0.5f
#define DIRECTIO_MIN  1.0e-6f
/* pixela per metrum profunditatis: minus nihil est nisi error */
#define LONGITUDO_MIN  0.1f

interior f32
_cogere (
    f32 valor,
    f32 minimus,
    f32 maximus)
{
    redde valor < minimus ? minimus : valor > maximus ? maximus : valor;
}

/* quot longitudines directionis usque ad marginem */
interior f32
_ad_marginem (
    f32 locus,
    f32 directio,
    f32 minimus,
    f32 maximus,
    f32 optimum)
{
    f32 t;

    si (directio > -DIRECTIO_MIN && directio < DIRECTIO_MIN)
    {
        redde optimum;
    }
    t = ((directio > 0.0f ? maximus : minimus) - locus) / directio;
    redde t < optimum ? t : optimum;
}

b32
vorago_sagittam_ponere (
          constans StatuaOculus* oculus,
                            i32  latitudo,
                            i32  altitudo,
    constans VoragoSagittaeArea* area,
             StereometriaVector  a,
             StereometriaVector  ad,
                  VoragoSagitta* sagitta)
{
    StereometriaMatrix visus;
    StereometriaVector p;
                   f32 x;
                   f32 y;
                   f32 profunditas;
                   f32 scala;
                   f32 pondus;
                   f32 dx;
                   f32 dy;
                   f32 longitudo;
                   f32 t;

    si (   !oculus || !area || !sagitta || latitudo == ZEPHYRUM
        || altitudo == ZEPHYRUM || !(area->dexter > area->sinister)
        || !(area->imus > area->summus))
    {
        redde FALSUM;
    }
    si (!statua_oculus_proicere(oculus, latitudo, altitudo, a, &x, &y,
        &profunditas))
    {
        redde FALSUM;
    }

    /* Punctum ut (X, Y, pondus), nondum divisum: linea ab (x, y) ad id
     * directionem (X - x * pondus, Y - y * pondus) habet, etiam cum
     * pondus negativum est (punctum post oculum) */
    visus   = statua_oculi_matrix(oculus);
    p       = stereometria_punctum_transformare(visus, ad, NIHIL);
    pondus  = -p.z;
    scala   = 0.5f * (f32)altitudo
        / (f32)tan((f64)(oculus->campus * PI / 360.0f));
    dx = p.x * scala + ((f32)latitudo * 0.5f - x) * pondus;
    dy = -p.y * scala + ((f32)altitudo * 0.5f - y) * pondus;
    longitudo = (f32)sqrt((f64)(dx * dx + dy * dy));
    si (!(longitudo > LONGITUDO_MIN))
    {
        redde FALSUM;
    }
    dx /= longitudo;
    dy /= longitudo;

    x  = _cogere(x, area->sinister, area->dexter);
    y  = _cogere(y, area->summus, area->imus);
    t  = _ad_marginem(x, dx, area->sinister, area->dexter, 1.0e20f);
    t  = _ad_marginem(y, dy, area->summus, area->imus, t);
    sagitta->x           = _cogere(x + dx * t, area->sinister,
        area->dexter);
    sagitta->y           = _cogere(y + dy * t, area->summus,
        area->imus);
    sagitta->directio_x  = dx;
    sagitta->directio_y  = dy;
    redde VERUM;
}

b32
vorago_sagittam_quaerere (
           constans VoragoLudus* ludus,
          constans StatuaOculus* oculus,
                            i32  latitudo,
                            i32  altitudo,
    constans VoragoSagittaeArea* area,
                  VoragoSagitta* sagitta)
{
    StereometriaVector foramen;
    StereometriaVector proxima  = stereometria_vector(0.0f, 0.0f, 0.0f);
    StereometriaMatrix visus;
                   f32 minima   = 0.0f;
                   i32 res      = ZEPHYRUM;
                   b32 inventa  = FALSUM;
                   i32 k;

    si (   !ludus || !oculus || !sagitta || ludus->reliquae == ZEPHYRUM
        || ludus->reliquae > ludus->mores.sagittae_reliquae)
    {
        redde FALSUM;
    }
    foramen  = stereometria_vector(ludus->fauces.x, 0.0f,
        ludus->fauces.z);
    visus    = statua_oculi_matrix(oculus);
    per (k = ZEPHYRUM; k < ludus->campus->numerus; k++)
    {
        StereometriaVector locus;
             StatuaSphaera sphaera;
                       f32 x;
                       f32 z;

        si (ludus->cibi[k].devoratus)
        {
            perge;
        }
        locus = corpora_situs(ludus->mundus, ludus->corpora[k]).positio;
        sphaera.x       = locus.x;
        sphaera.y       = locus.y;
        sphaera.z       = locus.z;
        sphaera.radius  = PARS_VISA
            * vorago_rei_latitudo(ludus->campus, k);
        si (!statua_sphaera_extra_visum(oculus, latitudo, altitudo,
            visus, &sphaera))
        {
            redde FALSUM;
        }
        x = locus.x - foramen.x;
        z = locus.z - foramen.z;
        si (!inventa || x * x + z * z < minima)
        {
            inventa  = VERUM;
            minima   = x * x + z * z;
            proxima  = locus;
            res      = k;
        }
    }
    si (!inventa || !vorago_sagittam_ponere(oculus, latitudo, altitudo,
        area, foramen, proxima, sagitta))
    {
        redde FALSUM;
    }
    sagitta->res = res;
    redde VERUM;
}
