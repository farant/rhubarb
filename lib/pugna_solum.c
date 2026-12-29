/* pugna_solum.c - vide pugna_solum.h */

#include "pugna_solum.h"
#include <math.h>
#include <string.h>

/* particula motus: dimidium cellae */
#define PARTICULA      0.125f
#define PARTICULAE     LXIV
/* pes tam prope solum in solo stat */
#define PROPE_SOLUM    0.05f
/* tenuius nullum corpus est: res iacta, vestigium suum servat */
#define TENUE          0.3f

/* altitudo soli; super saxum aut aquam summum cellae */
interior b32
_altitudo (
    constans MundusSolum* solum,
                     f32  x,
                     f32  z,
                     f32* y)
{
    redde mundus_solum_altitudo(solum, x, z, y)
        || mundus_solum_summum(solum, x, z, y);
}

interior b32
_nimis_altum (
    constans MundusSolum* solum,
                     f32  y)
{
    redde solum->fundi != NIHIL
        && y < solum->aquae_altitudo - PUGNA_SOLUM_VADUM;
}

b32
pugna_solum_aptum (
    constans PugnaSolum* s,
                    f32  x,
                    f32  z,
                    f32  radius,
                    f32* y)
{
    f32 altitudo;

    si (   !s->solum || !mundus_solum_stare(s->solum, x, z, radius)
        || !mundus_solum_altitudo(s->solum, x, z, &altitudo)
        || _nimis_altum(s->solum, altitudo))
    {
        redde FALSUM;
    }
    si (y)
    {
        *y = altitudo;
    }
    redde VERUM;
}

/* ab (x0, z0) ad (x1, z1), pedibus in y */
interior b32
_ire_licet (
    constans PugnaSolum* s,
                    b32  athleta,
                    b32  stat,
                    f32  y,
                    f32  x0,
                    f32  z0,
                    f32  x1,
                    f32  z1,
                    f32  radius)
{
    f32 novum;

    si (mundus_solum_altitudo(s->solum, x1, z1, &novum))
    {
        si (!athleta && _nimis_altum(s->solum, novum))
        {
            redde FALSUM;
        }
        si (stat ? mundus_solum_licet(s->solum, x0, z0, x1, z1, radius)
            : mundus_solum_patet(s->solum, x1, z1, radius, y))
        {
            redde VERUM;
        }
        /* qui iam loco non bono est (saxum, angulus) exire potest */
        redde !(stat ? mundus_solum_stare(s->solum, x0, z0, radius)
                : mundus_solum_patet(s->solum, x0, z0, radius, y))
            && novum <= y + MUNDUS_ASCENSUS_MAXIMUS
            && (!stat || novum >= y - MUNDUS_ASCENSUS_MAXIMUS);
    }
    redde athleta && !stat
        && mundus_solum_patet(s->solum, x1, z1, radius, y);
}

interior b32
_movere (
    vacuum* contextus,
       b32  athleta,
       f32* x,
       f32* y,
       f32* z,
       f32  radius,
       f32  altitudo,
       f32  motus_x,
       f32  motus_y,
       f32  motus_z)
{
    constans PugnaSolum* s      = (constans PugnaSolum*)contextus;
                    f32  solum  = 0.0f;
                    f32  iter  = (f32)sqrt((f64)(motus_x * motus_x
                        + motus_z * motus_z));
                    b32 stat;
                    i32 numerus;
                    i32 k;

    (vacuum)altitudo;
    si (!s->solum || !_altitudo(s->solum, *x, *z, &solum))
    {
        redde VERUM;
    }
    si (athleta && radius > TENUE)
    {
        radius = PUGNA_SOLUM_ATHLETA;
    }
    stat     = motus_y <= 0.0f && *y <= solum + PROPE_SOLUM;
    numerus  = iter > 0.0f ? (i32)(iter / PARTICULA) + I : ZEPHYRUM;
    numerus  = numerus > PARTICULAE ? PARTICULAE : numerus;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 x1 = *x + motus_x / (f32)numerus;
        f32 z1 = *z + motus_z / (f32)numerus;

        si (_ire_licet(s, athleta, stat, *y, *x, *z, x1, z1, radius))
        {
            *x = x1;
            *z = z1;
        }
        alioquin si (_ire_licet(s, athleta, stat, *y, *x, *z, x1, *z,
                     radius))
        {
            *x = x1;
        }
        alioquin si (_ire_licet(s, athleta, stat, *y, *x, *z, *x, z1,
                     radius))
        {
            *z = z1;
        }
        alioquin
        {
            frange;
        }
        si (stat)
        {
            (vacuum)_altitudo(s->solum, *x, *z, y);
        }
    }
    (vacuum)_altitudo(s->solum, *x, *z, &solum);
    si (!stat)
    {
        *y += motus_y;
        si (*y > solum)
        {
            redde FALSUM;
        }
    }
    *y = solum;
    redde VERUM;
}

interior b32
_solum (
    vacuum* contextus,
       f32  x,
       f32  z,
       f32* y)
{
    constans PugnaSolum* s = (constans PugnaSolum*)contextus;

    redde s->solum && _altitudo(s->solum, x, z, y);
}

vacuum
pugna_solum_incipere (
    PugnaSolum* s)
{
    memset(s, ZEPHYRUM, magnitudo(PugnaSolum));
    s->terra.contextus  = s;
    s->terra.movere     = _movere;
    s->terra.solum      = _solum;
}
