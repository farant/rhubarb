/* harena_acta.h - voluntates pugnae in actis ludi (acta_ludi.h): axes
 * duo (x, z mundi), actiones "ictus" "saltus" "fuga", iussa mutationes
 * morum ("pone pugna.vita 8"). Lusor secundus: axes duo post primi,
 * actiones "ictus_ii" "saltus_ii" "fuga_ii"; acta unius sine eis.
 *
 * Voluntas inscripta eadem ad bitum redit, ergo pugna quoque.
 */
#ifndef HARENA_ACTA_H
#define HARENA_ACTA_H

/* <aedilis corpus="lib/harena_acta.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "chorda.h"
#include "piscina.h"
#include "pugna.h"

/* ad inscribendum */
b32
harena_acta_creare (
    ActaLudi* acta,
     Piscina* piscina);

/* creare et legere, unius aut duorum */
b32
harena_acta_legere (
    ActaLudi* acta,
      chorda  textus,
     Piscina* piscina);

/* ut acta_ludi_scribere, forma unius si secundus nihil voluit */
chorda
harena_acta_scribere (
    constans ActaLudi* acta,
              Piscina* piscina);

/* ut acta_ludi_addere. : PUGNA_ATHLETAE */
b32
harena_acta_addere (
                  ActaLudi* acta,
    constans PugnaVoluntas* voluntates);

/* ut acta_ludi_proxima. : PUGNA_ATHLETAE */
b32
harena_acta_proxima (
         ActaLudi* acta,
    PugnaVoluntas* voluntates);

/* directiones ad centesimas, quales in actis servantur */
PugnaVoluntas
harena_acta_voluntas (
    PugnaVoluntas voluntas);

#endif /* HARENA_ACTA_H */
