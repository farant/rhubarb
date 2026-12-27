/* sonus_brevis.c - vide sonus_brevis.h */

#include "sonus_brevis.h"
#include "auditus.h"
#include "sonus.h"
#include <string.h>

/* supra voces loci (V), infra strata continua (X) */
#define SONUS_BREVIS_GRADUS  VIII

b32
sonus_brevis_parare (
                 SonusAmbiens* s,
           constans character* fons,
    constans SonitusParametra* parametra,
                          i64  semen,
                  SonusBrevis* sonus)
{
    SonusLociSegmentum  segmentum;
                   i32  numerus  = ZEPHYRUM;
          constans f32* tabula   = NIHIL;
                   f32* exempla;
                   i32  n;

    memset(sonus, ZEPHYRUM, magnitudo(*sonus));
    si (!s->piscina)
    {
        redde FALSUM;
    }
    si (fons)
    {
        tabula = sonus_ambiens_voces_legere(s, fons, &segmentum, I,
            &numerus);
    }
    si (tabula && numerus > ZEPHYRUM)
    {
        sonus->exempla    = tabula + segmentum.initium;
        sonus->longitudo  = segmentum.longitudo;
        redde VERUM;
    }
    si (!parametra)
    {
        redde FALSUM;
    }
    n = sonitus_longitudo(parametra, semen);
    exempla = (f32*)piscina_allocare(s->piscina,
        ((memoriae_index)n + I) * magnitudo(f32));
    si (n == ZEPHYRUM || !exempla)
    {
        redde FALSUM;
    }
    (vacuum)sonitus_reddere(parametra, semen, exempla, n);
    sonus->exempla    = exempla;
    sonus->longitudo  = n;
    redde VERUM;
}

b32
sonus_brevis_sonare (
            SonusAmbiens* s,
    constans SonusBrevis* sonus,
                     f32  lucrum,
                     f32  positio)
{
    MixturaIussum iussum;

    si (!s->apertus || !sonus->exempla || !(lucrum > 0.0f))
    {
        redde FALSUM;
    }
    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
        auditus_momentum() + (s64)auditus_mora());
    iussum.ansa = mixtura_rector_capere(s->rector, SONUS_BREVIS_GRADUS);
    si (mixtura_ansa_nulla(iussum.ansa))
    {
        redde FALSUM;
    }
    iussum.exempla    = sonus->exempla;
    iussum.longitudo  = sonus->longitudo;
    iussum.lucrum     = (lucrum > 1.0f ? 1.0f : lucrum)
        * s->forma.volumen;
    iussum.positio    = positio < -1.0f ? -1.0f
        : positio > 1.0f ? 1.0f : positio;
    si (!auditus_iubere(&iussum))
    {
        mixtura_rector_dimittere(s->rector, iussum.ansa);
        redde FALSUM;
    }
    s->sonatae++;
    redde VERUM;
}
