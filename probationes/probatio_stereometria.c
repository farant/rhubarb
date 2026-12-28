/* probatio_stereometria.c - mathematica spatii (stereometria.h)
 *
 * vectores: crux dextera, productum, longitudo, normalizatio (nullus
 * manet nullus), mixtio. rotationes: y fert +x in -z, x fert +y in
 * +z. trs: scala prima, deinde rotatio, deinde translatio; aequat
 * multiplicationem. multiplicare: b primum. slerp: fines, medium, via
 * brevior, prope parallelos. perspectiva: prope -> -1, procul -> +1.
 * in_trs: compositum resolvitur in partes suas (et scala negativa).
 * algebra quaternionum: productum = rotationes compositae, vertere =
 * matrix, revertere = inversa, provehere contra axem et angulum.
 * ternaria: productum, transposita, inversa symmetrica (singularis dat
 * nullam). bita: computatio longa sine sin et cos in omni machina ad
 * bitum eadem (digestum fixum).
 */
#include "latina.h"
#include "stereometria.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define EPSILON 0.00001f

#define CREDO_VECTOR(v, ex, ey, ez) \
    fac { \
        CREDO_F32_PROXIMUS ((v).x, (ex), EPSILON); \
        CREDO_F32_PROXIMUS ((v).y, (ey), EPSILON); \
        CREDO_F32_PROXIMUS ((v).z, (ez), EPSILON); \
    } dum (FALSUM)

/* rotatio anguli circa axem y */
interior StereometriaQuaternio
_circa_y (
    f32 angulus)
{
    StereometriaQuaternio q;

    q.x = 0.0f;
    q.y = (f32)sin((f64)angulus * 0.5);
    q.z = 0.0f;
    q.w = (f32)cos((f64)angulus * 0.5);
    redde q;
}

interior vacuum
_sectio_vectores (
    CredoContextus* c)
{
    StereometriaVector v;

    (vacuum)c;
    v = stereometria_crux(stereometria_vector(1.0f, 0.0f, 0.0f),
        stereometria_vector(0.0f, 1.0f, 0.0f));
    CREDO_VECTOR (v, 0.0f, 0.0f, 1.0f);
    v = stereometria_addere(stereometria_vector(1.0f, 2.0f, 3.0f),
        stereometria_vector(4.0f, 5.0f, 6.0f));
    CREDO_VECTOR (v, 5.0f, 7.0f, 9.0f);
    v = stereometria_subtrahere(stereometria_vector(1.0f, 2.0f, 3.0f),
        stereometria_vector(4.0f, 6.0f, 8.0f));
    CREDO_VECTOR (v, -3.0f, -4.0f, -5.0f);
    v = stereometria_scalare(stereometria_vector(1.0f, -2.0f, 3.0f),
        2.0f);
    CREDO_VECTOR (v, 2.0f, -4.0f, 6.0f);
    CREDO_F32_PROXIMUS (stereometria_productum(
        stereometria_vector(1.0f, 2.0f, 3.0f),
        stereometria_vector(4.0f, 5.0f, 6.0f)), 32.0f, EPSILON);
    CREDO_F32_PROXIMUS (stereometria_longitudo(
        stereometria_vector(3.0f, 4.0f, 12.0f)), 13.0f, EPSILON);
    v = stereometria_normalizare(stereometria_vector(0.0f, 3.0f, 4.0f));
    CREDO_VECTOR (v, 0.0f, 0.6f, 0.8f);
    v = stereometria_normalizare(stereometria_vector(0.0f, 0.0f, 0.0f));
    CREDO_VECTOR (v, 0.0f, 0.0f, 0.0f);
    v = stereometria_miscere(stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(2.0f, 4.0f, -8.0f), 0.25f);
    CREDO_VECTOR (v, 0.5f, 1.0f, -2.0f);
}

