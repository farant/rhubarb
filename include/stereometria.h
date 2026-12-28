/*
 * stereometria.h - mathematica spatii: vectores, quaterniones, matrices
 *
 * Fundamentum simulacrorum (project-specs/simulacra-spec.md IV.1) et
 * corporum rigidorum: vector trium f32, quaternio, matrix IV x IV,
 * matrix ternaria (III x III). Functiones purae, valores per copiam;
 * nihil de simulacris, plagulis aut pixelis scit.
 *
 * CONVENTIONES (semel hic, ubique servatae):
 *   - manus dextera; +y sursum; oculus per -z spectat
 *   - matrix columnis primum: e[columna * IV + ordo]; translatio in
 *     e[XII], e[XIII], e[XIV]
 *   - vector columna est: p' = M * p. In a * b, b PRIMUM applicatur
 *   - anguli in radianis
 *   - quaternio (x, y, z, w), w pars scalaris (ordo glTF)
 *
 * EADEM BITA IN OMNI MACHINA: functio quae sola + - * / et sqrt
 * adhibet eadem bita dat in Mac, Linux, Windows (IEEE 754; vexilla
 * -ffp-contract=off et /fp:precise, issues/00650). Bibliothecam
 * mathematicam systematis (sin, cos, tan, acos), ergo bita quae inter
 * machinas differre POSSUNT, hae solae adhibent:
 *   stereometria_quaternio_ex_axe, stereometria_quaternio_slerp,
 *   stereometria_rotatio_x, stereometria_rotatio_y,
 *   stereometria_perspectiva, stereometria_perspectiva_inversa
 * Simulatio quae iterari debet eas in gradu suo non vocat. Porta:
 * probatio_stereometria, sectio "bita".
 *
 * matrix.h et quaternio.h domus algebra exacta sunt (Z, Q), non haec.
 */

#ifndef STEREOMETRIA_H
#define STEREOMETRIA_H

/* <aedilis corpus="lib/stereometria.c"/> */

#include "latina.h"

#define STEREOMETRIA_PI 3.14159265358979323846f

nomen structura {
    f32 x;
    f32 y;
    f32 z;
} StereometriaVector;

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} StereometriaQuaternio;

nomen structura {
    f32 e[XVI];
} StereometriaMatrix;

/* III x III, columnis primum: e[columna * III + ordo] */
nomen structura {
    f32 e[IX];
} StereometriaTernaria;


/* ==================================================
 * Vectores
 * ================================================== */

StereometriaVector
stereometria_vector (
    f32 x,
    f32 y,
    f32 z);

StereometriaVector
stereometria_addere (
    StereometriaVector a,
    StereometriaVector b);

/* a - b */
StereometriaVector
stereometria_subtrahere (
    StereometriaVector a,
    StereometriaVector b);

StereometriaVector
stereometria_scalare (
    StereometriaVector a,
                   f32 s);

/* productum scalare (a . b) */
f32
stereometria_productum (
    StereometriaVector a,
    StereometriaVector b);

/* productum vectoriale (a x b): x crux y = z */
StereometriaVector
stereometria_crux (
    StereometriaVector a,
    StereometriaVector b);

f32
stereometria_longitudo (
    StereometriaVector a);

/* longitudo I; vector nullus manet nullus (numquam per 0 dividit) */
StereometriaVector
stereometria_normalizare (
    StereometriaVector a);

/* a + (b - a) * t; t extra [0, 1] extrapolat */
StereometriaVector
stereometria_miscere (
    StereometriaVector a,
    StereometriaVector b,
                   f32 t);


/* ==================================================
 * Quaterniones
 * ================================================== */

/* (0, 0, 0, 1) */
StereometriaQuaternio
stereometria_quaternio_identitas (
    vacuum);

/* longitudo I; quaternio nullus fit identitas */
StereometriaQuaternio
stereometria_quaternio_normalizare (
    StereometriaQuaternio q);

/* interpolatio sphaerica, via brevior (b invertitur si a . b < 0);
 * prope parallelos (a . b > 0.9995) linealiter miscet et normalizat.
 * t = 0 -> a, t = 1 -> b (aut -b, rotatio eadem) */
StereometriaQuaternio
stereometria_quaternio_slerp (
    StereometriaQuaternio a,
    StereometriaQuaternio b,
                      f32 t);

/* a * b (Hamilton): rotatio b PRIMA, deinde a. Non normalizat */
StereometriaQuaternio
stereometria_quaternio_multiplicare (
    StereometriaQuaternio a,
    StereometriaQuaternio b);

/* (-x, -y, -z, w): rotatio inversa, si q normalizatus est */
StereometriaQuaternio
stereometria_quaternio_coniugare (
    StereometriaQuaternio q);

/* v rotatione q versus (ex spatio corporis in mundum); q normalizatus
 * exspectatur */
StereometriaVector
stereometria_quaternio_vertere (
    StereometriaQuaternio q,
       StereometriaVector v);

/* v rotatione inversa versus (ex mundo in spatium corporis); q
 * normalizatus exspectatur */
StereometriaVector
stereometria_quaternio_revertere (
    StereometriaQuaternio q,
       StereometriaVector v);

