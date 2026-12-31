/* membrum_flexum.c - vide membrum_flexum.h */

#include "membrum_flexum.h"
#include <math.h>

#define MINIMUM      0.00001f
#define EXTENSIO     0.999f    /* membrum numquam omnino rectum */

/* pars @v ad @axem perpendicularis, longitudinis I; si nulla est,
 * perpendicularis quaevis */
interior StereometriaVector
_perpendicularis (
    StereometriaVector v,
    StereometriaVector axis)
{
    StereometriaVector p = stereometria_subtrahere(v,
        stereometria_scalare(axis, stereometria_productum(v, axis)));

    si (stereometria_longitudo(p) < MINIMUM)
    {
        p = stereometria_crux(axis, fabs((f64)axis.y) < 0.9
            ? stereometria_vector(0.0f, 1.0f, 0.0f)
            : stereometria_vector(1.0f, 0.0f, 0.0f));
    }
    redde stereometria_normalizare(p);
}

MembrumFlexum
membrum_flectere (
    StereometriaVector radix,
    StereometriaVector meta,
                   f32 a,
                   f32 b,
    StereometriaVector polus)
{
         MembrumFlexum m;
    StereometriaVector via      = stereometria_subtrahere(meta, radix);
                   f32 d        = stereometria_longitudo(via);
                   f32 maxima   = (a + b) * EXTENSIO;
                   f32 minima   = (f32)fabs((f64)(a - b)) + MINIMUM;
                   f32 l;
                   f32 c;
                   f32 altum;
    StereometriaVector axis;

    axis = d > MINIMUM ? stereometria_scalare(via, 1.0f / d)
        : stereometria_vector(0.0f, -1.0f, 0.0f);
    l           = d > maxima ? maxima : d < minima ? minima : d;
    m.attingit  = d <= maxima && d >= minima;
    c           = (a * a + l * l - b * b) / (2.0f * l);
    altum       = a * a - c * c;
    altum       = altum > 0.0f ? (f32)sqrt((f64)altum) : 0.0f;
    m.radix     = radix;
    m.finis     = stereometria_addere(radix, stereometria_scalare(axis,
        l));
    m.medium = stereometria_addere(radix, stereometria_addere(
        stereometria_scalare(axis, c), stereometria_scalare(
            _perpendicularis(polus, axis), altum)));
    redde m;
}

StereometriaMatrix
membrum_os_locare (
    StereometriaVector ab,
    StereometriaVector ad,
    StereometriaVector frons)
{
    StereometriaMatrix m   = stereometria_identitas();
    StereometriaVector y   = stereometria_normalizare(
        stereometria_subtrahere(ab, ad));
    StereometriaVector z;
    StereometriaVector x;

    si (stereometria_longitudo(y) < 0.5f)
    {
        y = stereometria_vector(0.0f, 1.0f, 0.0f);
    }
    z          = _perpendicularis(frons, y);
    x          = stereometria_crux(y, z);
    m.e[0]     = x.x;
    m.e[I]     = x.y;
    m.e[II]    = x.z;
    m.e[IV]    = y.x;
    m.e[V]     = y.y;
    m.e[VI]    = y.z;
    m.e[VIII]  = z.x;
    m.e[IX]    = z.y;
    m.e[X]     = z.z;
    m.e[XII]   = ab.x;
    m.e[XIII]  = ab.y;
    m.e[XIV]   = ab.z;
    redde m;
}