interior vacuum
_sectio_rotationes (
    CredoContextus* c)
{
    StereometriaVector v;
                   f32 w;

    (vacuum)c;
    v = stereometria_punctum_transformare(
        stereometria_rotatio_y(STEREOMETRIA_PI * 0.5f),
        stereometria_vector(1.0f, 0.0f, 0.0f), &w);
    CREDO_VECTOR (v, 0.0f, 0.0f, -1.0f);
    CREDO_F32_PROXIMUS (w, 1.0f, EPSILON);
    v = stereometria_punctum_transformare(
        stereometria_rotatio_x(STEREOMETRIA_PI * 0.5f),
        stereometria_vector(0.0f, 1.0f, 0.0f), NIHIL);
    CREDO_VECTOR (v, 0.0f, 0.0f, 1.0f);
    /* directio translationem neglegit, punctum non */
    v = stereometria_directionem_transformare(
        stereometria_translatio(stereometria_vector(5.0f, 6.0f, 7.0f)),
        stereometria_vector(1.0f, 0.0f, 0.0f));
    CREDO_VECTOR (v, 1.0f, 0.0f, 0.0f);
    v = stereometria_punctum_transformare(
        stereometria_translatio(stereometria_vector(5.0f, 6.0f, 7.0f)),
        stereometria_vector(1.0f, 0.0f, 0.0f), NIHIL);
    CREDO_VECTOR (v, 6.0f, 6.0f, 7.0f);
}

interior vacuum
_sectio_trs (
    CredoContextus* c)
{
    StereometriaMatrix m;
    StereometriaVector v;

    (vacuum)c;
    m = stereometria_ex_trs(stereometria_vector(1.0f, 2.0f, 3.0f),
        stereometria_quaternio_identitas(),
        stereometria_vector(2.0f, 2.0f, 2.0f));
    v = stereometria_punctum_transformare(m,
        stereometria_vector(1.0f, 1.0f, 1.0f), NIHIL);
    CREDO_VECTOR (v, 3.0f, 4.0f, 5.0f);
    /* scala, deinde rotatio (y, 90 gradus), deinde translatio:
     * (1,0,0) -> (2,0,0) -> (0,0,-2) -> (10,0,-2) */
    m = stereometria_ex_trs(stereometria_vector(10.0f, 0.0f, 0.0f),
        _circa_y(STEREOMETRIA_PI * 0.5f),
        stereometria_vector(2.0f, 3.0f, 4.0f));
    v = stereometria_punctum_transformare(m,
        stereometria_vector(1.0f, 0.0f, 0.0f), NIHIL);
    CREDO_VECTOR (v, 10.0f, 0.0f, -2.0f);
    /* (0,0,1) -> (0,0,4) -> (4,0,0) -> (14,0,0) */
    v = stereometria_punctum_transformare(m,
        stereometria_vector(0.0f, 0.0f, 1.0f), NIHIL);
    CREDO_VECTOR (v, 14.0f, 0.0f, 0.0f);
}

interior vacuum
_sectio_multiplicare (
    CredoContextus* c)
{
    StereometriaMatrix m;
    StereometriaMatrix r;
    StereometriaVector v;
                   i32 k;

    (vacuum)c;
    /* translatio * rotatio: rotatio PRIMA */
    m = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(1.0f, 0.0f, 0.0f)),
        stereometria_rotatio_y(STEREOMETRIA_PI * 0.5f));
    v = stereometria_punctum_transformare(m,
        stereometria_vector(1.0f, 0.0f, 0.0f), NIHIL);
    CREDO_VECTOR (v, 1.0f, 0.0f, -1.0f);
    /* ordo inversus: translatio prima -> (2,0,0) -> (0,0,-2) */
    r = stereometria_rotatio_y(STEREOMETRIA_PI * 0.5f);
    m = stereometria_multiplicare(r,
        stereometria_translatio(stereometria_vector(1.0f, 0.0f, 0.0f)));
    v = stereometria_punctum_transformare(m,
        stereometria_vector(1.0f, 0.0f, 0.0f), NIHIL);
    CREDO_VECTOR (v, 0.0f, 0.0f, -2.0f);
    /* identitas neutra */
    r = stereometria_rotatio_x(0.3f);
    m = stereometria_multiplicare(stereometria_identitas(), r);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        CREDO_F32_PROXIMUS (m.e[k], r.e[k], EPSILON);
    }
    /* translatio in e[XII..XIV] */
    m = stereometria_translatio(stereometria_vector(7.0f, 8.0f, 9.0f));
    CREDO_F32_PROXIMUS (m.e[XII], 7.0f, EPSILON);
    CREDO_F32_PROXIMUS (m.e[XIII], 8.0f, EPSILON);
    CREDO_F32_PROXIMUS (m.e[XIV], 9.0f, EPSILON);
}

