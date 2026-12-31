/* harena_lateris_formae.h - FORMAE solorum quae a latere videntur:
 * lucerna, scala, colores lapidum, locatio
 *
 * Communes harena_saltus_pictura.c et harena_carrus_pictura.c.
 */
#ifndef HARENA_LATERIS_FORMAE_H
#define HARENA_LATERIS_FORMAE_H

/* <aedilis corpus="lib/harena_lateris_formae.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_locatae.h"
#include "statua_structor.h"
#include "stereometria.h"

#define HARENA_PALLIA  IV       /* colores solorum in ordine */

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} HarenaForma;

/* statuam finire et in @forma ponere. @lucens: materia quae ipsa lucet,
 * aut -I */
b32
harena_formam_finire (
           Piscina* piscina,
    StatuaStructor* s,
       HarenaForma* forma,
               s32  lucens);

/* materia lapidis, colore pallii tincta */
s32
harena_forma_lapis (
    StatuaStructor* s,
               i32  pallium,
               f32  r,
               f32  g,
               f32  b,
               f32  vis);

b32
harena_formam_lucernae (
        Piscina* piscina,
    HarenaForma* forma,
            b32  accensa);

/* ostium cum gradibus; redde materiam quae lucet */
s32
harena_formam_scalae (
    StatuaStructor* s,
               i32  pallium);

/* circa axem y versam ponere */
vacuum
harena_formam_locare (
           StatuaLocatae* index,
    constans HarenaForma* forma,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  angulus);

/* in via flexa. @directio: positiva ad +z; @devexitas: latus +z
 * deprimitur; @clivus: sursum. Anguli; clivus primus fit */
vacuum
harena_formam_vertere (
           StatuaLocatae* index,
    constans HarenaForma* forma,
      StereometriaVector  locus,
                     f32  directio,
                     f32  devexitas,
                     f32  clivus);

/* circa axem z (in plano picturae) versam ponere */
vacuum
harena_formam_inclinare (
           StatuaLocatae* index,
    constans HarenaForma* forma,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  angulus);

#endif /* HARENA_LATERIS_FORMAE_H */
