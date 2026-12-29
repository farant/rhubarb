/* fauces_pictura.c - vide fauces_pictura.h */

#include "fauces_pictura.h"
#include "statua_structor.h"
#include <math.h>

#define PI       3.14159265f
#define LATERA   LXIV
/* polygonum circulum tegat, ne rima appareat */
#define LAXITAS  1.004f

hic_manens constans FaucesStratum TERRA[] = {
    { 0.0f, 92.0f, 120.0f, 52.0f }, { 0.07f, 112.0f, 78.0f, 50.0f },
    { 0.35f, 98.0f, 68.0f, 45.0f }, { 0.75f, 78.0f, 54.0f, 38.0f },
    { 1.2f, 56.0f, 39.0f, 29.0f }, { 1.8f, 36.0f, 26.0f, 21.0f },
    { 2.5f, 20.0f, 15.0f, 14.0f }, { 3.4f, 9.0f, 7.0f, 8.0f },
    { 8.0f, 0.0f, 0.0f, 0.0f }
};

interior StereometriaVector
_in_circulo (
    i32 k,
    f32 y)
{
    f64 a = (f64)k * 2.0 * (f64)PI / (f64)LATERA;

    redde stereometria_vector((f32)cos(a), y, (f32)sin(a));
}

/* facies ad axem spectant: 'intus' extra parietem est */
interior vacuum
_anulum_addere (
    StatuaStructor* s,
               s32  materia,
               f32  summum,
               f32  imum)
{
    i32 k;

    per (k = ZEPHYRUM; k < LATERA; k++)
    {
        StereometriaVector a = _in_circulo(k, summum);
        StereometriaVector b = _in_circulo(k + I, summum);
        StereometriaVector c = _in_circulo(k + I, imum);
        StereometriaVector d = _in_circulo(k, imum);
        StereometriaVector intus  = stereometria_vector(a.x * 2.0f,
            (summum + imum) * 0.5f, a.z * 2.0f);

        statua_structor_triangulum(s, materia, a, b, c, intus, NIHIL);
        statua_structor_triangulum(s, materia, a, c, d, intus, NIHIL);
    }
}

interior vacuum
_fundum_addere (
    StatuaStructor* s,
               s32  materia,
               f32  imum)
{
    i32 k;

    per (k = ZEPHYRUM; k < LATERA; k++)
    {
        statua_structor_triangulum(s, materia, _in_circulo(k, imum),
            _in_circulo(k + I, imum),
            stereometria_vector(0.0f, imum, 0.0f),
            stereometria_vector(0.0f, imum - 1.0f, 0.0f), NIHIL);
    }
}

Statua*
fauces_puteum_struere (
                   Piscina* piscina,
    constans FaucesStratum* strata,
                       i32  numerus)
{
    StatuaStructor* s        = statua_structor_creare(piscina);
               s32  materia  = ZEPHYRUM;
               i32  k;

    si (!strata || numerus < II)
    {
        strata   = TERRA;
        numerus  = (i32)(magnitudo(TERRA)
            / magnitudo(TERRA[ZEPHYRUM]));
    }
    si (!s)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k + I < numerus; k++)
    {
        materia = statua_structor_materia(s, strata[k].rubrum,
            strata[k].viride, strata[k].caeruleum, FALSUM);
        _anulum_addere(s, materia, -strata[k].profunditas,
            -strata[k + I].profunditas);
    }
    _fundum_addere(s, materia, -strata[numerus - I].profunditas);
    redde statua_structor_finire(s);
}

StereometriaMatrix
fauces_putei_situs (
    f32 x,
    f32 altitudo,
    f32 z,
    f32 radius)
{
    redde stereometria_ex_trs(stereometria_vector(x, altitudo, z),
        stereometria_quaternio_identitas(),
        stereometria_vector(radius * LAXITAS, radius,
        radius * LAXITAS));
}

vacuum
fauces_solum_aperire (
    Statua* statua)
{
    i32 k;

    per (k = ZEPHYRUM; k < statua->materiarum; k++)
    {
        statua->materiae[k].perforabilis = VERUM;
    }
}

vacuum
fauces_lucem_ponere (
    StatuaPictrixLux* lux,
                 f32  x,
                 f32  z,
                 f32  radius)
{
    lux->puteus[ZEPHYRUM]  = x;
    lux->puteus[I]         = z;
    lux->puteus[II]        = radius;
}