interior vacuum
_sectio_slerp (
    CredoContextus* c)
{
    StereometriaQuaternio a;
    StereometriaQuaternio b;
    StereometriaQuaternio q;
    StereometriaQuaternio medius;

    (vacuum)c;
    a       = stereometria_quaternio_identitas();
    b       = _circa_y(STEREOMETRIA_PI * 0.5f);
    medius  = _circa_y(STEREOMETRIA_PI * 0.25f);
    q       = stereometria_quaternio_slerp(a, b, 0.0f);
    CREDO_F32_PROXIMUS (q.y, a.y, EPSILON);
    CREDO_F32_PROXIMUS (q.w, a.w, EPSILON);
    q = stereometria_quaternio_slerp(a, b, 1.0f);
    CREDO_F32_PROXIMUS (q.y, b.y, EPSILON);
    CREDO_F32_PROXIMUS (q.w, b.w, EPSILON);
    q = stereometria_quaternio_slerp(a, b, 0.5f);
    CREDO_F32_PROXIMUS (q.x, 0.0f, EPSILON);
    CREDO_F32_PROXIMUS (q.y, medius.y, EPSILON);
    CREDO_F32_PROXIMUS (q.z, 0.0f, EPSILON);
    CREDO_F32_PROXIMUS (q.w, medius.w, EPSILON);
    /* via brevior: ad -b eadem rotatio media */
    b.y  = -b.y;
    b.w  = -b.w;
    q    = stereometria_quaternio_slerp(a, b, 0.5f);
    CREDO_F32_PROXIMUS (q.y, medius.y, EPSILON);
    CREDO_F32_PROXIMUS (q.w, medius.w, EPSILON);
    /* q ad -q: manet q */
    b    = _circa_y(1.0f);
    a.x  = -b.x;
    a.y  = -b.y;
    a.z  = -b.z;
    a.w  = -b.w;
    q    = stereometria_quaternio_slerp(b, a, 0.5f);
    CREDO_F32_PROXIMUS (q.y, b.y, EPSILON);
    CREDO_F32_PROXIMUS (q.w, b.w, EPSILON);
    /* prope parallelos: longitudo I manet */
    a = _circa_y(0.5f);
    b = _circa_y(0.5001f);
    q = stereometria_quaternio_slerp(a, b, 0.5f);
    CREDO_F32_PROXIMUS (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w,
        1.0f, EPSILON);
    CREDO_F32_PROXIMUS (q.y, _circa_y(0.50005f).y, EPSILON);
    /* normalizare: nullus fit identitas */
    a.x  = 0.0f;
    a.y  = 0.0f;
    a.z  = 0.0f;
    a.w  = 0.0f;
    q    = stereometria_quaternio_normalizare(a);
    CREDO_F32_PROXIMUS (q.w, 1.0f, EPSILON);
    a.w  = 2.0f;
    a.y  = 2.0f;
    q    = stereometria_quaternio_normalizare(a);
    CREDO_F32_PROXIMUS (q.y, 0.70710678f, EPSILON);
    CREDO_F32_PROXIMUS (q.w, 0.70710678f, EPSILON);
}

interior vacuum
_sectio_perspectiva_inversa (
    CredoContextus* c)
{
    StereometriaMatrix m;
    StereometriaVector v;
                   f32 w;

    (vacuum)c;
    /* campus 90 gradus, ratio II, prope 0.5 */
    m = stereometria_perspectiva_inversa(STEREOMETRIA_PI * 0.5f, 2.0f,
        0.5f);
    /* planum propinquum: profunditas I */
    v = stereometria_punctum_transformare(m,
        stereometria_vector(0.0f, 0.0f, -0.5f), &w);
    CREDO_F32_PROXIMUS (w, 0.5f, EPSILON);
    CREDO_F32_PROXIMUS (v.z / w, 1.0f, EPSILON);
    /* remotius = minus, numquam infra ZEPHYRUM */
    v = stereometria_punctum_transformare(m,
        stereometria_vector(0.0f, 0.0f, -5.0f), &w);
    CREDO_F32_PROXIMUS (v.z / w, 0.1f, EPSILON);
    v = stereometria_punctum_transformare(m,
        stereometria_vector(0.0f, 0.0f, -1000000.0f), &w);
    CREDO_VERUM (v.z / w > 0.0f);
    CREDO_VERUM (v.z / w < 0.000001f);
    /* margines ut perspectiva ordinaria: ad distantiam V, y = 5,
     * x = 10 */
    v = stereometria_punctum_transformare(m,
        stereometria_vector(10.0f, 5.0f, -5.0f), &w);
    CREDO_F32_PROXIMUS (v.x / w, 1.0f, EPSILON);
    CREDO_F32_PROXIMUS (v.y / w, 1.0f, EPSILON);
    v = stereometria_punctum_transformare(m,
        stereometria_vector(-10.0f, -5.0f, -5.0f), &w);
    CREDO_F32_PROXIMUS (v.x / w, -1.0f, EPSILON);
    CREDO_F32_PROXIMUS (v.y / w, -1.0f, EPSILON);
}

