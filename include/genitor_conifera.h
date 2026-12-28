/*
 * genitor_conifera.h - arbores coniferae: picea rubens, pinus
 * strobus et abies balsamea (genitor.h). Tres genitores, machinatio
 * communis (truncus, cortex, stipites mortui, tempora anni).
 *
 * PICEA RUBENS ("picea"): conus angustus et densus. Rami in ORDINIBUS
 * circa truncum; quisque ramus FRONS una est (lamina acuum crassa):
 * imae deorsum pendent apice sursum verso, summae ascendunt. Nucleus
 * obscurus truncum intra comam tegit. Cortex rufo-fuscus, squamis
 * parvis. Arbor silvae vetus ramos imos amisit (stipites mortui
 * manent); arbor campi comam fere ad humum tenet.
 *
 * PINUS STROBUS ("pinus"): arbor altissima. Rami in ordinibus RARIS,
 * fere plani, longi, apice sursum; acus in GLEBIS mollibus planis ad
 * fines ramorum, colore caeruleo-viridi: strata cum caelo inter ea.
 * Iuvenis conus regularis; vetus coma inaequalis, rami summi longi
 * in unam partem ("vexillum"). Cortex iuveni levis cinereo-viridis,
 * veteri in iuga lata obscura fissus.
 *
 * ABIES BALSAMEA ("abies"): conus rectus acutus, ordines crebri et
 * aequi, rami fere plani; acus obscurae paulum caeruleae; cortex
 * levis cinereus vesiculis resinae. Minor quam picea. Parametrum
 * VENTUS (0 .. 1) eam ad limitem arborum ducit: arbor humilis,
 * truncus inclinatus, rami in latere venti perempti ("vexillum"),
 * tapes ramorum longorum humi (sub nive tutus); vento summo tapes
 * fere solus, minor quam persona. Ventus ad +x flat: qui arborem
 * ponit eam gyrat.
 *
 * AETAS et APERTURA (0 .. 1) ut in genitor_acer.h: terra eas petit.
 *
 * TEMPORA: semper virentes. Ver acus novas clariores, hiems
 * obscuriores dat; pinus autumno paulum flavescit (acus veteres
 * cadunt). Forma per annum eadem; nix pictoris est.
 *
 * Mensurae: unitates mundi (persona II alta); pes in origine. Scala
 * ad betulam et acer relata, non vera.
 */

#ifndef GENITOR_CONIFERA_H
#define GENITOR_CONIFERA_H

/* <aedilis corpus="lib/genitor_conifera.c"/> */

#include "genitor.h"

/* quod aetas, apertura et scalae dant */
nomen structura {
    f32 altitudo;        /* apex */
    f32 radius_trunci;   /* ad pedem, sine radicibus */
    f32 coma_initium;    /* altitudo ramorum vivorum imorum */
    f32 coma_radius;     /* radius comae latissimae */
} GenitorConiferaMensurae;

constans Genitor*
genitor_picea (vacuum);

constans Genitor*
genitor_pinus (vacuum);

constans Genitor*
genitor_abies (vacuum);

/*
 * mensuras arboris ex petitione computare (truncus solidus in tabula
 * gressus, spatium inter arbores). Valores petitionis intra fines
 * esse debent (genitor_valorem_ponere eos cogit). Argumentum NIHIL:
 * nihil fit.
 */
vacuum
genitor_picea_mensurae (
        constans GenitorPetitio* petitio,
        GenitorConiferaMensurae* mensurae);

/* cum vento coma_radius tapetem tegit et coma_initium ad 0 it */
vacuum
genitor_abies_mensurae (
        constans GenitorPetitio* petitio,
        GenitorConiferaMensurae* mensurae);

vacuum
genitor_pinus_mensurae (
        constans GenitorPetitio* petitio,
        GenitorConiferaMensurae* mensurae);

#endif /* GENITOR_CONIFERA_H */
