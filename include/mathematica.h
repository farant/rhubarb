/*
 * mathematica.h - sinus, cosinus, arcus tangens, potentia,
 * exponentialis, logarithmus machinae ludorum
 *
 * EADEM BITA IN OMNI MACHINA. Functiones bibliothecae C (sin, cos,
 * atan2, pow, exp) norma IEEE 754 ultimo bito liberae sunt: Apple,
 * Microsoft, GNU aliter rotundant. Numerus qui inde in decisionem
 * venit (ubi turris, quot lapides) mundum alium in alia machina dat.
 * Hae functiones ex sola + - * / et integris fiunt, quae ubique idem
 * dant (vexilla -ffp-contract=off et /fp:precise, issues/00650).
 *
 * GENERATORES has adhibent, non <math.h>. Ex <math.h> licent quae
 * norma exacte definit: sqrt, fabs, floor, ceil, fmod.
 *
 * ACCURATIO: error semper infra unitatem unam loci ultimi (mensurae
 * in lib/mathematica.worklog.md), etiam pro angulis ingentibus.
 * Argumenta f64; f32 vocans ipse convertit:
 *   x = (f32)mathematica_cosinus((f64)angulus);
 *
 * Argumenta specialia ut in norma C: non numerus dat non numerum,
 * sinus infiniti non numerus est, x elevatum ad 0 semper 1 est.
 * Bita NON NUMERI sola (signum, onus) inter machinas differre
 * possunt: ne friantur.
 */

#ifndef MATHEMATICA_H
#define MATHEMATICA_H

/* <aedilis corpus="lib/mathematica.c"/> */

#include "latina.h"

/* angulus in radianis, quilibet */
f64
mathematica_sinus (
    f64 angulus);

f64
mathematica_cosinus (
    f64 angulus);

/* ambo simul: bita eadem ac duae vocationes, reductio semel.
 * @sinus, @cosinus: NIHIL licet */
vacuum
mathematica_sinus_cosinus (
    f64  angulus,
    f64* sinus,
    f64* cosinus);

/* angulus puncti (x, y) ab axe x: [-pi, pi]. ORDO ut atan2: y prius.
 * (0, 0) dat 0 aut pi cum signis, ut atan2 */
f64
mathematica_arcus_tangens (
    f64 y,
    f64 x);

/* e elevatum ad x */
f64
mathematica_exponentialis (
    f64 x);

/* logarithmus naturalis; 0 dat -infinitum, negativus non numerum */
f64
mathematica_logarithmus (
    f64 x);

/* basis elevata ad exponentem; basis negativa exponentem integrum
 * poscit, aliter non numerus */
f64
mathematica_potentia (
    f64 basis,
    f64 exponens);

#endif /* MATHEMATICA_H */