interior vacuum
_sectio_perspectiva (
    CredoContextus* c)
{
    StereometriaMatrix m;
    StereometriaVector v;
                   f32 w;

    (vacuum)c;
    /* campus 90 gradus, ratio II: tan(45) = 1 */
    m = stereometria_perspectiva(STEREOMETRIA_PI * 0.5f, 2.0f, 1.0f,
        10.0f);
    v = stereometria_punctum_transformare(m,
        stereometria_vector(0.0f, 0.0f, -1.0f), &w);
    CREDO_F32_PROXIMUS (w, 1.0f, EPSILON);
    CREDO_F32_PROXIMUS (v.z / w, -1.0f, EPSILON);
    v = stereometria_punctum_transformare(m,
        stereometria_vector(0.0f, 0.0f, -10.0f), &w);
    CREDO_F32_PROXIMUS (w, 10.0f, EPSILON);
    CREDO_F32_PROXIMUS (v.z / w, 1.0f, 0.0001f);
    /* margo superior et dexter ad distantiam V: y = 5, x = 10 */
    v = stereometria_punctum_transformare(m,
        stereometria_vector(10.0f, 5.0f, -5.0f), &w);
    CREDO_F32_PROXIMUS (v.x / w, 1.0f, EPSILON);
    CREDO_F32_PROXIMUS (v.y / w, 1.0f, EPSILON);
}

interior vacuum
_sectio_in_trs (
    CredoContextus* c)
{
       StereometriaMatrix m;
       StereometriaVector t;
       StereometriaVector s;
       StereometriaVector v;
    StereometriaQuaternio r;
    StereometriaQuaternio q;

    (vacuum)c;
    q = _circa_y(0.7f);
    m = stereometria_ex_trs(stereometria_vector(1.0f, -2.0f, 3.0f), q,
        stereometria_vector(2.0f, 3.0f, 0.5f));
    stereometria_in_trs(m, &t, &r, &s);
    CREDO_VECTOR (t, 1.0f, -2.0f, 3.0f);
    CREDO_VECTOR (s, 2.0f, 3.0f, 0.5f);
    CREDO_F32_PROXIMUS (r.x, q.x, EPSILON);
    CREDO_F32_PROXIMUS (r.y, q.y, EPSILON);
    CREDO_F32_PROXIMUS (r.z, q.z, EPSILON);
    CREDO_F32_PROXIMUS (r.w, q.w, EPSILON);
    /* rotatio ultra 180 gradus (vestigium negativum): recomposita
     * eadem puncta fert */
    q.x = 0.8f;
    q.y = 0.0f;
    q.z = 0.6f;
    q.w = 0.0f;
    m    = stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f), q,
        stereometria_vector(1.0f, 1.0f, 1.0f));
    stereometria_in_trs(m, &t, &r, &s);
    v = stereometria_punctum_transformare(stereometria_ex_trs(t, r, s),
        stereometria_vector(1.0f, 2.0f, 3.0f), NIHIL);
    CREDO_VECTOR (v,
        stereometria_punctum_transformare(m,
            stereometria_vector(1.0f, 2.0f, 3.0f), NIHIL).x,
        stereometria_punctum_transformare(m,
            stereometria_vector(1.0f, 2.0f, 3.0f), NIHIL).y,
        stereometria_punctum_transformare(m,
            stereometria_vector(1.0f, 2.0f, 3.0f), NIHIL).z);
    /* speculum (determinans negativus): scala x negatur, recomposita
     * aequat */
    m = stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f),
        _circa_y(0.4f), stereometria_vector(-1.0f, 2.0f, 3.0f));
    stereometria_in_trs(m, &t, &r, &s);
    CREDO_VECTOR (s, -1.0f, 2.0f, 3.0f);
    v = stereometria_punctum_transformare(stereometria_ex_trs(t, r, s),
        stereometria_vector(1.0f, 1.0f, 1.0f), NIHIL);
    CREDO_VECTOR (v,
        stereometria_punctum_transformare(m,
            stereometria_vector(1.0f, 1.0f, 1.0f), NIHIL).x,
        stereometria_punctum_transformare(m,
            stereometria_vector(1.0f, 1.0f, 1.0f), NIHIL).y,
        stereometria_punctum_transformare(m,
            stereometria_vector(1.0f, 1.0f, 1.0f), NIHIL).z);
    /* columna nulla: scala 0, rotatio identitas */
    m = stereometria_ex_trs(stereometria_vector(4.0f, 5.0f, 6.0f),
        _circa_y(0.4f), stereometria_vector(0.0f, 2.0f, 3.0f));
    stereometria_in_trs(m, &t, &r, &s);
    CREDO_VECTOR (t, 4.0f, 5.0f, 6.0f);
    CREDO_F32_PROXIMUS (s.x, 0.0f, EPSILON);
    CREDO_F32_PROXIMUS (r.w, 1.0f, EPSILON);
}

