/* dicta_tabula.h - verba et dicta personarum ex plagulis TSV
 *
 *   verba:  id <TAB> glossa
 *   dicta:  linea notata (dictum.h) <TAB> sensus totius lineae
 *
 * Lineae vacuae et quae '#' incipiunt praetereuntur. Chordae in
 * plagulas ipsas indicant: octeti vivant dum tabula.
 */

#ifndef DICTA_TABULA_H
#define DICTA_TABULA_H

/* <aedilis corpus="lib/dicta_tabula.c"/> */

#include "latina.h"
#include "chorda.h"
#include "dictum.h"
#include "piscina.h"

nomen structura {
    chorda textus;
    chorda sensus;
} DictaLinea;

nomen structura {
    DictumVerbum* verba;          /* inventum: omnia FALSUM */
             i32  verborum;
      DictaLinea* lineae;
             i32  linearum;
} DictaTabula;

/* FALSUM: linea sine TAB (numerus eius, ab I, in *mala; dicta post
 * verba numerantur), aut memoria deest */
b32
dicta_tabulam_legere (
    DictaTabula* t,
         chorda  verba,
         chorda  dicta,
            i32* mala,
        Piscina* piscina);

/* index verbi; -I si deest */
s32
dicta_verbum_invenire (
    constans DictaTabula* t,
                  chorda  id);

/* verba inventa notare: "id,id,..." aut "all". FALSUM: id ignotum, in
 * *malum; priora notata manent */
b32
dicta_verba_discere (
           DictaTabula* t,
    constans character* indices,
                chorda* malum);

#endif /* DICTA_TABULA_H */
