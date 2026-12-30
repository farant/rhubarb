/* hortus.h - HORTUS LAPIDUM INVENTORUM: ubi quisque stet, quis prope
 * sit, quando exerceatur, quid floreat
 *
 * Lapis quisque locum SUUM habet, ut in tabula kana: vocales a i u e o
 * dextrorsum, consonantes procul; hiragana a sinistra semitae, katakana
 * a dextra. Nondum inventi locus humi patet. Omnes ad +z spectant, unde
 * lusor venit: oculus qui numquam gyratur litteras semper videt.
 *
 * Quae inventa sint in eruditione sunt (eruditio.h). Lapide iterum
 * ducto eruditio augetur, et flos iuxta eum crescit.
 *
 * PURUM: nihil pingit, nihil sonat (hortus_pictura.h).
 */

#ifndef HORTUS_H
#define HORTUS_H

/* <aedilis corpus="lib/hortus.c"/> */

#include "latina.h"
#include "eruditio.h"

#define HORTUS_LAPIDUM       92u
#define HORTUS_NULLUS        HORTUS_LAPIDUM
#define HORTUS_FLORUM        24u       /* per lapidem, summum */
#define HORTUS_GRADUS_X      2.9f      /* inter columnas */
#define HORTUS_GRADUS_Z      5.4f      /* inter ordines */
#define HORTUS_SEMITA        3.4f      /* a medio ad columnam primam */
#define HORTUS_LATUS         18.0f     /* lusor |x| */
#define HORTUS_FINIS_Z       (-54.0f)
#define HORTUS_INITIUM_Z     9.0f

nomen structura {
    i32 runa;
    i32 signum;                        /* kana.h, eruditio.h */
    f32 x;
    f32 z;
    b32 notus;
    i32 exercitia;
} HortusLapis;

nomen enumeratio {
    HORTUS_AMBULAT = ZEPHYRUM,
    HORTUS_EXERCET
} HortusModus;

nomen structura {
    HortusLapis lapides[HORTUS_LAPIDUM];
            i32 notorum;
    HortusModus modus;
    /* lusor */
            f32 x;
            f32 z;
            f32 vx;
            f32 vz;
            f32 angulus;               /* spectat (sin, cos) */
            i32 proximus;              /* ante quem stat, aut NULLUS */
    /* mus: quo eatur */
            b32 petit;
            i32 petitus;               /* lapis, aut NULLUS: punctum */
            f32 petitus_x;
            f32 petitus_z;
            f32 haeret;                /* secundae sine progressu */
            i32 exercitus;             /* lapis qui exercetur */
} Hortus;

vacuum
hortus_incipere (
              Hortus* h,
   constans Eruditio* e);

/* @x, @z: voluntas, -1 .. 1, z ad oculum. VERUM: lusor ad lapidem
 * petitum pervenit et exerceri vult */
b32
hortus_gradi (
    Hortus* h,
       f32  x,
       f32  z,
       f32  secundae);

/* locus in solo indicatus: lapis notus eo loco petitur, aliter
 * punctum */
vacuum
hortus_petere (
    Hortus* h,
       i32  lapis,
       f32  x,
       f32  z);

/* lapis notus quem radius ab (ox, oy, oz) per (dx, dy, dz) primum
 * tangit; NULLUS */
i32
hortus_lapidem_tangere (
    constans Hortus* h,
                f32  ox,
                f32  oy,
                f32  oz,
                f32  dx,
                f32  dy,
                f32  dz);

/* FALSUM: nemo prope */
b32
hortus_exercere (
    Hortus* h);

/* littera perfecta: numerus in horto et in eruditione. VERUM: flos
 * novus crescit */
b32
hortus_perficere (
      Hortus* h,
    Eruditio* e);

vacuum
hortus_desinere (
    Hortus* h);

/* flos @k lapidis: locus a lapide, color 0 .. 4, scala */
vacuum
hortus_florem (
    constans HortusLapis* l,
                     i32  k,
                     f32* x,
                     f32* z,
                     i32* color,
                     f32* scala);

/* runa ductus -> signum kana */
i32
hortus_signum_runae (
    i32 runa);

#endif /* HORTUS_H */