/* rotationes duae obliquae, communes sectionibus infra */
interior StereometriaQuaternio
_obliquus (
    f32 angulus)
{
    redde stereometria_quaternio_ex_axe(
        stereometria_vector(1.0f, -2.0f, 0.5f), angulus);
}

interior vacuum
_sectio_algebra_quaternionum (
    CredoContextus* c)
{
    StereometriaQuaternio a;
    StereometriaQuaternio b;
    StereometriaQuaternio q;
       StereometriaMatrix m;
       StereometriaVector v = stereometria_vector(0.3f, -1.2f, 2.0f);
       StereometriaVector w;
       StereometriaVector x;

    (vacuum)c;
    /* ex_axe: circa y ut _circa_y; axis quavis longitudine */
    q  = stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 7.0f, 0.0f), 0.8f);
    b  = _circa_y(0.8f);
    CREDO_F32_PROXIMUS (q.x, 0.0f, EPSILON);
    CREDO_F32_PROXIMUS (q.y, b.y, EPSILON);
    CREDO_F32_PROXIMUS (q.z, 0.0f, EPSILON);
    CREDO_F32_PROXIMUS (q.w, b.w, EPSILON);
    /* axis nullus: identitas */
    q = stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 0.0f, 0.0f), 0.8f);
    CREDO_VERUM (q.x == 0.0f && q.y == 0.0f && q.z == 0.0f
        && q.w == 1.0f);
    /* z, 90 gradus: x fit y */
    q = stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 0.0f, 1.0f), STEREOMETRIA_PI * 0.5f);
    CREDO_VECTOR (stereometria_quaternio_vertere(q,
        stereometria_vector(1.0f, 0.0f, 0.0f)), 0.0f, 1.0f, 0.0f);
    CREDO_VECTOR (stereometria_quaternio_revertere(q,
        stereometria_vector(0.0f, 1.0f, 0.0f)), 1.0f, 0.0f, 0.0f);

    /* productum: b prima, deinde a (ordo refert) */
    a = _obliquus(1.1f);
    b = _circa_y(-0.6f);
    q = stereometria_quaternio_multiplicare(a, b);
    w  = stereometria_quaternio_vertere(a,
        stereometria_quaternio_vertere(b, v));
    CREDO_VECTOR (stereometria_quaternio_vertere(q, v), w.x, w.y, w.z);
    q = stereometria_quaternio_multiplicare(b, a);
    x = stereometria_quaternio_vertere(q, v);
    CREDO_VERUM (stereometria_longitudo(stereometria_subtrahere(x, w))
        > 0.1f);

    /* a * coniugatus = identitas; revertere vertere tollit */
    q = stereometria_quaternio_multiplicare(a,
        stereometria_quaternio_coniugare(a));
    CREDO_F32_PROXIMUS (q.x, 0.0f, EPSILON);
    CREDO_F32_PROXIMUS (q.y, 0.0f, EPSILON);
    CREDO_F32_PROXIMUS (q.z, 0.0f, EPSILON);
    CREDO_F32_PROXIMUS (q.w, 1.0f, EPSILON);
    w = stereometria_quaternio_revertere(a,
        stereometria_quaternio_vertere(a, v));
    CREDO_VECTOR (w, v.x, v.y, v.z);

    /* vertere aequat matricem ex_trs */
    m  = stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f), a,
        stereometria_vector(1.0f, 1.0f, 1.0f));
    w  = stereometria_directionem_transformare(m, v);
    CREDO_VECTOR (stereometria_quaternio_vertere(a, v), w.x, w.y, w.z);
}

