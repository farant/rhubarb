/* harena_mores.h - MORES HARENAE: oculus et ornatus ludi (certamen
 * ipsum: pugna_mores.h), et nexus eorum in tabula communi "harena.*"
 */
#ifndef HARENA_MORES_H
#define HARENA_MORES_H

/* <aedilis corpus="lib/harena_mores.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "personae_ludi.h"

nomen structura {
    f32 oculi_altitudo;      /* mundi pars visa a summo ad imum */
    f32 oculi_campus;        /* angulus verticalis; angustus: paene
                              * sine perspectiva */
    f32 oculi_inclinatio;    /* gradus sub horizonte */
    f32 oculi_celeritas;     /* sequendi, per secundam */
    f32 oculi_sequela;       /* 0: conclavis medium, I: athleta */
    f32 quassatio;           /* 0: nulla; I ordinaria */
    f32 spora_altitudo;      /* athleta: 2 */
    f32 portata[PERSONAE_LUDI];
    b32 vestigium;           /* arcus teli */
    b32 candor;              /* percussa albescit */
    f32 elastica;            /* figura saltu tenditur, descensu
                              * premitur; 0: numquam */
    b32 admonitio;           /* limax ante ictum rubescit */
    s32 saltus_per;          /* hypogeum: ex solis tot unum a latere
                              * luditur (harena_saltus_solum_est);
                              * ZEPHYRUM: numquam */
    s32 carrus_per;          /* ex his tot unum in carro fossorio
                              * (harena_carrus_solum_est) */
    s32 vorago_per;          /* harena_vorago_solum_est */
    s32 bellum_per;          /* harena_bellum_solum_est */
    s32 furtum_per;          /* lusori cui bestiola est */
    s32 ludicrum_per;        /* cum voragine alternat */
    s32 circus_per;          /* ex solis a latere quae carrus relinquit
                              * (harena_circus_solum_est) */
    s32 turba_per;           /* harena_ordo: a secundo solo */
    s32 turba_puncta;        /* puncta artium impensa, minimum;
                              * 0: semper */
    s32 machinae;            /* centesimae ostiorum cum valvis */
    f32 musica;              /* 0: nulla; I ordinaria */
    s32 carri_illisus;       /* I .. III, harena_sonum_illisus_eligere */
} HarenaMores;

HarenaMores
harena_mores_ordinarii (vacuum);

/* modulum "harena" instituere et @mores (ordinarios) ligare */
b32
harena_mores_instituere (
         Constitutio* tabula,
         HarenaMores* mores,
    ConstitutioCausa* causa);

#endif /* HARENA_MORES_H */
