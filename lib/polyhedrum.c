/* polyhedrum.c - vide polyhedrum.h */
#include "polyhedrum.h"

#define TOLERANTIA    0.00001f
#define AREA_MINIMA   0.0000001f

vacuum
polyhedrum_basis (
    StereometriaVector  normalis,
    StereometriaVector* prima,
    StereometriaVector* secunda)
{
    StereometriaVector axis;
    StereometriaVector a;
                   f32 x = normalis.x < 0.0f ? -normalis.x : normalis.x;
                   f32 y = normalis.y < 0.0f ? -normalis.y : normalis.y;
                   f32 z = normalis.z < 0.0f ? -normalis.z : normalis.z;

    si (!prima || !secunda)
    {
        redde;
    }
    /* axis minime normali parallelus */
    axis = (y <= x && y <= z) ? stereometria_vector(0.0f, 1.0f, 0.0f)
        : (x <= z) ? stereometria_vector(1.0f, 0.0f, 0.0f)
        : stereometria_vector(0.0f, 0.0f, 1.0f);
    a = stereometria_normalizare(stereometria_crux(axis, normalis));
    *prima = a;
    *secunda = stereometria_crux(normalis, a);
}

/* polygonum per semispatium secare. Redde: numerus angulorum */
interior i32
_secare (
      constans StereometriaVector* anguli,
                              i32  numerus,
        constans PolyhedrumPlanum* planum,
               StereometriaVector* exitus)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        StereometriaVector a = anguli[k];
        StereometriaVector b = anguli[(k + I) % numerus];
        f32 d_a = stereometria_productum(planum->normalis, a)
            - planum->distantia;
        f32 d_b = stereometria_productum(planum->normalis, b)
            - planum->distantia;

        si (d_a <= TOLERANTIA && n < POLYHEDRUM_ANGULI_MAXIMI)
        {
            exitus[n++] = a;
        }
        si (   ((d_a > TOLERANTIA && d_b < -TOLERANTIA)
                || (d_a < -TOLERANTIA && d_b > TOLERANTIA))
            && n < POLYHEDRUM_ANGULI_MAXIMI)
        {
            exitus[n++] = stereometria_miscere(a, b,
                d_a / (d_a - d_b));
        }
    }
    redde n;
}

interior f32
_area (
    constans StereometriaVector* anguli,
                            i32  numerus)
{
    StereometriaVector summa = stereometria_vector(0.0f, 0.0f, 0.0f);
                   i32 k;

    per (k = I; k + I < numerus; k++)
    {
        summa = stereometria_addere(summa, stereometria_crux(
            stereometria_subtrahere(anguli[k], anguli[ZEPHYRUM]),
            stereometria_subtrahere(anguli[k + I], anguli[ZEPHYRUM])));
    }
    redde stereometria_longitudo(summa) * 0.5f;
}

i32
polyhedrum_facies (
    constans PolyhedrumPlanum* plana,
                          i32  planorum,
                          f32  ambitus,
             PolyhedrumFacies* facies)
{
    i32 scriptae = ZEPHYRUM;
    i32 k;
    i32 j;

    si (   !plana || !facies || planorum == ZEPHYRUM
        || planorum > POLYHEDRUM_PLANA_MAXIMA || !(ambitus > 0.0f))
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < planorum; k++)
    {
        StereometriaVector a[POLYHEDRUM_ANGULI_MAXIMI];
        StereometriaVector b[POLYHEDRUM_ANGULI_MAXIMI];
        StereometriaVector prima;
        StereometriaVector secunda;
        StereometriaVector centrum = stereometria_scalare(
            plana[k].normalis, plana[k].distantia);
        i32 n = IV;

        polyhedrum_basis(plana[k].normalis, &prima, &secunda);
        a[ZEPHYRUM] = stereometria_addere(centrum, stereometria_addere(
            stereometria_scalare(prima, -ambitus),
            stereometria_scalare(secunda, -ambitus)));
        a[I]        = stereometria_addere(centrum, stereometria_addere(
            stereometria_scalare(prima, ambitus),
            stereometria_scalare(secunda, -ambitus)));
        a[II]       = stereometria_addere(centrum, stereometria_addere(
            stereometria_scalare(prima, ambitus),
            stereometria_scalare(secunda, ambitus)));
        a[III]      = stereometria_addere(centrum, stereometria_addere(
            stereometria_scalare(prima, -ambitus),
            stereometria_scalare(secunda, ambitus)));
        per (j = ZEPHYRUM; j < planorum && n >= III; j++)
        {
            i32 m;

            si (j == k)
            {
                perge;
            }
            n = _secare(a, n, &plana[j], b);
            per (m = ZEPHYRUM; m < n; m++)
            {
                a[m] = b[m];
            }
        }
        si (n >= III && _area(a, n) > AREA_MINIMA)
        {
            facies[scriptae].planum     = k;
            facies[scriptae].angulorum  = n;
            per (j = ZEPHYRUM; j < n; j++)
            {
                facies[scriptae].anguli[j] = a[j];
            }
            scriptae++;
        }
    }
    redde scriptae;
}

StereometriaVector
polyhedrum_faciei_centrum (
    constans PolyhedrumFacies* facies)
{
    StereometriaVector summa = stereometria_vector(0.0f, 0.0f, 0.0f);
                   i32 k;

    si (!facies || facies->angulorum == ZEPHYRUM)
    {
        redde summa;
    }
    per (k = ZEPHYRUM; k < facies->angulorum; k++)
    {
        summa = stereometria_addere(summa, facies->anguli[k]);
    }
    redde stereometria_scalare(summa, 1.0f / (f32)facies->angulorum);
}
