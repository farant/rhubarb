/* <aedilis corpus="lib/constitutio_additamenta.c"/> */
/* constitutio_additamenta.h - additamenta EX PLAGULIS in tabulam
 * communem: legere, instituere (constitutio_lectio.h), activare
 *
 * HOC CURSU SOLUM activantur: acta id nesciunt. Ordo plagularum nihil
 * refert: postulatum post dependens nominari potest. Modulus in plagula
 * declaratus instituitur, non activatur.
 *
 * USUS:
 *   vitia = xar_creare(piscina, magnitudo(chorda));
 *   si (!constitutio_additamenta_onerare(tabula, viae, viarum,
 *       piscina, vitia))
 *       vitia homini ostendere: "via: causa"
 */

#ifndef CONSTITUTIO_ADDITAMENTA_H
#define CONSTITUTIO_ADDITAMENTA_H

#include "latina.h"
#include "piscina.h"
#include "xar.h"
#include "constitutio.h"

/* @vitia: Xar de chorda "via: causa", a vocante creatus; causae
 * adduntur. @piscina: ut tabula vivat. Redde: FALSUM si plagula legi
 * nequit, prava est, aut additamentum recusatur */
b32
constitutio_additamenta_onerare (
                         Constitutio* tabula,
       constans character* constans* viae,
                                 i32  viarum,
                             Piscina* piscina,
                                 Xar* vitia);

/* "praefixum: causa" vitiis addere, forma eadem */
vacuum
constitutio_vitium_addere (
                    Xar* vitia,
                Piscina* piscina,
     constans character* praefixum,
     constans character* causa);

#endif /* CONSTITUTIO_ADDITAMENTA_H */
