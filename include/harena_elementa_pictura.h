/* harena_elementa_pictura.h - elementa visa et audita: crystalli circa
 * rigentem, glacies et ignis in solo, flammae ardentium, fulmina,
 * glandes elementa portantes, dolia pruinosa, frusta, soni
 *
 * Status pugna_elementa solus legitur, ergo fons quilibet eadem specie
 * videtur. Tincturam creaturarum harena_pictura ex 'affectus' dat.
 */
#ifndef HARENA_ELEMENTA_PICTURA_H
#define HARENA_ELEMENTA_PICTURA_H

/* <aedilis corpus="lib/harena_elementa_pictura.c"/> */

#include "latina.h"
#include "harena_elementa.h"
#include "harena_hypogeum.h"
#include "harena_pictura.h"
#include "harena_sonus.h"
#include "piscina.h"
#include "pugna.h"
#include "statua_locatae.h"

nomen structura HarenaElementaPictura HarenaElementaPictura;

HarenaElementaPictura*
harena_elementa_pictura_creare (
    Piscina* piscina);

/* @h: dolia; @missilia: glandes et turres quae elementa portant; NIHIL
 * licet. @pars: glandium inter gradus, 0 .. 1 */
vacuum
harena_elementa_locare (
      HarenaElementaPictura* p,
    constans HarenaElementa* elementa,
    constans HarenaHypogeum* h,
          constans Missilia* missilia,
             constans Pugna* pugna,
              StatuaLocatae* index,
                        f32  mundi,
                        f32  pars);

/* post gradum quemque */
vacuum
harena_elementa_picturam_gradui (
      HarenaElementaPictura* p,
    constans HarenaElementa* elementa,
          constans Missilia* missilia,
             constans Pugna* pugna,
              HarenaPictura* pictura);

vacuum
harena_elementa_sonare (
    constans HarenaElementa* elementa,
                HarenaSonus* sonus);

#endif /* HARENA_ELEMENTA_PICTURA_H */
