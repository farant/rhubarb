/* peculium.h - PECULIUM: nummi, res emptae, taberna mercatoris
 *
 * Regulae solae: neque pictura, neque locus, neque textus in
 * schirmo. Quis ubi stet, quando emat, vocans iudicat.
 *
 * NUMMI sunt glandes (peculium_nummi_titulus): alia pecunia ibi solum
 * mutatur.
 *
 * TABERNA tres res diversas offert, ex semine et profunditate. Res
 * quarum summa iam habetur non offertur; REMEDIUM semper superest,
 * ergo tres semper sunt.
 *
 * FORMAE bestiolae novam non dant, sed unam ex habitis mutant: primam
 * quae adhuc simplex est. Sine tali non offeruntur.
 *
 * AUCTUS lusorum omnium communes sunt: peculium_augere in quemque
 * athletam ante gradum quemque scribit (PugnaAthleta: fugae_additae,
 * saltus_additi, saltus_auctus, cursus_auctus). Sine rebus omnia 0.
 *
 * USUS:
 *   peculium_incipere(&p, ZEPHYRUM);
 *   peculium_tabernam_struere(&p, &mores, semen, profunditas, &t);
 *   exitus = peculium_emere(&p, &mores, &t, k);
 *   ante gradum: peculium_augere(&p, &mores, &pugna.athletae[j]);
 */
#ifndef PECULIUM_H
#define PECULIUM_H

/* <aedilis corpus="lib/peculium.c"/> */

#include "latina.h"
#include "asseclae.h"
#include "pugna.h"

#define PECULIUM_MERCES     3
#define PECULIUM_SUMMA      9999

nomen enumeratio {
    PECULIUM_CRYSTALLUS = ZEPHYRUM,  /* fuga addita */
    PECULIUM_CALIGAE,                /* saltus altior */
    PECULIUM_PINNA,                  /* saltus in aere */
    PECULIUM_CALCEI,                 /* cursus celerior */
    PECULIUM_ASSECLA,                /* bestiola quae sequitur */
    PECULIUM_SPINA,                  /* formae: asseclae.h */
    PECULIUM_BOLETUS,
    PECULIUM_FLOS,
    PECULIUM_FAUCES,                 /* quotiens per solum lusor quisque
                                      * fauces fieri possit */
    PECULIUM_REMEDIUM,               /* statim sanat, non servatur */
    PECULIUM_RES
} PeculiumRes;

nomen structura {
    s32 pretium[PECULIUM_RES];
    s32 maxima[PECULIUM_RES];        /* 0: numquam offertur */
    s32 pondus[PECULIUM_RES];        /* quotiens inter ceteras veniat */
    f32 caligarum_vis;               /* pars altitudinis addita */
    f32 calceorum_vis;               /* pars celeritatis, per par */
    s32 remedii_vita;
    f32 casus_pars;                  /* nummorum pars casu amissa */
} PeculiumMores;

nomen structura {
             s32 nummi;
             s32 res[PECULIUM_RES];
    AsseclaForma formae[ASSECLAE_MAXIMUS];   /* bestiolae cuiusque */
} Peculium;

nomen structura {
    PeculiumRes merx[PECULIUM_MERCES];
            b32 vendita[PECULIUM_MERCES];
} Taberna;

nomen enumeratio {
    PECULIUM_NIHIL_EMPTUM = ZEPHYRUM,
    PECULIUM_EMPTUM,
    PECULIUM_PAUPER,                 /* nummi non sufficiunt */
    PECULIUM_PLENUM                  /* summa iam habetur */
} PeculiumExitus;

PeculiumMores
peculium_mores_ordinarii (vacuum);

vacuum
peculium_incipere (
    Peculium* peculium,
         s32  nummi);

/* intra 0 .. PECULIUM_SUMMA */
vacuum
peculium_nummos_addere (
    Peculium* peculium,
         s32  nummi);

/* idem semen, eadem profunditas, eaedem res habitae: eadem taberna */
vacuum
peculium_tabernam_struere (
         constans Peculium* peculium,
    constans PeculiumMores* mores,
                       i64  semen,
                       s32  profunditas,
                   Taberna* taberna);

/* merx @index: nummi solvuntur, res additur, vendita notatur.
 * REMEDIUM vocans ipse adhibet; an quisquam laesus sit prior rogat */
PeculiumExitus
peculium_emere (
                  Peculium* peculium,
    constans PeculiumMores* mores,
                   Taberna* taberna,
                       i32  index);

/* res gratis inventa (dominus victus, cista). FALSUM: summa iam
 * habetur aut res non servatur; nihil mutatum */
b32
peculium_invenire (
                  Peculium* peculium,
    constans PeculiumMores* mores,
               PeculiumRes  res);

/* omnes ceciderunt: res manent, nummorum pars perit. Redde amissos */
s32
peculium_cadere (
                  Peculium* peculium,
    constans PeculiumMores* mores);

/* auctus in athletam; crystallus nova plena venit */
vacuum
peculium_augere (
         constans Peculium* peculium,
    constans PeculiumMores* mores,
              PugnaAthleta* athleta);

/* Anglice, lusori */
constans character*
peculium_titulus (
    PeculiumRes res);

constans character*
peculium_descriptio (
    PeculiumRes res);

/* "acorn", "acorns" */
constans character*
peculium_nummi_titulus (
    s32 numerus);

#endif /* PECULIUM_H */
