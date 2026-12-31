/* harena_furti_pictura.h - FURTUM pictum: aula corvi et custodum, res,
 * rapulum ipsum, ora visus; soni, bullae, index rerum
 *
 * Nihil hic decernitur. Custodes harena_pictura pingit, cetera haec
 * plagula; heros celatur. Visus custodis puncta in solo sunt, ubi re
 * vera desinit.
 */
#ifndef HARENA_FURTI_PICTURA_H
#define HARENA_FURTI_PICTURA_H

/* <aedilis corpus="lib/harena_furti_pictura.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "harena_furtum.h"
#include "harena_mores.h"
#include "harena_pictura.h"
#include "harena_scriptura.h"
#include "harena_sonus.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_locatae.h"

nomen structura HarenaFurtiPictura HarenaFurtiPictura;

/* NIHIL: memoria deest. @f vivat dum pingitur. Exemplar rapuli ex
 * @bibliotheca, si adest */
HarenaFurtiPictura*
harena_furti_pictura_creare (
                  Piscina* piscina,
         BibliothecaRerum* bibliotheca,
    constans HarenaFurtum* f);

/* ludus novus; locum in @pictura ponit. @semen corvum eligit. @pugna
 * vivat dum pingitur */
vacuum
harena_furti_picturam_incipere (
    HarenaFurtiPictura* p,
         HarenaPictura* pictura,
        constans Pugna* pugna,
                   i32  semen);

/* post harena_furtum_gradi et harena_picturam_gradui */
vacuum
harena_furti_picturam_gradui (
    HarenaFurtiPictura* p,
         HarenaPictura* pictura,
        constans Pugna* pugna);

vacuum
harena_furtum_sonare (
    constans HarenaFurtum* f,
              HarenaSonus* sonus);

/* index rerum, bullae, signa custodum, monita */
vacuum
harena_furtum_scribere (
        HarenaFurtiPictura* p,
    constans HarenaPictura* pictura,
      constans HarenaMores* visus,
            constans Pugna* pugna,
          constans Pictrix* pictrix,
           HarenaScriptura* s);

#endif /* HARENA_FURTI_PICTURA_H */
