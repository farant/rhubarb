/* heros_formae.h - formae et colores quibus omnes figurae lusorum
 * struuntur
 *
 * Supra fabricam incolarum (incola_fabrica.h): anuli a lineis, tubi,
 * bullae, panni cum oris et parte interiore, stellae exstantes; et
 * pilorum, granorum colorumque ministri, quibus pictores utuntur.
 */
#ifndef HEROS_FORMAE_H
#define HEROS_FORMAE_H

/* <aedilis corpus="lib/heros_formae.c"/> */

#include "latina.h"
#include "incola_fabrica.h"
#include "stereometria.h"

/* pannus sine facie interiore */
#define HEROS_SINE_INTUS  XCIX

/* anulus horizontalis: altitudo, radii, medium */
nomen structura {
    f32 y;
    f32 rx;
    f32 radius_z;
    f32 z;
} HerosLinea;

/* ordo panni: ut linea, cum angulis suis */
nomen structura {
    f32 y;
    f32 rx;
    f32 radius_z;
    f32 z;
    f32 ab;       /* gradus: 0 frons, 90 latus sinistrum */
    f32 ad;
} HerosPlaga;

i32
heros_sors (
    s32 x,
    s32 y,
    i32 semen);

vacuum
heros_tingere (
     i8* rgb,
    f32  r,
    f32  g,
    f32  b,
    f32  lux);

/* fila pilorum, secundum y longa */
f32
heros_pili (
    s32 x,
    s32 y,
    i32 semen);

f32
heros_granum (
    s32 x,
    s32 y,
    i32 semen);

IncolaAnulus
heros_anulus (
    f32 x,
    f32 y,
    f32 z,
    f32 rx,
    f32 radius_z);

/* anuli horizontales a lineis, totus ambitus */
vacuum
heros_lineas (
          IncolaFabrica* f,
                    s32  articulus,
                    i32  genus,
                    f32  x,
    constans HerosLinea* l,
                    i32  numerus,
                    i32  latera,
                    f32  dentes,
            IncolaRegio* regio);

/* quid bracchii fiat: vestis, membrum, aut utrumque */
#define HEROS_MANICAE  I
#define HEROS_MANUS    II

/* antebracchium nudum: sub manica aliena, quae brevior esse potest */
vacuum
heros_cubitum (
    IncolaFabrica* f,
              s32  articulus,
              i32  genus,
              i32  latus);

/* tubus per puncta; radii singulorum */
vacuum
heros_tubum (
                   IncolaFabrica* f,
                             s32  articulus,
                             i32  genus,
     constans StereometriaVector* via,
                    constans f32* radii,
                             i32  numerus,
                             i32  latera,
                     IncolaRegio* regio);

vacuum
heros_globum (
      IncolaFabrica* f,
                s32  articulus,
                i32  genus,
                f32  x,
                f32  y,
                f32  z,
                f32  rx,
                f32  ry,
                f32  rz,
                i32  latera,
        IncolaRegio* regio);

vacuum
heros_capsam (
    IncolaFabrica* f,
              s32  articulus,
              i32  genus,
              f32  x,
              f32  y,
              f32  z,
              f32  dx,
              f32  dy,
              f32  dz);

/* discus parvus in superficie, normali @n */
vacuum
heros_bullam (
         IncolaFabrica* f,
                   s32  articulus,
                   i32  genus,
    StereometriaVector  centrum,
    StereometriaVector  n,
                   f32  radius,
           IncolaRegio* regio);

/* taenia plana per @viam; @normae: quo facies spectet */
vacuum
heros_taeniam (
                   IncolaFabrica* f,
                             s32  articulus,
                             i32  genus,
     constans StereometriaVector* via,
     constans StereometriaVector* normae,
                             i32  numerus,
                             f32  lata,
                             f32  crassa);

/* circulus clausus circa @medium in plano @u @v */
vacuum
heros_circulum (
         IncolaFabrica* f,
                   s32  articulus,
                   i32  genus,
    StereometriaVector  medium,
    StereometriaVector  u,
    StereometriaVector  v,
                   f32  crassus);

/* PANNUS: superficies exterior, interior, et margines omnes. Ordines
 * inter angulos suos currunt, ergo ora libere secantur */
vacuum
heros_pannum (
          IncolaFabrica* f,
                    s32  articulus,
                    i32  genus,
                    i32  genus_intus,
    constans HerosPlaga* p,
                    i32  numerus,
                    i32  latera,
                    f32  crassitudo,
                    b32  speculum);

/* Stella quinque cuspidum in superficie anulorum exstans: @t locus
 * inter anulos (1.5 = medius inter I et II), @gradus circa eos (0
 * frons), @versio gradus quibus vertitur. Curvaturam sequitur */
vacuum
heros_stellam (
            IncolaFabrica* f,
                      s32  articulus,
                      i32  genus,
    constans IncolaAnulus* anuli,
                      i32  numerus,
                      f32  t,
                      f32  gradus,
                      f32  radius,
                      f32  versio,
              IncolaRegio* regio);

/* punctum in superficie anulorum: @t et @gradus ut supra */
StereometriaVector
heros_in_anulis (
    constans IncolaAnulus* anuli,
                      i32  numerus,
                      f32  t,
                      f32  gradus);

/* macula rotunda, paulo tumida: triangula VIII. Ordo primus texturae
 * medium est, ultimus ora */
vacuum
heros_maculam (
            IncolaFabrica* f,
                      s32  articulus,
                      i32  genus,
    constans IncolaAnulus* anuli,
                      i32  numerus,
                      f32  t,
                      f32  gradus,
                      f32  radius,
              IncolaRegio* regio);

#endif /* HEROS_FORMAE_H */
