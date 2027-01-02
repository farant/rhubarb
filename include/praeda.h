/* praeda.h - PRAEDA: nummi quos creaturae victae spargunt
 *
 * Post pugna_gradi eventus MORITUR leguntur: interdum nummi exsiliunt,
 * in solum cadunt, ad athletam propinquum volant, capiuntur. Sors
 * propria est: certamen ipsum idem manet, sive praeda adest sive abest.
 *
 * USUS:
 *   praeda_incipere(&praeda, semen);
 *   pugna_gradi(...);
 *   peculium_nummos_addere(&p, praeda_gradi(&praeda, &mores, &pugna,
 *       PUGNA_DT));
 */
#ifndef PRAEDA_H
#define PRAEDA_H

/* <aedilis corpus="lib/praeda.c"/> */

#include "latina.h"
#include "pugna.h"
#include "sors.h"

#define PRAEDA_NUMMI 48

nomen structura {
    f32 pars;                    /* 0 .. 1: quotiens victa spargit */
    s32 minimum;
    s32 maximum;
    f32 trahit;                  /* intra hanc ad athletam volat */
} PraedaMores;

nomen structura {
    b32 adest;
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    f32 solum;                   /* ubi iacet */
    f32 tempus;                  /* ex quo exsiluit */
} PraedaNummus;

nomen structura {
    PraedaNummus nummi[PRAEDA_NUMMI];
            Sors sors;
} Praeda;

PraedaMores
praeda_mores_ordinarii (vacuum);

vacuum
praeda_incipere (
    Praeda* praeda,
       i64  semen);

/* @numerus nummi ex loco (x, y, z) exsiliunt; solum in y est.
 * Serie plena vetustissimus cedit */
vacuum
praeda_spargere (
    Praeda* praeda,
       f32  x,
       f32  y,
       f32  z,
       s32  numerus);

/* Redde: quot hoc gradu capti */
s32
praeda_gradi (
                  Praeda* praeda,
    constans PraedaMores* mores,
          constans Pugna* pugna,
                     f32  dt);

i32
praeda_numerus (
    constans Praeda* praeda);

/* nummus proximus loco (x, y, z) intra @radium qui iam volat; @locus:
 * III numeri. FALSUM: nullus */
b32
praeda_volantem_legere (
    constans Praeda* praeda,
                f32  x,
                f32  y,
                f32  z,
                f32  radius,
                f32* locus);

#endif /* PRAEDA_H */
