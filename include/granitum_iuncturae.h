/*
 * granitum_iuncturae.h - campus iuncturarum graniti (documenti 3.1,
 * 14.2.1): ubi petra fracta est
 *
 * Tres ordines planorum parallelorum petram in CELLULAS secant:
 *
 *     ordo 0 (primus)   prope verticalis, directio 3.1.1
 *     ordo I (alter)    prope verticalis, angulo 3.1.6 a primo
 *     ordo II (crustae) iacens (3.2.2): cellulam supra et infra
 *                       claudit
 *
 * Iunctura 'index' ordinis sui locum secundum normalem habet:
 *
 *     (index + (fortuitum - 0.5) * variatio * 0.9) * spatium
 *
 * ita ordo iuncturarum numquam turbatur et variatio (3.1.4) eas in
 * fascias cogit. Fortuitum ex ratione integra (fixus.h): cellula
 * eadem in omni machina. Cellula (i, j, k) inter iuncturas i et
 * i + I ordinis primi iacet, et cetera.
 *
 * Saxum (genitor_saxum.h) cellula una est; rupes (gradus IV) strues
 * cellularum. Omnes eundem campum legunt, ergo saxum iuxta rupem
 * formam eius continuat.
 *
 * Mensurae in UNITATIBUS MUNDI (granitum_unitates). Axis y sursum;
 * directio 0 ad -z (septentrionem) spectat et dextrorsum crescit.
 */

#ifndef GRANITUM_IUNCTURAE_H
#define GRANITUM_IUNCTURAE_H

/* <aedilis corpus="lib/granitum_iuncturae.c"/> */

#include "latina.h"
#include "polyhedrum.h"

#define GRANITUM_IUNCTURAE_ORDINES  III

nomen structura {
    /* normalis cuiusque ordinis, unitaria */
    StereometriaVector normales[GRANITUM_IUNCTURAE_ORDINES];
                   f32 spatia[GRANITUM_IUNCTURAE_ORDINES];
                   f32 variatio;   /* [0, 1] */
                   i32 semen;
} GranitumIuncturae;

/*
 * granitum_iuncturae_parare - campum ex parametris familiae parare
 *
 * @valores: GRANITUM_PARAMETRA valores (extra fines coguntur)
 *
 * Redde: FALSUM si argumenta NIHIL
 */
b32
granitum_iuncturae_parare (
         constans f32* valores,
                  i32  semen,
    GranitumIuncturae* exitus);

/* locus iuncturae secundum normalem ordinis sui; argumenta prava:
 * 0 */
f32
granitum_iuncturae_locus (
    constans GranitumIuncturae* iuncturae,
                           i32  ordo,
                           s32  index);

/* cellula quae punctum tenet: indices trium ordinum */
vacuum
granitum_iuncturae_cellula (
    constans GranitumIuncturae* iuncturae,
            StereometriaVector  punctum,
                           s32  indices[GRANITUM_IUNCTURAE_ORDINES]);

/* sex plana cellulae: plana[II * o] latus inferius ordinis o
 * (normalis versa), plana[II * o + I] latus superius */
vacuum
granitum_iuncturae_plana (
    constans GranitumIuncturae* iuncturae,
                  constans s32  indices[GRANITUM_IUNCTURAE_ORDINES],
              PolyhedrumPlanum  plana[VI]);

/* centrum cellulae: ubi tria plana media concurrunt */
StereometriaVector
granitum_iuncturae_centrum (
    constans GranitumIuncturae* iuncturae,
                  constans s32  indices[GRANITUM_IUNCTURAE_ORDINES]);

#endif /* GRANITUM_IUNCTURAE_H */
