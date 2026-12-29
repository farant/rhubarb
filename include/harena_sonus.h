/* harena_sonus.h - SONI harenae: ex eventibus pugnae
 *
 * Soni omnes generati sunt (sonus_brevis.h); plagula
 * soni/harena_<titulus>.wav, si in bibliotheca rerum adest, praevalet.
 */
#ifndef HARENA_SONUS_H
#define HARENA_SONUS_H

/* <aedilis corpus="lib/harena_sonus.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "gigas.h"
#include "piscina.h"
#include "pugna.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"

#define HARENA_SONI  XXIV              /* index: genus eventus, plus
                                      * ictus tertius */

nomen structura {
        SonusAmbiens ambiens;
         SonusBrevis breves[HARENA_SONI];
         SonusBrevis gigantis[GIGAS_EVENTUS_CADIT + I];
    BibliothecaRerum bibliotheca;
} HarenaSonus;

/* @res: radix bibliothecae aut NIHIL. @volumen 0 .. 1. Structura suo
 * loco maneat. FALSUM: tacet */
b32
harena_sonum_aperire (
            HarenaSonus* s,
                Piscina* piscina,
     constans character* res,
                    f32  volumen);

/* post gradum quemque: eventus eius sonant */
vacuum
harena_sonum_gradui (
       HarenaSonus* s,
    constans Pugna* pugna);

/* idem ex eventibus gigantis, ubi is adest */
vacuum
harena_sonum_gigantis (
       HarenaSonus* s,
    constans Gigas* gigas);

/* quoque quadro */
vacuum
harena_sonum_curare (
    HarenaSonus* s,
            s64  ms);

vacuum
harena_sonum_claudere (
    HarenaSonus* s);

#endif /* HARENA_SONUS_H */
