/* imago_png_lector.h - decodificator PNG domus (lector; codificator est
 * imago_png.h)
 *
 * Accipit (spec III): IHDR, PLTE, tRNS, IDAT plura, IEND; genera
 * coloris 0, 2, 3, 4, 6; profunditates 1, 2, 4, 8, 16 ubi norma sinit
 * (16 -> VIII per octetum altum, ut stb et sips); tRNS alpha dat
 * generibus 0, 2, 3; filtra 0-4; intertextura Adam7.
 *
 * SEVERIOR QUAM STB: CRC omnis fragmenti (flatura_crc32) et Adler-32
 * zlib probantur. Mensura inflata EXACTA ex IHDR nota est: inflatio
 * ultra eam NIMIS_DATORUM, citra TRUNCATUM (flatura_zlib_inflare_in,
 * limes in buffer vocantis). Fragmentum criticum ignotum recusatur;
 * accessorium ignotum omittitur.
 *
 * FASCIAE (spec D5): fluxus totus prius inflatur (~4F pro RGBA;
 * PNG telephonorum imagines visus sunt, ~3-4 MP), deinde fasciae
 * versuum ex eo fiunt. Intertexta: fascia una, imago tota.
 *
 * Scala solum 1. Linea severitatis et vita fasciae: imago_forma.h.
 *
 * USUS: ut imago_jpeg.h, praefixo imago_png_lector_.
 */
/* <aedilis corpus="lib/imago_png_lector.c"/> */
#ifndef IMAGO_PNG_LECTOR_H
#define IMAGO_PNG_LECTOR_H

#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"
#include "imago_forma.h"

nomen structura ImagoPngLector ImagoPngLector;

/* IHDR solum: nihil allocat; segmenta NIHIL manent */
ImagoStatus
imago_png_lector_caput (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
              ImagoRelatio* relatio);

/* fragmenta omnia (CRC), inflatio limitata, defiltratio; NIHIL si
 * recusatum. Monstratorem relationis retinet. */
ImagoPngLector*
imago_png_lector_aperire (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
              ImagoRelatio* relatio);

/* VERUM dum fasciae restant (XVI versus summum); FALSUM in fine */
b32
imago_png_lector_fascia (
    ImagoPngLector* lector,
       ImagoFascia* fascia);

ImagoStatus
imago_png_lector_decodere (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
                     Imago* imago,
              ImagoRelatio* relatio);

#endif /* IMAGO_PNG_LECTOR_H */
