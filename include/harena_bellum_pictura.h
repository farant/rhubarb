/* harena_bellum_pictura.h - PICTURA SOLI BELLI: campus, turres et quae
 * iaciunt, signum, repagulum, nidi, scala
 *
 * Oculus obliquus solitus est; athletas et creaturas harena_pictura.h
 * pingit. Statuae soli huius sunt: harena_bellum_picturam_dimittere
 * eas machinae reddit.
 *
 * USUS:
 *   p = harena_bellum_pictura_creare(piscina);
 *   LOCUS_NOVUS: harena_bellum_picturam_incipere(p, pictrix, &bellum);
 *   quoque gradu: harena_bellum_picturam_gradui(p, pictura);
 *   in locatore: harena_bellum_locare(p, index, mundi, pars);
 */
#ifndef HARENA_BELLUM_PICTURA_H
#define HARENA_BELLUM_PICTURA_H

/* <aedilis corpus="lib/harena_bellum_pictura.c"/> */

#include "latina.h"
#include "harena_bellum.h"
#include "harena_pictura.h"
#include "harena_sonus.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura HarenaBellumPictura HarenaBellumPictura;

HarenaBellumPictura*
harena_bellum_pictura_creare (
    Piscina* piscina);

/* @bellum vivat dum pingitur. FALSUM: memoria deest */
b32
harena_bellum_picturam_incipere (
     HarenaBellumPictura* p,
           StatuaPictrix* pictrix,
   constans HarenaBellum* bellum);

vacuum
harena_bellum_picturam_dimittere (
    HarenaBellumPictura* p,
          StatuaPictrix* pictrix);

/* post harena_bellum_gradi: scintillae et tremor */
vacuum
harena_bellum_picturam_gradui (
    HarenaBellumPictura* p,
          HarenaPictura* pictura);

/* @pars: inter gradum priorem et praesentem, rebus iactis */
vacuum
harena_bellum_locare (
    HarenaBellumPictura* p,
          StatuaLocatae* index,
                    f32  mundi,
                    f32  pars);

/* quae a lusore primo longinqua sunt tacent */
vacuum
harena_bellum_sonare (
    constans HarenaBellum* bellum,
              HarenaSonus* sonus);

#endif /* HARENA_BELLUM_PICTURA_H */