interior vacuum
_sectio_provehere (
    CredoContextus* c)
{
    StereometriaQuaternio q;
    StereometriaQuaternio r;
       StereometriaVector velocitas;
                      i32 k;

    (vacuum)c;
    /* velocitas nulla: nihil mutatur */
    q  = _obliquus(0.9f);
    r  = stereometria_quaternio_provehere(q,
        stereometria_vector(0.0f, 0.0f, 0.0f), 0.01f);
    CREDO_F32_PROXIMUS (r.x, q.x, EPSILON);
    CREDO_F32_PROXIMUS (r.w, q.w, EPSILON);
    /* gradus unus magnus: angulus 2 atan(a / 2) */
    r = stereometria_quaternio_provehere(
        stereometria_quaternio_identitas(),
        stereometria_vector(0.0f, 2.0f, 0.0f), 0.5f);
    CREDO_F32_PROXIMUS (r.y / r.w, 0.5f, EPSILON);
    CREDO_F32_PROXIMUS (r.x, 0.0f, EPSILON);
    /* CC gradus parvi: rotatio 1.0 radiani, in spatio MUNDI (ante q) */
    velocitas = stereometria_normalizare(
        stereometria_vector(1.0f, -2.0f, 0.5f));
    q = _circa_y(0.4f);
    r = q;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        r = stereometria_quaternio_provehere(r, velocitas, 0.005f);
    }
    q = stereometria_quaternio_multiplicare(_obliquus(1.0f), q);
    CREDO_F32_PROXIMUS (r.x, q.x, 0.0001f);
    CREDO_F32_PROXIMUS (r.y, q.y, 0.0001f);
    CREDO_F32_PROXIMUS (r.z, q.z, 0.0001f);
    CREDO_F32_PROXIMUS (r.w, q.w, 0.0001f);
    CREDO_F32_PROXIMUS (r.x * r.x + r.y * r.y + r.z * r.z + r.w * r.w,
        1.0f, EPSILON);
}

