/* caterva.c - vide caterva.h */

#include "caterva.h"
#include <math.h>
#include <string.h>

#define SERIES        77u
#define PRAEVISIO     3.0f       /* iter ante se quod petit */
#define FINIS         0.8f
#define SCALA_PARVA   0.62f
#define GRADUS_ALTUS  1.0f       /* qui altius stat non petitur */
#define INTERVALLUM   1.1f       /* inter socios globi */

CatervaMores
caterva_mores_ordinarii (vacuum)
{
    CatervaMores m;

    m.mora          = 1.2f;
    m.globus        = II;
    m.summa         = 44u;
    m.sporarum      = 0.4f;
    m.parvarum      = 0.4f;
    m.visus         = 3.2f;
    m.visus_finis   = 5.5f;
    m.limacis_mora  = 0.2f;
    redde m;
}

vacuum
caterva_incipere (
    Caterva* caterva,
        i64  semen)
{
    memset(caterva, ZEPHYRUM, magnitudo(*caterva));
    sors_seminare(&caterva->sors, semen, SERIES);
}

interior vacuum
_nuntiare (
                Caterva* c,
    CatervaEventusGenus  genus,
                    f32  x,
                    f32  y,
                    f32  z)
{
    si (c->eventuum < CATERVA_EVENTUS)
    {
        c->eventus[c->eventuum].genus  = genus;
        c->eventus[c->eventuum].x      = x;
        c->eventus[c->eventuum].y      = y;
        c->eventus[c->eventuum].z      = z;
        c->eventuum++;
    }
}

interior b32
_emittere (
                Caterva* caterva,
   constans CatervaMores* mores,
         constans Trames* tramites,
                    i32  trames,
                    f32  iter,
                  Pugna* pugna,
    constans PugnaMores* pugnae)
{
        f32 sors_generis  = sors_f32(&caterva->sors);
        f32 sors_scalae   = sors_f32(&caterva->sors);
        f32 latus         = sors_f32(&caterva->sors) * 1.6f - 0.8f;
        b32 spora         = sors_generis < mores->sporarum;
    PugnaCreatura* c;
        f32 x;
        f32 z;
        i32 k;

    trames_locus(&tramites[trames], iter, latus, &x, &z);
    k = pugna_creaturam_addere(pugna, pugnae, spora ? PUGNA_SPORA
        : PUGNA_LIMAX, spora ? PUGNA_SPORAE_SCALA : sors_scalae
        < mores->parvarum ? SCALA_PARVA : 1.0f, x, z);
    si (k == PUGNA_NEMO)
    {
        redde FALSUM;
    }
    c                            = &pugna->creaturae[k];
    c->irata                     = spora;
    c->ducitur                   = VERUM;
    c->dux_x                     = x;
    c->dux_z                     = z;
    caterva->socii[k].id         = c->id;
    caterva->socii[k].trames     = trames;
    caterva->socii[k].latus      = latus;
    caterva->emissae++;
    _nuntiare(caterva, CATERVA_EVENTUS_NASCITUR, c->x, c->y, c->z);
    redde VERUM;
}

vacuum
caterva_implere (
                 Caterva* caterva,
   constans CatervaMores* mores,
         constans Trames* tramites,
                     i32  tramitum,
                   Pugna* pugna,
     constans PugnaMores* pugnae,
                     i32  numerus,
                     f32  pars)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus && tramitum > ZEPHYRUM; k++)
    {
        i32 trames  = k % tramitum;
        f32 iter    = trames_longitudo(&tramites[trames]) * pars
            * ((f32)k + sors_f32(&caterva->sors)) / (f32)numerus;

        (vacuum)_emittere(caterva, mores, tramites, trames, iter, pugna,
            pugnae);
    }
    caterva->eventuum = ZEPHYRUM;
}

