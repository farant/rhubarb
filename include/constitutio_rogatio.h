/*
 * constitutio_rogatio.h - tabula communis per rogationes textuales
 * lecta: verba tria, ludo cuique eadem
 *
 *   valores [PRAEFIXUM]   "nomen = valor" per lineam
 *   valor NOMEN           valor, praestitutus, fines, descriptio
 *   explica NOMEN         quae strata quid dicant, '*' ante victorem
 *
 * Solum LEGUNT. Portus (rogationes.h) ea ludo sine opere eius addit.
 *
 * USUS:
 *   character responsum[4096];
 *   si (constitutio_rogationi_respondere(tabula, "valor aura.vis",
 *       responsum, magnitudo(responsum)))
 *       responsum mittere
 */

#ifndef CONSTITUTIO_ROGATIO_H
#define CONSTITUTIO_ROGATIO_H

/* <aedilis corpus="lib/constitutio_rogatio.c"/> */

#include "latina.h"
#include "constitutio.h"

/* formae verborum, pro indice auxilii */
#define CONSTITUTIO_ROGATIO_FORMAE \
    "valores [PRAEFIXUM], valor NOMEN, explica NOMEN"

/* Rogationi respondere. FALSUM si verbum alienum est aut tabula NIHIL
 * (responsum non tactum). Responsum nimis longum ad lineam integram
 * secatur, et linea ultima dicit quot lineae desint. @capacitas
 * saltem CONSTITUTIO_CAUSA_MENSURA + XVI */
b32
constitutio_rogationi_respondere (
            Constitutio* tabula,
     constans character* linea,
              character* responsum,
                    i32  capacitas);

#endif /* CONSTITUTIO_ROGATIO_H */