/* m == identitas intra tolerantiam */
interior b32
_ternaria_identitas (
    StereometriaTernaria m,
                     f32 tolerantia)
{
    i32 k;
    f32 differentia;

    per (k = ZEPHYRUM; k < IX; k++)
    {
        differentia = m.e[k] - ((k % IV == ZEPHYRUM) ? 1.0f : 0.0f);
        si (!(differentia < tolerantia && differentia > -tolerantia))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* R * diagonalis(d) * R transposita: inertia corporis in mundo */
interior StereometriaTernaria
_inertia (
    StereometriaQuaternio q,
       StereometriaVector d)
{
    StereometriaTernaria r = stereometria_ternaria_ex_quaternione(q);
    StereometriaTernaria s = r;
                     i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        s.e[k]        = s.e[k] * d.x;
        s.e[III + k]  = s.e[III + k] * d.y;
        s.e[VI + k]   = s.e[VI + k] * d.z;
    }
    redde stereometria_ternaria_multiplicare(s,
        stereometria_ternaria_transponere(r));
}

interior b32
_ternaria_nulla (
    StereometriaTernaria m)
{
    i32 k;

    per (k = ZEPHYRUM; k < IX; k++)
    {
        si (m.e[k] != 0.0f) redde FALSUM;
    }
    redde VERUM;
}

interior vacuum
_sectio_ternaria (
    CredoContextus* c)
{
    StereometriaQuaternio a = _obliquus(1.1f);
    StereometriaQuaternio b = _circa_y(-0.6f);
     StereometriaTernaria m;
     StereometriaTernaria n;
     StereometriaTernaria inversa;
       StereometriaMatrix magna;
       StereometriaVector v = stereometria_vector(0.3f, -1.2f, 2.0f);
       StereometriaVector w;
                      i32 k;
                      i32 j;

    (vacuum)c;
    /* eadem rotatio ac quaternio; elementa AD BITUM ut ex_trs */
    m = stereometria_ternaria_ex_quaternione(a);
    w = stereometria_quaternio_vertere(a, v);
    CREDO_VECTOR (stereometria_ternaria_applicare(m, v), w.x, w.y, w.z);
    magna  = stereometria_ex_trs(stereometria_vector(0.0f, 0.0f, 0.0f),
        a, stereometria_vector(1.0f, 1.0f, 1.0f));
    per (k = ZEPHYRUM; k < III; k++)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            CREDO_VERUM (m.e[k * III + j] == magna.e[k * IV + j]);
        }
    }
    /* transposita: elementa translata, rotatio inversa */
    n = stereometria_ternaria_transponere(m);
    CREDO_VERUM (n.e[I] == m.e[III] && n.e[VI] == m.e[II]
        && n.e[V] == m.e[VII] && n.e[IV] == m.e[IV]);
    CREDO_VERUM (_ternaria_identitas(
        stereometria_ternaria_multiplicare(m, n), EPSILON));
    /* productum: b primum */
    n  = stereometria_ternaria_multiplicare(m,
        stereometria_ternaria_ex_quaternione(b));
    w  = stereometria_quaternio_vertere(
        stereometria_quaternio_multiplicare(a, b), v);
    CREDO_VECTOR (stereometria_ternaria_applicare(n, v), w.x, w.y, w.z);

    /* inversa inertiae obliquae; symmetrica exacte */
    m = _inertia(a, stereometria_vector(2.0f, 0.5f, 5.0f));
    CREDO_VERUM (stereometria_ternaria_symmetrica_inversa(m,
        &inversa));
    CREDO_VERUM (_ternaria_identitas(
        stereometria_ternaria_multiplicare(m, inversa), EPSILON));
    CREDO_VERUM (inversa.e[I] == inversa.e[III]
        && inversa.e[II] == inversa.e[VI]
        && inversa.e[V] == inversa.e[VII]);
    /* lapillus (1e-9) et mons (1e9): magnitudo ipsa non iudicatur */
    m = _inertia(a, stereometria_vector(2.0e-9f, 1.0e-9f, 3.0e-9f));
    CREDO_VERUM (stereometria_ternaria_symmetrica_inversa(m,
        &inversa));
    CREDO_VERUM (_ternaria_identitas(
        stereometria_ternaria_multiplicare(m, inversa), EPSILON));
    m = _inertia(a, stereometria_vector(2.0e9f, 1.0e9f, 3.0e9f));
    CREDO_VERUM (stereometria_ternaria_symmetrica_inversa(m,
        &inversa));
    CREDO_VERUM (_ternaria_identitas(
        stereometria_ternaria_multiplicare(m, inversa), EPSILON));

    /* singulares: FALSUM et matrix nulla */
    m = _inertia(a, stereometria_vector(2.0f, 0.0f, 5.0f));
    CREDO_FALSUM (stereometria_ternaria_symmetrica_inversa(m,
        &inversa));
    CREDO_VERUM (_ternaria_nulla(inversa));
    m              = _inertia(a, stereometria_vector(0.0f, 0.0f, 0.0f));
    inversa.e[IV]  = 9.0f;
    CREDO_FALSUM (stereometria_ternaria_symmetrica_inversa(m,
        &inversa));
    CREDO_VERUM (_ternaria_nulla(inversa));
    /* non finita (1e30 * 1e30 in f32 excedit): recusatur */
    m              = _inertia(a, stereometria_vector(1.0f, 1.0f,
        1.0f));
    m.e[ZEPHYRUM] = 1.0e30f;
    m.e[ZEPHYRUM] *= m.e[ZEPHYRUM];
    CREDO_FALSUM (stereometria_ternaria_symmetrica_inversa(m,
        &inversa));
    CREDO_VERUM (_ternaria_nulla(inversa));
}

/* FNV-1a super verba XXXII bitorum */
interior i32
_bita_addere (
              i32  digestum,
     constans f32* valores,
              i32  numerus)
{
    i32 k;
    i32 bita;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        memcpy(&bita, valores + k, magnitudo(bita));
        digestum ^= bita;
        digestum *= 0x01000193u;
    }
    redde digestum;
}

#define BITORUM_GRADUS 4000

/* Corpus volvitur per BITORUM_GRADUS gradus: quaternio provectus,
 * rotationes compositae, inertia et inversa eius, vectores versi.
 * Omnis fructus medius in digestum it. Constantes sunt fractiones
 * binariae et integri: nec sin nec cos nec lectio decimalis bita mutare
 * potest. In gradu 'turbatus' velocitas bito ULTIMO mutatur
 * (BITORUM_GRADUS: numquam). */
