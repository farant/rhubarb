/* asseclae.h - ASSECLAE: bestiolae quae athletas sequuntur et pro
 * eis pugnant
 *
 * Quaeque ducem habet (athletae alternis), post eum laxe ambulat
 * (pedisequi.h), hostem vigilem propinquum petit: accedit, insilit,
 * ferit, resilit. Ipsae tangi non possunt et neminem obstant. Creaturas
 * dormientes et sporas mites non tangunt.
 *
 * FORMAE. Quaeque simplex nascitur; SPINA gravius et saepius ferit,
 * BOLETUS etiam hostes circa petitum, FLOS interdum ducem laesum sanat.
 *
 * OBSTACULA. Ut creaturae in capsis sistuntur et in hiatum non cadunt.
 * Quae a duce relicta est arcu ad eum salit: numquam amittitur.
 *
 * EVENTUS. Ictus, nubes boleti et sanatio breviter servantur (ubi,
 * quando, quam late), ut pictura eos ostendat: asseclae_effectus.h.
 *
 * USUS:
 *   asseclae_incipere(&c);           solum novum quoque
 *   post pugna_gradi:
 *   asseclae_gradi(&c, &mores, numerus, &pugna, &pugna_mores,
 *       PUGNA_DT);
 */
#ifndef ASSECLAE_H
#define ASSECLAE_H

/* <aedilis corpus="lib/asseclae.c"/> */

#include "latina.h"
#include "pedisequi.h"
#include "pugna.h"
#include "pugna_mores.h"

#define ASSECLAE_MAXIMUS 12
#define ASSECLAE_EVENTUS_MAXIMI  XXIV      /* recentissimi servantur */
#define ASSECLAE_EVENTUS_VITA    2.0f      /* secundae */
#define ASSECLAE_EVENTUS_PARTES  VIII      /* directiones circum */

nomen structura {
    s32 damnum;
    f32 mora;                    /* secundae inter ictus */
    f32 celeritas;
    f32 conspectus;              /* hostem intra hanc a duce petit */
    f32 impulsus;
    s32 spinae_damnum;           /* pro damno solito */
    f32 spinae_mora;             /* pars morae solitae */
    f32 boleti_radius;
    f32 floris_mora;             /* secundae inter sanationes */
    f32 laxitas;                 /* 0: agmen strictum .. 1 */
} AsseclaeMores;

nomen enumeratio {
    ASSECLA_SIMPLEX = ZEPHYRUM,
    ASSECLA_SPINA,
    ASSECLA_BOLETUS,
    ASSECLA_FLOS,
    ASSECLAE_FORMAE
} AsseclaForma;

nomen enumeratio {
    ASSECLA_SEQUITUR = ZEPHYRUM,
    ASSECLA_INSILIT,               /* arcu ad hostem */
    ASSECLA_REDIT                  /* arcu ad ducem */
} AsseclaeActus;

nomen structura {
             b32 adest;
    AsseclaForma forma;
             f32 sanatio;        /* FLOS: usque ad sanationem */
             f32 x;
             f32 y;
             f32 z;
             f32 ante_x;
             f32 ante_z;
    AsseclaeActus actus;
             f32 tempus;         /* in actu */
             f32 mora;           /* usque ad ictum proximum */
             f32 haeret;         /* secundae sine progressu */
             i32 meta;           /* creatura aut PUGNA_NEMO */
             f32 ab_x;           /* arcus initium */
             f32 ab_y;
             f32 ab_z;
             b32 currit;         /* pictori: pedes moventur */
             f32 passus;         /* pictori: secundae gressus pleni */
} Assecla;

nomen enumeratio {
    ASSECLAE_ICTUS = ZEPHYRUM,   /* forma: quae percusserit */
    ASSECLAE_NUBES,              /* boleti: @radius */
    ASSECLAE_SANATIO             /* floris: ab eo ad ducem */
} AsseclaeEventusGenus;

nomen structura {
                    b32  adest;
   AsseclaeEventusGenus  genus;
           AsseclaForma  forma;
                    i32  signum;     /* ordo ab initio: sors pictoris */
                    f32  aetas;
                    f32  x;          /* ubi; SANATIO: dux, quem
                                      * sequitur */
                    f32  y;
                    f32  z;
                    f32  ab_x;       /* unde: comes ipse */
                    f32  ab_y;
                    f32  ab_z;
                    f32  ante_x;     /* ICTUS: quo */
                    f32  ante_z;
                    f32  radius;
                    f32  solum[ASSECLAE_EVENTUS_PARTES]; /* NUBES:
                                      * solum in margine supra y, a +x
                                      * ad +z circum */
                    i32  athleta;    /* SANATIO */
} AsseclaeEventus;

nomen structura {
    Assecla comites[ASSECLAE_MAXIMUS];
      Pedisequus grex[ASSECLAE_MAXIMUS];  /* motus eorundem */
      i32 numerus;
      i32 sanati;                /* hoc gradu */
      AsseclaeEventus eventus[ASSECLAE_EVENTUS_MAXIMI];
      i32 eventuum;              /* ab initio; proximus locus */
} Asseclae;

AsseclaeMores
asseclae_mores_ordinarii (vacuum);

vacuum
asseclae_incipere (
    Asseclae* asseclae);

/* @formae: una per asseclam aut NIHIL (omnes simplices); @plena: vita
 * athletae integri. @numerus: quot adsint; novae iuxta ducem apparent. Redde: quot hoc
 * gradu hostem percusserint */
i32
asseclae_gradi (
                  Asseclae* asseclae,
    constans AsseclaeMores* mores,
                        i32  numerus,
      constans AsseclaForma* formae,
                        s32  plena,
                      Pugna* pugna,
        constans PugnaMores* pugna_mores,
                        f32  dt);

/* pars actus peracta, 0..1 (saltus et reditus; aliter 0): pictori */
f32
asseclae_pars (
    constans Assecla* assecla);

#endif /* ASSECLAE_H */
