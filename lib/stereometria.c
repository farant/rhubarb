/* stereometria.c - mathematica spatii (conventiones: stereometria.h) */

#include "stereometria.h"
#include <math.h>

/* cos anguli supra quem slerp linealiter miscet */
#define SLERP_LIMEN 0.9995f

/* longitudo infra quam vector aut columna nulla habetur */
#define MINIMUM 0.00000001f

/* matrix ternaria per elementum maximum divisa: determinans infra quem
 * singularis habetur; elementum maximum infra quod nulla habetur
 * (inversa f32 excederet) */
#define DETERMINANS_MINIMUS 0.000001
#define ELEMENTUM_MINIMUM   1.0e-30


/* ==================================================
 * Vectores
 * ================================================== */

StereometriaVector
stereometria_vector (
    f32 x,
    f32 y,
    f32 z)
{
    StereometriaVector v;

    v.x = x;
    v.y = y;
    v.z = z;
    redde v;
}

StereometriaVector
stereometria_addere (
    StereometriaVector a,
    StereometriaVector b)
{
    redde stereometria_vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

StereometriaVector
stereometria_subtrahere (
    StereometriaVector a,
    StereometriaVector b)
{
    redde stereometria_vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

StereometriaVector
stereometria_scalare (
    StereometriaVector a,
                   f32 s)
{
    redde stereometria_vector(a.x * s, a.y * s, a.z * s);
}

f32
stereometria_productum (
    StereometriaVector a,
    StereometriaVector b)
{
    redde a.x * b.x + a.y * b.y + a.z * b.z;
}

StereometriaVector
stereometria_crux (
    StereometriaVector a,
    StereometriaVector b)
{
    redde stereometria_vector(a.y * b.z - a.z * b.y, a.z * b.x
        - a.x * b.z,
        a.x * b.y - a.y * b.x);
}

f32
stereometria_longitudo (
    StereometriaVector a)
{
    redde (f32)sqrt((f64)stereometria_productum(a, a));
}

StereometriaVector
stereometria_normalizare (
    StereometriaVector a)
{
    f32 l = stereometria_longitudo(a);

    si (l < MINIMUM)
    {
        redde stereometria_vector(0.0f, 0.0f, 0.0f);
    }
    redde stereometria_scalare(a, 1.0f / l);
}

StereometriaVector
stereometria_miscere (
    StereometriaVector a,
    StereometriaVector b,
                   f32 t)
{
    redde stereometria_vector(a.x + (b.x - a.x) * t, a.y + (b.y
        - a.y) * t,
        a.z + (b.z - a.z) * t);
}


/* ==================================================
 * Quaterniones
 * ================================================== */

StereometriaQuaternio
stereometria_quaternio_identitas (
    vacuum)
{
    StereometriaQuaternio q;

    q.x = 0.0f;
    q.y = 0.0f;
    q.z = 0.0f;
    q.w = 1.0f;
    redde q;
}

StereometriaQuaternio
stereometria_quaternio_normalizare (
    StereometriaQuaternio q)
{
    f32 l;

    l = (f32)sqrt((f64)(q.x * q.x + q.y * q.y + q.z * q.z
        + q.w * q.w));
    si (l < MINIMUM)
    {
        redde stereometria_quaternio_identitas();
    }
    l    = 1.0f / l;
    q.x  = q.x * l;
    q.y  = q.y * l;
    q.z  = q.z * l;
    q.w  = q.w * l;
    redde q;
}

StereometriaQuaternio
stereometria_quaternio_slerp (
    StereometriaQuaternio a,
    StereometriaQuaternio b,
                      f32 t)
{
    StereometriaQuaternio q;
                      f32 d;
                      f32 angulus;
                      f32 sinus;
                      f32 pa;
                      f32 pb;

    d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    si (d < 0.0f)
    {
        d    = -d;
        b.x  = -b.x;
        b.y  = -b.y;
        b.z  = -b.z;
        b.w  = -b.w;
    }
    si (d > SLERP_LIMEN)
    {
        pa = 1.0f - t;
        pb = t;
    }
    alioquin
    {
        angulus  = (f32)acos((f64)d);
        sinus    = (f32)sin((f64)angulus);
        pa       = (f32)sin((f64)((1.0f - t) * angulus)) / sinus;
        pb       = (f32)sin((f64)(t * angulus)) / sinus;
    }
    q.x = a.x * pa + b.x * pb;
    q.y = a.y * pa + b.y * pb;
    q.z = a.z * pa + b.z * pb;
    q.w = a.w * pa + b.w * pb;
    redde stereometria_quaternio_normalizare(q);
}

StereometriaQuaternio
stereometria_quaternio_multiplicare (
    StereometriaQuaternio a,
    StereometriaQuaternio b)
{
    StereometriaQuaternio q;

    q.x = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
    q.y = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x;
    q.z = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w;
    q.w = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
    redde q;
}

StereometriaQuaternio
stereometria_quaternio_coniugare (
    StereometriaQuaternio q)
{
    q.x = -q.x;
    q.y = -q.y;
    q.z = -q.z;
    redde q;
}

/* u pars vectorialis: t = 2 (u x v); v + w t + u x t */
StereometriaVector
stereometria_quaternio_vertere (
    StereometriaQuaternio q,
       StereometriaVector v)
{
    StereometriaVector u = stereometria_vector(q.x, q.y, q.z);
    StereometriaVector t =
        stereometria_scalare(stereometria_crux(u, v), 2.0f);

    redde stereometria_addere(stereometria_addere(v,
        stereometria_scalare(t, q.w)), stereometria_crux(u, t));
}

StereometriaVector
stereometria_quaternio_revertere (
    StereometriaQuaternio q,
       StereometriaVector v)
{
    redde stereometria_quaternio_vertere(
        stereometria_quaternio_coniugare(q), v);
}

StereometriaQuaternio
stereometria_quaternio_ex_axe (
    StereometriaVector axis,
                   f32 angulus)
{
    StereometriaQuaternio q;
                      f32 longitudo = stereometria_longitudo(axis);
                      f32 sinus;

    si (longitudo < MINIMUM)
    {
        redde stereometria_quaternio_identitas();
    }
    sinus  = (f32)sin((f64)angulus * 0.5) / longitudo;
    q.x    = axis.x * sinus;
    q.y    = axis.y * sinus;
    q.z    = axis.z * sinus;
    q.w    = (f32)cos((f64)angulus * 0.5);
    redde q;
}

StereometriaQuaternio
stereometria_quaternio_provehere (
    StereometriaQuaternio q,
       StereometriaVector velocitas,
                      f32 tempus)
{
    StereometriaQuaternio gradus;
                      f32 dimidium = tempus * 0.5f;

    gradus.x  = velocitas.x * dimidium;
    gradus.y  = velocitas.y * dimidium;
    gradus.z  = velocitas.z * dimidium;
    gradus.w  = 0.0f;
    gradus    = stereometria_quaternio_multiplicare(gradus, q);
    q.x       = q.x + gradus.x;
    q.y       = q.y + gradus.y;
    q.z       = q.z + gradus.z;
    q.w       = q.w + gradus.w;
    redde stereometria_quaternio_normalizare(q);
}


/* ==================================================
 * Matrices
 * ================================================== */

StereometriaMatrix
stereometria_identitas (
    vacuum)
{
    StereometriaMatrix m;
                   i32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        m.e[k] = (k % V == ZEPHYRUM) ? 1.0f : 0.0f;
    }
    redde m;
}

StereometriaMatrix
stereometria_multiplicare (
    StereometriaMatrix a,
    StereometriaMatrix b)
{
    StereometriaMatrix m;
                   i32 columna;
                   i32 ordo;

    per (columna = ZEPHYRUM; columna < IV; columna++)
    {
        per (ordo = ZEPHYRUM; ordo < IV; ordo++)
        {
            m.e[columna * IV + ordo] =
                  a.e[ordo] * b.e[columna * IV]
                + a.e[IV + ordo] * b.e[columna * IV + I]
                + a.e[VIII + ordo] * b.e[columna * IV + II]
                + a.e[XII + ordo] * b.e[columna * IV + III];
        }
    }
    redde m;
}

StereometriaMatrix
stereometria_translatio (
    StereometriaVector t)
{
    StereometriaMatrix m = stereometria_identitas();

    m.e[XII]   = t.x;
    m.e[XIII]  = t.y;
    m.e[XIV]   = t.z;
    redde m;
}

StereometriaMatrix
stereometria_rotatio_x (
    f32 angulus)
{
    StereometriaMatrix m   = stereometria_identitas();
                   f32 cs  = (f32)cos((f64)angulus);
                   f32 sn  = (f32)sin((f64)angulus);

    m.e[V]   = cs;
    m.e[VI]  = sn;
    m.e[IX]  = -sn;
    m.e[X]   = cs;
    redde m;
}

StereometriaMatrix
stereometria_rotatio_y (
    f32 angulus)
{
    StereometriaMatrix m   = stereometria_identitas();
                   f32 cs  = (f32)cos((f64)angulus);
                   f32 sn  = (f32)sin((f64)angulus);

    m.e[ZEPHYRUM]  = cs;
    m.e[II]        = -sn;
    m.e[VIII]      = sn;
    m.e[X]         = cs;
    redde m;
}

StereometriaMatrix
stereometria_ex_trs (
       StereometriaVector translatio,
    StereometriaQuaternio rotatio,
       StereometriaVector scala)
{
    StereometriaMatrix m    = stereometria_identitas();
                   f32 x_x  = rotatio.x * rotatio.x;
                   f32 y_y  = rotatio.y * rotatio.y;
                   f32 z_z  = rotatio.z * rotatio.z;
                   f32 x_y  = rotatio.x * rotatio.y;
                   f32 x_z  = rotatio.x * rotatio.z;
                   f32 y_z  = rotatio.y * rotatio.z;
                   f32 w_x  = rotatio.w * rotatio.x;
                   f32 w_y  = rotatio.w * rotatio.y;
                   f32 w_z  = rotatio.w * rotatio.z;

    m.e[ZEPHYRUM]  = (1.0f - 2.0f * (y_y + z_z)) * scala.x;
    m.e[I]         = (2.0f * (x_y + w_z)) * scala.x;
    m.e[II]        = (2.0f * (x_z - w_y)) * scala.x;
    m.e[IV]        = (2.0f * (x_y - w_z)) * scala.y;
    m.e[V]         = (1.0f - 2.0f * (x_x + z_z)) * scala.y;
    m.e[VI]        = (2.0f * (y_z + w_x)) * scala.y;
    m.e[VIII]      = (2.0f * (x_z + w_y)) * scala.z;
    m.e[IX]        = (2.0f * (y_z - w_x)) * scala.z;
    m.e[X]         = (1.0f - 2.0f * (x_x + y_y)) * scala.z;
    m.e[XII]       = translatio.x;
    m.e[XIII]      = translatio.y;
    m.e[XIV]       = translatio.z;
    redde m;
}

/* quaternio ex matrice rotationis pura (columnae a, b, d unitariae):
 * ramus maximae diagonalis, ne per parvum dividatur */
interior StereometriaQuaternio
_quaternio_ex_columnis (
    StereometriaVector a,
    StereometriaVector b,
    StereometriaVector d)
{
    StereometriaQuaternio q;
                      f32 vestigium = a.x + b.y + d.z;
                      f32 s;

    si (vestigium > 0.0f)
    {
        s    = (f32)sqrt((f64)(vestigium + 1.0f)) * 2.0f;
        q.w  = 0.25f * s;
        q.x  = (b.z - d.y) / s;
        q.y  = (d.x - a.z) / s;
        q.z  = (a.y - b.x) / s;
    }
    alioquin si (a.x > b.y && a.x > d.z)
    {
        s    = (f32)sqrt((f64)(1.0f + a.x - b.y - d.z)) * 2.0f;
        q.w  = (b.z - d.y) / s;
        q.x  = 0.25f * s;
        q.y  = (b.x + a.y) / s;
        q.z  = (d.x + a.z) / s;
    }
    alioquin si (b.y > d.z)
    {
        s    = (f32)sqrt((f64)(1.0f + b.y - a.x - d.z)) * 2.0f;
        q.w  = (d.x - a.z) / s;
        q.x  = (b.x + a.y) / s;
        q.y  = 0.25f * s;
        q.z  = (d.y + b.z) / s;
    }
    alioquin
    {
        s    = (f32)sqrt((f64)(1.0f + d.z - a.x - b.y)) * 2.0f;
        q.w  = (a.y - b.x) / s;
        q.x  = (d.x + a.z) / s;
        q.y  = (d.y + b.z) / s;
        q.z  = 0.25f * s;
    }
    redde stereometria_quaternio_normalizare(q);
}

vacuum
stereometria_in_trs (
       StereometriaMatrix  m,
       StereometriaVector* translatio,
    StereometriaQuaternio* rotatio,
       StereometriaVector* scala)
{
    StereometriaVector a = stereometria_vector(m.e[ZEPHYRUM], m.e[I],
        m.e[II]);
    StereometriaVector b = stereometria_vector(m.e[IV], m.e[V],
        m.e[VI]);
    StereometriaVector d = stereometria_vector(m.e[VIII], m.e[IX],
        m.e[X]);
    StereometriaVector s;

    s.x = stereometria_longitudo(a);
    s.y = stereometria_longitudo(b);
    s.z = stereometria_longitudo(d);
    /* speculum: determinans negativus -> scala x negatur */
    si (stereometria_productum(stereometria_crux(a, b), d) < 0.0f)
    {
        s.x = -s.x;
    }
    si (translatio)
    {
        *translatio = stereometria_vector(m.e[XII], m.e[XIII],
            m.e[XIV]);
    }
    si (scala)
    {
        *scala = s;
    }
    si (!rotatio)
    {
        redde;
    }
    si (   (s.x < MINIMUM && s.x > -MINIMUM)
        || s.y < MINIMUM
        || s.z < MINIMUM)
    {
        *rotatio = stereometria_quaternio_identitas();
        redde;
    }
    *rotatio = _quaternio_ex_columnis(stereometria_scalare(a, 1.0f
        / s.x),
        stereometria_scalare(b, 1.0f / s.y), stereometria_scalare(d,
        1.0f / s.z));
}

StereometriaMatrix
stereometria_perspectiva (
    f32 campus_y,
    f32 ratio,
    f32 prope,
    f32 procul)
{
    StereometriaMatrix m;
                   f32 f = 1.0f / (f32)tan((f64)campus_y * 0.5);
                   i32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        m.e[k] = 0.0f;
    }
    m.e[ZEPHYRUM]  = f / ratio;
    m.e[V]         = f;
    m.e[X]         = (procul + prope) / (prope - procul);
    m.e[XI]        = -1.0f;
    m.e[XIV]       = 2.0f * procul * prope / (prope - procul);
    redde m;
}

