/* harena_elementa_pictura.h - elementa visa et audita: crystalli circa
 * rigentem, glacies in solo, dolia pruinosa, frusta, soni
 *
 * Status pugna_elementa solus legitur, ergo fons quilibet eadem specie
 * videtur. Tincturam creaturarum harena_pictura ex 'tarditas' dat.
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

/* @h: dolia; NIHIL licet */
vacuum
harena_elementa_locare (
      HarenaElementaPictura* p,
    constans HarenaElementa* elementa,
    constans HarenaHypogeum* h,
             constans Pugna* pugna,
              StatuaLocatae* index,
                        f32  mundi);

/* post gradum quemque */
vacuum
harena_elementa_picturam_gradui (
    constans HarenaElementa* elementa,
             constans Pugna* pugna,
              HarenaPictura* pictura);

vacuum
harena_elementa_sonare (
    constans HarenaElementa* elementa,
                HarenaSonus* sonus);

#endif /* HARENA_ELEMENTA_PICTURA_H */
