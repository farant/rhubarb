/* possessiones_discrimen.h - DISCRIMINA duarum possessionum: quid in
 * servato altero aliud sit
 *
 * Valor quisque qui differt semel nominatur, ut "peculium.nummi".
 * Chartae (quadrata sescenta et plura) numerum quadratorum
 * mutatorum solum dant.
 *
 * NIHIL OMITTITUR: si structurae octetis differunt nec ullus valor hic
 * notus differt, linea "aliud" datur. Campus novus possessionum ergo
 * clamat donec hic addatur.
 *
 * PURUM: plagulas non tangit; vide tools/servata_conferre.c.
 */
#ifndef POSSESSIONES_DISCRIMEN_H
#define POSSESSIONES_DISCRIMEN_H

/* <aedilis corpus="lib/possessiones_discrimen.c"/> */

#include "latina.h"
#include "possessiones.h"

/* valores ut textus; vivunt donec functio redeat */
nomen vacuum (*PossessionesDiscrimenFunctio) (
                vacuum* contextus,
    constans character* clavis,
    constans character* a,
    constans character* b);

/* Redde: quot discrimina; @functio NIHIL licet */
i32
possessiones_discernere (
            constans Possessiones* a,
            constans Possessiones* b,
     PossessionesDiscrimenFunctio  functio,
                           vacuum* contextus);

#endif /* POSSESSIONES_DISCRIMEN_H */
