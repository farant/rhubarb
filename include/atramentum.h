/* atramentum.h - semitae in pixela, integre (acervus textus,
 * stratum IV)
 *
 * Semita (lineamenta.h) scalatur et area eius per pixelum quodque
 * computatur: tectura 0-255. Modus Leviani (font-rs, stb_truetype v2,
 * ftgrays): quaeque linea aream suam signatam cellulis relinquit,
 * deinde summa per versum currit. Regula non-nulla; partes
 * superpositae eiusdem sensus semel numerantur.
 *
 * INTEGRA TANTUM: puncta in 1/256 pixeli, areae in 1/131072. Eadem
 * semita eosdem octetos dat in omni machina et compilatore. Error
 * solus ex rotundatione punctorum et ex curvis in lineas fractis
 * (minus quam 1/32 pixeli a curva vera) venit.
 *
 * De litteris nihil scit: semitas undecumque pingit.
 */

#ifndef ATRAMENTUM_H
#define ATRAMENTUM_H

/* <aedilis corpus="lib/atramentum.c"/> */

#include "latina.h"
#include "piscina.h"
#include "lineamenta.h"

/* magnitudo (pixela per quadratum) et positiones in LXIV partibus */
#define ATRAMENTUM_PIXELUM  LXIV

/* latus maximum picturae unius, pixela */
#define ATRAMENTUM_LATUS_MAXIMUM  4096u

nomen structura {
     i8* tectura;      /* latitudo * altitudo; linea summa prima */
    i32  latitudo;     /* ZEPHYRUM: nihil pingendum (spatium) */
    i32  altitudo;
    s32  x;            /* ab origine calami ad pixelum sinistrum */
    s32  y;            /* a linea basis SURSUM ad oram summam */
} Atramentum;

/* unitates: per quadratum fontis. magnitudo: LXIV = pixelum I per
 * quadratum. fractio: calamus inter pixela [0, LXIV). Tectura in
 * piscina. FALSUM si pictura nimis magna. */
b32
atramentum_pingere (
             Atramentum* a,
    constans Lineamenta* l,
                    i32  unitates,
                    i32  mensura,
                    i32  fractio,
                Piscina* piscina);

/* Tecturam colore super imaginem RGBA miscere; (x, y) = calamus in
 * linea basis. color: 0x00RRGGBB; opacitas 0-255. Imago opaca aut
 * perspicua esse potest (alpha non praemultiplicata, ut pictrix eam
 * miscet). Extra imaginem praeciditur. */
vacuum
atramentum_miscere (
    constans Atramentum* a,
                     i8* pixela,
                    i32  latitudo,
                    i32  altitudo,
                    s32  x,
                    s32  y,
                    i32  color,
                    i32  opacitas);

#endif /* ATRAMENTUM_H */
