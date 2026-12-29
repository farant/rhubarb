/* harena_acta.h - voluntas pugnae in actis ludi (acta_ludi.h): axes
 * duo (x, z mundi), actiones "ictus" "saltus" "fuga", iussa mutationes
 * morum ("pone pugna.vita 8")
 *
 * Voluntas inscripta eadem ad bitum redit, ergo pugna quoque.
 */
#ifndef HARENA_ACTA_H
#define HARENA_ACTA_H

/* <aedilis corpus="lib/harena_acta.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "piscina.h"
#include "pugna.h"

b32
harena_acta_creare (
    ActaLudi* acta,
     Piscina* piscina);

/* ut acta_ludi_addere */
b32
harena_acta_addere (
                  ActaLudi* acta,
    constans PugnaVoluntas* voluntas);

/* ut acta_ludi_proxima */
b32
harena_acta_proxima (
         ActaLudi* acta,
    PugnaVoluntas* voluntas);

/* directiones ad centesimas, quales in actis servantur */
PugnaVoluntas
harena_acta_voluntas (
    PugnaVoluntas voluntas);

#endif /* HARENA_ACTA_H */
