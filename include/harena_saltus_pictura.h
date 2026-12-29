/* harena_saltus_pictura.h - PICTURA SOLI A LATERE: saxa, asseres,
 * spinae, lucernae, scala, murus longinquus
 *
 * Formae ex campo quoque novae struuntur, in piscina propria quae cum
 * solo proximo destruitur (pictrix eas prius dimittit). Personas,
 * scintillas, lucem harena_pictura.h pingit: hic LOCUS est, et OCULUS
 * qui a latere spectat.
 *
 * USUS:
 *   sp = harena_saltus_pictura_creare(piscina);
 *   solum novum: harena_saltus_picturam_incipere(sp, pictrix, &saltus);
 *       harena_picturam_locum_ponere(pictura, harena_saltus_locare, sp);
 *   quoque gradu: harena_saltus_picturam_gradui(sp, &pugna);
 *   quoque quadro: harena_picturam_a_latere(pictura,
 *       &oculus) post harena_saltus_oculus(sp, pars, &oculus);
 */
#ifndef HARENA_SALTUS_PICTURA_H
#define HARENA_SALTUS_PICTURA_H

/* <aedilis corpus="lib/harena_saltus_pictura.c"/> */

#include "latina.h"
#include "harena_pictura.h"
#include "harena_saltus.h"
#include "piscina.h"
#include "pugna.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura HarenaSaltusPictura HarenaSaltusPictura;

HarenaSaltusPictura*
harena_saltus_pictura_creare (
    Piscina* piscina);

/* @saltus vivat dum pingitur. FALSUM: memoria deest */
b32
harena_saltus_picturam_incipere (
     HarenaSaltusPictura* pictura,
           StatuaPictrix* pictrix,
   constans HarenaSaltus* saltus);

/* formas soli dimittere (exitus ex solo, finis ludi) */
vacuum
harena_saltus_picturam_dimittere (
    HarenaSaltusPictura* pictura,
          StatuaPictrix* pictrix);

/* post harena_saltus_gradi */
vacuum
harena_saltus_picturam_gradui (
    HarenaSaltusPictura* pictura);

/* ante quadrum quodque. @pars: inter gradum priorem et praesentem */
vacuum
harena_saltus_oculus (
      HarenaSaltusPictura* pictura,
                      f32  pars,
    HarenaOculusLateralis* oculus);

/* dimidia latitudo mundi visa (harena_saltus_gradi) */
f32
harena_saltus_dimidium (
    constans HarenaSaltus* saltus,
                      f32  ratio);      /* latitudo per altitudinem */

/* HarenaLocator; @datum: HarenaSaltusPictura* */
vacuum
harena_saltus_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi);

#endif /* HARENA_SALTUS_PICTURA_H */
