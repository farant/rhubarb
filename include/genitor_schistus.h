/*
 * genitor_schistus.h - genitor "schistus": scopulus schisti, ut
 * moles una ex volumine sculpta (familia schisti; forma sola, color
 * canus planus)
 *
 * Omnes fasciculi laminarum eandem inclinationem habent
 * (schistus.h). Quisque a pede sursum secundum laminam porrigitur
 * donec CULMEN scopuli aut POSTICUM (latus versus ascensum) attingit,
 * ibique fractus desinit; unde forma ex inclinatione sola nascitur:
 *
 *     plana (10)      tabulae et crepidines
 *     inclinata (35)  hinc clivus lenis (dorsum fasciculi summi),
 *                     illinc facies gradata finium fractorum
 *     ardua (65)      laminae stantes, crista serrata
 *
 *     I    fasciculi: iuncturis suis in tabulas secti, finibus
 *          inaequalibus; prope fines in folia pauca soluti
 *     II   commissurae apertae: aliquot inter fasciculos per totum
 *          scopulum hiant, sub superiore cavatae
 *     III  iuncturae apertae in singulis fasciculis
 *     IV   tempestas (parva: schistus acutus manet)
 *     V    undae lenes laminarum
 *
 * Mensurae in PEDIBUS, ut in documento. Origo: medium vestigii,
 * humus y = 0; reticulum infra humum apertum est. Semen locum in
 * petra et fracturas eligit; inclinatio semine non mutatur (petra
 * haerens tota eodem inclinatur). Tempus anni neglegitur.
 */

#ifndef GENITOR_SCHISTUS_H
#define GENITOR_SCHISTUS_H

/* <aedilis corpus="lib/genitor_schistus.c"/> */

#include "genitor.h"

constans Genitor*
genitor_schistus (vacuum);

#endif /* GENITOR_SCHISTUS_H */
