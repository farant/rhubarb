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

/* ARBORES LONGINQUAE (project-specs/longinqua-spec.md gradus II):
 * forma simplex pro quaque arbore procul visa. Mensurae ex formis
 * veris hospitis; color linearis temporis anni. */
nomen structura {
    b32 adest;          /* FALSUM: genus procul non pingitur */
    b32 nivalis;        /* StatuaMateria.nivalis */
    b32 nuda;           /* VERUM: forma non pingitur (arbor lata
                         * hieme: rami nudi procul vix apparent);
                         * materia alpha ZEPHYRUM cum limine */
    b32 conica;         /* VERUM: conus acutus (picea); FALSUM: gleba
                         * rotundior (comae latae, pinus) */
    f32 altitudo[II];   /* arboris iuvenis (aetas 0), veteris (1) */
    f32 latitudo[II];   /* radius comae: iuvenis, veteris */
    f32 color[III];
} TerrenumArborLonginqua;

nomen structura {
    /* numero speciei */
    TerrenumArborLonginqua genera[TERRENUM_ARBORES_MAXIMAE];
    /* arbores summum in statua una; ZEPHYRUM = nullae. Si plures
     * nascuntur, maiores serventur et comae latiores fiunt ne silva
     * rarescat */
                       i32 maximae;
} TerrenumArboresLonginquae;

/* materia arborum longinquarum generis g in statua longinqua
 * arborea: haec plus g */
#define TERRENUM_STATUAE_MATERIA_LONGINQUA XIV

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
 * terrenum_statuam_lenis_struere - idem, sed solum LENITER in rupem
 * transit: clivus cuiusque faciei cum vicinis miscetur (lenis), a
 * TERRENUM_LENIS_IMUS ad TERRENUM_LENIS_SUMMUS color soli in @medium
 * vertitur, et tegula rupis demum a SUMMO incipit. Ita facies singula
 * praerupta inter mitiores non exsilit. Formae, gressus et clivus
 * TERRENUM_RUPIS_CLIVUS aliorum non mutantur: color solus.
 *
 * @medius: color rupis medius (terrenum_rupis_color_medius); NIHIL,
 *          aut materia rupis nulla: ut terrenum_statuam_rupis_struere
 */
#define TERRENUM_LENIS_IMUS    1.1f
#define TERRENUM_LENIS_SUMMUS  2.1f

Statua*
terrenum_statuam_lenis_struere (
           constans TerrenumRegio* regio,
                              f32  x0,
                              f32  z0,
                              f32  latus,
                              f32  passus,
    constans TerrenumRupesMateria* rupes,
                     constans f32* medius,
                          Piscina* piscina);

/* color tegulae medius (in luce lineari), sRGB 0 .. 255. FALSUM:
 * tegula nulla, @rgb intactum */
b32
terrenum_rupis_color_medius (
    constans TerrenumRupesMateria* rupes,
                              f32* rgb);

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

/*
 * terrenum_statuam_longinquam_arboream_struere - idem cum ARBORIBUS
 * LONGINQUIS: arbores cellarum rerum (terrenum_res_cellae: loca,
 * genera, aetates eaedem ac propinquarum) ut formae simplices sine
 * trunco in eadem statua, pars una per genus praesens: genus
 * conicum conus quattuor laterum pede in solo demisso, cetera gleba
 * sedecim facierum (apex imus, cingulum, cingulum minus, apex
 * summus) supra solum pendens. Materiae LONGINQUAE, unilaterales, sine textura, colore
 * @arbores; una per speciem regionis post ceteras semper adest
 * (TERRENUM_STATUAE_MATERIA_LONGINQUA + genus), etiam generis
 * absentis: color earum postea mutari potest.
 *
 * @arbores: NIHIL aut maximae ZEPHYRUM: ut
 *           terrenum_statuam_longinquam_struere
 */
Statua*
terrenum_statuam_longinquam_arboream_struere (
                constans TerrenumRegio* regio,
                                   f32  x0,
                                   f32  z0,
                                   f32  latus,
                                   i32  facies,
                                   i32  pixela,
                                   f32  demissio,
    constans TerrenumArboresLonginquae* arbores,
                               Piscina* piscina);

#endif /* TERRENUM_STATUA_H */