interior i32
_computatio_longa (
    i32 turbatus)
{
    StereometriaQuaternio q      = stereometria_quaternio_identitas();
    StereometriaQuaternio summa  = stereometria_quaternio_identitas();
     StereometriaTernaria m      =
         stereometria_ternaria_ex_quaternione(q);
     StereometriaTernaria r;
     StereometriaTernaria inertia;
     StereometriaTernaria inversa;
       StereometriaVector velocitas;
       StereometriaVector v = stereometria_vector(1.0f, 0.5f, -0.25f);
                      i32 digestum = 0x811C9DC5u;
                      i32 bita;
                      i32 k;

    per (k = ZEPHYRUM; k < BITORUM_GRADUS; k++)
    {
        velocitas = stereometria_vector(
            (f32)((s32)(k * 37u % 101u) - 50) / 16.0f,
            (f32)((s32)(k * 53u % 89u) - 44) / 32.0f,
            (f32)((s32)(k * 71u % 97u) - 48) / 8.0f);
        si (k == turbatus)
        {
            memcpy(&bita, &velocitas.y, magnitudo(bita));
            bita ^= 1u;
            memcpy(&velocitas.y, &bita, magnitudo(bita));
        }
        q      = stereometria_quaternio_provehere(q, velocitas,
            1.0f / 64.0f);
        summa  = stereometria_quaternio_normalizare(
            stereometria_quaternio_multiplicare(q, summa));
        r = stereometria_ternaria_ex_quaternione(q);
        m = stereometria_ternaria_multiplicare(r, m);
        inertia = _inertia(summa, stereometria_vector(0.75f, 2.5f,
            (f32)(k % 7u + 1u)));
        si (!stereometria_ternaria_symmetrica_inversa(inertia,
                &inversa))
        {
            redde ZEPHYRUM;
        }
        v = stereometria_normalizare(stereometria_addere(
            stereometria_quaternio_revertere(q, v),
            stereometria_ternaria_applicare(inversa, velocitas)));
        digestum = _bita_addere(digestum, &q.x, IV);
        digestum = _bita_addere(digestum, &summa.x, IV);
        digestum = _bita_addere(digestum, m.e, IX);
        digestum = _bita_addere(digestum, inertia.e, IX);
        digestum = _bita_addere(digestum, inversa.e, IX);
        digestum = _bita_addere(digestum, &v.x, III);
    }
    redde digestum;
}

/* FIXUM, idem in Windows (MSVC), Linux (gcc, clang), Mac (clang). Si
 * una sola machina dissentit, NOLI novum figere: vexilla fluitantia
 * quaere (issues/00650). */
#define BITORUM_DIGESTUM 0x8BD8BA38u

interior vacuum
_sectio_bita (
    CredoContextus* c)
{
    i32 digestum = _computatio_longa(BITORUM_GRADUS);

    (vacuum)c;
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
    /* bitum unum velocitatis mutatum digestum mutat. (Gradus quilibet
     * non promittitur: rotundatio bitum ultimum absorbere potest, ut
     * in gradu ultimo facit) */
    CREDO_VERUM (_computatio_longa(ZEPHYRUM) != BITORUM_DIGESTUM);
    CREDO_VERUM (_computatio_longa(BITORUM_GRADUS / II)
        != BITORUM_DIGESTUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vectores", _sectio_vectores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "rotationes", _sectio_rotationes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "trs", _sectio_trs, NIHIL, NIHIL, NIHIL, NIHIL },
    { "multiplicare", _sectio_multiplicare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "slerp", _sectio_slerp, NIHIL, NIHIL, NIHIL, NIHIL },
    { "perspectiva", _sectio_perspectiva, NIHIL, NIHIL, NIHIL, NIHIL },
    { "perspectiva_inversa", _sectio_perspectiva_inversa, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "in_trs", _sectio_in_trs, NIHIL, NIHIL, NIHIL, NIHIL },
    { "algebra_quaternionum", _sectio_algebra_quaternionum, NIHIL,
      NIHIL, NIHIL, NIHIL },
    { "provehere", _sectio_provehere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ternaria", _sectio_ternaria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("stereometria", SECTIONES);
}