StereometriaMatrix
stereometria_perspectiva_inversa (
    f32 campus_y,
    f32 ratio,
    f32 prope)
{
    StereometriaMatrix m;
                   f32 f = 1.0f / (f32)tan((f64)campus_y * 0.5);
                   i32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        m.e[k] = 0.0f;
    }
    m.e[ZEPHYRUM]  = f / ratio;
    m.e[V]         = f;
    m.e[XI]        = -1.0f;
    m.e[XIV]       = prope;
    redde m;
}

StereometriaVector
stereometria_punctum_transformare (
    StereometriaMatrix  m,
    StereometriaVector  p,
                   f32* w)
{
    si (w)
    {
        *w = m.e[III] * p.x + m.e[VII] * p.y + m.e[XI] * p.z + m.e[XV];
    }
    redde stereometria_vector(
        m.e[ZEPHYRUM] * p.x + m.e[IV] * p.y + m.e[VIII] * p.z
            + m.e[XII],
        m.e[I] * p.x + m.e[V] * p.y + m.e[IX] * p.z + m.e[XIII],
        m.e[II] * p.x + m.e[VI] * p.y + m.e[X] * p.z + m.e[XIV]);
}

StereometriaVector
stereometria_directionem_transformare (
    StereometriaMatrix m,
    StereometriaVector d)
{
    redde stereometria_vector(
        m.e[ZEPHYRUM] * d.x + m.e[IV] * d.y + m.e[VIII] * d.z,
        m.e[I] * d.x + m.e[V] * d.y + m.e[IX] * d.z,
        m.e[II] * d.x + m.e[VI] * d.y + m.e[X] * d.z);
}


