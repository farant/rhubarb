/* scidularium_pictura.h - SCIDULARIUM PICTUM: mensa, liber in anulis,
 * folia perspicua cum scidulis, scidula una ante oculum
 *
 * Quid ubi iaceat Liber dicit (scidularium_liber.h); hic lux, umbra,
 * pellicula, fundus hebes. Texturas scidularum vocans creat et solvit:
 * hic per ansas solum nominantur.
 *
 * Scaena in luce lineari, in meta maiore quam fenestra (ad duplum, sed
 * non ultra SCIDULARII_PIXELA_MAXIMA), deinde in schirmum. Scidula ante
 * oculum recta in fenestram pingitur, coloribus suis.
 */

#ifndef SCIDULARIUM_PICTURA_H
#define SCIDULARIUM_PICTURA_H

/* <aedilis corpus="lib/scidularium_pictura.c"/> */

#include "latina.h"
#include "pictrix.h"
#include "piscina.h"
#include "scidularium_liber.h"
#include "scidularium_materia.h"
#include "stereometria.h"

#define SCIDULARII_PIXELA_MAXIMA  6500000.0f
#define SCIDULARII_LOCI           (LIBRI_FOLIA_MAXIMA * VIII)
#define SCIDULARII_LOCUS_NULLUS   SCIDULARII_LOCI
#define SCIDULARII_MENSAE_ADDITAE VIII
#define SCIDULARII_CAMPUS         0.50f     /* radiani */

nomen enumeratio {
    SCIDULARII_SOLIDUM_TABULA = ZEPHYRUM,
    SCIDULARII_SOLIDUM_DORSUM,
    SCIDULARII_SOLIDUM_PANNUS,              /* interior tabulae */
    SCIDULARII_SOLIDUM_PANNUS_DORSI,
    SCIDULARII_SOLIDUM_REGULA,              /* ferrum sub anulis */
    SCIDULARII_SOLIDUM_ANULUS,
    SCIDULARII_SOLIDA
} ScidulariumSolidum;

nomen enumeratio {
    SCIDULARII_MENSA_LIGNUM = ZEPHYRUM,
    SCIDULARII_MENSA_TOFUS,
    SCIDULARII_MENSAE                       /* deinde additae */
} ScidulariumMensa;

nomen structura {
    PictrixCopia vertices;
    PictrixCopia indices;
             i32 numerus;
} ScidulariumForma;

nomen structura {
             Pictrix* pictrix;
             Piscina* piscina;
    PictrixApparatus  solida;
    PictrixApparatus  folia;
    PictrixApparatus  perspicua;
    PictrixApparatus  propinqua;            /* recta in fenestram */
    PictrixApparatus  foci;
    ScidulariumForma  formae[SCIDULARII_SOLIDA];
    ScidulariumForma  reticulum;
        PictrixCopia  quadrum;
        PictrixCopia  quadrum_umbrae;
        PictrixCopia  quadrum_fenestrae;
      PictrixTextura  umbra;
      PictrixTextura  color;
      PictrixTextura  profunditas;
      PictrixTextura  hebetes[II];
      PictrixTextura  corium;
      PictrixTextura  mensae[SCIDULARII_MENSAE
                          + SCIDULARII_MENSAE_ADDITAE][II];  /* color,
                                               * relevum */
                 b32 mensae_mixtae[SCIDULARII_MENSAE_ADDITAE];
                 i32 mensarum;             /* cum additis */
                 i32 mensa;                /* ScidulariumMensa */
                 i32 latitudo;             /* metae */
                 i32 altitudo;
} ScidulariumPictura;

nomen structura {
    StereometriaVector locus;
    StereometriaMatrix proiectio;
    StereometriaVector dexter;              /* axes schirmi */
    StereometriaVector sursum;
    StereometriaVector retro;               /* ad oculum */
} ScidulariumOculus;

