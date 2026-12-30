/* terrenum_petra.h - QUAE PETRA ubique iacet: granitum aut schistus
 *
 * Functio pura loci mundi (ut terrenum.h): tesserae vicinae eandem
 * petram vident. In quoque puncto petra UNA est, numquam mixta
 * (documentum Frani 9.2.1): confinium linea acuta est. Prope
 * confinium VENAE graniti schistum secant, tenuiores quo longius a
 * granito (9.2.2).
 *
 * Schistus unam INCLINATIONEM per totam regionem habet: rupes ergo
 * vultum suum ex eo accipit quo spectat (planum leve, gradus, striae
 * obliquae), sine ullo iudicio proprio.
 */
/* <aedilis corpus="lib/terrenum_petra.c"/> */
#ifndef TERRENUM_PETRA_H
#define TERRENUM_PETRA_H

#include "latina.h"
#include "granitum_iuncturae.h"
#include "stereometria.h"

nomen structura {
    i32 semen;
    f32 inclinatio;   /* gradus, 5 .. 85 */
    f32 directio;     /* gradus: quo laminae cadunt, 0 = +x, 90 = +z */
    f32 schistus;     /* 0 .. 1: quota pars terrae schistus sit */
    f32 unda;         /* latitudo arearum petrae, in unitatibus */
    f32 venae;        /* 0 .. 1: densitas venarum prope confinium */
    f32 zona;         /* quousque venae a granito perveniant */
} TerrenumPetrae;

/* inclinatio et directio ex semine, dimidia pars schistus */
TerrenumPetrae
terrenum_petrae_ordinariae (
    i32 semen);

/* distantia fere a confinio, in unitatibus: supra 0 schistus (sine
 * venis), infra 0 granitum */
f32
terrenum_petrae_confinium (
    constans TerrenumPetrae* petrae,
         StereometriaVector  punctum);

/* distantia a vena proxima: infra 0 intra venam graniti. Continua:
 * linea ubi 0 est inter puncta vicina interpolari potest. Extra zonam
 * et in granito nulla vena est (numerus magnus) */
f32
terrenum_petrae_venae (
    constans TerrenumPetrae* petrae,
         StereometriaVector  punctum);

/* campus iuncturarum schisti: ordo 0 per directionem, ordo I
 * secundum lapsum, ordo II laminae inclinatae (11.3.1) */
vacuum
terrenum_petrae_iuncturae (
    constans TerrenumPetrae* petrae,
          GranitumIuncturae* exitus);

#endif /* TERRENUM_PETRA_H */
