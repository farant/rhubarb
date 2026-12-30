/* vorago_acta.h - voluntas voraginis in actis ludi (acta_ludi.h): axes
 * duo ad centesimas, actio "iacit" */

#ifndef VORAGO_ACTA_H
#define VORAGO_ACTA_H

/* <aedilis corpus="lib/vorago_acta.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "piscina.h"
#include "vorago_ludus.h"

b32
vorago_acta_creare (
    ActaLudi* acta,
     Piscina* piscina);

/* voluntas ad centesimas, qualis in actis servatur: ludus hanc agat */
VoragoVoluntas
vorago_acta_rotundare (
    VoragoVoluntas voluntas);

/* ut acta_ludi_addere */
b32
vorago_acta_addere (
                   ActaLudi* acta,
    constans VoragoVoluntas* voluntas);

/* ut acta_ludi_proxima */
b32
vorago_acta_proxima (
          ActaLudi* acta,
    VoragoVoluntas* voluntas);

#endif /* VORAGO_ACTA_H */
