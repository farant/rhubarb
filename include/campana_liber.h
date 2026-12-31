/* campana_liber.h - CAMPANAE TEXTU SCRIPTAE: liber STML in formas et
 * mores campanarum (campana.h)
 *
 * Campana nova plagulam mutat, non codicem. Exemplar:
 * musica/campanae.stml
 *
 *   <campanae>
 *     <forma titulus="ecclesiae" tonus="410" diametrum="0.7"
 *         pondus="620">
 *       <pars ratio="0.5" vis="0.3" mora="20"/>
 *     </forma>
 *     <campana titulus="oppidi" forma="ecclesiae" tonus="440"
 *         duritia="0.7" inaequalitas="0.5" amplitudo="0.8"/>
 *   </campanae>
 *
 * <campana>: titulus et forma (supra data) necessaria, et aut tonus
 * (Hz) aut diametrum (metra); cetera: crassitudo duritia inaequalitas
 * fissura resonantia semen amplitudo.
 *
 * LECTOR RECUSAT librum totum, cum linea et causa: elementum,
 * attributum, numerum aut titulum ignotum.
 */
#ifndef CAMPANA_LIBER_H
#define CAMPANA_LIBER_H

/* <aedilis corpus="lib/campana_liber.c"/> */

#include "latina.h"
#include "campana.h"
#include "chorda.h"
#include "internamentum.h"
#include "piscina.h"

#define CAMPANAE_LIBRI_MAXIMAE  XLVIII
#define CAMPANAE_LIBRI_FORMAE   XII

nomen structura {
    character* titulus;
      Campana  campana;
          f32  amplitudo;      /* quam fortiter inter alias sonet */
} CampanaLibriCampana;

nomen structura {
             CampanaForma  formae[CAMPANAE_LIBRI_FORMAE];
                character* formarum_tituli[CAMPANAE_LIBRI_FORMAE];
                      i32  formarum;
      CampanaLibriCampana  campanae[CAMPANAE_LIBRI_MAXIMAE];
                      i32  campanarum;
} CampanaLiber;

nomen structura {
          i32 linea;
    character causa[CXXVIII];
} CampanaLibriVitium;

/* NIHIL si liber vitium habet; @vitium (NIHIL licet) id nominat */
CampanaLiber*
campana_librum_legere (
                 chorda  textus,
                Piscina* piscina,
    InternamentumChorda* intern,
     CampanaLibriVitium* vitium);

/* NIHIL si titulus abest */
constans CampanaLibriCampana*
campana_libri_invenire (
    constans CampanaLiber* liber,
       constans character* titulus);

#endif /* CAMPANA_LIBER_H */