/* ==================================================
 * Matrices ternariae
 * ================================================== */

StereometriaTernaria
stereometria_ternaria_ex_quaternione (
    StereometriaQuaternio q)
{
    StereometriaTernaria m;
                     f32 x_x = q.x * q.x;
                     f32 y_y = q.y * q.y;
                     f32 z_z = q.z * q.z;
                     f32 x_y = q.x * q.y;
                     f32 x_z = q.x * q.z;
                     f32 y_z = q.y * q.z;
                     f32 w_x = q.w * q.x;
                     f32 w_y = q.w * q.y;
                     f32 w_z = q.w * q.z;

    m.e[ZEPHYRUM]  = 1.0f - 2.0f * (y_y + z_z);
    m.e[I]         = 2.0f * (x_y + w_z);
    m.e[II]        = 2.0f * (x_z - w_y);
    m.e[III]       = 2.0f * (x_y - w_z);
    m.e[IV]        = 1.0f - 2.0f * (x_x + z_z);
    m.e[V]         = 2.0f * (y_z + w_x);
    m.e[VI]        = 2.0f * (x_z + w_y);
    m.e[VII]       = 2.0f * (y_z - w_x);
    m.e[VIII]      = 1.0f - 2.0f * (x_x + y_y);
    redde m;
}

