/* hypogeum_castra.h - CASTRA: cubiculum in quo mercator considit
 *
 * Post hypogeum_struere: interdum cubiculum unum sine munere castra
 * fit, plana et sine creaturis. Solum ceterum idem manet, ergo porta,
 * clavis et viae ut prius perfici possunt.
 *
 * RES CASTRORUM in angulo cubiculi stant, a mediis viis remotae:
 * tentorium, mercator, ignis, cista (hae corpora sistunt) et ante eas
 * tres merces in tapetibus (quas transire licet). Regula et pictura
 * loca eadem hinc legunt; unitates, a medio cubiculi.
 *
 * USUS:
 *   hypogeum_struere(...);
 *   (vacuum)hypogeum_castra_ponere(&solum, 60);
 *   k = hypogeum_castra_cubiculum(&solum);    HYPOGEUM_ABEST: nulla
 */
#ifndef HYPOGEUM_CASTRA_H
#define HYPOGEUM_CASTRA_H

/* <aedilis corpus="lib/hypogeum_castra.c"/> */

#include "latina.h"
#include "hypogeum.h"

#define HYPOGEUM_CASTRA_MERCES 3

nomen enumeratio {
    HYPOGEUM_CASTRA_TENTORIUM = ZEPHYRUM,
    HYPOGEUM_CASTRA_MERCATOR,
    HYPOGEUM_CASTRA_IGNIS,
    HYPOGEUM_CASTRA_CISTA,
    HYPOGEUM_CASTRA_RES
} HypogeumCastraRes;

nomen structura {
    f32 x;
    f32 z;
    f32 latus;                   /* capsae; 0: transitur */
} HypogeumCastraLocus;

/* @centesimae 0 .. 100: quotiens solum castra habeat. Redde:
 * cubiculum aut HYPOGEUM_ABEST */
s32
hypogeum_castra_ponere (
    Hypogeum* solum,
         s32  centesimae);

s32
hypogeum_castra_cubiculum (
    constans Hypogeum* solum);

HypogeumCastraLocus
hypogeum_castra_locus (
    HypogeumCastraRes res);

/* @index 0 .. HYPOGEUM_CASTRA_MERCES - I */
HypogeumCastraLocus
hypogeum_castra_merx (
    i32 index);

#endif /* HYPOGEUM_CASTRA_H */
