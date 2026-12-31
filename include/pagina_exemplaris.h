/* pagina_exemplaris.h - pagina exemplaris: lingua quaeque ex fonte suo
 *
 * Pagina ex directorio legitur: specimen.tsv (fons, directio, titulus,
 * textus) et fontes ibi nominati. Textus quisque quattuor
 * magnitudinibus pingitur.
 *
 * Directio: dextrorsum, sinistrorsum, aut verba. 'verba': linea una
 * colloquii, ubi {verbum|lectio|glossa} furigana supra et glossam infra
 * verbum ponit; glossa vacua = verbum nondum collectum.
 *
 * ORDO SIMPLEX, consulto: runa una = glypha una; linea sinistrorsum
 * tota invertitur. Neque conformatio neque bidi: strata sequentia
 * (project-specs/text-stack-visio.md) haec facient, et pagina haec
 * ostendet quid mutaverint.
 */

#ifndef PAGINA_EXEMPLARIS_H
#define PAGINA_EXEMPLARIS_H

/* <aedilis corpus="lib/pagina_exemplaris.c"/> */

#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"

/* Pagina in piscinam picta. FALSUM: causa (Anglice) nominat quid
 * defuerit. */
b32
pagina_exemplaris_pingere (
     constans character*  directorium,
                  Imago*  imago,
     constans character** causa,
                Piscina*  piscina);

#endif /* PAGINA_EXEMPLARIS_H */
