/* ambulator_charta.c - vide ambulator_charta.h */

#include "ambulator_charta.h"
#include "fenestra_tempus.h"
#include <stdio.h>
#include <string.h>

vacuum
ambulator_chartam_parare (
    AmbulatorCharta* a,
                s32  gradus,
                s32  semen,
                s32  latus,
                s32  clavis)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->gradus  = gradus;
    a->semen   = semen;
    a->latus   = latus;
    a->clavis  = clavis;
    a->parata  = VERUM;
}

b32
ambulator_chartam_curare (
           AmbulatorCharta* a,
                   Piscina* piscina,
                  Opifices* opifices,
    constans TerrenumRegio* regio,
    constans OrbisTerrenum* orbis,
                       f32  x,
                       f32  z,
                       b32  adest)
{
    i64 ante;
    f64 ms;
    b32 nova;

    si (   a->gradus <= ZEPHYRUM || a->defecit || !opifices || !orbis
        || !regio)
    {
        redde FALSUM;
    }
    ante = fenestra_tempus_obtinere_pulsus();
    si (!a->viva)
    {
        ChartaFons fons;

        memset(&fons, ZEPHYRUM, magnitudo(fons));
        fons.regio = regio;
        fons.orbis = orbis;
        fons.semen = a->semen;
        fons.latus = a->latus;
        a->viva     = charta_vivam_creare(piscina, opifices, &fons,
            a->gradus);
        si (!a->viva)
        {
            a->defecit = VERUM;
            fprintf(stderr, "ambulator: charta insulae deest\n");
            redde FALSUM;
        }
        charta_vivae_notitiam_ponere(a->viva, &a->prima);
    }
    si (adest)
    {
        a->locus_notus  = VERUM;
        a->x            = x;
        a->z            = z;
    }
    /* locus nondum notus: extra insulam, ubi nihil videtur */
    nova  = charta_vivam_curare(a->viva, a->locus_notus ? a->x : 1.0e7f,
        a->locus_notus ? a->z : 1.0e7f);
    ms    = (f64)(fenestra_tempus_obtinere_pulsus() - ante) * 1000.0
        / fenestra_tempus_obtinere_frequentiam();
    a->quadra++;
    a->ms_summa    += ms;
    a->ms_maximum  = ms > a->ms_maximum ? ms : a->ms_maximum;
    a->tarda       += ms > 0.5;
    redde nova;
}

b32
ambulator_charta_potest (
    constans AmbulatorCharta* a)
{
    redde a->gradus > ZEPHYRUM && !a->defecit;
}

vacuum
ambulator_chartam_reddere (
           AmbulatorCharta* a,
    constans ChartaMemoria* m)
{
    (vacuum)charta_memoriam_reddere(m, a->semen, a->clavis, &a->prima);
    a->locus_notus = FALSUM;
    si (a->viva)
    {
        charta_vivae_notitiam_ponere(a->viva, &a->prima);
    }
}

vacuum
ambulator_chartam_condere (
    constans AmbulatorCharta* a,
               ChartaMemoria* m)
{
    si (a->parata)
    {
        charta_memoriam_condere(m, a->viva
            ? charta_vivae_notitia(a->viva) : &a->prima, a->semen,
            a->clavis);
    }
}

vacuum
ambulator_chartam_claudere (
    AmbulatorCharta* a)
{
    ChartaVivaNumeri n;

    si (!a->viva)
    {
        redde;
    }
    charta_vivae_numeri(a->viva, &n);
    imprimere("ambulator: charta insulae: %s, silvae %u, tesserae"
        " pictae %u, debitae %u, fractae %u; filum ludi: quadra %u, medium"
        " %.4f ms, maximum %.3f ms, supra 0.5 ms %u\n",
        n.parata ? "parata" : "nondum parata",
        (insignatus integer)n.silvarum,
        (insignatus integer)n.tesserarum,
        (insignatus integer)n.debitae,
        (insignatus integer)n.defecerunt,
        (insignatus integer)a->quadra,
        a->quadra > ZEPHYRUM ? a->ms_summa / (f64)a->quadra : 0.0,
        a->ms_maximum, (insignatus integer)a->tarda);
    /* servatum post chartam clauditur: noscit quid notum fuerit */
    a->prima = *charta_vivae_notitia(a->viva);
    charta_vivam_destruere(a->viva);
    a->viva = NIHIL;
}
