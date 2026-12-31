/* sonus_phrasis.h - PHRASIS SONI: syllabae et ictus in tempore positi,
 * ex numeris facti
 *
 * Lateres sonus.h unum exemplum per vocationem dant; sonitus.h unum
 * sonum cum clivo uno. Hic SERIES est: quaeque syllaba curvam
 * altitudinis per puncta, harmonicas suas, raucitatem et spiritum
 * habet, quisque ictus modos suos (lignum, os, testa). Avibus factum,
 * sed de avibus nihil scit: grylli, ranae, bestiae, passus, dolia.
 *
 * DUAE VOCES: quae simul stant adduntur. Syllaba altera eodem initio
 * addita vox altera est.
 *
 * Exempla f32 ad SONUS_FREQUENTIA, unius canalis, intra [-1, 1].
 * Phrasis VALOR est in memoria vocantis: sine piscina, sine statu.
 * Eadem phrasis semper eadem exempla dat (strepitus ex semine).
 *
 * USUS:
 *   sonus_phrasim_parare(&p);
 *   y = sonus_phrasi_syllabam_addere(&p, 0.01f, 0.2f);
 *   y->numerus = II;  y->puncta[0] = 1800.0f;  y->puncta[1] = 3200.0f;
 *   n = sonus_phrasis_longitudo(&p);
 *   sonus_phrasim_reddere(&p, exempla, n);
 *
 * Textu scribitur: sonus_phrasis_liber.h
 */
#ifndef SONUS_PHRASIS_H
#define SONUS_PHRASIS_H

/* <aedilis corpus="lib/sonus_phrasis.c"/> */

#include "latina.h"
#include "sonus.h"

#define SONUS_PHRASIS_SYLLABAE     LXIV
#define SONUS_PHRASIS_PUNCTA       VIII
#define SONUS_PHRASIS_HARMONICAE   XVI
#define SONUS_PHRASIS_MODI         VI

nomen enumeratio {
    SONUS_SYLLABA_TONUS = ZEPHYRUM,
    SONUS_SYLLABA_ICTUS
} SonusSyllabaeGenus;

/* pars ictus quae sonat: frequentia, vis, mora ad silentium */
nomen structura {
    f32 frequentia;         /* Hz */
    f32 vis;
    f32 mora;               /* secundae, donec -60 dB */
} SonusModus;

nomen structura {
    SonusSyllabaeGenus genus;
                   f32 initium;        /* secundae */
                   f32 mora;
                   f32 vis;            /* 0 .. 1 */

    /* TONUS: curva altitudinis. I punctum: recta; II: clivus; III:
     * arcus per medium; plura aut @loca posita: curva lenis per omnia
     * puncta */
                   f32 puncta[SONUS_PHRASIS_PUNCTA];     /* Hz */
                   f32 loca[SONUS_PHRASIS_PUNCTA];       /* 0 .. 1 */
                   b32 locata;
                   i32 numerus;
                   f32 harmonicae[SONUS_PHRASIS_HARMONICAE];
                   f32 tremor;         /* pars frequentiae */
                   f32 tremoris;       /* Hz */
                   f64 impetus;        /* secundae: 0 ad plenum */
                   f64 cadens;         /* pars morae qua vis cadit */

    /* vis celeriter fracta: 0 levis .. 1 tota */
                   f32 raucitas;
                   f32 raucitas_mutatio;    /* ad finem additur */
                   f64 raucitatis;          /* Hz */

    /* strepitus colatus loco toni: 0 nullus .. 1 solus. In ictu:
     * crepitus tactus, per @impetus evanescens */
                   f32 spiritus;
                   f32 spiritus_mutatio;
                   f32 spiritus_frequentia; /* Hz; 0: tonum sequitur */
                   f32 spiritus_acumen;     /* Q: magnum, angustus */
                   i64 semen;               /* strepitus */

    /* ICTUS */
            SonusModus modi[SONUS_PHRASIS_MODI];
                   i32 modorum;
} SonusSyllaba;

nomen structura {
    SonusSyllaba syllabae[SONUS_PHRASIS_SYLLABAE];
             i32 numerus;
             b32 deest;                /* syllaba reiecta: plena */
} SonusPhrasis;

vacuum
sonus_phrasim_parare (
    SonusPhrasis* p);

/* tonus purus sine punctis: vocans curvam ponit. NIHIL si plena */
SonusSyllaba*
sonus_phrasi_syllabam_addere (
    SonusPhrasis* p,
             f32  initium,
             f32  mora);

/* ictus sine modis: vocans eos per sonus_ictui_modum_addere dat.
 * NIHIL si plena */
SonusSyllaba*
sonus_phrasi_ictum_addere (
    SonusPhrasis* p,
             f32  initium,
             f32  vis);

/* moram ictus producit; FALSUM si modi pleni */
b32
sonus_ictui_modum_addere (
    SonusSyllaba* y,
             f32  frequentia,
             f32  vis,
             f32  mora);

/* quot exempla phrasis teneat, cum cauda brevi */
i32
sonus_phrasis_longitudo (
    constans SonusPhrasis* p);

/* Exempla priora delentur. Redde: exempla scripta (@capacitas non
 * exceditur) */
i32
sonus_phrasim_reddere (
    constans SonusPhrasis* p,
                      f32* exempla,
                      i32  capacitas);

#endif /* SONUS_PHRASIS_H */
