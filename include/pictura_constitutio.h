/* <aedilis corpus="lib/pictura_constitutio.c"/> */
/* pictura_constitutio.h - PICTURA SIMPLEX in tabula communi:
 * "pictura.tuber", pro machinis debilibus ("potato")
 *
 * Sola pictura simplicior fit: mundus, regulae, creaturae eaedem.
 * Ordinarie FALSUM: pictura plena. Qualitas ipsa hic uno loco stat, ut
 * ambulator et harena eandem monstrent.
 *
 * LUMEN CONCLAVIUM quoque hic eligitur (conclave_lumen.h):
 * "pictura.lumen" et una scala "pictura.claritas". Ordinarie anguli
 * obscuriores et calidi (Franus, 2026-12-30).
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
#define PICTURA_LUMINIS_VALOR    "pictura.lumen"
#define PICTURA_CLARITATIS_VALOR "pictura.claritas"
#define PICTURA_CLARITATIS_GRADUS 0.25f
/* terra infinita: tesserae pictae et herbosae in quamque partem */
#define PICTURA_TUBERIS_RADIUS   III
#define PICTURA_TUBERIS_GRAMEN   I

nomen structura {
    b32 tuber;
    b32 lumen;       /* conclavia: umbrae lucernarum et lux reflexa */
    f32 claritas;    /* conclavia: 0 obscura et calida .. I clara */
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
