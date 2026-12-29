/* harena_acta.h - voluntates pugnae in actis ludi (acta_ludi.h): axes
 * duo (x, z mundi), actiones "ictus" "saltus" "fuga", iussa mutationes
 * morum ("pone pugna.vita 8"). Lusor secundus: axes duo post primi,
 * actiones "ictus_ii" "saltus_ii" "fuga_ii"; acta unius sine eis.
 * Iactus (iactus.h): axes quattuor ultimi (directio, pars portatae;
 * primi, secundi), actiones "iactus" "iactus_ii"; acta sine iactu sine
 * eis scribuntur, et vetera adhuc leguntur. Fauces (harena_fauces.h):
 * actiones "fauces" "fauces_ii", eodem modo voluntariae. Telum
 * (telum.h): actiones "telum" "telum_ii", tentae dum arcus in manu
 * est; aeque voluntariae.
 *
 * Voluntas inscripta eadem ad bitum redit, ergo pugna quoque.
 */
#ifndef HARENA_ACTA_H
#define HARENA_ACTA_H

/* <aedilis corpus="lib/harena_acta.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "chorda.h"
#include "iactus.h"
#include "piscina.h"
#include "pugna.h"

/* ad inscribendum */
b32
harena_acta_creare (
    ActaLudi* acta,
     Piscina* piscina);

/* creare et legere, formae cuiuslibet */
b32
harena_acta_legere (
    ActaLudi* acta,
      chorda  textus,
     Piscina* piscina);

/* ut acta_ludi_scribere, forma minima quae omnia tenet */
chorda
harena_acta_scribere (
    constans ActaLudi* acta,
              Piscina* piscina);

/* ut acta_ludi_addere. Uterque: PUGNA_ATHLETAE; @iactus, @fauces
 * (petitiones) NIHIL licent */
b32
harena_acta_addere (
                   ActaLudi* acta,
     constans PugnaVoluntas* voluntates,
    constans IactusVoluntas* iactus,
               constans b32* fauces);

/* ut acta_ludi_proxima. Uterque: PUGNA_ATHLETAE; @iactus, @fauces
 * (petitiones) NIHIL licent */
b32
harena_acta_proxima (
          ActaLudi* acta,
     PugnaVoluntas* voluntates,
    IactusVoluntas* iactus,
               b32* fauces);

/* directiones ad centesimas, quales in actis servantur */
PugnaVoluntas
harena_acta_voluntas (
    PugnaVoluntas voluntas);

IactusVoluntas
harena_acta_iactus (
    IactusVoluntas voluntas);

#endif /* HARENA_ACTA_H */
