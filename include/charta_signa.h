/*
 * charta_signa.h - SIGNA CHARTAE: montes, arbores, saxa, opera hominum
 *
 * Quodque signum stat ad (x, y) = medium PEDIS, 'altitudo' pixela
 * sursum; lumen a sinistra, umbra a dextra. Signum quod post se est
 * TEGIT: vocans ergo a summo chartae deorsum ducat (y crescente).
 * Eadem forma, idem semen = idem signum; signa duo eiusdem generis cum
 * seminibus diversis similia sunt, non paria.
 *
 * MONS formam veram accipit: 'profilum' est latus montis ab occidente
 * ad orientem visum (0 pes .. 1 cacumen), quod vocans ex terra sua
 * legit. Ita mons in charta monti in mundo similis est.
 *
 * USUS:
 *   charta_montem(c, &mons);
 *   charta_signum(c, CHARTA_SIGNUM_PICEA, x, y, 24.0f, semen);
 */

#ifndef CHARTA_SIGNA_H
#define CHARTA_SIGNA_H

/* <aedilis corpus="lib/charta_signa.c"/> */

#include "latina.h"
#include "charta_stilus.h"

#define CHARTA_PROFILI_PUNCTA  XLIX

nomen structura {
    f32 x;           /* medium pedis */
    f32 y;
    f32 semilatus;   /* a medio ad oram, pixela */
    f32 altitudo;    /* pixela */
    f32 profilum[CHARTA_PROFILI_PUNCTA];   /* 0 .. 1 */
    f32 asperitas;   /* 0 collis lenis .. 1 rupes fracta */
    i32 semen;
    b32 tenuis;      /* ora sola: mons procul conspectus */
} ChartaMons;

enumeratio {
    /* arbores */
    CHARTA_SIGNUM_PICEA = 0,    /* conifera acuta */
    CHARTA_SIGNUM_PINUS,        /* conifera ramis planis */
    CHARTA_SIGNUM_FRONDOSA,     /* corona rotunda */
    CHARTA_SIGNUM_CUPRESSUS,    /* flamma angusta */
    CHARTA_SIGNUM_PINEA,        /* umbella */
    CHARTA_SIGNUM_PALUS,        /* harundines */
    CHARTA_SIGNUM_HERBA,        /* culmi in aperto */
    /* saxa */
    CHARTA_SIGNUM_THOLUS,       /* petra rotunda nuda */
    CHARTA_SIGNUM_DIMIDIUS,     /* tholus sectus */
    CHARTA_SIGNUM_ACUS,         /* acus iuxta se */
    CHARTA_SIGNUM_STRUES,       /* saxa super saxa */
    CHARTA_SIGNUM_PINNAE,       /* laminae inclinatae */
    CHARTA_SIGNUM_IUGUM,        /* dorsum obliquum */
    CHARTA_SIGNUM_CIRCUS,       /* sinus montis */
    CHARTA_SIGNUM_IGNIFER,      /* conus cum cratere */
    /* opera hominum */
    CHARTA_SIGNUM_CASTELLUM,
    CHARTA_SIGNUM_CASTRA,
    CHARTA_SIGNUM_ANTRUM,
    CHARTA_SIGNUM_OPPIDUM,      /* domus circa turrim */
    CHARTA_SIGNUM_PORTUS,       /* ancora */
    CHARTA_SIGNA
};

vacuum
charta_montem (
              Charta* c,
 constans ChartaMons* mons);

vacuum
charta_signum (
    Charta* c,
       i32  signum,
       f32  x,
       f32  y,
       f32  altitudo,
       i32  semen);

/* rosa ventorum: septentrio sursum */
vacuum
charta_rosam (
    Charta* c,
       f32  x,
       f32  y,
       f32  radius);

#endif /* CHARTA_SIGNA_H */
