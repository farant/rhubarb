/* imagines_schirmi.h - IMAGINES SUPER SCAENAM: texturae in
 * parallelogrammis, translucidae aut lucentes
 *
 * Quod super picturam finitam it: litterae margine molli, halones,
 * scintillae, velum. Imago semel in machinam fertur
 * (imagines_schirmi_imaginem) et quoque quadro ubivis, quantavis,
 * quolibet colore ponitur; nihil iterum mittitur.
 *
 * LOCUS duobus modis:
 *   rectangulum   pixela metae, y deorsum
 *   in mundo      parallelogrammum in mundo, ex oculo visum; res
 *                 scaenae id NON tegunt
 *
 * MIXTIO: opaca secundum alpha, aut ADDITA (lux: rgb per colorem
 * additur, alpha neglegitur).
 *
 * USUS quoque quadro, post scaenam et ante pictrix_praesentare:
 *   imagines_schirmi_incipere(&im, latitudo, altitudo);
 *   imagines_schirmi_rectangulum(&im, textura, x, y, l, a, color,
 *       FALSUM);
 *
 * Pixela tabulae recta alpha sunt: ubi alpha ZEPHYRUM est, rgb tamen
 * color litterae sit, ne margo obscuretur.
 */

#ifndef IMAGINES_SCHIRMI_H
#define IMAGINES_SCHIRMI_H

/* <aedilis corpus="lib/imagines_schirmi.c"/> */

#include "latina.h"
#include "pictrix.h"
#include "statua_pictura.h"
#include "stereometria.h"

nomen structura {
             Pictrix* pictrix;
    PictrixApparatus  apparatus[II];    /* mixta, addita */
      PictrixTextura  alba;             /* pixelum unum: vela */
                 f32  latitudo;
                 f32  altitudo;
} ImaginesSchirmi;

/* FALSUM: umbrator non vertitur aut machina negat */
b32
imagines_schirmi_initiare (
    ImaginesSchirmi* im,
            Pictrix* pictrix);

vacuum
imagines_schirmi_solvere (
    ImaginesSchirmi* im);

/* post pictrix_restituere. Imagines a vocante petitae irritae sunt:
 * vocans eas obliviscitur et denuo petit */
b32
imagines_schirmi_restituere (
    ImaginesSchirmi* im);

/* pixela RGBA; a vocante per pictrix_texturam_solvere solvenda */
PictrixTextura
imagines_schirmi_imaginem (
        ImaginesSchirmi* im,
     constans character* titulus,
                    i32  latitudo,
                    i32  altitudo,
           constans i32* pixela);

/* fenestra meta fit. @latitudo, @altitudo: pixela metae */
b32
imagines_schirmi_incipere (
    ImaginesSchirmi* im,
                i32  latitudo,
                i32  altitudo);

/* @color: r g b a, texturam multiplicat; NIHIL: alba plena. @textura
 * ansa ZEPHYRA: color solus */
vacuum
imagines_schirmi_rectangulum (
    ImaginesSchirmi* im,
     PictrixTextura  textura,
                f32  x,
                f32  y,
                f32  latitudo,
                f32  altitudo,
       constans f32* color,
                b32  addita);

/* @angulus: summus sinister imaginis in mundo; @dexter, @deorsum: ab
 * eo ad angulos vicinos */
vacuum
imagines_schirmi_in_mundo (
          ImaginesSchirmi* im,
           PictrixTextura  textura,
    constans StatuaOculus* oculus,
       StereometriaVector  angulus,
       StereometriaVector  dexter,
       StereometriaVector  deorsum,
             constans f32* color,
                      b32  addita);

#endif /* IMAGINES_SCHIRMI_H */
