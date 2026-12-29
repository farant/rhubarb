/* trames.c - vide trames.h */

#include "trames.h"
#include <math.h>
#include <string.h>

#define MINIMUM  0.01f           /* puncta propiora idem sunt */

interior f32
_longitudo (
    f32 x,
    f32 z)
{
    redde (f32)sqrt((f64)(x * x + z * z));
}

vacuum
trames_incipere (
    Trames* trames,
       f32  latitudo)
{
    memset(trames, ZEPHYRUM, magnitudo(*trames));
    trames->latitudo = latitudo;
}

b32
trames_addere (
    Trames* trames,
       f32  x,
       f32  z)
{
    i32 k    = trames->punctorum;
    f32 iter = 0.0f;

    si (k >= TRAMES_PUNCTA)
    {
        redde FALSUM;
    }
    si (k > ZEPHYRUM)
    {
        f32 l = _longitudo(x - trames->x[k - I], z - trames->z[k - I]);

        si (l < MINIMUM)
        {
            redde FALSUM;
        }
        iter = trames->iter[k - I] + l;
    }
    trames->x[k]     = x;
    trames->z[k]     = z;
    trames->iter[k]  = iter;
    trames->punctorum++;
    redde VERUM;
}

f32
trames_longitudo (
    constans Trames* trames)
{
    redde trames->punctorum > ZEPHYRUM
        ? trames->iter[trames->punctorum - I] : 0.0f;
}

vacuum
trames_locus (
    constans Trames* trames,
                f32  iter,
                f32  latus,
                f32* x,
                f32* z)
{
    f32 l;
    f32 d_x;
    f32 d_z;
    i32 k = I;

    si (trames->punctorum < II)
    {
        *x = trames->x[ZEPHYRUM];
        *z = trames->z[ZEPHYRUM];
        redde;
    }
    dum (k + I < trames->punctorum && trames->iter[k] < iter)
    {
        k++;
    }
    l     = trames->iter[k] - trames->iter[k - I];
    d_x   = (trames->x[k] - trames->x[k - I]) / l;
    d_z   = (trames->z[k] - trames->z[k - I]) / l;
    iter  -= trames->iter[k - I];
    iter  = iter < 0.0f ? 0.0f : iter > l ? l : iter;
    *x    = trames->x[k - I] + d_x * iter
        - d_z * latus * trames->latitudo;
    *z    = trames->z[k - I] + d_z * iter
        + d_x * latus * trames->latitudo;
}

f32
trames_proximum (
    constans Trames* trames,
                f32  x,
                f32  z,
                f32* distantia)
{
    f32 minima  = trames->punctorum > ZEPHYRUM
        ? _longitudo(x - trames->x[ZEPHYRUM], z - trames->z[ZEPHYRUM])
        : 0.0f;
    f32 iter  = 0.0f;
    i32 k;

    per (k = I; k < trames->punctorum; k++)
    {
        f32 l    = trames->iter[k] - trames->iter[k - I];
        f32 d_x  = (trames->x[k] - trames->x[k - I]) / l;
        f32 d_z  = (trames->z[k] - trames->z[k - I]) / l;
        f32 r_x  = x - trames->x[k - I];
        f32 r_z  = z - trames->z[k - I];
        f32 s    = r_x * d_x + r_z * d_z;
        f32 d;

        s = s < 0.0f ? 0.0f : s > l ? l : s;
        d = _longitudo(r_x - d_x * s, r_z - d_z * s);
        si (d < minima)
        {
            minima  = d;
            iter    = trames->iter[k - I] + s;
        }
    }
    si (distantia)
    {
        *distantia = minima;
    }
    redde iter;
}

i32
trames_eligere (
    constans Trames* tramites,
                i32  numerus,
                f32  x,
                f32  z)
{
    i32 electa  = ZEPHYRUM;
    f32 minima  = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 d;

        (vacuum)trames_proximum(&tramites[k], x, z, &d);
        si (k == ZEPHYRUM || d < minima)
        {
            minima  = d;
            electa  = k;
        }
    }
    redde electa;
}
