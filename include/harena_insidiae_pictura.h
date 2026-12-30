/* harena_insidiae_pictura.h - conclave insidiarum pictum: aula, saxa,
 * dolia, funes, unda; notae scriptae, bullae, soni
 *
 * Saxa quae in catenam nectuntur lucem gerunt; ubi lux deest, ibi
 * catena rumpitur.
 */
#ifndef HARENA_INSIDIAE_PICTURA_H
#define HARENA_INSIDIAE_PICTURA_H

/* <aedilis corpus="lib/harena_insidiae_pictura.c"/> */

#include "latina.h"
#include "harena_insidiae.h"
#include "harena_mores.h"
#include "harena_pictura.h"
#include "harena_scriptura.h"
#include "harena_sonus.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_locatae.h"

nomen structura HarenaInsidiarumPictura HarenaInsidiarumPictura;

/* NIHIL: memoria deest. @h vivat dum pingitur */
HarenaInsidiarumPictura*
harena_insidiarum_pictura_creare (
                     Piscina* piscina,
     constans HarenaInsidiae* h);

/* pugna nova; locum in @pictura ponit */
vacuum
harena_insidiarum_picturam_incipere (
    HarenaInsidiarumPictura* p,
              HarenaPictura* pictura);

/* post harena_insidiae_gradi et harena_picturam_gradui */
vacuum
harena_insidiarum_picturam_gradui (
    HarenaInsidiarumPictura* p,
              HarenaPictura* pictura,
             constans Pugna* pugna);

vacuum
harena_insidias_sonare (
    constans HarenaInsidiae* h,
                HarenaSonus* sonus);

/* bullae, copia, latebra, catena. @clare: ludus currit, nec pausa */
vacuum
harena_insidias_scribere (
    HarenaInsidiarumPictura* p,
     constans HarenaPictura* pictura,
       constans HarenaMores* visus,
             constans Pugna* pugna,
           constans Pictrix* pictrix,
            HarenaScriptura* s);

#endif /* HARENA_INSIDIAE_PICTURA_H */
