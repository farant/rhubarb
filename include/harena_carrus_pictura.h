/* harena_carrus_pictura.h - PICTURA SOLI IN CARRO: ferrum super
 * tibicines, carri, saxa, stalactites, glandes, spelunca
 *
 * Ut harena_saltus_pictura.h: LOCUS (HarenaLocator) et OCULUS a latere;
 * formae in piscina propria, quae cum solo proximo destruitur.
 *
 * USUS:
 *   cp = harena_carrus_pictura_creare(piscina);
 *   solum novum: harena_carrus_picturam_incipere(cp, pictrix,
 *       &carrus);
 *       harena_picturam_locum_ponere(pictura, harena_carrus_locare,
 *           cp);
 *   quoque gradu: harena_carrus_picturam_gradui(cp);
 *   quoque quadro: harena_carrus_oculus(cp, pars, &oculus);
 *       harena_picturam_a_latere(pictura, &oculus);
 */
#ifndef HARENA_CARRUS_PICTURA_H
#define HARENA_CARRUS_PICTURA_H

/* <aedilis corpus="lib/harena_carrus_pictura.c"/> */

#include "latina.h"
#include "harena_carrus.h"
#include "harena_pictura.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura HarenaCarrusPictura HarenaCarrusPictura;

HarenaCarrusPictura*
harena_carrus_pictura_creare (
    Piscina* piscina);

/* @carrus vivat dum pingitur. FALSUM: memoria deest */
b32
harena_carrus_picturam_incipere (
     HarenaCarrusPictura* pictura,
           StatuaPictrix* pictrix,
   constans HarenaCarrus* carrus);

vacuum
harena_carrus_picturam_dimittere (
    HarenaCarrusPictura* pictura,
          StatuaPictrix* pictrix);

/* post harena_carrus_gradi */
vacuum
harena_carrus_picturam_gradui (
    HarenaCarrusPictura* pictura);

/* post harena_carrus_picturam_gradui: favillae a rotis - in plano
 * rarae, deorsum et post metam densae, plurimae in ferrum recidentibus */
vacuum
harena_carrus_picturam_scintillare (
    HarenaCarrusPictura* pictura,
          HarenaPictura* harenae);

/* ante quadrum quodque. @pars: inter gradum priorem et praesentem */
vacuum
harena_carrus_oculus (
      HarenaCarrusPictura* pictura,
                      f32  pars,
    HarenaOculusLateralis* oculus);

/* HarenaLocator; @datum: HarenaCarrusPictura* */
vacuum
harena_carrus_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi);

#endif /* HARENA_CARRUS_PICTURA_H */
