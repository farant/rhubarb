/*
 * charta_stilus.h - CHARTA MANU DUCTA: stilus, atramenta, papyrus
 *
 * Charta est tabula cum paucis ATRAMENTIS (strata opacitatis) super
 * papyrum. Stilus lineam ducit ut manus: latitudo pressu variat, via
 * paulum tremit, fines acuuntur. Quod propius est id quod post est
 * TEGIT: charta_tegere atramentum intra polygonum tollit, deinde
 * figura nova super locum vacuum ducitur (montes in ordinibus).
 *
 * Omnia ex semine: eadem charta, eadem vocata, idem semen = eadem
 * imago. Nihil de mundo aut de ludo scit; signa montium et arborum in
 * charta_signa.h.
 *
 * USUS:
 *   Charta* c = charta_creare(piscina, 2400, 2400, VII);
 *   ChartaStilus s = charta_stilus(CHARTA_FUSCUM, 3.0f);
 *   charta_ducere(c, &s, puncta, numerus);       (x, y alterna)
 *   imago = charta_imaginem_facere(c, piscina);
 */

#ifndef CHARTA_STILUS_H
#define CHARTA_STILUS_H

/* <aedilis corpus="lib/charta_stilus.c"/> */

#include "latina.h"
#include "imago.h"
#include "piscina.h"

enumeratio {
    CHARTA_FUSCUM = 0,       /* atramentum commune, fere nigrum */
    CHARTA_CAERULEUM,        /* aqua */
    CHARTA_RUBRUM,           /* opera hominum */
    CHARTA_LAVATIO_FUSCA,    /* atramentum dilutum: umbrae */
    CHARTA_LAVATIO_CAERULEA, /* idem: aqua */
    CHARTA_ATRAMENTA
};

nomen structura {
          i32  latitudo;
          i32  altitudo;
          i32  semen;
          /* FENESTRA: strata partem solam chartae maioris tenent, a
           * puncto (x0, y0) eius. Omnes coordinatae sunt chartae totius,
           * tremor et papyrus quoque: fenestrae vicinae ergo sine sutura
           * iunguntur */
          s32  x0;
          s32  y0;
          i32  tota_latitudo;
          i32  tota_altitudo;
          f32  vis;          /* 0 .. 1: omne atramentum sequens dilutum;
                              * 1 ab initio */
           i8* strata[CHARTA_ATRAMENTA];   /* 0 vacuum .. 255 plenum */
} Charta;

nomen structura {
    i32 atramentum;      /* CHARTA_* */
    f32 latitudo;        /* pixela, media */
    f32 pressus;         /* 0 .. 1: quantum latitudo variet */
    f32 tremor;          /* pixela: quantum via erret */
    f32 tremoris_unda;   /* pixela viae inter errores */
    f32 acumen_primum;   /* 0 .. 1: latitudo in initio ... */
    f32 acumen_ultimum;  /* ... et in fine, pars mediae */
    f32 vis;             /* 0 .. 1: opacitas */
} ChartaStilus;

/* NIHIL si memoria deest aut dimensio nulla */
Charta*
charta_creare (
    Piscina* piscina,
        i32  latitudo,
        i32  altitudo,
        i32  semen);

/* chartam fenestram facere: strata tenent (x0, y0) chartae quae tota
 * 'latitudo' x 'altitudo' est. Ante primam lineam vocetur */
vacuum
charta_fenestram_ponere (
    Charta* c,
       s32  x0,
       s32  y0,
       i32  latitudo,
       i32  altitudo);

/* stilus communis: levis tremor, fines paulum acuti */
ChartaStilus
charta_stilus (
    i32 atramentum,
    f32 latitudo);

/* lineam per 'numerus' puncta (x, y alterna) ducere */
vacuum
charta_ducere (
                Charta* c,
 constans ChartaStilus* stilus,
          constans f32* puncta,
                   s32  numerus);

/* lineam rectam ducere */
vacuum
charta_lineam (
                Charta* c,
 constans ChartaStilus* stilus,
                   f32  x0,
                   f32  y0,
                   f32  x1,
                   f32  y1);

/* polygonum implere (atramentum aut lavatio) */
vacuum
charta_implere (
          Charta* c,
             i32  atramentum,
             f32  vis,
    constans f32* puncta,
             s32  numerus);

/* idem, sed vis inter 'plena_y' et 'nulla_y' ad 0 cadit: umbra quae
 * infra in papyrum evanescit */
vacuum
charta_lavare (
          Charta* c,
             i32  atramentum,
             f32  vis,
             f32  plena_y,
             f32  nulla_y,
    constans f32* puncta,
             s32  numerus);

/* polygonum vacuare: strata omnia intra id tolluntur */
vacuum
charta_tegere (
          Charta* c,
    constans f32* puncta,
             s32  numerus);

/* pixelum unum: maior opacitas manet */
vacuum
charta_punctum (
    Charta* c,
       i32  atramentum,
       s32  x,
       s32  y,
       f32  vis);

/* strepitus lenis 0 .. 1 in plano, unda I; ex semine solo */
f32
charta_strepitus (
    i32 semen,
    f32 x,
    f32 y);

/* sors 0 .. 1 ex tribus numeris */
f32
charta_sors (
    i32 semen,
    s32 a,
    s32 b);

/* papyrus et atramenta in imaginem opacam. Pixela NIHIL si memoria
 * deest */
Imago
charta_imaginem_facere (
    constans Charta* c,
            Piscina* piscina);

#endif /* CHARTA_STILUS_H */
