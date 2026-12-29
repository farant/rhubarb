/* harena_saltus.h - SOLUM A LATERE: solum hypogei quod sicut saltator
 * luditur, uno aut duobus lusoribus
 *
 * Leges motus saltatoris ipsius sunt (saltator_ludus.h): lusor quisque
 * SaltatorLudus suum agit in campo communi, et vectores, qui ex numero
 * gradus pendent, ambobus iidem sunt. Pugna hic nihil movet: vitas
 * fert, et ex ea pictura et soni legunt - athletae et eventus quoque
 * gradu a nobis scribuntur, pugna_gradi non vocatur.
 *
 * CASUS aut spinae: vita una perit, lusor ad LUCERNAM ultimam redit.
 * Sine vita iacet ibi donec alter duas secundas prope stat. Ambo
 * iacentes (aut solus): exitus PUGNA_PERDITA, et vocans
 * harena_saltus_resurgere vocat: a lucerna eadem, vitis plenis.
 * DUO: oculus communis est et recedit; lucerna quam alter attingit
 * ambobus valet; qui ultra DISTANTIAM post alterum manet ad lucernam
 * sine damno fertur. Scalam unus attingere satis est.
 *
 * Structura copiari NON potest (campus intus monstratur).
 */
#ifndef HARENA_SALTUS_H
#define HARENA_SALTUS_H

/* <aedilis corpus="lib/harena_saltus.c"/> */

#include "latina.h"
#include "harena_saltus_campus.h"
#include "piscina.h"
#include "pugna.h"
#include "saltator_campus.h"
#include "saltator_ludus.h"

#define HARENA_SALTUS_DISTANTIA  24.0f
#define HARENA_SALTUS_FINIS      XXXVI     /* gradus post scalam */

/* suntne sola quaedam a latere? primum: II, inde quodque @per_sola; ubi
 * profunditas per III dividitur numquam (gigantis sola sunt). @per_sola
 * ZEPHYRUM aut minus: nullum */
b32
harena_saltus_solum_est (
    s32 per_sola,
    s32 profunditas);

nomen structura {
     SaltatorCampus campus;
      SaltatorLudus ludi[PUGNA_ATHLETAE];
    HarenaSaltusVia via;                /* probata, ab initio */
                s32 profunditas;
                i32 statio;             /* index rei: lucerna communis,
                                         * aut initium */
                i32 quies[PUGNA_ATHLETAE];   /* gradus sine motu */
                f32 gyrus[PUGNA_ATHLETAE];   /* -1 .. 1: quo spectat */
                i32 fugae_aeris[PUGNA_ATHLETAE];     /* ex quo solum
                                         * reliquit */
                f32 levatio;            /* secundae iuxta iacentem */
                i32 finis;              /* gradus post scalam tactam;
                                         * ZEPHYRUM: nondum */
                f32 oculus_x;
                f32 oculus_y;
                f32 residuum_x;         /* oculi a loco casus */
                f32 residuum_y;
                f32 recessus;           /* 0: distantia solita */
} HarenaSaltus;

/* campum gignit et probat, athletas pugnae ad initium ponit; vitae
 * manent, creaturae et dona tolluntur. FALSUM: nulla varietas probata
 * est (solum hoc praetermittendum). @piscina: temporaria intra
 * vocationem crescit et reficitur */
b32
harena_saltus_incipere (
            HarenaSaltus* saltus,
                   Pugna* pugna,
     constans PugnaMores* mores,
                     i64  semen,
                     s32  profunditas,
                 Piscina* piscina);

/* gradus unus. @voluntates: x dextrorsum, z deorsum (non directio
 * mundi obliqua). @dimidium: dimidia latitudo visa */
vacuum
harena_saltus_gradi (
              HarenaSaltus* saltus,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates,
                       f32  dimidium);

/* scala tacta est et mora peracta: solum proximum */
b32
harena_saltus_peractum (
    constans HarenaSaltus* saltus);

/* post PUGNA_PERDITA: a lucerna ultima, vitis plenis */
vacuum
harena_saltus_resurgere (
           HarenaSaltus* saltus,
                  Pugna* pugna,
    constans PugnaMores* mores);

/* lusor secundus iuxta primum accedit aut abit */
vacuum
harena_saltus_socium_ponere (
           HarenaSaltus* saltus,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  adest);

/* via probata iteratur; valet dum ab initio sine casu luditur */
PugnaVoluntas
harena_saltus_automaton (
    constans HarenaSaltus* saltus);

#endif /* HARENA_SALTUS_H */
