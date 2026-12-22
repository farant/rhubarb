/* granitum_iuncturae.c - vide granitum_iuncturae.h */
#include "granitum_iuncturae.h"
#include "granitum.h"
#include "fixus.h"
#include <math.h>

#define GRADUS_IN_RADIANTES  0.01745329252f
#define VARIATIO_MAXIMA      0.9f
#define RIVUS_IUNCTURARUM    97u

interior f32
_valor (
    constans f32* valores,
             i32  index)
{
    constans GenitorParametrum* p = &GRANITUM_FAMILIA.parametra[index];
                           f32  v = valores[index];

    si (!(v > p->minimum))
    {
        redde p->minimum;
    }
    redde v > p->maximum ? p->maximum : v;
}

/* normalis ordinis verticalis: planum directionem 'directio' tenet
 * et 'inclinatio' gradus a plano iacente inclinatur */
interior StereometriaVector
_normalis (
    f32 directio,
    f32 inclinatio)
{
    f32 d = directio * GRADUS_IN_RADIANTES;
    f32 i = inclinatio * GRADUS_IN_RADIANTES;
    /* directio plani (sin d, 0, -cos d); perpendicularis iacens
     * (cos d, 0, sin d) */
    redde stereometria_normalizare(stereometria_vector(
        (f32)cos((duplex)d) * (f32)sin((duplex)i),
        (f32)cos((duplex)i),
        (f32)sin((duplex)d) * (f32)sin((duplex)i)));
}

b32
granitum_iuncturae_parare (
         constans f32* valores,
                  i32  semen,
    GranitumIuncturae* exitus)
{
    f32 directio;

    si (!valores || !exitus)
    {
        redde FALSUM;
    }
    directio = _valor(valores, GRANITUM_DIRECTIO);
    exitus->normales[ZEPHYRUM] = _normalis(directio,
        _valor(valores, GRANITUM_INCLINATIO_PRIMA));
    exitus->normales[I] = _normalis(
        directio + _valor(valores, GRANITUM_ANGULUS),
        _valor(valores, GRANITUM_INCLINATIO_ALTERA));
    exitus->normales[II] = stereometria_vector(0.0f, 1.0f, 0.0f);
    exitus->spatia[ZEPHYRUM] = granitum_unitates(
        _valor(valores, GRANITUM_SPATIUM_PRIMUM));
    exitus->spatia[I] = granitum_unitates(
        _valor(valores, GRANITUM_SPATIUM_ALTERUM));
    exitus->spatia[II] = granitum_unitates(
        _valor(valores, GRANITUM_CRUSTA));
    exitus->variatio  = _valor(valores, GRANITUM_VARIATIO);
    exitus->semen     = semen;
    redde VERUM;
}

f32
granitum_iuncturae_locus (
    constans GranitumIuncturae* iuncturae,
                           i32  ordo,
                           s32  index)
{
    f32 fortuitum;

    si (!iuncturae || ordo >= GRANITUM_IUNCTURAE_ORDINES)
    {
        redde 0.0f;
    }
    fortuitum = (f32)fixus_fortuitum((i32)index, ordo,
        iuncturae->semen + RIVUS_IUNCTURARUM) / (f32)FIXUS_UNUM;
    redde ((f32)index + (fortuitum - 0.5f) * iuncturae->variatio
        * VARIATIO_MAXIMA) * iuncturae->spatia[ordo];
}

vacuum
granitum_iuncturae_cellula (
    constans GranitumIuncturae* iuncturae,
            StereometriaVector  punctum,
                           s32  indices[GRANITUM_IUNCTURAE_ORDINES])
{
    i32 o;

    si (!iuncturae || !indices)
    {
        redde;
    }
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        f32 d = stereometria_productum(iuncturae->normales[o],
            punctum);
        s32 i = (s32)floor((duplex)(d / iuncturae->spatia[o]));

        /* iunctura i inter (i - 0.45) et (i + 0.45) spatia iacet:
         * cellula i - I, i aut i + I est */
        si (d < granitum_iuncturae_locus(iuncturae, o, i))
        {
            i--;
        }
        alioquin si (d >= granitum_iuncturae_locus(iuncturae, o,
                     i + I))
        {
            i++;
        }
        indices[o] = i;
    }
}

vacuum
granitum_iuncturae_plana (
    constans GranitumIuncturae* iuncturae,
                  constans s32  indices[GRANITUM_IUNCTURAE_ORDINES],
              PolyhedrumPlanum  plana[VI])
{
    i32 o;

    si (!iuncturae || !indices || !plana)
    {
        redde;
    }
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        plana[II * o].normalis = stereometria_scalare(
            iuncturae->normales[o], -1.0f);
        plana[II * o].distantia = -granitum_iuncturae_locus(iuncturae,
            o, indices[o]);
        plana[II * o + I].normalis   = iuncturae->normales[o];
        plana[II * o + I].distantia  = granitum_iuncturae_locus(
            iuncturae, o, indices[o] + I);
    }
}

StereometriaVector
granitum_iuncturae_centrum (
    constans GranitumIuncturae* iuncturae,
                  constans s32  indices[GRANITUM_IUNCTURAE_ORDINES])
{
    StereometriaVector n[GRANITUM_IUNCTURAE_ORDINES];
    StereometriaVector c;
                   f32 m[GRANITUM_IUNCTURAE_ORDINES];
                   f32 determinans;
                   i32 o;

    si (!iuncturae || !indices)
    {
        redde stereometria_vector(0.0f, 0.0f, 0.0f);
    }
    per (o = ZEPHYRUM; o < GRANITUM_IUNCTURAE_ORDINES; o++)
    {
        n[o] = iuncturae->normales[o];
        m[o] = (granitum_iuncturae_locus(iuncturae, o, indices[o])
            + granitum_iuncturae_locus(iuncturae, o, indices[o] + I))
            * 0.5f;
    }
    /* tria plana n . x = m: regula Cramer per producta crucis */
    determinans = stereometria_productum(n[ZEPHYRUM],
        stereometria_crux(n[I], n[II]));
    c = stereometria_addere(
        stereometria_scalare(stereometria_crux(n[I], n[II]),
            m[ZEPHYRUM]),
        stereometria_addere(
            stereometria_scalare(stereometria_crux(n[II],
                n[ZEPHYRUM]), m[I]),
            stereometria_scalare(stereometria_crux(n[ZEPHYRUM],
                n[I]), m[II])));
    redde stereometria_scalare(c, 1.0f / determinans);
}
