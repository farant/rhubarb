/* turres.c - vide turres.h */

#include "turres.h"
#include <math.h>
#include <string.h>

#define MORA_VACUA    0.15f      /* nemo petitur: non quoque gradu
                                  * quaerit */
#define MORA_PRIMA    0.5f       /* post vigiliam */
#define PRAEVISIO     0.7f       /* pars motus hostis praevisa */

TurresMores
turres_mores_ordinarii (vacuum)
{
    TurresMores m;
    TurrisMores* t;

    memset(&m, ZEPHYRUM, magnitudo(m));
    t = &m.genera[TURRIS_SIMPLEX];
    t->forma = iactus_glandis();
    t->forma.campi[IACTUS_CELERITAS]  = 19.0f;
    t->forma.campi[IACTUS_GRAVITAS]   = 9.0f;
    t->forma.campi[IACTUS_PORTATA]    = 8.5f;
    t->forma.campi[IACTUS_AREA]       = 0.5f;
    t->forma.campi[IACTUS_DAMNUM]     = 1.0f;
    t->forma.campi[IACTUS_IMPULSUS]   = 2.0f;
    t->mora   = 0.7f;
    t->manus  = 1.45f;
    t = &m.genera[TURRIS_DISPLODENS];
    t->forma = iactus_glandis();
    t->forma.campi[IACTUS_CELERITAS]  = 9.0f;
    t->forma.campi[IACTUS_GRAVITAS]   = 15.0f;
    t->forma.campi[IACTUS_PORTATA]    = 10.0f;
    t->forma.campi[IACTUS_CORPUS]     = 0.24f;
    t->forma.campi[IACTUS_AREA]       = 2.4f;
    t->forma.campi[IACTUS_DAMNUM]     = 3.0f;
    t->forma.campi[IACTUS_IMPULSUS]   = 8.0f;
    t->forma.campi[IACTUS_SUBLATIO]   = 5.0f;
    t->mora   = 2.8f;
    t->manus  = 1.5f;
    redde m;
}

vacuum
turres_incipere (
    Turres* turres)
{
    memset(turres, ZEPHYRUM, magnitudo(*turres));
    missilia_incipere(&turres->missilia);
}

b32
turrim_addere (
         Turres* turres,
    TurrisGenus  genus,
            b32  vigil,
            f32  x,
            f32  y,
            f32  z)
{
    Turris* t;

    si (turres->numerus >= TURRES_MAXIMAE)
    {
        redde FALSUM;
    }
    t = &turres->singulae[turres->numerus++];
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->genus   = genus;
    t->vigil   = vigil;
    t->x       = x;
    t->y       = y;
    t->z       = z;
    t->ante_x  = 1.0f;
    t->iecit   = 10.0f;
    /* ne omnes simul iaciant */
    t->mora = MORA_PRIMA + 0.17f * (f32)turres->numerus;
    redde VERUM;
}

i32
turrim_excitare (
    Turres* turres,
       f32  x,
       f32  z,
       f32  distantia)
{
    i32 proxima  = PUGNA_NEMO;
    f32 minima   = distantia * distantia;
    i32 k;

    per (k = ZEPHYRUM; k < turres->numerus; k++)
    {
        constans Turris* t = &turres->singulae[k];
                    f32  d = (t->x - x) * (t->x - x)
                        + (t->z - z) * (t->z - z);

        si (!t->vigil && d < minima)
        {
            minima   = d;
            proxima  = k;
        }
    }
    si (proxima != PUGNA_NEMO)
    {
        turres->singulae[proxima].vigil    = VERUM;
        turres->singulae[proxima].vigilia  = 0.0f;
        turres->singulae[proxima].mora     = MORA_PRIMA;
    }
    redde proxima;
}

interior vacuum
_turrim_gradi (
                 Turres* turres,
                 Turris* t,
    constans TurrisMores* m,
         constans Pugna* pugna,
                    f32  dt)
{
    constans PugnaCreatura* c;
                       i32  meta;
                       f32  ad_x;
                       f32  ad_z;
                       f32  l;
                       f32  tempus;

    t->iecit += dt;
    si (!t->vigil)
    {
        redde;
    }
    t->vigilia  += dt;
    t->mora     -= dt;
    si (t->mora > 0.0f)
    {
        redde;
    }
    meta = missilia_hostem_quaerere(pugna, t->x, t->y, t->z,
        m->forma.campi[IACTUS_PORTATA], ZEPHYRUM);
    si (meta == PUGNA_NEMO)
    {
        t->mora = MORA_VACUA;
        redde;
    }
    c       = &pugna->creaturae[meta];
    ad_x    = c->x - t->x;
    ad_z    = c->z - t->z;
    l       = (f32)sqrt((f64)(ad_x * ad_x + ad_z * ad_z));
    tempus  = l / m->forma.campi[IACTUS_CELERITAS] * PRAEVISIO;
    ad_x    += c->vx * tempus;
    ad_z    += c->vz * tempus;
    l       = (f32)sqrt((f64)(ad_x * ad_x + ad_z * ad_z));
    si (l > 0.01f)
    {
        t->ante_x = ad_x / l;
        t->ante_z = ad_z / l;
    }
    t->mora = MORA_VACUA;
    si (missilia_iacere(&turres->missilia, &m->forma, ZEPHYRUM, t->x,
        t->y + m->manus, t->z, c->solum, ad_x, ad_z))
    {
        t->mora   = m->mora;
        t->iecit  = 0.0f;
    }
}

vacuum
turres_gradi (
                 Turres* turres,
    constans TurresMores* mores,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
                    f32  dt)
{
    i32 k;

    missilia_eventus_vacare(&turres->missilia);
    per (k = ZEPHYRUM; k < turres->numerus; k++)
    {
        Turris* t = &turres->singulae[k];

        _turrim_gradi(turres, t, &mores->genera[t->genus], pugna, dt);
    }
    missilia_gradi(&turres->missilia, pugna, pugnae, dt);
}

i32
turres_signatura (
    constans Turres* turres)
{
    i32 summa = missilia_signatura(&turres->missilia);
    i32 k;

    per (k = ZEPHYRUM; k < turres->numerus; k++)
    {
        constans Turris* t = &turres->singulae[k];
                    i32  bita;
                    f32  mora = t->mora + 0.0f;

        memcpy(&bita, &mora, magnitudo(bita));
        summa = (summa ^ bita) * 16777619u;
        summa = (summa ^ (t->vigil ? I : ZEPHYRUM)) * 16777619u;
    }
    redde summa;
}
