/* ambulator_gigas.c - vide ambulator_gigas.h */

#include "ambulator_gigas.h"
#include "constitutio_mores.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#define PI                 3.14159265f
#define SEMEN_GIGANTUM     0x60FE5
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
/* quantum tremoris post gradum manet, et ubi desinit */
#define TREMORIS_RESIDUUM  0.93f
#define TREMORIS_FINIS     30.0f
#define FINIS_ULTIMUS      68.0f       /* intra q->relictus */
#define PRAEMIA            III         /* corda victori */

hic_manens constans ConstitutioMos MORES[] = {
    { "gigantes.pars", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorGigantesMores, pars),
      "0", "1", "0.05",
      "How many of the lonely rocky places have a golem; 0 is none" },
    { "gigantes.mora", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorGigantesMores, mora),
      "0", "600", "5",
      "Minutes until a beaten golem's place has one again" },
    { "gigantes.moles", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorGigantesMores, moles),
      "0.5", "3", "0.1",
      "Size of the golems; 1 is the size of the dungeon boss" },
    { "gigantes.recessus", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorGigantesMores, recessus),
      "1", "3", "0.1",
      "Camera distance while a golem is awake is multiplied by this" },
    { "gigantes.suspectus", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorGigantesMores, suspectus),
      "0", "25", "1",
      "Degrees the camera looks further up while a golem is awake" },
    { "gigantes.quassatio", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorGigantesMores, quassatio),
      "0", "2", "0.1",
      "How much a golem's blows shake the camera; 0 is not at all" }
};

