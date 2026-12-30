/* <aedilis corpus="lib/statua_copia.c"/> */
/* statua_copia.h - STATUA COMPACTA: copia statuae in memoria quam
 * minima
 *
 * Genitores et structores dum laborant multum allocant quod statua
 * finita non eget (reticula crescentia, partes intermediae). Qui
 * statuam diu servat eam in piscina laboris gignat, compactam in
 * piscinam suam copiet, laborem destruat. Copia eadem est ad octetum:
 * pictura non mutatur.
 *
 * Tota copia ALLOCATIO UNA est: piscina parva alveum accipit qui ei
 * soli sufficit.
 *
 * PIXELA COMMUNIA: imago quam statuae multae legunt (rupes tesserarum)
 * non copianda est: vocans pixela eius nominat, copia ea MUTUATUR.
 *
 * USUS:
 *   labor  = piscina_generare_dynamicum("labor", MMMMXCVI);
 *   statua = statua_copiare(genitor_gignere(g, &p, labor),
 *       NIHIL, ZEPHYRUM, piscina);
 *   piscina_destruere(labor);
 */

#ifndef STATUA_COPIA_H
#define STATUA_COPIA_H

#include "latina.h"
#include "piscina.h"
#include "statua.h"

/* octeti quos statua_copiare petit; ZEPHYRUM si NIHIL */
memoriae_index
statua_copiae_mensura (
        constans Statua* statua,
    constans i8* constans* communia,
                       i32 communium);

/* copia: nihil in fontem monstrat praeter pixela in @communia
 * (@communium numerus; NIHIL licet). NIHIL si fons NIHIL est aut
 * memoria deficit */
Statua*
statua_copiare (
        constans Statua* statua,
    constans i8* constans* communia,
                       i32 communium,
                  Piscina* piscina);

#endif /* STATUA_COPIA_H */
