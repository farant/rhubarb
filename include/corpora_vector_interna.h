/*
 * corpora_vector_interna.h - PRIVATUM corporum rigidorum: vectores in
 * loco
 *
 * Eaedem formulae ac stereometria_*, eodem ordine terminorum, ergo
 * eadem bita; sed staticae, ut compilator eas in circulos intimos
 * inserat (tactus et solutor milies eas vocant). Solum corpora_*.c
 * hoc includunt, et quodque omnes adhibet.
 */

#ifndef CORPORA_VECTOR_INTERNA_H
#define CORPORA_VECTOR_INTERNA_H

#include "latina.h"
#include "stereometria.h"

interior StereometriaVector
_vector (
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

interior StereometriaVector
_addere (
    StereometriaVector a,
    StereometriaVector b)
{
    redde _vector(a.x + b.x, a.y + b.y, a.z + b.z);
}

interior StereometriaVector
_subtrahere (
    StereometriaVector a,
    StereometriaVector b)
{
    redde _vector(a.x - b.x, a.y - b.y, a.z - b.z);
}

interior StereometriaVector
_scalare (
    StereometriaVector a,
                   f32 s)
{
    redde _vector(a.x * s, a.y * s, a.z * s);
}

/* a + u * t */
interior StereometriaVector
_secundum (
    StereometriaVector a,
    StereometriaVector u,
                   f32 t)
{
    redde _addere(a, _scalare(u, t));
}

interior f32
_productum (
    StereometriaVector a,
    StereometriaVector b)
{
    redde a.x * b.x + a.y * b.y + a.z * b.z;
}

interior StereometriaVector
_crux (
    StereometriaVector a,
    StereometriaVector b)
{
    redde _vector(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x);
}

/* ut stereometria_quaternio_vertere */
interior StereometriaVector
_vertere (
    StereometriaQuaternio q,
       StereometriaVector v)
{
    StereometriaVector u = _vector(q.x, q.y, q.z);
    StereometriaVector t = _scalare(_crux(u, v), 2.0f);

    redde _addere(_addere(v, _scalare(t, q.w)), _crux(u, t));
}

#endif /* CORPORA_VECTOR_INTERNA_H */
