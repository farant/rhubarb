/* terrenum_viae.h - viae (orbis_viae.h) in solo subtili
 *
 * Lineae viarum fiunt STATIONES: per IV unitates libra viae computatur
 * ex solo vero, secundum viam lenita, ne ultra modum effossa aut
 * aggerata sit nec, ubi terra sinit, nimis ardua. Pro puncto quolibet
 * deinde dicitur quam longe via absit et ad quam libram iaceat;
 * terrenum (TerrenumRegio.via) solum, colorem, plantas ex hoc facit.
 *
 * Bivium libram unam habet: viae ibi iunguntur sine gradu.
 *
 * TRANSITUS: ubi via aquam transit, solum verum per unitates singulas
 * legitur. Rivus humilis inter ripas humiles VADUM est: ripa et alveus
 * manent, via per aquam it. Aqua altior aut fauces: PONS a ripa ad
 * ripam; sub eo nec solum nec color viae est, et ripae humiles
 * aggerantur ut pons supra aquam stet. Statuae: viae_opera.h.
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

#define TERRENUM_VIAE_TRANSITUS_MAXIMI  CXXVIII
#define TERRENUM_VIAE_SINE_AQUA         (-900.0f)   /* infra: nulla */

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

nomen structura {
    f32 x0;            /* caput et finis: ripae siccae, in media via */
    f32 z0;
    f32 y0;            /* libra viae ibi */
    f32 x1;
    f32 z1;
    f32 y1;
    f32 aqua;          /* superficies summa inter ripas */
    f32 imum;          /* solum infimum inter ripas */
    f32 madida;        /* unitates viae sub aqua */
    f32 dimidium;      /* viae */
    i32 genus;         /* ORBIS_TRANSITUS_* */
    i32 via_genus;     /* ORBIS_VIA_* */
    s32 via;           /* index in OrbisViae */
} TerrenumViaeTransitus;

/* transitus omnes, ordine viarum; NIHIL et 0 si nulli */
constans TerrenumViaeTransitus*
terrenum_vias_transitus (
    constans TerrenumVias* viae,
                      s32* numerus);

/* unitates viae; 0 si index pravus */
f32
terrenum_vias_longitudo (
    constans TerrenumVias* viae,
                      s32  index);

/* idem sine iudicio, etiam in ponte et aqua; @dimidium viae ibi. FALSUM:
 * extra viam */
b32
terrenum_vias_iter (
    constans TerrenumVias* viae,
                      s32  index,
                      f32  iter,
                      f32* x,
                      f32* z,
                      f32* d_x,
                      f32* d_z,
                      f32* dimidium);

/* punctum in media via, @iter unitates a capite, et directio. FALSUM:
 * extra viam, aut ibi iuxta stare non licet (pons, aqua) */
b32
terrenum_vias_punctum (
    constans TerrenumVias* viae,
                      s32  index,
                      f32  iter,
                      f32* x,
                      f32* z,
                      f32* d_x,
                      f32* d_z);

/* ORBIS_VIA_*; -I si index pravus (viae: 0, 1 .. donec -I) */
s32
terrenum_vias_genus (
    constans TerrenumVias* viae,
                      s32  index);

/* LOCA ad quae viae ferunt, chartae nota: nihil in terra mutant */
enumeratio {
    TERRENUM_VIARUM_OPPIDUM = 0,
    TERRENUM_VIARUM_PORTUS
};

#define TERRENUM_VIARUM_LOCI_MAXIMI  XVI

nomen structura {
    f32 x;             /* unitates */
    f32 z;
    i32 genus;         /* TERRENUM_VIARUM_* */
} TerrenumViarumLocus;

/* antequam operarii legant. FALSUM: plena */
b32
terrenum_vias_locum_addere (
    TerrenumVias* viae,
             f32  x,
             f32  z,
             i32  genus);

/* NIHIL et 0 si nulla */
constans TerrenumViarumLocus*
terrenum_vias_loca (
    constans TerrenumVias* viae,
                      s32* numerus);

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
