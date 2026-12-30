/* runae_linea.h - rupturae linearum (UAX #14, Unicode 15.1)
 *
 * Ubi linea rumpi POSSIT aut DEBEAT. Ubi rumpatur, dispositio decidit
 * (latitudines hic ignorantur).
 *
 * Purum: nulla allocatio, nullus status mutabilis, totale. Octeti
 * invalidi: U+FFFD quisque.
 *
 * NON HIC: Thai, Khmer, Lao, Birmanica (classis SA) dictionarium
 * poscunt; sine eo intra verbum non rumpuntur.
 */

#ifndef RUNAE_LINEA_H
#define RUNAE_LINEA_H

/* <aedilis corpus="lib/runae_linea.c"/> */

#include "latina.h"

nomen enumeratio {
    RUNAE_LINEA_NON = ZEPHYRUM,    /* hic non rumpitur */
    RUNAE_LINEA_LICET,
    RUNAE_LINEA_DEBET              /* post finem lineae scriptum */
} RunaeLineaRuptura;

/* kana parva et signum longum (ゃ, っ, ー) in initio lineae: STRICTA
 * vetat (libri; ordinaria Unicode), LAXA permittit (columnae angustae,
 * bullae) */
nomen enumeratio {
    RUNAE_LINEA_STRICTA = ZEPHYRUM,
    RUNAE_LINEA_LAXA
} RunaeLineaPolitica;

/* rupturae[k] = RunaeLineaRuptura ANTE octetum k; octeti intra runam et
 * octetus ZEPHYRUM semper NON. rupturae mensura octetorum tenet. Finis
 * textus implicitus est (LB3), non scribitur. */
vacuum
runae_linea_rupturae (
           constans i8* textus,
                   i32  mensura,
    RunaeLineaPolitica  politica,
                    i8* rupturae);

#endif /* RUNAE_LINEA_H */
