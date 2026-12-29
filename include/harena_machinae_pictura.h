/* harena_machinae_pictura.h - PICTURA ET SONUS MACHINARUM: valvae in
 * ostiis, lucernae a columnis pendentes
 *
 * Ex HarenaMachinae solo legit. Situs inter gradum priorem et ultimum
 * miscentur: motus aequus est quotiescumque pingitur.
 */
#ifndef HARENA_MACHINAE_PICTURA_H
#define HARENA_MACHINAE_PICTURA_H

/* <aedilis corpus="lib/harena_machinae_pictura.c"/> */

#include "latina.h"
#include "harena_hypogeum.h"
#include "harena_machinae.h"
#include "harena_pictura.h"
#include "harena_sonus.h"
#include "piscina.h"
#include "statua_locatae.h"

nomen structura HarenaMachinaePictura HarenaMachinaePictura;

/* NIHIL si memoria deest */
HarenaMachinaePictura*
harena_machinae_pictura_creare (
    Piscina* piscina);

/* @pars: gradus ultimi pars iam transacta, 0 .. I */
vacuum
harena_machinae_locare (
    HarenaMachinaePictura* p,
  constans HarenaMachinae* machinae,
  constans HarenaHypogeum* h,
            StatuaLocatae* index,
                      f32  pars);

/* post gradum: scintillae, assulae, tremor */
vacuum
harena_machinae_picturam_gradui (
    constans HarenaMachinae* machinae,
              HarenaPictura* pictura);

vacuum
harena_machinae_sonare (
    constans HarenaMachinae* machinae,
                HarenaSonus* sonus);

#endif /* HARENA_MACHINAE_PICTURA_H */
