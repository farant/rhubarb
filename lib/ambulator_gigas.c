/* ambulator_gigas.c - vide ambulator_gigas.h */

#include "ambulator_gigas.h"
#include "constitutio_mores.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#define PI                 3.14159265f
#define SEMEN_GIGANTUM     0x60FE5
#define CELLA              64.0f
/* locus: medium planum, circulus proximus ambulabilis, rupes ultra */
#define DIRECTIONES        VIII
#define CLIVUS_MEDII       0.25f
#define CLIVUS_CIRCULI     0.45f
#define CIRCULUS           5.0f
#define RUPES_SPATIUM      13.0f
#define RUPIS_PONDUS       0.6f
#define SILVA_SUMMA        0.35f
/* acervus inter saxa sparsa paulum cedit */
#define CORPORIS_RADIUS    1.4f
#define CONATUS            XVII
#define VISUS_NULLUS       0.01f       /* pax: ne statim surgat */
#define CONSIDENDI_TEMPUS  2.0f
#define PRAEMIA            III         /* corda victori */

hic_manens constans ConstitutioMos MORES[] = {
    { "gigantes.pars", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorGigantesMores, pars),
      "0", "1", "0.05",
      "How many of the lonely rocky places have a golem; 0 is none" },
    { "gigantes.mora", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorGigantesMores, mora),
      "0", "600", "5",
      "Minutes until a beaten golem's place has one again" }
};

AmbulatorGigantesMores
ambulator_gigantes_mores_ordinarii (vacuum)
{
    AmbulatorGigantesMores m;

    m.pars  = 0.35f;
    m.mora  = 30.0f;
    redde m;
}

b32
ambulator_gigantes_constitutio_instituere (
               Constitutio* tabula,
    AmbulatorGigantesMores* mores,
          ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "gigantes", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

interior b32
_siccus (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z,
                       f32  supra)
{
    redde terrenum_altitudo(r, x, z)
        > terrenum_aqua_loci(r, x, z) + supra;
}

b32
ambulator_gigantis_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    i32 plani   = ZEPHYRUM;
    i32 rupes   = ZEPHYRUM;
    i32 k;

    si (   !_siccus(regio, x, z, 0.6f)
        || terrenum_silva(regio, x, z) >= SILVA_SUMMA
        || terrenum_formae_pondus(regio, x, z) > 0.0f
        || terrenum_clivus(regio, x, z) >= CLIVUS_MEDII)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < DIRECTIONES; k++)
    {
        f64 angulus  = (f64)k * 2.0 * (f64)PI / (f64)DIRECTIONES;
        f32 s        = (f32)sin(angulus);
        f32 c        = (f32)cos(angulus);
        f32 p_x      = x + CIRCULUS * s;
        f32 p_z      = z + CIRCULUS * c;

        si (   terrenum_clivus(regio, p_x, p_z) < CLIVUS_CIRCULI
            && _siccus(regio, p_x, p_z, 0.3f))
        {
            plani++;
        }
        si (terrenum_saxetum(regio, x + RUPES_SPATIUM * s,
            z + RUPES_SPATIUM * c) > RUPIS_PONDUS)
        {
            rupes++;
        }
    }
    redde plani + I >= DIRECTIONES && rupes >= II;
}

vacuum
ambulator_gigas_incipere (
    AmbulatorGigas* g,
               i64  semen)
{
    NidiMores m;

    memset(g, ZEPHYRUM, magnitudo(*g));
    m.latus   = CELLA;
    m.pars    = 0.0f;
    m.minima  = I;
    m.maxima  = I;
    m.mora    = 0.0f;
    nidi_incipere(&g->nidi, semen ^ SEMEN_GIGANTUM, &m);
}

interior f32
_distantia (
    f32 x,
    f32 z)
{
    redde (f32)sqrt((f64)(x * x + z * z));
}

interior b32
_ponere (
                     AmbulatorGigas* g,
                              Pugna* pugna,
    constans AmbulatorGigantisLocus* q,
                     constans Nidus* nidus)
{
    f64 aspectus = (f64)(nidus->x * 0.7f + nidus->z * 1.3f);
    i32 k;

    per (k = ZEPHYRUM; k < CONATUS; k++)
    {
        f64 angulus  = (f64)k * (f64)PI * 0.25;
        f32 radius   = k == ZEPHYRUM ? 0.0f
            : (k <= VIII ? 1.5f : 3.0f);
        f32 x        = nidus->x + radius * (f32)sin(angulus);
        f32 z        = nidus->z + radius * (f32)cos(angulus);

        si (!pugna_solum_aptum(q->solum, x, z, CORPORIS_RADIUS, NIHIL))
        {
            perge;
        }
        si (!gigas_ponere(&g->gigas, pugna, q->pugnae, q->gigantis, x,
            z, (f32)sin(aspectus), (f32)cos(aspectus)))
        {
            redde FALSUM;
        }
        g->gigas.visus        = AMBULATOR_GIGANTIS_VISUS;
        g->gigas.visus_finis  = AMBULATOR_GIGANTIS_FINIS;
        g->cella_x            = nidus->cella_x;
        g->cella_z            = nidus->cella_z;
        g->victus             = FALSUM;
        redde VERUM;
    }
    redde FALSUM;
}

