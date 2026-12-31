/* pictura_qualitas.h - qualitas picturae ex textu
 *
 * Ludi eandem optionem accipiunt (-qualitas TEXTUS): verba per comma
 * separata, a pictura plena incipientia.
 *
 *   scala=0.5          latus picturae ante amplificationem (0.1 .. 1)
 *   umbrae=1024        latus tabulae umbrarum (0: nullae umbrae)
 *   umbrarum-ratio=0.5 distantia umbrarum minuitur
 *   textura=128        texturae maiores ad hoc latus minuuntur
 *   parva=0.01         res minores (pars dimidiae altitudinis) absunt
 *   umbra-parva=0.02   umbrae earum absunt
 *   sine-acie          acies visus numquam
 *   sine-tabulis       relevum et asperitas numquam
 *   simplex            umbrator vilis
 *   foci=2             quot lucernae umbras iaciant (0 .. 4)
 *
 * USUS:
 *   StatuaPictrixQualitas q;
 *   si (pictura_qualitatem_legere("scala=0.5,simplex", &q))
 *       statua_pictrix_qualitatem_ponere(sp, &q);
 */

#ifndef PICTURA_QUALITAS_H
#define PICTURA_QUALITAS_H

/* <aedilis corpus="lib/pictura_qualitas.c"/> */

#include "latina.h"
#include "statua_pictrix.h"

/* Redde: FALSUM si verbum ignotum aut numerus extra fines (qualitas
 * tum ordinaria est). Textus NIHIL aut vacuus: ordinaria, VERUM */
b32
pictura_qualitatem_legere (
        constans character* textus,
     StatuaPictrixQualitas* qualitas);

#endif /* PICTURA_QUALITAS_H */
