/*
 * fixus.h - ratio in puncto fixo et strepitus integer
 *
 * Numeri in s32 ubi FIXUS_UNUM (65536) unitatem significat; producta
 * per s64. Nullum fluitans, nulla functio mathematica machinae:
 * eadem argumenta eosdem numeros reddunt in omni machina et
 * compilatore. Ideo texturae genitae (textura_genita.h,
 * granitum_superficies.h) octetos eosdem ubique habent.
 *
 * Coordinatae tegulae in [0, FIXUS_UNUM): strepitus et cellulae
 * REPETUNT post tegulam unam, sine sutura.
 */

#ifndef FIXUS_H
#define FIXUS_H

/* <aedilis corpus="lib/fixus.c"/> */

#include "latina.h"

#define FIXUS_UNUM      65536
#define FIXUS_DIMIDIUM  32768

/* a * b */
s32
fixus_duc (
    s32 a,
    s32 b);

/* v intra [imum, summum] coactum */
s32
fixus_coge (
    s32 v,
    s32 imum,
    s32 summum);

/* a + (b - a) * t */
s32
fixus_misce (
    s32 a,
    s32 b,
    s32 t);

/* 0 infra a, FIXUS_UNUM supra b, lenis inter (a < b) */
s32
fixus_gradatio (
    s32 a,
    s32 b,
    s32 v);

/* dispersio trium numerorum in XXXII bita */
i32
fixus_dispersio (
    i32 x,
    i32 y,
    i32 s);

/* fortuitum ex tribus numeris: [0, FIXUS_UNUM) */
s32
fixus_fortuitum (
    i32 x,
    i32 y,
    i32 s);

/* radix quadrata integra (pavimentum) */
i32
fixus_radix (
    i64 v);

/* strepitus valoris repetens: 'periodus' cellulae per tegulam;
 * [0, FIXUS_UNUM) */
s32
fixus_strepitus (
    s32 x,
    s32 y,
    i32 periodus,
    i32 semen);

/* summa octavarum (periodus duplicatur, pondus dimidiatur):
 * [0, FIXUS_UNUM) */
s32
fixus_moles (
    s32 x,
    s32 y,
    i32 periodus,
    i32 octavae,
    i32 semen);

/*
 * fixus_cellulae - cellulae repetentes (Worley)
 *
 * 'periodus' cellulae per tegulam, punctum unum in quaque.
 *
 * @prima, @secunda: distantia ad punctum proximum et secundum (in
 *     cellulis: FIXUS_UNUM = latus cellulae)
 * @signum: numerus cellulae proximae (idem per totam cellulam)
 * @a_x, @a_y: vector a puncto proximo ad locum, in cellulis
 */
vacuum
fixus_cellulae (
    s32  x,
    s32  y,
    i32  periodus,
    i32  semen,
    s32* prima,
    s32* secunda,
    i32* signum,
    s32* a_x,
    s32* a_y);

/*
 * IN SPATIO (tres dimensiones, SINE repetitione): locus est cellula
 * integra (tres numeri signati, quilibet) et pars intra eam (tres
 * numeri in [0, FIXUS_UNUM)). Campi mundi (granitum_campus.h) his
 * utuntur: locus idem numeros eosdem ubique dat.
 */

/* coordinatam integram 'p' in cellulam lateris 'latus' (> 0) et
 * partem intra eam dividere; p negativum deorsum rotundatur */
vacuum
fixus_cellam (
    s32  p,
    s32  latus,
    s32* cella,
    s32* pars);

/* dispersio cellulae spatii in XXXII bita */
i32
fixus_dispersio_spatii (
    s32 x,
    s32 y,
    s32 z,
    i32 s);

/* strepitus valoris in spatio (interpolatio trilinearis lenis):
 * [0, FIXUS_UNUM) */
s32
fixus_strepitus_spatii (
    constans s32* cella,
    constans s32* pars,
             i32  semen);

/*
 * fixus_cellulae_spatii - cellulae Worley in spatio
 *
 * Punctum unum in quaque cellula; XXVII vicinae quaeruntur.
 *
 * @prima, @secunda: distantia ad punctum proximum et secundum
 *     (FIXUS_UNUM = latus cellulae)
 * @signum: dispersio cellulae proximae (eadem per totum granum)
 * @a: vector a puncto proximo ad locum, tres numeri
 */
vacuum
fixus_cellulae_spatii (
    constans s32* cella,
    constans s32* pars,
             i32  semen,
             s32* prima,
             s32* secunda,
             i32* signum,
             s32* a);

/* [0, FIXUS_UNUM] -> octetus 0 .. 255 (cogitur) */
i8
fixus_octetus (
    s32 v);

#endif /* FIXUS_H */
