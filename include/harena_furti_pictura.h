/* harena_furti_pictura.h - FURTUM pictum: aula corvi et custodum, res,
 * rapulum ipsum, machinae; soni, bullae, index rerum
 *
 * Nihil hic decernitur. Custodes harena_pictura pingit, cetera haec
 * plagula; heros celatur.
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
#include "statua.h"
#include "statua_locatae.h"

#define HARENA_FURTI_PROSPECTUS  1.05f   /* oculi altitudo */

nomen structura HarenaFurtiPictura HarenaFurtiPictura;

/* NIHIL: memoria deest. Exemplaria rapulorum ex @bibliotheca; NIHIL:
 * vocans ea harena_furti_picturam_vestire dat, aliter ex codice */
HarenaFurtiPictura*
harena_furti_pictura_creare (
             Piscina* piscina,
    BibliothecaRerum* bibliotheca);

/* FALSUM, nihil mutato: statua deest */
b32
harena_furti_picturam_vestire (
    HarenaFurtiPictura* p,
               Piscina* piscina,
          AsseclaForma  forma,
                Statua* statua);

/* ludus novus; locum in @pictura ponit. @semen corvum eligit. @f et
 * @pugna vivant dum pinguntur */
vacuum
harena_furti_picturam_incipere (
       HarenaFurtiPictura* p,
            HarenaPictura* pictura,
    constans HarenaFurtum* f,
           constans Pugna* pugna,
                      i32  semen);

/* locus alius sequitur: heros iterum pingitur */
vacuum
harena_furti_picturam_dimittere (
    HarenaFurtiPictura* p,
         HarenaPictura* pictura);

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
