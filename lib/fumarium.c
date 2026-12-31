/* fumarium.c - fumus e fumariis; caput include/fumarium.h */

#include "fumarium.h"

#include <math.h>
#include <string.h>

/* ventus scaenae (flexio herbae) in celeritatem fumi: supra tecta, non
 * ad solum ut aspergo */
#define VENTUS_FUMI     4.5f
/* particulae per secundam ex igne pleno, et vita earum media */
#define COPIA           4.0f
#define VITA_MINIMA     7.0f
#define VITA_MAXIMA     12.0f
/* quantum nebula una tegat */
#define CANDOR          0.24f

interior ParticulaeRecepta
_receptum (vacuum)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus              = ZEPHYRUM;
    r.vita_minima        = VITA_MINIMA;
    r.vita_maxima        = VITA_MAXIMA;
    r.dispersio          = 0.10f;
    r.celeritas_minima   = 1.3f;
    r.celeritas_maxima   = 1.7f;
    r.radius             = 0.12f;
    r.gravitas           = -0.04f;
    r.resistentia        = 0.10f;
    r.venti_pondus       = 0.30f;
    r.mensura_initio     = 0.9f;
    r.mensura_summa      = 4.4f;
    r.mensura_fine       = 5.0f;
    r.summum             = 0.8f;
    r.mensurae_varietas  = 0.3f;
    r.gyrus              = 20.0f;
    redde r;
}

/* sors in [0, 1) */
interior f32
_sors (
    Fumarium* f)
{
    f->sors = f->sors * 1664525u + 1013904223u;
    redde (f32)(f->sors >> VIII) / 16777216.0f;
}

/* particulae per secundam quas fons ad spectatorem edit */
interior f32
_copia (
    constans FumariumFons* q,
                      f32  x,
                      f32  z)
{
    f32 d_x  = q->x - x;
    f32 d_z  = q->z - z;
    f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    f32 vis  = q->vis > 1.0f ? 1.0f : q->vis;

    si (!(vis > 0.0f) || d >= FUMARIUM_PROCUL)
    {
        redde 0.0f;
    }
    /* plena usque ad tres quartas, deinde ad nihil */
    d = 4.0f * (1.0f - d / FUMARIUM_PROCUL);
    redde COPIA * vis * (d > 1.0f ? 1.0f : d);
}

b32
fumarium_initiare (
    Fumarium* f,
     Piscina* piscina)
{
    memset(f, ZEPHYRUM, magnitudo(*f));
    si (!piscina)
    {
        redde FALSUM;
    }
    f->sors        = MMXXVII;
    f->particulae  = particulae_creare(piscina, FUMARIUM_MAXIMA,
        (i64)MMXXIX);
    redde f->particulae != NIHIL;
}

vacuum
fumarium_fontes_ponere (
                 Fumarium* f,
    constans FumariumFons* fontes,
                      i32  numerus)
{
    f->fontes   = fontes;
    f->fontium  = fontes ? numerus : ZEPHYRUM;
}

b32
fumarium_curare (
    Fumarium* f,
         f32  x,
         f32  z,
         f32  ventus,
         s64  ms)
{
    ParticulaeRecepta r         = _receptum();
                  f32 secundae  = (f32)ms / 1000.0f;
                  f32 vivae     = 0.0f;
                  f32 pars      = 1.0f;
                  f32 flatus[II];
                  i32 k;

    si (!f->particulae || ms <= ZEPHYRUM)
    {
        redde f->particulae
            && particulae_numerus(f->particulae) > ZEPHYRUM;
    }
    si (secundae > PARTICULAE_GRADUS_MAXIMUS)
    {
        secundae = PARTICULAE_GRADUS_MAXIMUS;
    }
    f->ardentes = ZEPHYRUM;
    per (k = ZEPHYRUM; k < f->fontium; k++)
    {
        f32 copia = _copia(&f->fontes[k], x, z);

        vivae        += copia * 0.5f * (VITA_MINIMA + VITA_MAXIMA);
        f->ardentes  += copia > 0.0f ? I : ZEPHYRUM;
    }
    /* decima pars libera manet: numerus vivarum circa medium errat */
    si (vivae > 0.9f * (f32)FUMARIUM_MAXIMA)
    {
        pars = 0.9f * (f32)FUMARIUM_MAXIMA / vivae;
    }
    per (k = ZEPHYRUM; k < f->fontium; k++)
    {
        constans FumariumFons* q = &f->fontes[k];
                          f32  copia = pars * secundae * _copia(q, x,
                              z);

        /* pars numeri fracta sorte solvitur */
        si (copia > 0.0f)
        {
            (vacuum)particulae_emittere(f->particulae, &r, q->x, q->y,
                q->z, (i32)(copia + _sors(f)), NIHIL);
        }
    }
    flatus[ZEPHYRUM]  = 0.8f * ventus * VENTUS_FUMI;
    flatus[I]         = 0.6f * ventus * VENTUS_FUMI;
    particulae_gradi(f->particulae, secundae, flatus, NIHIL, NIHIL);
    redde particulae_numerus(f->particulae) > ZEPHYRUM;
}

i32
fumarium_vapores (
       Fumarium* f,
    StatuaVapor* vapores,
            i32  capacitas)
{
    i32 numerus;
    i32 n        = ZEPHYRUM;
    i32 k;

    si (!f->particulae || !vapores)
    {
        redde ZEPHYRUM;
    }
    numerus = particulae_numerus(f->particulae);
    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
        ParticulaVisa v;
                  f32 candor;

        si (!particulae_legere(f->particulae, k, &v))
        {
            perge;
        }
        /* cito densus fit, deinde lente dissolvitur dum crescit */
        candor = v.aetas < 0.08f ? v.aetas / 0.08f
            : (1.0f - v.aetas) / 0.92f;
        vapores[n].x       = v.x;
        vapores[n].y       = v.y;
        vapores[n].z       = v.z;
        vapores[n].radius  = 0.5f * v.mensura;
        vapores[n].candor  = CANDOR * candor;
        n++;
    }
    f->picta = n;
    si (n > f->maxima)
    {
        f->maxima = n;
    }
    redde n;
}
