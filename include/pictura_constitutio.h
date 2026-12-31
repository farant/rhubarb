/* <aedilis corpus="lib/pictura_constitutio.c"/> */
/* pictura_constitutio.h - PICTURA SIMPLEX in tabula communi:
 * "pictura.tuber", pro machinis debilibus ("potato")
 *
 * Sola pictura simplicior fit: mundus, regulae, creaturae eaedem.
 * Ordinarie FALSUM: pictura plena. Qualitas ipsa hic uno loco stat, ut
 * ambulator et harena eandem monstrent.
 *
 * USUS:
 *   mores = pictura_mores_ordinarii();
 *   pictura_constitutio_instituere(tabula, &mores, &causa);
 *   cum mutatur: q = pictura_tuberis_qualitas();
 *       statua_pictrix_qualitatem_ponere(sp, tuber ? &q : NIHIL);
 */

#ifndef PICTURA_CONSTITUTIO_H
#define PICTURA_CONSTITUTIO_H

#include "latina.h"
#include "constitutio.h"
#include "statua_pictrix.h"

#define PICTURA_TUBERIS_VALOR    "pictura.tuber"
/* terra infinita: tesserae pictae et herbosae in quamque partem */
#define PICTURA_TUBERIS_RADIUS   III
/* moles rupium simul in opere: quaeque memoriam suam tenet */
#define PICTURA_TUBERIS_MOLES    I
#define PICTURA_TUBERIS_GRAMEN   I

nomen structura {
    b32 tuber;
} PicturaMores;

PicturaMores
pictura_mores_ordinarii (vacuum);

StatuaPictrixQualitas
pictura_tuberis_qualitas (vacuum);

/* modulum "pictura" instituere et @mores ligare. @mores ordinarii
 * sint; vivant dum tabula */
b32
pictura_constitutio_instituere (
         Constitutio* tabula,
        PicturaMores* mores,
    ConstitutioCausa* causa);

#endif /* PICTURA_CONSTITUTIO_H */
