/* insidiae.h - INSIDIAE: saxa erecta, dolia, funes, et CATENA qua alia
 * aliam agit
 *
 * Machina sola: nec pugna, nec pictura, nec sors. Saxum in axem suum
 * cadit, ab eo aversum qui impulit; dolium post funem brevem displodit;
 * funis tactus ad ambos palos flammam mittit. LINEA a cista ad unam
 * insidiam per solum iacet: cistam nihil nisi insidiam_agere agit, deinde
 * flamma ad illam currit. Quod attingitur ipsum agit, et numerus catenae
 * crescit.
 *
 * LEX EXACTA: corpora physica non sunt. Ergo quod insidiae_praevidere
 * promittit, id ipsum fit; ordo recte positus numquam casu sistit.
 *
 * USUS:
 *   insidiae_purgare(&i);
 *   k = insidiam_ponere(&i, INSIDIA_SAXUM, x, z, 1.0f, 0.0f);
 *   (vacuum)insidiam_agere(&i, k, lusor_x, lusor_z, VERUM);
 *   quoque gradu: insidiae_gradi(&i, dt);
 *       per (k = ZEPHYRUM; k < i.eventuum; k++) { i.eventus[k] ... }
 */
#ifndef INSIDIAE_H
#define INSIDIAE_H

/* <aedilis corpus="lib/insidiae.c"/> */

#include "latina.h"

#define INSIDIAE_MAXIMAE     XL
#define INSIDIARUM_EVENTUS   LXIV
#define INSIDIA_NULLA        0xFFFFFFFFu

#define INSIDIAE_SAXUM_ALTUM   2.0f
#define INSIDIAE_SAXUM_LATUM   1.1f
#define INSIDIAE_DOLII_RADIUS  3.2f     /* explosionis */
#define INSIDIAE_PALI_RADIUS   1.6f     /* quae palus funis agat */

nomen enumeratio {
    INSIDIA_SAXUM = ZEPHYRUM,
    INSIDIA_DOLIUM,
    INSIDIA_FUNIS,
    INSIDIA_LINEA,               /* cista a lusore sola percussa */
    INSIDIARUM_GENERA
} InsidiaGenus;

nomen enumeratio {
    INSIDIA_ABEST = ZEPHYRUM,
    INSIDIA_STAT,
    INSIDIA_AGIT,                /* cadit, ardet, currit */
    INSIDIA_IACET                /* peracta */
} InsidiaStatus;

nomen structura {
     InsidiaGenus genus;
    InsidiaStatus status;
              f32 x;
              f32 z;
              f32 axis_x;        /* saxum: quo cadat, aut contra */
              f32 axis_z;
              f32 ad_x;          /* funis: palus alter */
              f32 ad_z;
              f32 casus_x;       /* saxum cadens: directio */
              f32 casus_z;
              f32 angulus;       /* radiani a statu recto */
              f32 angulus_prior;
              f32 velocitas;
              b32 innititur;     /* in saxum proximum cecidit */
              f32 rupta;         /* funis: 0 .. 1 ubi tactus */
              f32 cursus;        /* funis: iter flammae utrimque */
              i32 meta;          /* linea: quam agat */
              i32 gradus;        /* ex quo agit */
              i32 ordo;          /* quota in catena, ab I */
} Insidia;

nomen enumeratio {
    INSIDIAE_EVENTUS_AGIT = I,   /* tacta: numerus crevit */
    INSIDIAE_EVENTUS_CECIDIT,    /* saxum solum ferit */
    INSIDIAE_EVENTUS_DISPLODIT
} InsidiaeEventusGenus;

nomen structura {
    InsidiaeEventusGenus genus;
                     i32 index;
                     i32 ordo;
} InsidiaeEventus;

nomen structura {
            Insidia singulae[INSIDIAE_MAXIMAE];
                i32 nexus;       /* quot in catena currente */
    InsidiaeEventus eventus[INSIDIARUM_EVENTUS];
                i32 eventuum;
} Insidiae;

vacuum
insidiae_purgare (
    Insidiae* i);

/* @axis: longitudo quaevis praeter ZEPHYRUM (funis eam non legit; palus
 * alter tum idem ac primus est). INSIDIA_NULLA: plena */
i32
insidiam_ponere (
        Insidiae* i,
    InsidiaGenus  genus,
             f32  x,
             f32  z,
             f32  axis_x,
             f32  axis_z);

/* cista in (@x, @z), linea ad @meta stantem. INSIDIA_NULLA: plena, aut
 * @meta non stat */
i32
insidiam_lineam_ponere (
    Insidiae* i,
         i32  meta,
         f32  x,
         f32  z);

/* quot generis huius non absint */
i32
insidiae_quot (
    constans Insidiae* i,
         InsidiaGenus  genus);

/* aliquid adhuc agit? */
b32
insidiae_agunt (
    constans Insidiae* i);

/* ex (@ab_x, @ab_z) tangere. FALSUM nisi stabat. Saxum quod vicinam ab
 * uno solo latere habet ad eam cadit, undecumque lusor ferit, si
 * @benigne */
b32
insidiam_agere (
    Insidiae* i,
         i32  index,
         f32  ab_x,
         f32  ab_z,
         b32  benigne);

vacuum
insidiae_gradi (
    Insidiae* i,
         f32  dt);

/* catena si @index nunc tangeretur: quot agant. @tactae (NIHIL licet):
 * INSIDIAE_MAXIMAE vexilla. @i non mutatur */
i32
insidiae_praevidere (
    constans Insidiae* i,
                  i32  index,
                  b32* tactae);

/* quas @index agens IPSA attingat, sine catena; saxum utrovis versu.
 * @proximae: INSIDIAE_MAXIMAE vexilla. Reddit quot sint */
i32
insidiae_attingere (
    constans Insidiae* i,
                  i32  index,
                  b32* proximae);

/* distantia puncti a funis segmento; @pars (NIHIL licet): ubi, 0 .. 1 */
f32
insidiae_ad_funem (
    constans Insidia* funis,
                 f32  x,
                 f32  z,
                 f32* pars);

/* peractas tollere (in manum redeunt), et lineas quarum meta iam non
 * stat; ceterae stantes manent */
vacuum
insidiae_colligere (
    Insidiae* i);

#endif /* INSIDIAE_H */
