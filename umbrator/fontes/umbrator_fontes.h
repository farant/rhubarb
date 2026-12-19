/* umbrator_fontes.h - plagulae umbratoris ex disco
 *
 * Plagulam radicis et omnes quas (per quotlibet gradus) includit
 * legit et tabulam fontium pro umbrator_iudicare reddit. Via in
 * 'includere "X"' ad DIRECTORIUM RADICIS refertur (directorium unum).
 *
 * Via radicis in tabula NOMEN PLAGULAE solum est ("lucidus.umbrator"),
 * ut culpae et '#line' nomen breve ferant; via inclusae ut scripta.
 * Plagula inclusa quae legi non potest omittitur: iudex eam ut
 * INCLUSIO_IGNOTA cum loco refert.
 */

#ifndef UMBRATOR_FONTES_H
#define UMBRATOR_FONTES_H

#include "latina.h"
#include "piscina.h"
#include "umbrator_iudex.h"

#define UMBRATOR_FONTES_MAXIMI LXIV

nomen structura {
          UmbratorFons  fontes[UMBRATOR_FONTES_MAXIMI];
                   i32  numerus;
    constans character* radix;     /* via radicis in tabula */
} UmbratorFontes;

/* FALSUM = radix legi non potest, tabula plena aut memoria deficit */
b32
umbrator_fontes_legere (
               Piscina* piscina,
    constans character* via_radicis,
        UmbratorFontes* fontes);

#endif /* UMBRATOR_FONTES_H */
