/* heros_mores.h - INGENIUM animalis: quomodo motus communes gerat
 *
 * Motus omnibus communes sunt (heros_motus.h); mores eos paulum
 * mutant, gestus partes quasdam cycli unius novas scribunt. Tempora et
 * ictus cyclorum numquam mutantur: pugna omnibus eadem est.
 *
 *   heros_mores_ordinarii(&m);  m.saltus = 0.7f;
 *   heros_motus_morati_addere(statua, latus_vestis, &m, NIHIL, 0,
 *       piscina);
 */
#ifndef HEROS_MORES_H
#define HEROS_MORES_H

/* <aedilis corpus="lib/heros_mores.c"/> */

#include "latina.h"

/* partes habitus quibus metae scribuntur */
nomen enumeratio {
    PARS_PELVIS = ZEPHYRUM,   /* x y z: a loco quietis */
    PARS_VOLUTIO,             /* gradus x y z totius corporis */
    PARS_TRUNCUS,             /* gradus */
    PARS_CAPUT,               /* gradus */
    PARS_MANUS_S,           /* carpus in spatio trunci, gradus manus */
    PARS_MANUS_D,
    PARS_PES_S,               /* talus; gradus (+: digiti deorsum) */
    PARS_PES_D,
    PARS_BACULUM,             /* vector, modus */
    PARS_VENTUS,              /* vis in pendula */
    PARS_RUTABULUM,           /* vector, modus */
    PARS_FOCALE,              /* vector in spatio trunci, pondus 0 .. 1 */
    PARS_FLAMMA,              /* quanto maior; 0: ut solet */
    PARTES
} HerosMotusPars;

nomen structura {
    f32 v[PARTES][IV];
} HerosHabitus;

/* "hoc tempore pars haec hunc valorem habet" */
nomen structura {
    f32 tempus;
    i32 pars;
    f32 v[IV];
} HerosNota;

/* notae quae partes suas in cyclo @titulus vincunt, ceteris manentibus;
 * notae partis eiusdem contiguae et tempore crescentes, ultima
 * tempore < 0 */
nomen structura {
    constans character* titulus;
    constans HerosNota* notae;
} HerosGestus;

/* OTIUM: cyclus proprius quem ludus lusori diu stanti dat
 * (otium_lusoris.h). In statua "otium_TITULUS" vocatur. Pars sine notis
 * ut in quiete movetur; ceterae a quiete ad notam primam, ab ultima ad
 * quietem ipsae transeunt */
nomen structura {
    constans character* titulus;
                   f32  duratio;
    constans HerosNota* notae;      /* ut in HerosGestus */
} HerosOtium;

#define HEROIS_OTIUM_PRAEFIXUM  "otium_"
/* otium sic incipiens sorte numquam venit: iussu tantum */
#define HEROIS_IUSSU_PRAEFIXUM  "iussu_"
#define HEROIS_OTII_BREVISSIMUM 1.5f
#define HEROIS_OTII_LONGISSIMUM 12.0f

/* omnia 0 (agitatio 1): motus communes intacti */
nomen structura {
    f32 saltus;        /* 0 .. 1: resilit, pedes alte tollit */
    f32 pondus;        /* 0 .. 1: gravis, late stat, latera librat */
    f32 furtum;        /* 0 .. 1: demissus et pronus repit */
    f32 agitatio;      /* bracchiorum in gressu; 1 = communis */
    f32 inclinatio;    /* gradus, trunci prorsum */
    f32 cauda;         /* gradus, radicis sursum */
    f32 cuspis;        /* gradus, partis extremae sursum */
    f32 vibratio;      /* gradus, caudae in latera */
} HerosMores;

nomen enumeratio {
    INCESSUS_NULLUS = ZEPHYRUM,
    INCESSUS_QUIES,
    INCESSUS_GRESSUS,
    INCESSUS_CURSUS
} HerosIncessus;

vacuum
heros_mores_ordinarii (
    HerosMores* m);

/* @phasis: cyclus unus = 1 */
vacuum
heros_mores_adhibere (
    constans HerosMores* m,
          HerosIncessus  incessus,
                    f32  phasis,
           HerosHabitus* h);

/* caudae gyrus in latera, gradus */
f32
heros_mores_vibratio (
    constans HerosMores* m,
          HerosIncessus  incessus,
                    f32  phasis);

/* "manus_sin" -> PARS_MANUS_S; PARTES: ignota */
i32
heros_mores_partem_invenire (
    constans character* titulus,
                   i32  longitudo);

/* inversum */
constans character*
heros_mores_partis_titulus (
    i32 pars);

#endif /* HEROS_MORES_H */
