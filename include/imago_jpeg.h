/* imago_jpeg.h - decodificator JPEG domus
 *
 * Accipit (spec II.1): SOF0 (baseline), SOF1 (sequentialis extensus,
 * VIII bitorum, Huffman), SOF2 (progressivus, Huffman); componentes I
 * (cinereum) aut III (YCbCr JFIF; RGB si Adobe APP14 transformatio 0);
 * rationes subsampulationis (hmax/h, vmax/v) I aut II in utroque axe
 * (4:4:4, 4:2:2, 4:2:0, 4:4:0), factores ipsi I..IV; intervalla
 * restitutionis; tabulae plures et redefinitae (DQT in scansione prima
 * componentis ligata); progressio inconstans cum nota (ut libjpeg).
 * Recusat NOMINATIM (spec II.2, NON_SUSTENTATUM cum causa): sine damno,
 * hierarchicum, arithmeticum, praecisio non VIII, componentes II aut IV
 * (CMYK/YCCK), DNL.
 *
 * SCALA (spec D4): 1/1, 1/2, 1/4, 1/8 per IDCT reductas super
 * coefficientes humiles cuiusque quadri - magnitudo emissa
 * ceil(latitudo/s) x ceil(altitudo/s), ut libjpeg. Ad 1/8 solus
 * coefficiens primus legitur: photographia 8064x6048 (48 MP) fit
 * 1008x756 sine imagine plena umquam in memoria.
 *
 * FASCIAE (spec D5): sequentialis versus reddit dum decodificat - apex
 * memoriae fascia una, non imago. Progressivus coefficientes prius
 * tenere debet (aperire scansiones omnes legit), deinde fascias IDCT
 * facit.
 *
 * ARITHMETICA INTEGRA SOLA (D3); ad scalam plenam octetim idem atque
 * `djpeg -dct int` (D11: IDCT islow, upsampling "fancy", YCbCr JFIF).
 * Omnis allocatio ex piscina vocantis (D6). Linea severitatis et
 * vita fasciae: vide imago_forma.h.
 *
 * USUS:
 *   ImagoOptiones o; ImagoRelatio r; ImagoFascia f; ImagoJpeg* j;
 *   memset(&o, 0, magnitudo(o)); o.scala = VIII;
 *   j = imago_jpeg_aperire(datum, mensura, &o, piscina, &r);
 *   si (j == NIHIL) ... r.status, r.causa ...
 *   dum (imago_jpeg_fascia(j, &f)) ... f.lineae versus ...
 *   si (r.status != IMAGO_STATUS_BENE) ... recusata in medio ...
 */
/* <aedilis corpus="lib/imago_jpeg.c"/> */
#ifndef IMAGO_JPEG_H
#define IMAGO_JPEG_H

#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"
#include "imago_forma.h"

nomen structura ImagoJpeg ImagoJpeg;

/*
 * imago_jpeg_caput - usque ad SOF solum legere: mensurae plenae et ad
 * scalam, forma, varietas. Nihil allocat; segmenta NIHIL manent.
 */
ImagoStatus
imago_jpeg_caput (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
              ImagoRelatio* relatio);

/*
 * imago_jpeg_aperire - caput, tabulas et (si optiones.segmenta) indicem
 * legere; progressivus hic scansiones omnes legit. Limites ANTE
 * allocationem pixelorum probantur. NIHIL si recusatum (relatio dicit
 * cur). Decodificator monstratorem relationis retinet: fascia eam
 * renovat.
 */
ImagoJpeg*
imago_jpeg_aperire (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
              ImagoRelatio* relatio);

/*
 * imago_jpeg_fascia - fasciam proximam reddere. VERUM dum fasciae
 * restant; FALSUM in fine (relatio->status BENE) aut in recusatione
 * (status positus; nihil partiale servandum).
 */
b32
imago_jpeg_fascia (
      ImagoJpeg* jpeg,
    ImagoFascia* fascia);

/*
 * imago_jpeg_decodere - imaginem totam: aperire + fasciae in Imago.
 */
ImagoStatus
imago_jpeg_decodere (
               constans i8* datum,
                       i32  mensura,
    constans ImagoOptiones* optiones,
                   Piscina* piscina,
                     Imago* imago,
              ImagoRelatio* relatio);

#endif /* IMAGO_JPEG_H */
