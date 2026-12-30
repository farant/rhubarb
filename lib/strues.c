/* strues.c - vide strues.h */
#include "strues.h"
#include "fixus.h"
#include <string.h>

#define RIVUS_CRASSITUDINUM   607u

/* crassitudo strati a media ad summum tanta parte differt */
#define CRASSITUDO_VARIA      0.25f
/* molle ad summum durius est: sub tecto fere rectum, ad pedem clivus */
#define MUTATIO_MOLLIS        0.1f
/* differentia duritiei quae cavum plenum facit */
#define DIFFERENTIA_PLENA     0.4f
/* cavum altius non fit quam haec pars crassitudinis strati mollis */
#define CAVUM_PARS            0.5f
/* crepido (6.2.8) super stratum durum, pars crassitudinis eius */
#define CREPIDO_PARS          0.3f

#define DECLIVITAS_DURI       0.05f
#define DECLIVITAS_CINERIS    1.6f

interior f32
_cogere (
    f32 v,
    f32 minimum,
    f32 maximum)
{
    si (!(v > minimum))
    {
        redde minimum;
    }
    redde v > maximum ? maximum : v;
}

f32
strues_declivitas (
    f32 durities)
{
    f32 mollities = _cogere((0.5f - durities) / 0.5f, 0.0f, 1.0f);

    redde DECLIVITAS_DURI + (DECLIVITAS_CINERIS - DECLIVITAS_DURI)
        * mollities;
}

/* foras a summo strati ad partem 'u' descensus (0 summum, 1 pes):
 * integrale declivitatis quae a pede ad summum quadratice mutatur, ut
 * pars prima diu eandem servet et summa sola recedat (3.2) */
interior f32
_descensus (
    constans StruesStratum* s,
                       f32  u)
{
    f32 prima  = strues_declivitas(s->durities);
    f32 summa  = strues_declivitas(s->durities + s->mutatio);
    f32 v      = 1.0f - u;

    redde (s->summum - s->imum) * (prima * u + (summa - prima)
        * (1.0f - v * v * v) / 3.0f);
}

interior vacuum
_frontes_computare (
    Strues* strues,
       f32  cavum)
{
    f32 foras = 0.0f;
    i32 k;

    per (k = strues->numerus; k > ZEPHYRUM; k--)
    {
        StruesStratum* s       = &strues->strata[k - I];
                  f32  crassa  = s->summum - s->imum;

        s->cavum = 0.0f;
        si (k < strues->numerus)
        {
            constans StruesStratum* supra = &strues->strata[k];

            si (supra->durities > s->durities)
            {
                s->cavum = _cogere(cavum * _cogere((supra->durities
                    - s->durities) / DIFFERENTIA_PLENA, 0.0f, 1.0f),
                    0.0f, CAVUM_PARS * crassa);
            }
            alioquin
            {
                foras += CREPIDO_PARS * crassa;
            }
        }
        s->frons  = foras - s->cavum;
        foras     = s->frons + _descensus(s, 1.0f);
    }
}

b32
strues_alternare (
    Strues* strues,
       f32  altitudo,
       i32  numerus,
       f32  pars_mollis,
       f32  durities,
       f32  durities_mollis,
       f32  mutatio,
       f32  cavum)
{
    f32 pondera[STRUES_STRATA_MAXIMA];
    f32 durorum  = 0.0f;
    f32 mollium  = 0.0f;
    f32 y        = 0.0f;
    i32 k;

    si (   !strues || !(altitudo > 0.0f) || numerus < I
        || numerus > STRUES_STRATA_MAXIMA)
    {
        redde FALSUM;
    }
    memset(strues, ZEPHYRUM, magnitudo(*strues));
    strues->numerus  = numerus;
    pars_mollis      = numerus > I ? _cogere(pars_mollis, 0.05f, 0.95f)
        : 0.0f;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 fortuna = (f32)fixus_fortuitum(k, numerus,
            RIVUS_CRASSITUDINUM) / (f32)FIXUS_UNUM;

        pondera[k] = 1.0f + (fortuna * 2.0f - 1.0f) * CRASSITUDO_VARIA;
        si (((numerus - I - k) & I) == ZEPHYRUM)
        {
            durorum += pondera[k];
        }
        alioquin
        {
            mollium += pondera[k];
        }
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StruesStratum* s      = &strues->strata[k];
                  b32  durum  = ((numerus - I - k) & I) == ZEPHYRUM;

        s->imum = y;
        y += altitudo * (durum
            ? (1.0f - pars_mollis) * pondera[k] / durorum
            : pars_mollis * pondera[k] / mollium);
        s->summum    = k + I == numerus ? altitudo : y;
        s->durities  = _cogere(durum ? durities : durities_mollis, 0.0f,
            1.0f);
        s->mutatio   = durum ? mutatio : MUTATIO_MOLLIS;
    }
    _frontes_computare(strues, _cogere(cavum, 0.0f, altitudo));
    redde VERUM;
}

s32
strues_stratum (
    constans Strues* strues,
                f32  y)
{
    s32 k;

    si (!strues || strues->numerus == ZEPHYRUM)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < (s32)strues->numerus - I; k++)
    {
        si (y < strues->strata[k].summum)
        {
            redde k;
        }
    }
    redde k;
}

/* pars descensus in strato: 0 ad summum, 1 ad pedem */
interior f32
_pars (
    constans StruesStratum* s,
                       f32  y)
{
    redde _cogere((s->summum - y) / (s->summum - s->imum), 0.0f, 1.0f);
}

f32
strues_durities (
    constans Strues* strues,
                s32  index,
                f32  y)
{
    constans StruesStratum* s;

    si (!strues || index < ZEPHYRUM || index >= (s32)strues->numerus)
    {
        redde 0.0f;
    }
    s = &strues->strata[index];
    redde _cogere(s->durities + s->mutatio * (1.0f - _pars(s, y)), 0.0f,
        1.0f);
}

f32
strues_frons (
    constans Strues* strues,
                s32  index,
                f32  y)
{
    constans StruesStratum* s;

    si (!strues || index < ZEPHYRUM || index >= (s32)strues->numerus)
    {
        redde 0.0f;
    }
    s = &strues->strata[index];
    redde s->frons + _descensus(s, _pars(s, y));
}
