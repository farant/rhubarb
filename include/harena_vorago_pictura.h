/* harena_vorago_pictura.h - PICTURA SOLI VORAGINIS: mensa cum rebus,
 * camera, puteus, oculus qui recedit
 *
 * Creaturas et lucem harena_pictura.h pingit; hic locus, res, foramen.
 *
 * USUS: ut harena_carrus_pictura.h; praeterea quoque quadro
 *   harena_vorago_foramen_visum (&x, &z, &radius) picturae datur
 *   (harena_picturam_fauces_ponere).
 */
#ifndef HARENA_VORAGO_PICTURA_H
#define HARENA_VORAGO_PICTURA_H

/* <aedilis corpus="lib/harena_vorago_pictura.c"/> */

#include "latina.h"
#include "harena_pictura.h"
#include "harena_vorago.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura HarenaVoragoPictura HarenaVoragoPictura;

HarenaVoragoPictura*
harena_vorago_pictura_creare (
    Piscina* piscina);

/* @vorago vivat dum pingitur. FALSUM: memoria deest */
b32
harena_vorago_picturam_incipere (
     HarenaVoragoPictura* pictura,
           StatuaPictrix* pictrix,
   constans HarenaVorago* vorago);

vacuum
harena_vorago_picturam_dimittere (
    HarenaVoragoPictura* pictura,
          StatuaPictrix* pictrix);

/* post harena_vorago_gradi */
vacuum
harena_vorago_picturam_gradui (
    HarenaVoragoPictura* pictura);

/* ante quadrum quodque. @pars: inter gradum priorem et praesentem */
vacuum
harena_vorago_oculus (
      HarenaVoragoPictura* pictura,
                      f32  pars,
    HarenaOculusLateralis* oculus);

/* post harena_vorago_oculus; radius ZEPHYRUM si clausum */
vacuum
harena_vorago_foramen_visum (
    constans HarenaVoragoPictura* pictura,
                             f32* x,
                             f32* z,
                             f32* radius);

/* punctum mundi in schirmo, post harena_vorago_oculus: 0 .. 1 a
 * sinistra et a summo. FALSUM: post oculum */
b32
harena_vorago_punctum_visum (
    constans HarenaVoragoPictura* pictura,
                             f32  aspectus,
                             f32  mundi_x,
                             f32  mundi_y,
                             f32  mundi_z,
                             f32* x,
                             f32* y);

/* figura herois @index-i in mensa ludi, unitatibus mundi: locus
 * personae in basi stantis, iam minutae. @varietas: 0 .. HARENA_HEROES - I. FALSUM: non
 * videtur */
b32
harena_vorago_heros_visus (
    constans HarenaVoragoPictura* pictura,
                             i32  index,
              StereometriaMatrix* locus,
                             i32* varietas);

/* HarenaLocator; @datum: HarenaVoragoPictura* */
vacuum
harena_vorago_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi);

#endif /* HARENA_VORAGO_PICTURA_H */
