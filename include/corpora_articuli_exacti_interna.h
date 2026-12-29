/*
 * corpora_articuli_exacti_interna.h - PRIVATUM: articuli coniuncti
 * simul et exacte soluti
 *
 * Iteratio vim per catenam uno articulo per iterationem fert: onus grave
 * in catena longa numquam pervenit. Hic aequationes omnium articulorum
 * qui corpora communia habent una matrix sunt (A = J M^-1 J^T) quae in
 * factores resolvitur (Cholesky). Matrix rara est: massa VI x VI pro
 * quoque pari articulorum qui corpus communicant. Ordo eliminandi:
 * articulus cui paucissimi vicini restant; itaque catena et arbor nihil
 * addunt, circulus massam unam per articulum.
 *
 * Duplex praecisio (f64) intus: ratio molis M et longitudo catenae in
 * f32 omnes numeros consumerent. Operationes solum + - * / sqrt, ergo
 * bita ubique eadem.
 *
 * REGULA: diagonalis paulum augetur (LENITAS), et impulsus summa eodem
 * minuitur. Circuli enim aequationes superfluas habent; sic vires eorum
 * finitae manent nec cumulantur.
 *
 * COPIA: complexus cuius massae EXACTI_MASSAE per articulum excedunt
 * (multi articuli in uno corpore, retia densa) hic non solvitur.
 * Iudicium de quoque complexu per se fit: a partibus et filis non
 * pendet.
 */

#ifndef CORPORA_ARTICULI_EXACTI_INTERNA_H
#define CORPORA_ARTICULI_EXACTI_INTERNA_H

/* <aedilis corpus="lib/corpora_articuli_exacti.c"/> */

#include "latina.h"
#include "corpora_mobile_genus_interna.h"
#include "stereometria.h"

#define EXACTI_ORDINES       VI
#define EXACTI_MASSAE        VI

/* aequationes unius articuli. Directiones inter se rectae et unius
 * longitudinis: impulsus x ordinis: -x vis in a, +x vis in b in
 * brachiis, et momentum */
nomen structura {
                Mobile* a;
                Mobile* b;
    StereometriaVector  brachium_a;
    StereometriaVector  brachium_b;
    StereometriaVector  vis[EXACTI_ORDINES];
    StereometriaVector  momentum[EXACTI_ORDINES];
                   f64  dextra[EXACTI_ORDINES];   /* velocitas tollenda;
                                                     post solvere:
                                                     impulsus */
                   f64 summa[EXACTI_ORDINES];    /* impulsus iam dati */
                   f64 responsa[EXACTI_ORDINES]; /* vocantis */
                   i32 ordines;
                   i32 articulus;                /* vocantis */
                   i32 initium;                  /* complexus in
                                                     sedibus */
                   i32 finis;
                   i32 turbatus;                 /* vocantis */
                   i32 exclusus;                 /* complexus nimis
                                                     densus */
} ExactusNodus;

nomen structura ExactusStatus ExactusStatus;
nomen structura ExactaMassa ExactaMassa;
nomen structura ExactusVicinus ExactusVicinus;

nomen structura {
      ExactusNodus* nodi;       /* vocans implet */
               i32  numerus;
     ExactusStatus* status;
       ExactaMassa* massae;
    ExactusVicinus* vicini;
    ExactusVicinus* columnae;
               i32* sedes;      /* ordo, deinde corpora */
               i32  massarum;
               i32  soluti;
               i32  parium;
} ExactiOpus;

memoriae_index
corpora_exacti_magnitudo (
    i32 articulorum);

/* loca distribuit; deinde vocans nodos implet */
ExactiOpus
corpora_exacti_creare (
    vacuum* memoria,
       i32  articulorum);

/* semel per gradum: complexus et ordo. Nodi a, b et ordines habent;
 * corpus cuius moles_inversa ZEPHYRUM est stat */
vacuum
corpora_exacti_ordinare (
    ExactiOpus* opus);

/* quotiens geometria mutata est: matrix et factores eius */
vacuum
corpora_exacti_resolvere (
    ExactiOpus* opus);

/* dextra (velocitas) -> impulsus qui eam tollunt, complexus unius aut
 * plurium: sedes ab @initio usque ad @finem */
vacuum
corpora_exacti_solvere (
    ExactiOpus* opus,
           i32  initium,
           i32  finis);

#endif /* CORPORA_ARTICULI_EXACTI_INTERNA_H */
