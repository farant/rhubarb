/* terrenum_statua.h - regio generata ut STATUA una, quam mundus ut
 * locum legit (project-specs/terrenum-spec.md VI gradus III ad V,
 * via brevissima: nihil in machina mutatur)
 *
 * Statua nodos signatos habet, ut locus manu factus (statua.h,
 * mundus_solum.h):
 *   solum    GRESSIBILE  solum in facies planas sectum, textura
 *                        colorum desuper picta
 *   aqua     AQUA        planum unum in altitudine aquae
 *   trunci   SOLIDUM     trunci arborum
 *   saxa     SOLIDUM     saxa
 *   ornatus  (nullum)    comae arborum, harundines, flores
 *
 * Ergo tabula gressus (mundus_solum_struere) ex statua ipsa fit:
 * aqua obstat, trunci et saxa obstant, cetera ambulantur.
 *
 * RUPES: facies soli cuius clivus TERRENUM_RUPIS_CLIVUS aequat aut
 * superat in parte sua est (nodus solum, materia propria): colore
 * petrae uno, aut - materia rupis data - tegula proiecta
 * (statua.h: StatuaMateria.proiecta).
 *
 * ADUMBRATIO: res formae simplices sunt (coni, arcae), non res
 * plasticae; regio tota statua UNA est, sine tesseris.
 */
/* <aedilis corpus="lib/terrenum_statua.c"/> */
#ifndef TERRENUM_STATUA_H
#define TERRENUM_STATUA_H

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "terrenum.h"

#define TERRENUM_STATUAE_NODI V

/* MATERIA RUPIS: tegula (color, relevum, tabula physica) quae in
 * facies praeruptas proicitur. Imagines NON copiantur: pixela
 * earum vivere debent quamdiu statua vivit. */
nomen structura {
    constans Imago* color;      /* necessaria */
    constans Imago* normales;   /* NIHIL: sine relevo */
    constans Imago* physica;    /* NIHIL: sine tabula physica */
               f32  tegula;     /* latus tegulae in unitatibus */
               f32  mixtio;     /* StatuaMateria.mixtio; 0 nulla */
} TerrenumRupesMateria;

/* nomina nodorum, ordine nodorum statuae (pro scriptore GLB) */
constans character*
terrenum_statuae_nodi_titulus (
    i32 nodus);

/*
 * terrenum_statuam_struere - quadratum regionis in statuam
 *
 * @x0, @z0: angulus quadrati in mundo
 * @latus:   latus quadrati (unitates)
 * @passus:  latus faciei soli (unitates); I ordinarium
 *
 * Res (arbor, saxum ...) quadrati est in quo pes eius stat; forma
 * eius marginem quadrati excedere potest. Quadrata vicina ergo sine
 * hiatu et sine re bis posita iunguntur (terrenum_tesserae.h).
 *
 * Statua finita est (statua_finire), unitates mundi tenet.
 *
 * Redde: NIHIL si argumenta prava (latus aut passus non positivus,
 * plus quam MMXLVIII facies in latere) aut memoria deficit
 */
Statua*
terrenum_statuam_struere (
    constans TerrenumRegio* regio,
                       f32  x0,
                       f32  z0,
                       f32  latus,
                       f32  passus,
                   Piscina* piscina);

/*
 * terrenum_statuam_rupis_struere - idem, facies praeruptae materia
 * rupis data pictae. Statua texturas rupis solum fert si facies
 * praeruptas habet. Materia NIHIL, sine colore aut tegula non
 * positiva: ut terrenum_statuam_struere (color petrae unus).
 */
Statua*
terrenum_statuam_rupis_struere (
           constans TerrenumRegio* regio,
                              f32  x0,
                              f32  z0,
                              f32  latus,
                              f32  passus,
    constans TerrenumRupesMateria* rupes,
                          Piscina* piscina);

/*
 * terrenum_statuam_longinquam_struere - quadratum regionis ut RES
 * LONGINQUA (project-specs/longinqua-spec.md gradus I): solum SOLUM,
 * @facies facies in latere, sine aqua, sine rebus (arbores, saxa,
 * flores), sine rupe separata - pars una, materia una. Textura
 * @pixela texelorum in latere, color cuiusque EX GENERATORE (altitudo
 * et clivus veri, non faciei latae: rupes in colore manet). Vertices
 * @demissio unitatibus DEMISSI (ne cum solo propinquo certent ubi
 * utrumque pingitur). Materiae LONGINQUAE (StatuaMateria.longinqua),
 * nivales et virides ut solum propinquum.
 *
 * Eadem terrenum_altitudo ac solum propinquum: in angulis facierum
 * latarum altitudo eadem (minus demissionem).
 *
 * Redde: NIHIL si argumenta prava aut memoria deficit
 */
Statua*
terrenum_statuam_longinquam_struere (
    constans TerrenumRegio* regio,
                       f32  x0,
                       f32  z0,
                       f32  latus,
                       i32  facies,
                       i32  pixela,
                       f32  demissio,
                   Piscina* piscina);

#endif /* TERRENUM_STATUA_H */