/* liber unus ut pingendus; ansa ZEPHYRA: abest */
nomen structura {
    constans Liber* liber;
               f32  latus;                  /* x in mensa */
               f32  corium[III];
    PictrixTextura  titulus;                /* campus (typarium.h) */
    PictrixTextura  typarium;
               i32  typarii_altitudo;       /* pixela */
               f32  pressura;               /* I ordinaria */
    PictrixTextura  ornamenta;              /* angulus | flos */
               f32  typarii_ratio;          /* latitudo / altitudo */
    PictrixTextura  charta;                 /* intra tabulas */
               f32  chartae_ratio;          /* latitudo / altitudo */
               b32  lineare;                /* viride, non rubrum */
    PictrixTextura  frontes[SCIDULARII_LOCI];
    PictrixTextura  posteriores[SCIDULARII_LOCI];
    PictrixTextura  vacuae[SCIDULARII_LOCI];
               b32  laminae[SCIDULARII_LOCI];
               i32  absens;                 /* scidula extracta */
               i32  electus;
               f32  electi_vis;
               i32  permutatus;             /* pictura modo mutata */
               f32  permutatio;             /* I .. 0 */
} ScidulariumLiberPictus;

/* scidula ante oculum: +x dextrorsum, +y ex fronte, +z deorsum */
nomen structura {
               b32 adest;
               f32 prope;                   /* 0 in loculo .. I */
StereometriaMatrix mundus;
    PictrixTextura frons;
    PictrixTextura tergum;
               b32 lamina;
} ScidulariumPropinqua;

/* FALSUM: umbrator non vertitur aut memoria deest */
b32
scidularium_picturam_creare (
    ScidulariumPictura* p,
               Pictrix* pictrix,
               Piscina* piscina);

/* corium ante picturam primam (scidularium_corium_generare) */
vacuum
scidularium_corium_ponere (
    ScidulariumPictura* p,
        constans Imago* corium);

/* mensa domus @k < SCIDULARII_MENSAE (scidularium_materia.h); omnes
 * ante scidularium_mensam_addere */
vacuum
scidularium_mensam_ponere (
             ScidulariumPictura* p,
                            i32  k,
    constans ScidulariumMateria* m);

/* mensa ex picturis (scidularium_materiam_componere). : pictura
 * etiam gyrata immiscetur, ne tegula appareat; solum materiis sine
 * directione (lapis). FALSUM: plena aut machina negat */
b32
scidularium_mensam_addere (
             ScidulariumPictura* p,
    constans ScidulariumMateria* m,
                            b32  mixta);

vacuum
scidularium_mensas_additas_solvere (
    ScidulariumPictura* p);

vacuum
scidularium_picturam_solvere (
    ScidulariumPictura* p);

/* @medium: punctum mensae in medio schirmo; @gyrus: radiani circum
 * medium (+ a dextra spectat); @devexitas: 0 desuper */
ScidulariumOculus
scidularium_oculum_ponere (
    StereometriaVector medium,
                   f32 gyrus,
                   f32 devexitas,
                   i32 latitudo,
                   i32 altitudo);

/* FALSUM: post oculum */
b32
scidularium_proicere (
    constans ScidulariumOculus* oculus,
            StereometriaVector  punctum,
                           i32  latitudo,
                           i32  altitudo,
                           f32* x,
                           f32* y);

/* Scidula in loco @locus ut iacet: matrix ut in
 * ScidulariumPropinqua (centimetra; centrum scidulae in origine) */
StereometriaMatrix
scidularium_scidulae_mundus (
    constans Liber* liber,
               f32  latus,
               i32  locus);

/* Intra quadrum pictricis; post eam fenestra meta est, ut tituli
 * superponi possint. FALSUM: machina negat */
b32
scidularium_pingere (
                     ScidulariumPictura* p,
        constans ScidulariumLiberPictus* libri,
                                    i32  librorum,
          constans ScidulariumPropinqua* propinqua,
             constans ScidulariumOculus* oculus,
                                    i32  latitudo,
                                    i32  altitudo);

#endif /* SCIDULARIUM_PICTURA_H */