/* distantia athletae stantis proximi in eodem fere solo */
interior f32
_athleta_proximus (
            constans Pugna* p,
    constans PugnaCreatura* c)
{
    f32 minima = 1.0e6f;
    i32 k;

    per (k = ZEPHYRUM; k < p->athletarum; k++)
    {
        constans PugnaAthleta* a    = &p->athletae[k];
                          f32  d_x  = a->x - c->x;
                          f32  d_z  = a->z - c->z;
                          f32  d_y  = a->solum - c->solum;
                          f32  d;

        si (   a->actus == PUGNA_IACET || d_y > GRADUS_ALTUS
            || d_y < -GRADUS_ALTUS)
        {
            perge;
        }
        d = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
        minima = d < minima ? d : minima;
    }
    redde minima;
}

/* FALSUM: e campo sublata */
interior b32
_ducere (
                 Caterva* caterva,
   constans CatervaMores* mores,
         constans Trames* tramites,
                     i32  tramitum,
         constans Pugna* pugna,
          PugnaCreatura* c,
          CatervaSocius* s)
{
    constans Trames* t;
                f32  d_x   = caterva->escae_x - c->x;
                f32  d_z   = caterva->escae_z - c->z;
                f32  ad_escam;
                f32  iter;

    si (s->id != c->id)
    {
        /* filia limacis, aut quam vocans addidit */
        s->id     = c->id;
        s->latus  = sors_f32(&caterva->sors) * 1.6f - 0.8f;
    }
    s->trames  = trames_eligere(tramites, tramitum, c->x, c->z);
    t          = &tramites[s->trames];
    iter       = trames_proximum(t, c->x, c->z, NIHIL);
    si (c->motus == PUGNA_MORITUR || c->motus == PUGNA_PARTITUR)
    {
        redde VERUM;
    }
    si (iter > trames_longitudo(t) - FINIS)
    {
        caterva->transierunt++;
        _nuntiare(caterva, CATERVA_EVENTUS_TRANSIIT, c->x, c->y, c->z);
        redde FALSUM;
    }
    ad_escam = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    si (caterva->esca && ad_escam < caterva->escae_radius
        + 0.5f * c->scala)
    {
        caterva->impegerunt++;
        _nuntiare(caterva, CATERVA_EVENTUS_IMPINGIT, c->x, c->y, c->z);
        redde FALSUM;
    }
    c->visus        = mores->visus;
    c->visus_finis  = mores->visus_finis;
    si (_athleta_proximus(pugna, c) < (c->ducitur ? mores->visus
        : mores->visus_finis))
    {
        c->ducitur = FALSUM;
        redde VERUM;
    }
    c->ducitur = VERUM;
    si (caterva->esca && ad_escam < caterva->escae_visus)
    {
        c->dux_x = caterva->escae_x;
        c->dux_z = caterva->escae_z;
    }
    alioquin
    {
        trames_locus(t, iter + PRAEVISIO, s->latus, &c->dux_x,
            &c->dux_z);
    }
    si (   c->genus == PUGNA_LIMAX && c->motus == PUGNA_QUIESCIT
        && c->mora > mores->limacis_mora)
    {
        c->mora = mores->limacis_mora;
    }
    redde VERUM;
}

vacuum
caterva_gradi (
                 Caterva* caterva,
   constans CatervaMores* mores,
         constans Trames* tramites,
                     i32  tramitum,
                   Pugna* pugna,
     constans PugnaMores* pugnae,
                     f32  dt)
{
    i32 vivae;
    i32 k;

    caterva->eventuum = ZEPHYRUM;
    si (tramitum == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        PugnaCreatura* c = &pugna->creaturae[k];

        si (   c->adest && !c->dormit && !c->aliena
            && !_ducere(caterva, mores, tramites, tramitum, pugna, c,
                &caterva->socii[k]))
        {
            c->adest = FALSUM;
        }
    }
    caterva->mora -= dt;
    si (caterva->mora > 0.0f)
    {
        redde;
    }
    caterva->mora  = mores->mora;
    vivae          = pugna_vivae(pugna);
    per (k = ZEPHYRUM; k < mores->globus && vivae + k < mores->summa;
        k++)
    {
        (vacuum)_emittere(caterva, mores, tramites, caterva->proxima,
            (f32)k * INTERVALLUM, pugna, pugnae);
    }
    caterva->proxima = (caterva->proxima + I) % tramitum;
}
