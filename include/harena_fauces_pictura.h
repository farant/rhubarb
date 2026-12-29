/* harena_fauces_pictura.h - PUTEUS lusoris qui foramen est
 * (harena_fauces.h): locus inter gradus, solum apertum, lusor celatus
 *
 * USUS: gradui post quemque gradum, ponere et locare in quoque quadro
 */
#ifndef HARENA_FAUCES_PICTURA_H
#define HARENA_FAUCES_PICTURA_H

/* <aedilis corpus="lib/harena_fauces_pictura.c"/> */

#include "latina.h"
#include "harena_fauces.h"
#include "harena_pictura.h"
#include "piscina.h"
#include "statua_locatae.h"

nomen structura HarenaFaucesPictura HarenaFaucesPictura;

HarenaFaucesPictura*
harena_fauces_pictura_creare (
    Piscina* piscina);

/* locus novus: nihil patet */
vacuum
harena_fauces_picturam_vacare (
    HarenaFaucesPictura* p,
          HarenaPictura* pictura);

vacuum
harena_fauces_picturam_gradui (
      HarenaFaucesPictura* p,
    constans HarenaFauces* fauces,
            HarenaPictura* pictura);

/* solum aperire ubi foramen inter gradus est */
vacuum
harena_fauces_picturam_ponere (
    HarenaFaucesPictura* p,
          HarenaPictura* pictura,
                    f32  pars);

vacuum
harena_fauces_locare (
    constans HarenaFaucesPictura* p,
                   StatuaLocatae* index);

#endif /* HARENA_FAUCES_PICTURA_H */
