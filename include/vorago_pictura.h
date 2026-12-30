/* vorago_pictura.h - PICTURA VORAGINIS: ex statu ludi in indicem
 * statuarum
 *
 * Solum et herbae materiae PERFORABILES sunt (statua.h): pictrix
 * foramen in eis secat (StatuaPictrixLux.puteus), etiam in umbris.
 * Puteus ipse statua ordinaria est, cum radio aucta.
 *
 * Inter gradus duos picta interpolantur; status ludi non mutatur.
 */

#ifndef VORAGO_PICTURA_H
#define VORAGO_PICTURA_H

/* <aedilis corpus="lib/vorago_pictura.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "vorago_campus.h"
#include "vorago_ludus.h"
#include "vorago_umbra.h"

nomen structura VoragoPictura VoragoPictura;

/* quae gradu moventur */
nomen structura {
    CorporaSitus situs[VORAGO_RES_MAXIMAE];
    /* cuius situs: res iacta corpus novum habet, prior nihil dicit */
CorporaManubrium corpora[VORAGO_RES_MAXIMAE];
             f32 x;
             f32 z;
             f32 radius;
             f32 oculus_x;
             f32 oculus_z;
             f32 oculus_distantia;
} VoragoVisus;

vacuum
vorago_visus_capere (
    constans VoragoLudus* ludus,
             VoragoVisus* visus);

/* @campus vivat dum pictura. NIHIL si memoria deficit */
VoragoPictura*
vorago_pictura_creare (
                  Piscina* piscina,
    constans VoragoCampus* campus);

/* oculus quo vorago_pictura_pingere cum eisdem argumentis pingit */
StatuaOculus
vorago_pictura_oculus (
    constans VoragoLudus* ludus,
    constans VoragoVisus* prior,
                     f32  pars);

/* rem unam extra campum locare (vorago_caverna_pictura.h): situs eius
 * inter  et  */
vacuum
vorago_pictura_rem_locare (
    constans VoragoPictura* pictura,
             StatuaLocatae* index,
                       i32  res,
     constans CorporaSitus* prior,
     constans CorporaSitus* nunc,
                       f32  pars);

/* scaenam totam pingere, inter pictrix_quadrum_incipere et
 * pictrix_praesentare. @pars: ubi inter @prior et statum praesentem,
 * 0 .. 1. @umbra: ubi umbra sit, NIHIL si nulla. @lapsus: quantum
 * oculus per foramen ceciderit (vorago_oculus_cadens). @numeri: NIHIL
 * licet */
b32
vorago_pictura_pingere (
                VoragoPictura* pictura,
                StatuaLocatae* index,
                StatuaPictrix* sp,
         constans VoragoLudus* ludus,
         constans VoragoVisus* prior,
                          f32  pars,
    constans VoragoUmbraLocus* umbra,
                          f32  lapsus,
                          i32  latitudo,
                          i32  altitudo,
          StatuaPictrixNumeri* numeri);

#endif /* VORAGO_PICTURA_H */
