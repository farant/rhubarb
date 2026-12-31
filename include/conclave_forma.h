/* conclave_forma.h - formae simplices in axibus REI: t secundum latus,
 * d quo spectat, y sursum; pes rei in origine
 *
 * Pingere rem = has functiones vocare: res ubivis et quoquo versa
 * eadem est. Structor materiam 'materia + color' accipit.
 *
 * USUS:
 *   f = conclave_forma(s, prima, x, y, z, gyrus, semen);
 *   conclave_capsa(&f, LIGNUM, -0.5f, 0.5f, 0.0f, 0.8f, -0.3f, 0.3f);
 */
#ifndef CONCLAVE_FORMA_H
#define CONCLAVE_FORMA_H

/* <aedilis corpus="lib/conclave_forma.c"/> */

#include "latina.h"
#include "statua_structor.h"
#include "stereometria.h"

nomen structura {
        StatuaStructor* s;
                   s32  materia;
    StereometriaVector  pes;
                   f32  t_x;
                   f32  t_z;
                   f32  d_x;
                   f32  d_z;
                   i32  semen;
} ConclaveForma;

/* @gyrus: quartae partes; 0 ad +z spectat, I ad +x, II ad -z, III ad
 * -x */
ConclaveForma
conclave_forma (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  y,
               f32  z,
               s32  gyrus,
               i32  semen);

/* 0 .. I, ex semine rei */
f32
conclave_fors (
    constans ConclaveForma* f,
                       i32  index);

StereometriaVector
conclave_ad (
    constans ConclaveForma* f,
                       f32  t,
                       f32  y,
                       f32  d);

vacuum
conclave_quadrangulum (
    constans ConclaveForma* f,
                       s32  color,
        StereometriaVector  a,
        StereometriaVector  b,
        StereometriaVector  c,
        StereometriaVector  d,
        StereometriaVector  intus);

/* capsa cuius summum in t et d per 'angustia' utrimque contrahitur
 * (negativa: crescit) */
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
                       f32  angustia);

vacuum
conclave_capsa (
    constans ConclaveForma* f,
                       s32  color,
                       f32  t0,
                       f32  t1,
                       f32  y0,
                       f32  y1,
                       f32  d0,
                       f32  d1);

/* inter duo puncta, uterque finis clausus si 'clausus' */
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
                       b32  clausus);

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
                       i32  semen);

/* planus, sursum spectans; ora fortuita */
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
                       i32  index);

/* paries planus in t (0 .. longitudo), inter d0 et d1, altitudine
 * 'summum', APERTURIS perforatus (ordine crescente, disiunctis) */
nomen structura {
    f32 t0;
    f32 t1;
    f32 y0;
    f32 y1;
} ConclaveForamen;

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
                         s32  numerus);

#endif /* CONCLAVE_FORMA_H */
