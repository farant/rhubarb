/*
 * schistus_ruina.h - acervus tabularum ad pedem rupis (documentum
 * Frani, sectio 7: petra soluta tabula est, et plana iacet)
 *
 * Declivitas a muro ad humum descendit, tabulis tecta: pleraeque
 * intra XV gradus a declivitate iacent, paucae in vicinas recumbunt
 * (7.2.1), nulla petram haerentem sequitur (7.2.2). Mensura 6 : 4 : 1
 * fere (7.1.1). Sub tabulis superficies minuta lacunas claudit.
 */

#ifndef SCHISTUS_RUINA_H
#define SCHISTUS_RUINA_H

/* <aedilis corpus="lib/schistus_ruina.c"/> */

#include "latina.h"
#include "schistus_petra.h"
#include "statua_structor.h"
#include "stereometria.h"

nomen structura {
    StereometriaVector pes;       /* medium lineae ubi murus humum
                                   * attingit, y = 0 */
    StereometriaVector secundum;  /* unitarius, iacens: per murum */
    StereometriaVector foras;     /* unitarius, iacens: a muro */
                   f32 longa;     /* dimidia, unitates */
                   f32 alta;      /* ad murum, unitates */
                   f32 tabula;    /* longitudo maxima, unitates */
                   i32 semen;
} SchistusRuina;

/*
 * schistus_ruinam_struere - acervum in structorem addere
 *
 * Redde: numerus tabularum; ZEPHYRUM si argumenta NIHIL aut mensurae
 * non positivae
 */
i32
schistus_ruinam_struere (
     constans SchistusRuina* ruina,
    constans SchistusVestis* vestis,
             StatuaStructor* structor);

/*
 * schistus_tabulas_struere - tabula una soluta aut acervulus parvus
 *
 * Tabulae prope origine iacent, fere libratae, infima paulum sub
 * y = 0; quaeque sequens brevior super priorem, paulum mota.
 *
 * @longa: longitudo infimae, unitates
 * @numerus: tabulae (I ..)
 *
 * Redde: numerus tabularum; ZEPHYRUM si argumenta prava
 */
i32
schistus_tabulas_struere (
    constans SchistusVestis* vestis,
             StatuaStructor* structor,
                        i32  semen,
                        f32  longa,
                        i32  numerus);

#endif /* SCHISTUS_RUINA_H */

