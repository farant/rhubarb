/* imago_deminutio.h - deminutor areae per fascias, coopertura rationali
 * exacta (imago_photographica, spec D4)
 *
 * CUR NOVUS: deminuere deinde rotare (rotatio imaginis minoris paene
 * nihil constat) eadem pixela dat ac rotare deinde deminuere SOLUM si
 * deminutor speculo symmetricus est. IMAGO_SCALA_AREA non est (limites
 * intervallorum XVI.XVI truncat: 252x189 -> 200x150 sub speculo LXIII
 * octetis differt, mensuratum 2026-12-02). IMAGO_SCALA_AREA et aurea
 * eius intacta manent.
 *
 * REGULA (recepta I): pixelum fontis i tegit unitates [i*w, (i+1)*w),
 * pixelum destinationis j tegit [j*W, (j+1)*W) (W, w latitudines fontis
 * et destinationis; verticaliter idem). Pondus = superpositio_x *
 * superpositio_y, integer exactus. Summae praemultiplicatae in i64:
 * S(c*a*p), S(a*p), S(p). alpha = round(S(a*p) / S(p)); color =
 * round(S(c*a*p) / S(a*p)), aut 0 si S(a*p) = 0. round(n/d) = (2n + d)
 * / (2d). Summae super eundem copiam sub omni symmetria: exitus
 * symmetricus. Rotundatio sola divisio ultima.
 *
 * FASCIAE: versus ordine dandi (ImagoFascia decodificatorum). Memoria:
 * duo versus accumulatorum (versus fontis duos destinationis tangit ad
 * summum; XXXII octeti per pixelum destinationis) + tabula columnarum
 * (VIII octeti per columnam fontis) + imago emissa. Numquam auget:
 * destinatio maior quam fons in axe quovis recusatur.
 *
 * USUS:
 *   ImagoDeminutor* d = imago_deminutorem_aperire(lat, alt, 1600, 1200,
 *       piscina);
 *   dum (imago_lector_fascia(lector, &f))
 *       imago_deminutori_fasciam_dare(d, &f);
 *   imago_deminutoris_imago(d, &parva);
 */
#ifndef IMAGO_DEMINUTIO_H
#define IMAGO_DEMINUTIO_H

#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"
#include "imago_forma.h"

/* <aedilis corpus="lib/imago_deminutio.c"/> */

nomen structura ImagoDeminutor ImagoDeminutor;

/* NIHIL si latus destinationis 0 aut maius quam fontis, aut memoria
 * deficit */
ImagoDeminutor*
imago_deminutorem_aperire (
         i32  latitudo_fontis,
         i32  altitudo_fontis,
         i32  latitudo,
         i32  altitudo,
     Piscina* piscina);

/* FALSUM si versus non ordine (lacuna aut iteratio), latitudo alia, aut
 * post versum ultimum */
b32
imago_deminutori_fasciam_dare (
             ImagoDeminutor* deminutor,
       constans ImagoFascia* fascia);

/* VERUM postquam omnes versus fontis venerunt; ex = imago in piscina
 * aperitionis */
b32
imago_deminutoris_imago (
    ImagoDeminutor* deminutor,
             Imago* ex);

/* commoditas: imago tota ut fascia una */
Imago
imago_deminuere (
    constans Imago* fons,
               i32  latitudo,
               i32  altitudo,
           Piscina* piscina);

#endif /* IMAGO_DEMINUTIO_H */
