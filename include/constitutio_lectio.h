/* <aedilis corpus="lib/constitutio_lectio.c"/> */
/* constitutio_lectio.h - plagulae STML in tabulam communem
 *
 * MODULUS declarat solum; ADDITAMENTUM declarat, deinde de tabula
 * dicit:
 *
 *   <additamentum titulus="boreas" versio="1">
 *     <postulatum titulus="aura" versio="1"/>
 *     <declaratio titulus="boreas.frigus" genus="fractus"
 *       praestitutum="0.5" minimum="0" maximum="1"/>
 *     <pone titulus="aura.vis" valor="0.9"/>
 *     <recordum genus="castella.turris" id="boreas.specula">
 *       <pone titulus="altitudo" valor="12"/>
 *     </recordum>
 *     <muta genus="castella.turris" id="castella:porta:3">
 *       <pone titulus="color" valor="canus"/>
 *     </muta>
 *     <remove genus="castella.turris" id="castella:porta:4"/>
 *   </additamentum>
 *
 * PLAGULAE UNA ONERANTUR: declarationes omnium primum, dicta postea,
 * ergo ordo plagularum nihil refert. Additamentum in quo quidquam
 * malum est institutum manet sed vitiatum: causa in statu eius legitur,
 * activari non potest, tabula eo non tangitur. Plagula quae legi
 * nequit aut canoni repugnat nihil instituit.
 *
 * Plagulas ipse vocans legit: hic textus solus accipitur. */

#ifndef CONSTITUTIO_LECTIO_H
#define CONSTITUTIO_LECTIO_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "constitutio.h"

nomen structura {
    constans character* via;      /* pro nuntiis */
                chorda  textus;
} ConstitutioPlagula;

/* vitia: Xar de chorda "via:linea: causa" (NIHIL licet).
 * Redde: VERUM si nullum */
b32
constitutio_plagulas_onerare (
                    Constitutio*  tabula,
    constans ConstitutioPlagula*  plagulae,
                            i32   numerus,
                        Piscina*  piscina,
                            Xar** vitia);

#endif /* CONSTITUTIO_LECTIO_H */
