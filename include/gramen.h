/* gramen.h - GRAMEN soli generati (project-specs/gramen-spec.md,
 * gradus I): omnes laminae tesserae unius ut STATUA UNA, ex semine
 * semel structa. Pictio una per tesseram; nihil per caespitem in
 * quadro computatur.
 *
 * CAESPES: aliquot laminae circa radicem unam; LAMINA triangulum
 * unum est (basis lata, apex acutus). Coordinatae texturae laminae
 * NON texturam legunt: t altitudo in lamina est (0 radix, 1 apex),
 * s sors caespitis (0 .. 1). Umbrator herbosus
 * (lib/umbratores/herbosus.umbrator) colorem ex textura SOLI sub
 * lamina legit (StatuaMateria.herbosa): gramen procul in colorem
 * soli sine sutura desinit.
 *
 * UBI CRESCIT (gramen_copia): non sub aqua nec in harena iuxta eam,
 * non in clivo arduo, non in saxeto; rarius sub arboribus. Radix in
 * FACIE soli stat (terrenum_faciei_altitudo, passu eodem ac statua
 * soli), non in altitudine generatoris cruda.
 *
 * PURA: mundum per regionem solam tangit; cellae caespitum mundi
 * totius sunt (tessera vicina eosdem caespites ad oram non iterat).
 *
 * USUS:
 *   GramenMores m = gramen_mores_ordinarii();
 *   Statua* g = gramen_tesseram_struere(&regio, x0, z0, 32.0f, 1.0f,
 *       &m, &solum->texturae[0], piscina, NIHIL);
 */
/* <aedilis corpus="lib/gramen.c"/> */
#ifndef GRAMEN_H
#define GRAMEN_H

#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"
#include "statua.h"
#include "terrenum.h"

#define GRAMEN_DENSITAS_MINIMA  0.25f
#define GRAMEN_DENSITAS_MAXIMA  16.0f
#define GRAMEN_LAMINAE_MAXIMAE  VIII

/* pars caespitum quae loco (x, z) maneat, 0 .. 1: PURA sit */
nomen f32 (*GramenPars) (
    constans vacuum* datum,
                f32  x,
                f32  z);

nomen structura {
    f32 densitas;   /* caespites per unitatem quadratam in prato
                     * aperto (GRAMEN_DENSITAS_MINIMA .. MAXIMA) */
    i32 laminae;    /* per caespitem (I .. GRAMEN_LAMINAE_MAXIMAE) */
    f32 altitudo;   /* altitudo media laminae, in unitatibus */
    f32 latitudo;   /* latitudo laminae ad radicem */
    /* locus exceptus (lacuna fontis): caespites ceteri iidem manent.
     * NIHIL: nullus */
         GramenPars  pars;
    constans vacuum* partis_datum;
} GramenMores;

nomen structura {
    i32 caespites;
    i32 triangula;
} GramenNumeri;

/* densitas IX, laminae V, altitudo 0.38, latitudo 0.07 */
GramenMores
gramen_mores_ordinarii (
    vacuum);

/*
 * gramen_copia - quota pars caespitum loco crescat (0 .. 1)
 *
 * @altitudo: altitudo soli loco
 * @clivus:   ascensus per unitatem itineris (0 planum)
 *
 * 0 sub aqua et minus 0.35 supra eam, in clivo 1.2 aut maiore, in
 * saxeto 0.6 aut maiore; sub silva densa ad 0.3 minuitur. Regio
 * NIHIL: 0.
 */
f32
gramen_copia (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  altitudo,
                       f32  clivus);

/*
 * gramen_tegimen - quantum gramen loco rem parvam in humo stantem
 * tegat: pars caespitum (copia et maculae) per altitudinem laminarum
 *
 * 0 solum nudum; circa 0.5 pratum medium; supra I gramen altum et
 * densum (fascia laeta ad pedem operis). Eadem regula qua gramen ipsum
 * seritur, sed inter angulos faciei linealis non est: aestimatio, non
 * numerus caespitum. Tempus anni et GramenMores non videt. Regio NIHIL: 0.
 */
f32
gramen_tegimen (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/*
 * gramen_tesseram_struere - gramen quadrati unius ut statua
 *
 * @x0, @z0, @latus: quadratum in mundo (statua in unitatibus mundi,
 *           locatio identitas)
 * @passus:  latus faciei soli; IDEM ac statuae soli esse debet (ut
 *           radices in faciebus stent)
 * @solum:   textura soli quadrati eiusdem. NON transcribitur: pixela
 *           vivere debent dum statua vivit (pictor texturam per
 *           pixela agnoscit: gramen et solum texturam UNAM habent)
 * @numeri:  NIHIL licet; etiam cum redditur NIHIL impletur
 *
 * Statua: nodus unus, pars una, materia una (herbosa = latus,
 * bilateralis). Eadem argumenta, statua eadem octetim.
 *
 * Redde: NIHIL si argumenta prava, nullus caespes crescit, aut
 * memoria deficit
 */
Statua*
gramen_tesseram_struere (
    constans TerrenumRegio* regio,
                       f32  x0,
                       f32  z0,
                       f32  latus,
                       f32  passus,
      constans GramenMores* mores,
            constans Imago* solum,
                   Piscina* piscina,
              GramenNumeri* numeri);

#endif /* GRAMEN_H */
