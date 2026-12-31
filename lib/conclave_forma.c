/* conclave_forma.c - vide conclave_forma.h */

#include "conclave_forma.h"
#include "fixus.h"
#include <math.h>
#include <string.h>

#define RIVUS_FORMAE  173u
#define DUO_PI        6.2831853f
#define DISCI_LATERA  XII

ConclaveForma
conclave_forma (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  y,
               f32  z,
               s32  gyrus,
               i32  semen)
{
    ConclaveForma f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.s        = s;
    f.materia  = materia;
    f.pes      = stereometria_vector(x, y, z);
    f.d_x      = (gyrus & III) == I ? 1.0f : (gyrus & III) == III
        ? -1.0f : 0.0f;
    f.d_z      = (gyrus & III) == ZEPHYRUM ? 1.0f : (gyrus & III) == II
        ? -1.0f : 0.0f;
    f.t_x      = f.d_z;
    f.t_z      = -f.d_x;
    f.semen    = semen;
    redde f;
}

f32
conclave_fors (
    constans ConclaveForma* f,
                       i32  index)
{
    redde (f32)fixus_fortuitum(index, RIVUS_FORMAE, f->semen)
        / (f32)FIXUS_UNUM;
}

StereometriaVector
conclave_ad (
    constans ConclaveForma* f,
                       f32  t,
                       f32  y,
                       f32  d)
{
    redde stereometria_vector(f->pes.x + f->t_x * t + f->d_x * d,
        f->pes.y + y, f->pes.z + f->t_z * t + f->d_z * d);
}

vacuum
conclave_quadrangulum (
    constans ConclaveForma* f,
                       s32  color,
        StereometriaVector  a,
        StereometriaVector  b,
        StereometriaVector  c,
        StereometriaVector  d,
        StereometriaVector  intus)
{
    statua_structor_triangulum(f->s, f->materia + color, a, b, c, intus,
        NIHIL);
    statua_structor_triangulum(f->s, f->materia + color, a, c, d, intus,
        NIHIL);
}

vacuum
conclave_truncus (
    constans ConclaveForma* f,
                       s32  color,
                       f32  t0,
                       f32  t1,
                       f32  y0,
                       f32  y1,
                       f32  d0,
                       f32  d1,
                       f32  angustia)
{
    StereometriaVector p[VIII];
    StereometriaVector intus = conclave_ad(f, (t0 + t1) * 0.5f, (y0
        + y1) * 0.5f, (d0 + d1) * 0.5f);
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        s32 q = k & III;
        f32 a = k < IV ? 0.0f : angustia;

        p[k] = conclave_ad(f, q == I || q == II ? t1 - a : t0 + a, k
            < IV ? y0 : y1, q < II ? d0 + a : d1 - a);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j = (k + I) & III;

        conclave_quadrangulum(f, color, p[k], p[j], p[j + IV], p[k
            + IV], intus);
    }
    conclave_quadrangulum(f, color, p[IV], p[V], p[VI], p[VII], intus);
    conclave_quadrangulum(f, color, p[ZEPHYRUM], p[I], p[II], p[III],
        intus);
}

vacuum
conclave_capsa (
    constans ConclaveForma* f,
                       s32  color,
                       f32  t0,
                       f32  t1,
                       f32  y0,
                       f32  y1,
                       f32  d0,
                       f32  d1)
{
    conclave_truncus(f, color, t0, t1, y0, y1, d0, d1, 0.0f);
}

vacuum
conclave_tubus (
    constans ConclaveForma* f,
                       s32  color,
                       f32  t0,
                       f32  y0,
                       f32  d0,
                       f32  r0,
                       f32  t1,
                       f32  y1,
                       f32  d1,
                       f32  r1,
                       i32  latera,
                       b32  clausus)
{
    StereometriaVector a = conclave_ad(f, t0, y0, d0);
    StereometriaVector b = conclave_ad(f, t1, y1, d1);

    statua_structor_tubus(f->s, f->materia + color, a, r0, b, r1,
        latera, 0.0f, 1.0f, clausus);
}

/* semiaxes per quartas partes gyri recte vertuntur */
vacuum
conclave_gleba (
    constans ConclaveForma* f,
                       s32  color,
                       f32  t,
                       f32  y,
                       f32  d,
                       f32  r_t,
                       f32  r_y,
                       f32  r_d,
                       f32  asperitas,
                       i32  semen)
{
    b32 versa = f->d_x != 0.0f;

    statua_structor_gleba(f->s, f->materia + color, conclave_ad(f, t, y,
        d), stereometria_vector(versa ? r_d : r_t, r_y, versa ? r_t
        : r_d), asperitas, semen);
}

vacuum
conclave_discus (
    constans ConclaveForma* f,
                       s32  color,
                       f32  t,
                       f32  y,
                       f32  d,
                       f32  r_t,
                       f32  r_d,
                       f32  asperitas,
                       i32  index)
{
    s32 k;

    per (k = ZEPHYRUM; k < DISCI_LATERA; k++)
    {
        f32 a    = DUO_PI * (f32)k / (f32)DISCI_LATERA;
        f32 b    = DUO_PI * (f32)(k + I) / (f32)DISCI_LATERA;
        f32 q_a  = 1.0f - asperitas * conclave_fors(f, index + (i32)k);
        f32 q_b  = 1.0f - asperitas * conclave_fors(f, index
            + (i32)((k + I) % DISCI_LATERA));

        statua_structor_triangulum(f->s, f->materia + color,
            conclave_ad(f, t, y, d), conclave_ad(f, t + r_t * q_a
            * (f32)cos((f64)a), y, d + r_d * q_a * (f32)sin((f64)a)),
            conclave_ad(f, t + r_t * q_b * (f32)cos((f64)b), y, d + r_d
            * q_b * (f32)sin((f64)b)), conclave_ad(f, t, y - 1.0f, d),
            NIHIL);
    }
}

vacuum
conclave_paries (
      constans ConclaveForma* f,
                         s32  color,
                         f32  t0,
                         f32  t1,
                         f32  summum,
                         f32  d0,
                         f32  d1,
    constans ConclaveForamen* foramina,
                         s32  numerus)
{
    f32 cursus = t0;
    s32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans ConclaveForamen* q = &foramina[k];

        si (q->t0 > cursus)
        {
            conclave_capsa(f, color, cursus, q->t0, 0.0f, summum, d0,
                d1);
        }
        si (q->y0 > 0.0f)
        {
            conclave_capsa(f, color, q->t0, q->t1, 0.0f, q->y0 < summum
                ? q->y0 : summum, d0, d1);
        }
        si (q->y1 < summum)
        {
            conclave_capsa(f, color, q->t0, q->t1, q->y1, summum, d0,
                d1);
        }
        cursus = q->t1;
    }
    si (t1 > cursus)
    {
        conclave_capsa(f, color, cursus, t1, 0.0f, summum, d0, d1);
    }
}