vacuum
ambulator_gigas_quaerere (
                     AmbulatorGigas* g,
                              Pugna* pugna,
    constans AmbulatorGigantisLocus* q)
{
    constans PugnaAthleta* p = &pugna->athletae[ZEPHYRUM];
                    Nidus  nidi[II];
                      i32  numerus;
                      i32  k;

    si (g->gigas.adest)
    {
        constans PugnaCreatura* c = &pugna->creaturae[g->gigas.index];
                           f32  y;

        si (   _distantia(c->x - p->x, c->z - p->z) <= q->relictus
            && q->solum->terra.solum(q->solum->terra.contextus, c->x,
                   c->z, &y))
        {
            redde;
        }
        gigas_tollere(&g->gigas, pugna);
    }
    /* mos vivus est: pars minor eosdem locos partim relinquit */
    g->nidi.mores.pars  = q->gigantes->pars;
    g->nidi.mores.mora  = q->gigantes->mora * 60.0f;
    numerus = nidi_quaerere(&g->nidi, p->x, p->z, q->propior,
        q->ulterior, q->aptus, q->contextus, nidi, II);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (_ponere(g, pugna, q, &nidi[k]))
        {
            redde;
        }
    }
}

/* corda ante iacentem cadunt */
interior vacuum
_praemia_relinquere (
    constans AmbulatorGigas* g,
                      Pugna* pugna,
        constans PugnaMores* pugnae)
{
    constans PugnaCreatura* c        = &pugna->creaturae[g->gigas.index];
                       i32  residua  = PRAEMIA;
                       i32  k;

    per (k = ZEPHYRUM; k < PUGNA_DONA && residua > ZEPHYRUM; k++)
    {
        PugnaDonum* d = &pugna->dona[k];
               f32  latus;

        si (d->adest)
        {
            perge;
        }
        latus      = ((f32)residua - 2.0f) * 1.3f;
        d->x       = c->x + c->ante_x * 3.4f - c->ante_z * latus;
        d->z       = c->z + c->ante_z * 3.4f + c->ante_x * latus;
        d->y       = c->y;
        d->tempus  = pugnae->doni_tempus * 2.0f;
        d->adest   = pugna->terra == NIHIL || pugna->terra->solum(
            pugna->terra->contextus, d->x, d->z, &d->y);
        residua--;
    }
}

vacuum
ambulator_gigas_gradui (
          AmbulatorGigas* g,
                   Pugna* pugna,
     constans PugnaMores* pugnae,
     constans GigasMores* mores,
                     f32  dt)
{
    Gigas* i = &g->gigas;

    si (!i->adest)
    {
        redde;
    }
    si (pugna->pax > 0.0f && ambulator_gigas_vigilat(g))
    {
        /* persona iacet: desistit */
        i->actus   = GIGAS_DORMIT;
        i->tempus  = 0.0f;
        memset(i->saxa, ZEPHYRUM, magnitudo(i->saxa));
        memset(i->undae, ZEPHYRUM, magnitudo(i->undae));
    }
    i->visus = pugna->pax > 0.0f ? VISUS_NULLUS
        : AMBULATOR_GIGANTIS_VISUS;
    si (i->actus == GIGAS_DORMIT && i->vita < i->vita_summa)
    {
        i->vita    = i->vita_summa;
        i->gradus  = I;
    }
    gigas_curare(i, pugna, pugnae, mores, dt);
    si (i->cecidit && !g->victus)
    {
        g->victus = VERUM;
        nidi_vastare(&g->nidi, g->cella_x, g->cella_z);
        _praemia_relinquere(g, pugna, pugnae);
    }
}

vacuum
ambulator_gigas_tempus (
    AmbulatorGigas* g,
               f32  secundae)
{
    nidi_gradi(&g->nidi, secundae);
}

b32
ambulator_gigas_vigilat (
    constans AmbulatorGigas* g)
{
    redde g->gigas.adest && g->gigas.actus != GIGAS_DORMIT
        && g->gigas.actus != GIGAS_MORITUR;
}

b32
ambulator_gigas_agitur (
    constans AmbulatorGigas* g)
{
    si (!g->gigas.adest)
    {
        redde FALSUM;
    }
    si (g->gigas.actus == GIGAS_DORMIT)
    {
        redde g->gigas.tempus < CONSIDENDI_TEMPUS;
    }
    redde g->gigas.actus != GIGAS_MORITUR
        || g->gigas.tempus < GIGAS_MORITUR_TEMPUS + CONSIDENDI_TEMPUS;
}

vacuum
ambulator_gigas_purgare (
    AmbulatorGigas* g,
             Pugna* pugna)
{
    gigas_tollere(&g->gigas, pugna);
    g->victus = FALSUM;
}
