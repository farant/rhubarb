/*
 * genitor_latifolia.h - arbores latifoliae silvae divitis: "fagus",
 * "fraxinus", "tilia" (genitor.h). Tres genitores, machinatio et
 * parametra communia; quod speciem facit in tabula eius stat
 * (genitor_latifolia.c).
 *
 * FAGUS (Fagus grandifolia): cortex levis cinereus etiam in vetere;
 * rami fere plani, folia in TABULATIS. HIEME folia pallida cuprea
 * retinet, iuvenis plurima, vetus in ramis imis.
 *
 * FRAXINUS (Fraxinus americana): truncus altus rectus, cortex in
 * rhombos sulcatus; rami OPPOSITI, coma alta et rara; autumno extra
 * purpurea, intus flava, et prima nudatur.
 *
 * TILIA (Tilia americana): saepe TRUNCI PLURES ex pede uno; coma
 * densa ovalis, foliis magnis; autumno pallide flava.
 *
 * AETAS et APERTURA ut in genitor_acer.h. Truncus et rami per annum
 * IDEM sunt. Mensurae: unitates mundi (persona II alta); pes in
 * origine.
 */

#ifndef GENITOR_LATIFOLIA_H
#define GENITOR_LATIFOLIA_H

/* <aedilis corpus="lib/genitor_latifolia.c"/> */

#include "genitor.h"

/* quod aetas, apertura et scalae dant */
nomen structura {
    f32 altitudo;        /* apex comae */
    f32 radius_trunci;   /* ad pedem; plures trunci: omnium una */
    f32 coma_initium;    /* altitudo ramorum imorum */
    f32 coma_radius;
} GenitorLatifoliaMensurae;

constans Genitor*
genitor_fagus (vacuum);

constans Genitor*
genitor_fraxinus (vacuum);

constans Genitor*
genitor_tilia (vacuum);

/* CORYLUS (Corylus avellana): frutex, caules multi ex pede uno,
 * autumno flavus */
constans Genitor*
genitor_corylus (vacuum);

/* mensurae arboris ex petitione (genitor_acer_mensurae): truncus
 * solidus in tabula gressus. Argumentum NIHIL: nihil fit */
vacuum
genitor_fagus_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae);

vacuum
genitor_fraxinus_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae);

vacuum
genitor_tilia_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae);

#endif /* GENITOR_LATIFOLIA_H */
