/* imago_profilum_tabulae.h - declaratio tabularum GENERATARUM
 * (lib/imago_profilum_tabulae.c; tools/imago_profilum_tabulae.sh).
 * Caput proprium ut clausura inclusionum (aedilis) fontem generatum
 * trahat; facies publica in imago_profilum.h.
 */
#ifndef IMAGO_PROFILUM_TABULAE_H
#define IMAGO_PROFILUM_TABULAE_H

#include "latina.h"

/* <aedilis corpus="lib/imago_profilum_tabulae.c"/> */

/* sRGB/P3 8 bit -> lineare 0..65535 */
externus constans i32 IMAGO_PROFILUM_DECODIFICATIO[CCLVI];

/* P3 D65 -> sRGB D65, x 2^14, ordine versuum; versus summa 16384 */
externus constans s32 IMAGO_PROFILUM_MATRIX[IX];

/* (lineare 0..65535) >> IV -> sRGB 8 bit */
externus constans i8 IMAGO_PROFILUM_CODIFICATIO[IV * MXXIV];

#endif /* IMAGO_PROFILUM_TABULAE_H */