StereometriaTernaria
stereometria_ternaria_multiplicare (
    StereometriaTernaria a,
    StereometriaTernaria b)
{
    StereometriaTernaria m;
                     i32 columna;
                     i32 ordo;

    per (columna = ZEPHYRUM; columna < III; columna++)
    {
        per (ordo = ZEPHYRUM; ordo < III; ordo++)
        {
            m.e[columna * III + ordo] =
                  a.e[ordo] * b.e[columna * III]
                + a.e[III + ordo] * b.e[columna * III + I]
                + a.e[VI + ordo] * b.e[columna * III + II];
        }
    }
    redde m;
}

StereometriaTernaria
stereometria_ternaria_transponere (
    StereometriaTernaria m)
{
    StereometriaTernaria t;
                     i32 columna;
                     i32 ordo;

    per (columna = ZEPHYRUM; columna < III; columna++)
    {
        per (ordo = ZEPHYRUM; ordo < III; ordo++)
        {
            t.e[columna * III + ordo] = m.e[ordo * III + columna];
        }
    }
    redde t;
}

StereometriaVector
stereometria_ternaria_applicare (
    StereometriaTernaria m,
      StereometriaVector v)
{
    redde stereometria_vector(
        m.e[ZEPHYRUM] * v.x + m.e[III] * v.y + m.e[VI] * v.z,
        m.e[I] * v.x + m.e[IV] * v.y + m.e[VII] * v.z,
        m.e[II] * v.x + m.e[V] * v.y + m.e[VIII] * v.z);
}

