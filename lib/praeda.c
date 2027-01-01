/* praeda.c - vide praeda.h */

#include "praeda.h"
#include <math.h>
#include <string.h>

#define SERIES_PRAEDAE  0x9AEDAULL
#define GRAVITAS        22.0f
#define EXSILIT         6.0f
#define SPARGIT         2.2f
#define MORA_CAPIENDI   0.45f      /* prius conspicitur */
#define VOLAT           13.0f
#define CAPITUR         0.7f
#define RESILIT         0.4f
#define MEDIUM_CORPORIS 0.8f

PraedaMores
praeda_mores_ordinarii (vacuum)
{
    PraedaMores m;

    m.pars     = 0.6f;
    m.minimum  = I;
    m.maximum  = III;
    m.trahit   = 3.0f;
    redde m;
}

vacuum
praeda_incipere (
    Praeda* praeda,
       i64  semen)
{
    memset(praeda, ZEPHYRUM, magnitudo(*praeda));
    sors_seminare(&praeda->sors, semen, SERIES_PRAEDAE);
}

/* locus liber aut vetustissimus */
interior PraedaNummus*
_locus (
    Praeda* p)
{
    PraedaNummus* vetus = &p->nummi[ZEPHYRUM];
             i32  k;

    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        si (!p->nummi[k].adest)
        {
            redde &p->nummi[k];
        }
        si (p->nummi[k].tempus > vetus->tempus)
        {
            vetus = &p->nummi[k];
        }
    }
    redde vetus;
}

vacuum
praeda_spargere (
    Praeda* praeda,
       f32  x,
       f32  y,
       f32  z,
       s32  numerus)
{
    s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        PraedaNummus* n        = _locus(praeda);
                 f32  angulus  = sors_f32(&praeda->sors) * 6.2831853f;
                 f32  vis      = SPARGIT * (0.4f
                     + 0.6f * sors_f32(&praeda->sors));

        n->adest   = VERUM;
        n->x       = x;
        n->y       = y + 0.3f;
        n->z       = z;
        n->vx      = vis * (f32)cos((f64)angulus);
        n->vz      = vis * (f32)sin((f64)angulus);
        n->vy      = EXSILIT * (0.8f + 0.4f * sors_f32(&praeda->sors));
        n->solum   = y;
        n->tempus  = 0.0f;
    }
}

/* FALSUM: sub (x, z) aqua, hiatus aut praeceps */
interior b32
_solidum (
           constans Pugna* pugna,
    constans PraedaNummus* n)
{
    f32 y = n->solum;

    redde !pugna->terra
        || (pugna->terra->solum(pugna->terra->contextus, n->x, n->z,
               &y)
        && y >= n->solum - 2.0f && y <= n->solum + 2.0f);
}

/* solum sub (x, z); in hiatu solum prius manet */
interior f32
_solum (
           constans Pugna* pugna,
    constans PraedaNummus* n)
{
    f32 y = n->solum;

    si (!pugna->terra)
    {
        redde 0.0f;
    }
    si (   !pugna->terra->solum(pugna->terra->contextus, n->x, n->z, &y)
        || y < n->solum - 2.0f || y > n->solum + 2.0f)
    {
        redde n->solum;
    }
    redde y;
}

/* athleta stans proximus intra @trahit; NIHIL: nemo */
interior constans PugnaAthleta*
_captor (
           constans Pugna* pugna,
    constans PraedaNummus* n,
                      f32  trahit)
{
    constans PugnaAthleta* captor = NIHIL;
                      f32  minima = trahit * trahit;
                      i32  k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];
                          f32  x = a->x - n->x;
                          f32  y = a->y - n->y;
                          f32  z = a->z - n->z;
                          f32  d = x * x + y * y + z * z;

        si (a->actus != PUGNA_IACET && d < minima)
        {
            minima = d;
            captor = a;
        }
    }
    redde captor;
}

/* VERUM: captus */
interior b32
_nummum_gradi (
             PraedaNummus* n,
     constans PraedaMores* mores,
           constans Pugna* pugna,
                      f32  dt)
{
    constans PugnaAthleta* a = n->tempus < MORA_CAPIENDI ? NIHIL
        : _captor(pugna, n, mores->trahit);
                      f32 y;

    n->tempus += dt;
    si (a)
    {
        f32 ad_x = a->x - n->x;
        f32 ad_y = a->y + MEDIUM_CORPORIS - n->y;
        f32 ad_z = a->z - n->z;
        f32 l     = (f32)sqrt((f64)(ad_x * ad_x + ad_y * ad_y
            + ad_z * ad_z));
        f32 iter = VOLAT * dt;

        si (l <= CAPITUR + iter)
        {
            redde VERUM;
        }
        n->x   += ad_x / l * iter;
        n->y   += ad_y / l * iter;
        n->z   += ad_z / l * iter;
        n->vx  = 0.0f;
        n->vy  = 0.0f;
        n->vz  = 0.0f;
        redde FALSUM;
    }
    n->vy  -= GRAVITAS * dt;
    n->x   += n->vx * dt;
    n->y   += n->vy * dt;
    n->z   += n->vz * dt;
    si (!_solidum(pugna, n))
    {
        /* ab ora resilit, ne super aquam pendeat */
        n->x   -= n->vx * dt;
        n->z   -= n->vz * dt;
        n->vx  *= -0.5f;
        n->vz  *= -0.5f;
    }
    y         = _solum(pugna, n);
    n->solum  = y;
    si (n->y <= y)
    {
        n->y   = y;
        n->vy  = n->vy < -3.0f ? -n->vy * RESILIT : 0.0f;
        n->vx  *= 0.5f;
        n->vz  *= 0.5f;
    }
    redde FALSUM;
}

s32
praeda_gradi (
                  Praeda* praeda,
    constans PraedaMores* mores,
          constans Pugna* pugna,
                     f32  dt)
{
    s32 capti = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < pugna->eventuum; k++)
    {
        constans PugnaEventus* e = &pugna->eventus[k];

        si (   e->genus == PUGNA_EVENTUS_MORITUR
            && sors_f32(&praeda->sors) < mores->pars)
        {
            PraedaNummus n;

            memset(&n, ZEPHYRUM, magnitudo(n));
            n.x      = e->x;
            n.z      = e->z;
            n.solum  = e->y;
            praeda_spargere(praeda, e->x, _solum(pugna, &n), e->z,
                sors_inter(&praeda->sors, mores->minimum,
                    mores->maximum));
        }
    }
    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        si (   praeda->nummi[k].adest
            && _nummum_gradi(&praeda->nummi[k], mores, pugna, dt))
        {
            praeda->nummi[k].adest = FALSUM;
            capti++;
        }
    }
    redde capti;
}

i32
praeda_numerus (
    constans Praeda* praeda)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        numerus += praeda->nummi[k].adest ? I : ZEPHYRUM;
    }
    redde numerus;
}

b32
praeda_volantem_legere (
    constans Praeda* praeda,
                f32  x,
                f32  y,
                f32  z,
                f32  radius,
                f32* locus)
{
    f32 minima    = radius * radius;
    b32 inventus  = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        constans PraedaNummus* n = &praeda->nummi[k];
                          f32  d;

        si (!n->adest || n->tempus < MORA_CAPIENDI)
        {
            perge;
        }
        d = (n->x - x) * (n->x - x) + (n->y - y) * (n->y - y)
            + (n->z - z) * (n->z - z);
        si (d < minima)
        {
            minima           = d;
            inventus         = VERUM;
            locus[ZEPHYRUM]  = n->x;
            locus[I]         = n->y;
            locus[II]        = n->z;
        }
    }
    redde inventus;
}
