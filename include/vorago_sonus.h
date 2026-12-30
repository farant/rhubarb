/* vorago_sonus.h - SONUS VORAGINIS: soni ludi (vorago_soni.h) per
 * instrumentum soni
 *
 * Sine instrumento ludus tacet et pergit; status ludi hinc numquam
 * mutatur. Structura suo loco maneat dum aperta est.
 */

#ifndef VORAGO_SONUS_H
#define VORAGO_SONUS_H

/* <aedilis corpus="lib/vorago_sonus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "vorago_caverna.h"
#include "vorago_ludus.h"
#include "vorago_soni.h"

nomen structura {
    SonusAmbiens ambiens;
     SonusBrevis soni[VORAGO_SONI][VORAGO_SONI_VARIAE];
     VoragoAuris auris;
             i32 gradus;             /* 0 .. III */
             i32 sonati;
} VoragoSonus;

/* FALSUM: tacet */
b32
vorago_sonum_aperire (
    VoragoSonus* s,
        Piscina* piscina,
            i32  gradus);

vacuum
vorago_sonum_gradum_ponere (
    VoragoSonus* s,
            i32  gradus);

/* campus ab initio */
vacuum
vorago_sonum_incipere (
             VoragoSonus* s,
    constans VoragoLudus* ludus);

/* post gradum quemque; tacitus quoque, ne nota vetus postea sonet */
vacuum
vorago_sonum_ludi (
             VoragoSonus* s,
    constans VoragoLudus* ludus);

vacuum
vorago_sonum_cavernae (
               VoragoSonus* s,
    constans VoragoCaverna* caverna);

/* quoque quadro */
vacuum
vorago_sonum_curare (
    VoragoSonus* s,
            s64  ms);

vacuum
vorago_sonum_claudere (
    VoragoSonus* s);

#endif /* VORAGO_SONUS_H */