AmbulatorGigantesMores
ambulator_gigantes_mores_ordinarii (vacuum)
{
    AmbulatorGigantesMores m;

    m.pars       = 0.35f;
    m.mora       = 30.0f;
    m.moles      = 2.0f;
    m.recessus   = 1.9f;
    m.suspectus  = 10.0f;
    m.quassatio  = 1.0f;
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

i32
ambulator_gigantis_locum_aestimare (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    i32 plani = ZEPHYRUM;
    i32 rupes = ZEPHYRUM;
    i32 k;

    si (   !_siccus(regio, x, z, 0.6f)
        || terrenum_silva(regio, x, z)  >= SILVA_SUMMA
        || terrenum_formae_pondus(regio, x, z) > 0.0f
        || terrenum_clivus(regio, x, z) >= CLIVUS_MEDII
        || !terrenum_sedes_vacat(regio, x, z, CIRCULUS))
    {
        redde ZEPHYRUM;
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
    redde plani + I >= DIRECTIONES && rupes >= II ? rupes : ZEPHYRUM;
}

b32
ambulator_gigantis_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z)
{
    redde terrenum_sedes_licet(regio, TERRENUM_SEDES_GIGAS,
            (s32)floor((f64)(x / AMBULATOR_GIGANTIS_CELLA)),
            (s32)floor((f64)(z / AMBULATOR_GIGANTIS_CELLA)))
        && ambulator_gigantis_locum_aestimare(regio, x, z)
            > ZEPHYRUM;
}

vacuum
ambulator_gigas_incipere (
    AmbulatorGigas* g,
               i64  semen)
{
    NidiMores m;

    memset(g, ZEPHYRUM, magnitudo(*g));
    m.latus   = AMBULATOR_GIGANTIS_CELLA;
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

vacuum
ambulator_gigantis_mores_ponere (
                     AmbulatorGigas* g,
                constans GigasMores* gigantis,
    constans AmbulatorGigantesMores* gigantes)
{
    gigas_mores_augere(gigantis, gigantes->moles, &g->mores);
}

f32
ambulator_gigantis_spatium (
    constans AmbulatorGigas* g,
                        f32  basis)
{
    redde basis * (1.0f + g->mores.moles) * 0.5f;
}

interior vacuum
_visum_ponere (
    AmbulatorGigas* g,
               b32  ictus)
{
    f32 finis = ambulator_gigantis_spatium(g, AMBULATOR_GIGANTIS_FINIS);

    g->gigas.visus = ambulator_gigantis_spatium(g,
        AMBULATOR_GIGANTIS_VISUS);
    /* procul ictus excitatur, nec impune dormit */
    si (ictus)
    {
        g->gigas.visus = FINIS_ULTIMUS;
    }
    /* ante desistit quam tollitur */
    g->gigas.visus_finis = finis < FINIS_ULTIMUS ? finis
        : FINIS_ULTIMUS;
}

/* quantum quisque eventus oculum iuxta stantem quatiat, unitates */
hic_manens constans structura {
    GigasEventusGenus genus;
                  f32 vis;
} QUASSUS[] = {
    { GIGAS_EVENTUS_RUGIT, 0.06f },
    { GIGAS_EVENTUS_PASSUS, 0.025f },
    { GIGAS_EVENTUS_FRANGITUR, 0.07f },
    { GIGAS_EVENTUS_QUATIT, 0.16f },
    { GIGAS_EVENTUS_GENUA, 0.10f },
    { GIGAS_EVENTUS_CADIT, 0.20f }
};

interior vacuum
_tremorem_curare (
           AmbulatorGigas* g,
    constans PugnaAthleta* p)
{
    i32 j;
    i32 k;

    g->tremor *= TREMORIS_RESIDUUM;
    per (k = ZEPHYRUM; k < g->gigas.eventuum; k++)
    {
        constans GigasEventus* e = &g->gigas.eventus[k];
                          f32  pars;

        pars = 1.0f - _distantia(e->x - p->x, e->z - p->z)
            / ambulator_gigantis_spatium(g, TREMORIS_FINIS);
        per (j = ZEPHYRUM; j < (i32)(magnitudo(QUASSUS)
            / magnitudo(QUASSUS[ZEPHYRUM])); j++)
        {
            f32 vis = QUASSUS[j].vis * g->mores.moles * pars;

            si (QUASSUS[j].genus == e->genus && vis > g->tremor)
            {
                g->tremor = vis;
            }
        }
    }
}

b32
ambulator_gigantis_oculum_gradui (
    AmbulatorGigas* g,
               f32  secundae)
{
    f32 prior = g->via;

    si (ambulator_gigas_vigilat(g))
    {
        g->via += secundae / AMBULATOR_RECESSUS_MORA;
    }
    alioquin
    {
        g->via -= secundae / AMBULATOR_REDITUS_MORA;
    }
    g->via = g->via < 0.0f ? 0.0f : (g->via > 1.0f ? 1.0f : g->via);
    si (!g->gigas.adest)
    {
        g->tremor = 0.0f;
    }
    redde g->via < prior || g->via > prior;
}

f32
ambulator_gigantis_recessus (
    constans AmbulatorGigas* g)
{
    redde g->via * g->via * (3.0f - 2.0f * g->via);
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
        f32 x = nidus->x + radius * (f32)sin(angulus);
        f32 z = nidus->z + radius * (f32)cos(angulus);

        si (!pugna_solum_aptum(q->solum, x, z,
            ambulator_gigantis_spatium(g, CORPORIS_RADIUS), NIHIL))
        {
            perge;
        }
        si (!gigas_ponere(&g->gigas, pugna, q->pugnae, q->gigantis, x,
            z, (f32)sin(aspectus), (f32)cos(aspectus)))
        {
            redde FALSUM;
        }
        _visum_ponere(g, FALSUM);
        g->cella_x  = nidus->cella_x;
        g->cella_z  = nidus->cella_z;
        g->victus   = FALSUM;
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
    g->nidi.mores.pars = q->gigantes->pars;
    g->nidi.mores.mora = q->gigantes->mora * 60.0f;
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
    constans PugnaCreatura* c =
        &pugna->creaturae[g->gigas.index];
                       i32 residua = PRAEMIA;
                       i32 k;

    per (k = ZEPHYRUM; k < PUGNA_DONA && residua > ZEPHYRUM; k++)
    {
        PugnaDonum* d = &pugna->dona[k];
               f32  latus;

        si (d->adest)
        {
            perge;
        }
        latus = ((f32)residua - 2.0f) * 1.3f * g->mores.moles;
        d->x = c->x + c->ante_x * 3.4f * g->mores.moles
            - c->ante_z * latus;
        d->z = c->z + c->ante_z * 3.4f * g->mores.moles
            + c->ante_x * latus;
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
    _visum_ponere(g, i->actus == GIGAS_DORMIT
        && pugna->creaturae[i->index].accepti > ZEPHYRUM);
    si (pugna->pax > 0.0f)
    {
        i->visus = VISUS_NULLUS;
    }
    si (i->actus == GIGAS_DORMIT && i->vita < i->vita_summa)
    {
        i->vita    = i->vita_summa;
        i->gradus  = I;
    }
    gigas_curare(i, pugna, pugnae, mores, dt);
    _tremorem_curare(g, &pugna->athletae[ZEPHYRUM]);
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
