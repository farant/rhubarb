/* lamina.h - rectangulum picturae quod in schirmo MANET
 *
 * pictrix_tabulam_pingere tabulam totam quoque quadro ad machinam
 * mittit: schirmo pleno aliquot ms, etiam si nihil mutatum est.
 * Lamina partem tabulae SEMEL mittit, cum mutatur, et deinde quoque
 * quadro rectangulum suum solum pingit. Pixelum tabulae pixelum
 * schirmi est; alpha picturam subiectam ostendit, ut in
 * pictrix_tabulam_pingere.
 *
 * USUS: initiare semel; renovare (aut vacare) cum pictura mutatur,
 * intra quadrum aut extra; pingere quoque quadro post scaenam et ante
 * pictrix_praesentare. Post pingere meta currens fenestra est.
 */

#ifndef LAMINA_H
#define LAMINA_H

/* <aedilis corpus="lib/lamina.c"/> */

#include "latina.h"
#include "pictrix.h"
#include "piscina.h"
#include "tabula_pixelorum.h"

nomen structura {
             Pictrix* pictrix;
    PictrixApparatus  apparatus;
      PictrixTextura  textura;      /* ansa ZEPHYRUM: vacua */
                 i32  x;            /* in schirmo */
                 i32  y;
                 i32  latitudo;
                 i32  altitudo;
} Lamina;

/* FALSUM: umbrator non vertitur (pictrix_error_ultimus) */
b32
lamina_initiare (
    Lamina* l,
   Pictrix* pictrix);

vacuum
lamina_solvere (
    Lamina* l);

/* post pictrix_restituere: apparatus novus, lamina vacua (vocans eam
 * renovat) */
b32
lamina_restituere (
    Lamina* l);

/* Pars tabulae ad schirmum coercita. FALSUM: memoria aut textura
 * deest (lamina tunc vacua). Pars tota extra tabulam: VERUM, vacua.
 * @officina: exemplum partis breve, post vocationem vacari potest */
b32
lamina_renovare (
                      Lamina* l,
    constans TabulaPixelorum* tabula,
                         s32  x,
                         s32  y,
                         i32  latitudo,
                         i32  altitudo,
                     Piscina* officina);

/* picturam eandem alio loco: nihil ad machinam mittitur. Pictura tota
 * intra schirmum maneat */
vacuum
lamina_locare (
    Lamina* l,
       i32  x,
       i32  y);

vacuum
lamina_vacare (
    Lamina* l);

/* habetne picturam? */
b32
lamina_plena (
    constans Lamina* l);

vacuum
lamina_pingere (
    constans Lamina* l);

#endif /* LAMINA_H */
