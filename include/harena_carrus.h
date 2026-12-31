/* harena_carrus.h - SOLUM IN CARRO: solum hypogei quod in carro
 * fossorio percurritur, uno aut duobus lusoribus
 *
 * Leges motus et via in harena_carrus_campus.h; hic vitae, lucernae,
 * glandes, socii. Ut in harena_saltus.h pugna_gradi non vocatur: Pugna
 * vitas fert, et pictura ac soni ex ea legunt.
 *
 * CASUS: vita una. SAXUM aut STALACTITES: vita una, carrus pergit et
 * paulisper tutus est. Solus a LUCERNA ultima redit.
 * DUO: quisque carrum suum habet, secundus INTERVALLO post primum. Qui
 * cecidit iuxta alterum in ferro redit; qui vitas perdidit, cum alter
 * lucernam proximam attigerit. Ambo sine vita (aut solus):
 * PUGNA_PERDITA, et vocans harena_carrus_resurgere vocat.
 *
 * VIA TRIPLEX (harena_semitae.h): oculus post carrum it; x voluntatis
 * ferrum mutat, z negativum quoque salit, z positivum aut fuga demittit.
 * Quisque lusor suum latus regit.
 *
 * GLANDES communes sunt; vocans captas gradus cuiusque legit et in
 * peculium ponit. Semel capta numquam redit.
 */
#ifndef HARENA_CARRUS_H
#define HARENA_CARRUS_H

/* <aedilis corpus="lib/harena_carrus.c"/> */

#include "latina.h"
#include "harena_carrus_campus.h"
#include "piscina.h"
#include "pugna.h"

#define HARENA_CARRUS_FINIS  XLVIII      /* gradus post metam */
#define HARENA_CARRUS_SEDES  0.55f       /* pedes supra rotas */
#define HARENA_CARRUS_AMPLITUDO 1.9f     /* oculi summa, in ferro */

/* cor rarum est, laesis frequentius: paulo antequam videatur, semel
 * decernitur */
nomen enumeratio {
    HARENA_COR_IGNOTUM = ZEPHYRUM,
    HARENA_COR_ABEST,
    HARENA_COR_NATAT,
    HARENA_COR_CAPTUM
} HarenaCordisStatus;

nomen structura {
    HarenaCarrusCampus campus;
    HarenaCarrusCorpus corpora[PUGNA_ATHLETAE];
   HarenaSemitaeCorpus latera[PUGNA_ATHLETAE];
                   i32 quies[PUGNA_ATHLETAE];   /* gradus ante reditum */
                   b32 abest[PUGNA_ATHLETAE];   /* extra viam: non
                                                 * pingitur; secundus
                                                 * ubi unus ludit */
                      s32 profunditas;
                      i32 statio;
                      b32 captae[HARENA_CARRUS_GLANDES];
                      i32 capti;        /* hoc gradu */
                      i32 summa;        /* in hoc solo */
       HarenaCordisStatus corda[HARENA_CARRUS_CORDA];
                      i32 sortes[HARENA_CARRUS_CORDA];   /* ex C */
                      i32 finis;        /* gradus post metam; ZEPHYRUM:
                                      * nondum */
                   f32 oculus_x;
                   f32 oculus_y;
                   f32 oculus_amplitudo;   /* I: solita; in montibus
                                            * ipsa crescit */
                   f32 oculus_z;           /* in via recta: vide
                                            * harena_semitarum_locus */
                   f32 conversio;          /* 0: a latere; 1: a tergo */
                   b32 labitur[PUGNA_ATHLETAE];   /* per hiatum
                                                   * semitae cadit */
                   f32 reditus;            /* post hunc casum: ante
                                            * partem ubi cecidit; 0: ad
                                            * lucernam */
} HarenaCarrus;

/* suntne ex solis a latere quaedam carri? quodque @per_carros-um eorum
 * (harena_saltus_solum_est); I: omnia, ZEPHYRUM: nullum */
b32
harena_carrus_solum_est (
    s32 per_sola,
    s32 per_carros,
    s32 profunditas);

/* viam gignit et probat, athletas in carros ponit; vitae manent.
 * FALSUM: nulla varietas probata est. @piscina: temporaria */
b32
harena_carrus_incipere (
            HarenaCarrus* carrus,
                   Pugna* pugna,
     constans PugnaMores* mores,
                     i64  semen,
                     s32  profunditas,
                 Piscina* piscina);

/* ad lucernam ante viam triplicem primam, aut statim ante partem
 * @genus: ut statim ludatur. FALSUM: nulla est */
b32
harena_carrus_ad_semitas (
            HarenaCarrus* carrus,
                   Pugna* pugna,
    HarenaSemitarumGenus  genus);

/* gradus unus; extra viam triplicem ex voluntatibus saltus solus
 * legitur */
vacuum
harena_carrus_gradi (
              HarenaCarrus* carrus,
                     Pugna* pugna,
       constans PugnaMores* mores,
    constans PugnaVoluntas* voluntates);

/* 0 .. 1: quam celeriter rotae @lusor-is in ferro volvantur; in aere,
 * ante cursum, extra viam 0. Legit tantum: pictura et sonus */
f32
harena_carrus_rotae (
    constans HarenaCarrus* carrus,
                      i32  lusor);

b32
harena_carrus_peractum (
    constans HarenaCarrus* carrus);

/* post PUGNA_PERDITA: a lucerna ultima, vitis plenis */
vacuum
harena_carrus_resurgere (
           HarenaCarrus* carrus,
                  Pugna* pugna,
    constans PugnaMores* mores);

vacuum
harena_carrus_socium_ponere (
           HarenaCarrus* carrus,
                  Pugna* pugna,
    constans PugnaMores* mores,
                    b32  adest);

/* via probata; post casum quoque valet */
PugnaVoluntas
harena_carrus_automaton (
    constans HarenaCarrus* carrus,
                      i32  athleta);

#endif /* HARENA_CARRUS_H */
