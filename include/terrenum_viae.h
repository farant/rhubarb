/* terrenum_viae.h - viae (orbis_viae.h) in solo subtili
 *
 * Lineae viarum fiunt STATIONES: per IV unitates libra viae computatur
 * ex solo vero, secundum viam lenita, ne ultra modum effossa aut
 * aggerata sit nec, ubi terra sinit, nimis ardua. Pro puncto quolibet
 * deinde dicitur quam longe via absit et ad quam libram iaceat;
 * terrenum (TerrenumRegio.via) solum, colorem, plantas ex hoc facit.
 *
 * Bivium libram unam habet: viae ibi iunguntur sine gradu. Ubi via
 * aquam transit (vadum, pons) solum ripae manet.
 *
 * Index per cellas: punctum procul a viis nihil constat. Quaerere PURUM
 * est: operarii simul legere possunt.
 *
 * USUS:
 *   TerrenumVias* v = terrenum_vias_parare(piscina, &regio, viae,
 *       x0, z0, latus);
 *   regio.via.quaerere = terrenum_vias_quaerere;
 *   regio.via.datum    = v;
 */
#ifndef TERRENUM_VIAE_H
#define TERRENUM_VIAE_H

/* <aedilis corpus="lib/terrenum_viae.c"/> */

#include "latina.h"
#include "orbis_viae.h"
#include "piscina.h"
#include "terrenum.h"

nomen structura TerrenumVias TerrenumVias;

/* solum hic legitur: 'regio' vias nondum habeat. (x0, z0) angulus,
 * 'latus' quadrati in unitatibus. NIHIL si argumentum aut memoria
 * deest */
TerrenumVias*
terrenum_vias_parare (
                   Piscina* piscina,
    constans TerrenumRegio* regio,
        constans OrbisViae* viae,
                       s32  x0,
                       s32  z0,
                       s32  latus);

/* TerrenumViamQuaerere; datum: TerrenumVias */
b32
terrenum_vias_quaerere (
       constans vacuum* datum,
                   f32  x,
                   f32  z,
     TerrenumViaeLocus* locus);

/* quantum via (orbis: viae[index]) summum fodiatur et aggeretur, et
 * clivus eius maximus; ad probandum. FALSUM: index pravus */
b32
terrenum_vias_mensurare (
    constans TerrenumVias* viae,
                      s32  index,
                      f32* fossum,
                      f32* aggeratum,
                      f32* clivus);

#endif /* TERRENUM_VIAE_H */
