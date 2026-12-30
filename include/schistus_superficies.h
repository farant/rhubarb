/*
 * schistus_superficies.h - superficies schisti ex parametris familiae
 * (documentum Frani "Schist asset generation", sectiones 8 et 10)
 *
 * DUAE superficies, quia petra foliata duas facies habet (8.1):
 *
 *   LAMINA    planum laminae ipsum: clarum, quietum, nitens; gradus
 *             tenues ubi lamina una defracta est
 *   FRACTURA  margo fractus trans laminas: obscurior, hebes, striatus.
 *             Striae SECUNDUM s (latitudinem imaginis) currunt; t
 *             trans laminas mensuratur
 *
 * Striae crassitudine valde variant, paulum flectuntur (10.2.5) et
 * alicubi evanescunt. Ubi iunctura est vocans t movet: ibi striae
 * franguntur (10.2.4).
 *
 * REPETIT utrimque. EADEM UBIQUE: ratio integra (fixus.h) post
 * introitum.
 */

#ifndef SCHISTUS_SUPERFICIES_H
#define SCHISTUS_SUPERFICIES_H

/* <aedilis corpus="lib/schistus_superficies.c"/> */

#include "latina.h"
#include "piscina.h"
#include "textura_genita.h"

#define SCHISTUS_FACIES_LAMINA    ZEPHYRUM
#define SCHISTUS_FACIES_FRACTURA  I
#define SCHISTUS_FACIERUM         II

#define SCHISTUS_SUPERFICIES_LATUS   DXII
/* pollices per tegulam: VIII pedes, IV unitates mundi */
#define SCHISTUS_SUPERFICIES_TEGULA  96.0f

nomen structura {
    constans f32* valores;  /* copia familiae: SCHISTUS_PARAMETRA
                             * numeri (extra fines coguntur) */
             i32 semen;
             i32 latus;     /* potentia binarii, XVI .. DXII */
             i32 facies;    /* SCHISTUS_FACIES_* */
} SchistusSuperficiesPetitio;

/*
 * schistus_superficies_striae - quot striae per tegulam pingantur
 *
 * Redde: ZEPHYRUM si valores NIHIL
 */
i32
schistus_superficies_striae (
    constans f32* valores);

/*
 * schistus_superficies_generare - tres imagines in piscina facere
 *
 * Redde: FALSUM si argumentum aut valores NIHIL, facies ignota, latus
 * non potentia binarii intra fines, aut memoria deficit
 */
b32
schistus_superficies_generare (
    constans SchistusSuperficiesPetitio* petitio,
                                Piscina* piscina,
                          TexturaGenita* exitus);

#endif /* SCHISTUS_SUPERFICIES_H */
