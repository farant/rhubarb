/* saltator_editio.h - EDITIO campi dum luditur: iussa in TEXTUM
 * plagulae, commentis et ordine servatis
 *
 *   adde GENUS ID X Y [ATTRIBUTUM=VALOR]...
 *   move ID X Y
 *   muta ID ATTRIBUTUM=VALOR...      (VALOR vacuus attributum tollit)
 *   tolle ID
 *   revoca | restitue                (retro, iterum)
 * Plura uno ictu: "tolle a ; move b 3 4".
 *
 * TOTUM AUT NIHIL: iussa omnia in exemplar textus fiunt, deinde lector
 * campi idem quo ludus incipit totum iudicat; recusatum nihil mutat et
 * causam dat. Ergo quod editum est semper iterum legi potest.
 *
 * Campus praesens et prior in locis duobus alternant: prior manet
 * donec editio sequens fit, ut ludus et pictura ex eo transeant.
 */
#ifndef SALTATOR_EDITIO_H
#define SALTATOR_EDITIO_H

/* <aedilis corpus="lib/saltator_editio.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "saltator_campus.h"

#define SALTATOR_EDITIONES_MAXIMAE  256u
#define SALTATOR_EDITIO_LINEA       512u     /* cum fine */

nomen structura {
           Piscina* piscina;
           Piscina* opera;          /* post quamque editionem vacatur */
    SaltatorCampus  campi[II];
               i32  activus;
            /* textus 0 lectus est; linea k textum k fecit */
            chorda textus[SALTATOR_EDITIONES_MAXIMAE];
            chorda lineae[SALTATOR_EDITIONES_MAXIMAE];
               i32 numerus;        /* textuum servatorum */
               i32 nunc;           /* index praesentis */
         character causa[SALTATOR_CAUSA_MAXIMA];
} SaltatorEditio;

/* FALSUM: campus recusatur, vide causam */
b32
saltator_editio_initiare (
    SaltatorEditio* e,
            chorda  textus,
           Piscina* piscina);

vacuum
saltator_editio_finire (
    SaltatorEditio* e);

/* linea ab uno ex iussis supra incipit? */
b32
saltator_editio_est_iussum (
    constans character* linea);

/* FALSUM: nihil mutatum, vide causam */
b32
saltator_editio_facere (
         SaltatorEditio* e,
     constans character* linea);

/* ad textum lectum; editiones omnes obliviscitur */
vacuum
saltator_editio_ad_initium (
    SaltatorEditio* e);

constans SaltatorCampus*
saltator_editio_campus (
    constans SaltatorEditio* e);

chorda
saltator_editio_textus (
    constans SaltatorEditio* e);

#endif /* SALTATOR_EDITIO_H */
