/* harena_merces.h - MERCES IN HYPOGEO: praeda, mercator, comites
 *
 * Peculium, praedam et comitatum cum solo hypogei iungit; regulae
 * eorum in modulis suis sunt. Pictura et textus alibi.
 *
 * COMMUNIA DUOBUS: nummi, res emptae, comites. Omnibus lapsis res
 * manent, nummorum pars perit.
 *
 * IN SOLIS A LATERE nihil horum agit: illa saltu solito probata sunt.
 *
 * EMPTIO: qui prope mercem stat et ictum NOVUM premit emit.
 *
 * USUS:
 *   ludus novus:   harena_merces_incipere(&m, nummi, semen);
 *   ante gradum:   harena_merces_ante(&m, &mores, &h, &pugna);
 *   post gradum:   harena_merces_post(&m, &mores, &h, &pugna,
 *                      &pugna_mores, voluntates, prior.athletae,
 *                      PUGNA_DT);
 */
#ifndef HARENA_MERCES_H
#define HARENA_MERCES_H

/* <aedilis corpus="lib/harena_merces.c"/> */

#include "latina.h"
#include "artes_praemium.h"
#include "asseclae.h"
#include "constitutio.h"
#include "harena_hypogeum.h"
#include "peculium.h"
#include "praeda.h"
#include "pugna.h"
#include "pugna_mores.h"

#define HARENA_MERCES_NULLA (-1)

nomen structura {
     PeculiumMores peculium;
       PraedaMores praeda;
     AsseclaeMores asseclae;
               s32 castra;       /* 0 .. 100: quotiens mercator adsit */
               s32 gigantis;     /* nummi ex gigante victo */
               s32 faucium;      /* 0 .. 100: quotiens dominus victus
                                  * PECULIUM_FAUCES relinquat */
} HarenaMercesMores;

nomen structura {
          Peculium peculium;
            Praeda praeda;
          Asseclae asseclae;
           Taberna taberna;
               i64 semen;
               s32 profunditas;  /* soli cui parata est; 0: nulli */
               b32 gigas;        /* praemium eius iam datum */
               i32 victi[ARTES_VICTI];  /* domini nondum praemiati:
                                  * harena_arbor_victos_curare */
               s32 cubiculum;    /* castrorum aut HYPOGEUM_ABEST */
               s32 ad_mercem;    /* prope quam quis stat; NULLA */
    PeculiumExitus emptio;       /* ultima, dum nuntius monstratur */
       PeculiumRes res;          /* eius */
               b32 sanus;        /* remedium integris negatum */
               f32 nuntii_tempus;
               s32 amissi;       /* casu ultimo, dum monstratur */
               s32 capti;        /* hoc gradu: sono */
               b32 emit;         /* hoc gradu: sono */
               b32 negat;        /* hoc gradu: sono */
} HarenaMerces;

HarenaMercesMores
harena_merces_mores_ordinarii (vacuum);

/* modulum "merces" instituere et @mores (ordinarios) ligare */
b32
harena_merces_mores_instituere (
          Constitutio* tabula,
    HarenaMercesMores* mores,
     ConstitutioCausa* causa);

vacuum
harena_merces_incipere (
    HarenaMerces* merces,
             s32  nummi,
             i64  semen);

/* auctus in athletas. Solo novo: praeda relicta perit, comites ad duces
 * veniunt, taberna impletur */
vacuum
harena_merces_ante (
                  HarenaMerces* merces,
    constans HarenaMercesMores* mores,
       constans HarenaHypogeum* h,
                         Pugna* pugna);

/* @priores: athletae ante gradum (bulla iam pressa non emit) */
vacuum
harena_merces_post (
                  HarenaMerces* merces,
    constans HarenaMercesMores* mores,
       constans HarenaHypogeum* h,
                         Pugna* pugna,
           constans PugnaMores* pugna_mores,
        constans PugnaVoluntas* voluntates,
         constans PugnaAthleta* priores,
                           f32  dt);

/* omnes ceciderunt et resurgunt */
vacuum
harena_merces_cadere (
                  HarenaMerces* merces,
    constans HarenaMercesMores* mores);

/* locus mercis in mundo */
vacuum
harena_merces_locus (
      constans HarenaMerces* merces,
    constans HarenaHypogeum* h,
                        i32  index,
                        f32* x,
                        f32* z);

#endif /* HARENA_MERCES_H */