/* rotatio anguli (radiani, manus dextera) circa axem; axis hic
 * normalizatur, axis nullus dat identitatem. SIN ET COS systematis
 * adhibet: bita inter machinas differre possunt (vide supra) */
StereometriaQuaternio
stereometria_quaternio_ex_axe (
    StereometriaVector axis,
                   f32 angulus);

/* q per tempus velocitate angulari (radiani per secundam, in spatio
 * MUNDI) provectus: q + (tempus / 2) * velocitas * q, normalizatum.
 * Sine sin et cos. Angulus gradus unius est 2 * atan(a / 2), ubi a =
 * |velocitas| * tempus: paulo minor quam a (a = 0.1: pars 0.0008;
 * a = 1: pars 0.07), axis exactus */
StereometriaQuaternio
stereometria_quaternio_provehere (
    StereometriaQuaternio q,
       StereometriaVector velocitas,
                      f32 tempus);


/* ==================================================
 * Matrices
 * ================================================== */

StereometriaMatrix
stereometria_identitas (
    vacuum);

/* a * b: b primum applicatur */
StereometriaMatrix
stereometria_multiplicare (
    StereometriaMatrix a,
    StereometriaMatrix b);

StereometriaMatrix
stereometria_translatio (
    StereometriaVector t);

/* rotatio circa axem x: +y versus +z it */
StereometriaMatrix
stereometria_rotatio_x (
    f32 angulus);

/* rotatio circa axem y: +x versus -z it */
StereometriaMatrix
stereometria_rotatio_y (
    f32 angulus);

/* translatio * rotatio * scala (scala prima applicatur); rotatio
 * normalizata exspectatur */
StereometriaMatrix
stereometria_ex_trs (
       StereometriaVector translatio,
    StereometriaQuaternio rotatio,
       StereometriaVector scala);

/* matrix generalis in translationem, rotationem, scalam resoluta
 * (nodus glTF cum 'matrix'). Scala ex longitudinibus columnarum;
 * determinans negativus scalam x negat. Columna nulla: scala 0,
 * rotatio identitas. Obliquitas (shear) amittitur. */
vacuum
stereometria_in_trs (
       StereometriaMatrix  m,
       StereometriaVector* translatio,
    StereometriaQuaternio* rotatio,
       StereometriaVector* scala);

/* perspectiva: campus_y angulus verticalis totus, ratio = latitudo /
 * altitudo, 0 < prope < procul. Post divisionem per w: z = -prope
 * fit -1, z = -procul fit +1; x et y visibilia in [-1, 1] */
StereometriaMatrix
stereometria_perspectiva (
    f32 campus_y,
    f32 ratio,
    f32 prope,
    f32 procul);

/* perspectiva PROFUNDITATIS INVERSAE, sine plano longinquo, pro
 * machina graphica (project-specs/pictura-gpu-spec.md, regula VII).
 * campus_y et ratio ut stereometria_perspectiva; 0 < prope. Post
 * divisionem per w: z = -prope fit 1, z ad infinitum it ad 0 (z' =
 * prope / -z); x et y visibilia in [-1, 1] */
StereometriaMatrix
stereometria_perspectiva_inversa (
    f32 campus_y,
    f32 ratio,
    f32 prope);

/* punctum (w = 1) transformatum; *w = w exitus, NON divisum (vocator
 * dividit - perspectiva). w NIHIL licet */
StereometriaVector
stereometria_punctum_transformare (
    StereometriaMatrix  m,
    StereometriaVector  p,
                   f32* w);

/* directio (w = 0): sine translatione */
StereometriaVector
stereometria_directionem_transformare (
    StereometriaMatrix m,
    StereometriaVector d);


/* ==================================================
 * Matrices ternariae (III x III)
 *
 * Rotationes et inertiae corporum rigidorum. Omnes sola + - * /
 * adhibent.
 * ================================================== */

/* rotatio quaternionis; q normalizatus exspectatur. Columnae sunt axes
 * corporis in mundo; eadem elementa ac stereometria_ex_trs */
StereometriaTernaria
stereometria_ternaria_ex_quaternione (
    StereometriaQuaternio q);

/* a * b: b primum applicatur */
StereometriaTernaria
stereometria_ternaria_multiplicare (
    StereometriaTernaria a,
    StereometriaTernaria b);

StereometriaTernaria
stereometria_ternaria_transponere (
    StereometriaTernaria m);

/* m * v */
StereometriaVector
stereometria_ternaria_applicare (
    StereometriaTernaria m,
      StereometriaVector v);

/* inversa matricis SYMMETRICAE (inertia, massa efficax). Diagonalis et
 * triangulum superius sola leguntur (e[III], e[VI], e[VII]); fructus
 * exacte symmetricus est.
 *
 * Redde: VERUM si inversa est. FALSUM, et *inversa tota nulla (corpus
 * quod nihil movet), si m singularis est: determinans matricis per
 * elementum maximum divisae infra 0.000001 iacet, aut elementum
 * maximum infra 1e-30, aut elementum non finitum. */
b32
stereometria_ternaria_symmetrica_inversa (
     StereometriaTernaria  m,
     StereometriaTernaria* inversa);

#endif /* STEREOMETRIA_H */
