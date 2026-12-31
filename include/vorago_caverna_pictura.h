/* vorago_caverna_pictura.h - PICTURA CAVERNAE: acervus rerum in antro,
 * quod oculus per foramen cadens intrat
 *
 * Res eaedem statuae sunt ac in campo (vorago_pictura.h); antrum ex
 * mensuris mundi struitur (vorago_caverna.h), ergo res ibi iacent ubi
 * paries videtur.
 */

#ifndef VORAGO_CAVERNA_PICTURA_H
#define VORAGO_CAVERNA_PICTURA_H

/* <aedilis corpus="lib/vorago_caverna_pictura.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "vorago_caverna.h"
#include "vorago_pictura.h"

nomen structura VoragoCavernaPictura VoragoCavernaPictura;

/* quae gradu moventur */
nomen structura {
    CorporaSitus situs[VORAGO_RES_MAXIMAE];
             i32 missa;
} VoragoCavernaVisus;

vacuum
vorago_cavernae_visus_capere (
    constans VoragoCaverna* caverna,
        VoragoCavernaVisus* visus);

/* @campi: pictura campi, cuius statuae adhibentur; vivat dum haec.
 * NIHIL si memoria deficit */
VoragoCavernaPictura*
vorago_caverna_pictura_creare (
                   Piscina* piscina,
    constans VoragoCaverna* caverna,
             VoragoPictura* campi);

/* antrum pictori demere, antequam piscina eius perit */
vacuum
vorago_caverna_pictura_dimittere (
    VoragoCavernaPictura* p,
           StatuaPictrix* sp);

/* ut vorago_pictura_pingere */
b32
vorago_caverna_pingere (
           VoragoCavernaPictura* p,
                  StatuaLocatae* index,
                  StatuaPictrix* sp,
         constans VoragoCaverna* caverna,
    constans VoragoCavernaVisus* prior,
                            f32  pars,
                            i32  latitudo,
                            i32  altitudo,
            StatuaPictrixNumeri* numeri);

#endif /* VORAGO_CAVERNA_PICTURA_H */
