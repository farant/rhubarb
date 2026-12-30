/*
 * tofus_superficies.h - superficies tofi ex parametris familiae
 * (documentum Frani "Tuff asset generation", sectiones 4, 8 et 10)
 *
 * DUAE facies, quia stratum durum et molle aliter teruntur (8.1):
 *
 *   DURA    granum subtile, glebae pumicis pallidae aut foveae unde
 *           ceciderunt, frusta petrae obscura pauca. Catervatim, cum
 *           spatiis vacuis: foveae aequales spongia essent (10.2.5)
 *   MOLLIS  arenosa, lineis tenuibus IACENTIBUS (secundum s)
 *
 * Imagines CLARAE et fere sine colore sunt: colorem strati materia
 * dat (tofus_colorem_strati), ita textura una omnibus stratis servit.
 * Nitor nullus (10.1.5).
 *
 * PUMEX cum duritie planior fit (4.2.2): infra IV decimas rotundus,
 * ad novem decimas sexies latior quam altus.
 *
 * REPETIT utrimque. EADEM UBIQUE: ratio integra (fixus.h) post
 * introitum.
 */

#ifndef TOFUS_SUPERFICIES_H
#define TOFUS_SUPERFICIES_H

/* <aedilis corpus="lib/tofus_superficies.c"/> */

#include "latina.h"
#include "piscina.h"
#include "textura_genita.h"

#define TOFUS_FACIES_DURA    ZEPHYRUM
#define TOFUS_FACIES_MOLLIS  I
#define TOFUS_FACIERUM       II

#define TOFUS_SUPERFICIES_LATUS   DXII
/* latus tegulae: unitates mundi (VIII pedes) */
#define TOFUS_SUPERFICIES_TEGULA  4.0f

nomen structura {
    constans f32* valores;  /* copia familiae: TOFUS_PARAMETRA
                             * numeri (extra fines coguntur) */
             i32 semen;
             i32 latus;     /* potentia binarii, XVI .. DXII */
             i32 facies;    /* TOFUS_FACIES_* */
} TofusSuperficiesPetitio;

/*
 * tofus_superficies_generare - tres imagines in piscina facere
 *
 * Redde: FALSUM si argumentum aut valores NIHIL, facies ignota, latus
 * non potentia binarii intra fines, aut memoria deficit
 */
b32
tofus_superficies_generare (
    constans TofusSuperficiesPetitio* petitio,
                             Piscina* piscina,
                       TexturaGenita* exitus);

#endif /* TOFUS_SUPERFICIES_H */