/* cofactores in f64: producta binorum f32 ibi exacta sunt. Divisio per
 * elementum maximum prior: inertia lapilli (1e-9) et montis eodem
 * limine iudicantur */
b32
stereometria_ternaria_symmetrica_inversa (
     StereometriaTernaria  m,
     StereometriaTernaria* inversa)
{
    f64 maximum;
    f64 a;
    f64 b;
    f64 d;
    f64 e;
    f64 f;
    f64 g;
    f64 c_a;
    f64 c_b;
    f64 c_d;
    f64 determinans;
    f64 k;
    i32 n;

    maximum = 0.0;
    per (n = ZEPHYRUM; n < IX; n++)
    {
        inversa->e[n] = 0.0f;
    }
    /* columna et ordo trianguli superioris */
    per (n = ZEPHYRUM; n < IX; n++)
    {
        si (n % III > n / III) perge;
        k = (f64)m.e[n];
        si (k < 0.0) k = -k;
        si (k > maximum) maximum = k;
    }
    si (maximum < ELEMENTUM_MINIMUM)
    {
        redde FALSUM;
    }
    /* | a b d |
     * | b e f |
     * | d f g | */
    a            = (f64)m.e[ZEPHYRUM] / maximum;
    b            = (f64)m.e[III] / maximum;
    d            = (f64)m.e[VI] / maximum;
    e            = (f64)m.e[IV] / maximum;
    f            = (f64)m.e[VII] / maximum;
    g            = (f64)m.e[VIII] / maximum;
    c_a          = e * g - f * f;
    c_b          = d * f - b * g;
    c_d          = b * f - d * e;
    determinans  = a * c_a + b * c_b + d * c_d;
    /* forma negata: NaN quoque recusatur */
    si (!(   determinans > DETERMINANS_MINIMUS
          || determinans < -DETERMINANS_MINIMUS))
    {
        redde FALSUM;
    }
    k                     = 1.0 / (determinans * maximum);
    inversa->e[ZEPHYRUM]  = (f32)(c_a * k);
    inversa->e[I]         = (f32)(c_b * k);
    inversa->e[II]        = (f32)(c_d * k);
    inversa->e[III]       = inversa->e[I];
    inversa->e[IV]        = (f32)((a * g - d * d) * k);
    inversa->e[V]         = (f32)((b * d - a * f) * k);
    inversa->e[VI]        = inversa->e[II];
    inversa->e[VII]       = inversa->e[V];
    inversa->e[VIII]      = (f32)((a * e - b * b) * k);
    redde VERUM;
}
