/* scidularium_materia.h - MATERIAE scidularii: corium, lignum, tofus
 * expolitus; et ornamenta quae corio imprimuntur
 *
 * Tabulae materiae quadratae sunt et REPETUNT. Octeti ita iacent, ut
 * machina quam paucissima legat:
 *
 *   CORIUM    rubrum, viride: relevum; caeruleum: tonus; alpha:
 *             asperitas. Color ipse a libro datur
 *   color     sRGB; alpha: asperitas
 *   normales  rubrum, viride: relevum (viride SURSUM); caeruleum:
 *             apertura (0 cavum obscurum)
 *
 * LIGNUM assis unius est: u secundum fibras, tegula quater longior quam
 * lata ponenda.
 *
 * Omnia ratione integra (fixus.h) praeter ornamenta. Computatio sola.
 */

#ifndef SCIDULARIUM_MATERIA_H
#define SCIDULARIUM_MATERIA_H

/* <aedilis corpus="lib/scidularium_materia.c"/> */

#include "latina.h"
#include "imago_typus.h"
#include "piscina.h"

#define SCIDULARII_MATERIAE_LATUS     DXII
#define SCIDULARII_ORNAMENTI_LATUS    1024  /* cellae; duae iuxta */

nomen structura {
    Imago color;
    Imago normales;
} ScidulariumMateria;

/* FALSUM (omnes tres): memoria deest */
b32
scidularium_corium_generare (
    Piscina* piscina,
      Imago* exitus);

b32
scidularium_lignum_generare (
               Piscina* piscina,
    ScidulariumMateria* exitus);

b32
scidularium_tofum_generare (
               Piscina* piscina,
    ScidulariumMateria* exitus);

/* Ornamenta ordinaria, si Franus nulla dedit: cella sinistra ANGULUS
 * (angulus tegumenti in angulo superiore sinistro cellae), dextra
 * FLOSCULUS dorsi. Tectura in alpha, pro typarium_ex_tectura. */
b32
scidularium_ornamenta_pingere (
    Piscina* piscina,
      Imago* exitus);

#endif /* SCIDULARIUM_MATERIA_H */
