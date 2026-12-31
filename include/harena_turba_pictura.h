/* harena_turba_pictura.h - PICTURA ET SONUS SOLI TURBAE: campus, lumina,
 * displosiones, scala
 *
 * Personas, creaturas, gigantem alii pingunt (harena_pictura.h,
 * harena_gigas_pictura.h).
 *
 * USUS:
 *   LOCUS_NOVUS: harena_turba_picturam_incipere(p, pictrix, &turba);
 *   quoque gradu: harena_turba_picturam_gradui(p, pictura, &pugna);
 *   in locatore: harena_turba_locare(p, index, mundi, pars);
 */
#ifndef HARENA_TURBA_PICTURA_H
#define HARENA_TURBA_PICTURA_H

/* <aedilis corpus="lib/harena_turba_pictura.c"/> */

#include "latina.h"
#include "harena_pictura.h"
#include "harena_sonus.h"
#include "harena_turba.h"
#include "piscina.h"
#include "pugna.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura HarenaTurbaPictura HarenaTurbaPictura;

HarenaTurbaPictura*
harena_turba_pictura_creare (
    Piscina* piscina);

/* @turba vivat dum pingitur. FALSUM: memoria deest */
b32
harena_turba_picturam_incipere (
     HarenaTurbaPictura* p,
          StatuaPictrix* pictrix,
   constans HarenaTurba* turba);

vacuum
harena_turba_picturam_dimittere (
    HarenaTurbaPictura* p,
         StatuaPictrix* pictrix);

/* post gradum quemque, etiam dum eligitur */
vacuum
harena_turba_picturam_gradui (
    HarenaTurbaPictura* p,
         HarenaPictura* pictura,
        constans Pugna* pugna);

/* @pugna NIHIL licet: ante gradum primum */
vacuum
harena_turba_locare (
    HarenaTurbaPictura* p,
         StatuaLocatae* index,
        constans Pugna* pugna,
                   f32  mundi,
                   f32  pars);

vacuum
harena_turba_sonare (
    constans HarenaTurba* turba,
             HarenaSonus* sonus);

#endif /* HARENA_TURBA_PICTURA_H */
