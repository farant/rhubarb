/* imago_exif.h - EXIF photographiae legere (imago_photographica pars I)
 *
 * LECTOR CAPSAM TIFF ACCIPIT, NON JPEG (spec D5): octeti post
 * "Exif\0\0" (JPEG APP1) aut fragmentum PNG eXIf. Locator per
 * continentem parvus est; HEIF/WebP postea locatores alios addent sine
 * lectore mutato.
 *
 * Legitur: Orientation (0x0112), DateTimeOriginal + OffsetTimeOriginal
 * + SubSecTimeOriginal (subsidium DateTime + OffsetTime), Make, Model,
 * PixelXDimension/PixelYDimension (solum relata: magnitudo vera ex
 * capite imaginis). Ordo octetorum II et MM; IFD0 orientationem,
 * fabricatorem, exemplar, DateTime et duos indices tenet (IFD Exif
 * 0x8769, IFD GPS 0x8825); IFD1 (pictura minor) neglegitur.
 *
 * LOCUS NUMQUAM SERVATUR (spec D6, Franus 2026-11-30: "best to not keep
 * location data"): lector solum dicit an IFD GPS adsit. Functio nulla
 * coordinatas reddit; IFD GPS numquam legitur.
 *
 * TEMPORA (D7): offset solum cum zona_nota; numquam conicitur. Dies
 * vacui ("    :  :  ") aut nulli ("0000:00:00") = absens, non malus.
 *
 * NUMQUAM ULTRA FINEM: omnis offset et numerus contra longitudinem
 * capsae in i64 probatur; IFD iterum visitata (circulus) recusatur;
 * DXII introitus per IFD et VIII IFD ad summum. Orientatio extra
 * I..VIII aut typi mali = I cum orientatio_mala, non recusatio: tag
 * unus malus photographiam non perdat.
 *
 * Purum: nulla plagula, nullum rete (D2). Nulla allocatio.
 *
 * USUS:
 *   ImagoOptiones o; ImagoRelatio r; ImagoExif e;
 *   memset(&o, 0, magnitudo(o)); o.segmenta = VERUM;
 *   imago_caput... aut imago_jpeg_aperire(datum, mensura, &o, p, &r);
 *   si (imago_exif_ex_datis(datum, mensura, &r, &e) == IMAGO_EXIF_BENE)
 *       ... e.orientatio, e.captio, e.gps_praesens ...
 */
/* <aedilis corpus="lib/imago_exif.c"/> */
#ifndef IMAGO_EXIF_H
#define IMAGO_EXIF_H

#include "latina.h"
#include "fasti.h"
#include "imago_forma.h"

/* tempus captionis (D7): dies_hora localis ut camera scripsit */
nomen structura {
    DiesHora dies_hora;
         s32 offset_minuta;   /* solum si zona_nota */
         b32 zona_nota;
         i32 millesimae;      /* ex SubSecTime; 0 si absens */
         b32 praesens;
} ImagoTempus;

nomen structura {
            i32 orientatio;          /* I..VIII; I si absens aut mala */
            b32 orientatio_absens;
            b32 orientatio_mala;
    ImagoTempus captio;
            b32 captio_ex_subsidio;  /* DateTime + OffsetTime */
      character fabricator[LXIV];    /* Make, C chorda terminata */
      character exemplar[LXIV];      /* Model */
            b32 gps_praesens;        /* numquam valores (D6) */
            i32 latitudo_exif;       /* 0 si absens; solum relata */
            i32 altitudo_exif;
} ImagoExif;

nomen enumeratio {
    IMAGO_EXIF_BENE = 0,
    IMAGO_EXIF_ABSENS,          /* nulla capsa EXIF */
    IMAGO_EXIF_NON_TIFF,        /* nec II nec MM */
    IMAGO_EXIF_MAGICUS_MALUS,   /* non XLII */
    IMAGO_EXIF_TRUNCATUM,       /* offset aut numerus ultra finem */
    IMAGO_EXIF_CIRCULUS,        /* IFD iterum visitata */
    IMAGO_EXIF_NIMIS_INTROITUUM /* plus DXII introitus aut VIII IFD */
} ImagoExifStatus;

#define IMAGO_EXIF_INTROITUS_MAXIMI  DXII
#define IMAGO_EXIF_IFD_MAXIMAE       VIII

/*
 * imago_exif_legere - capsam TIFF legere
 *
 * exif semper impletur: praefinita (orientatio I absens, cetera
 * nulla), deinde quod legi potuit. Status vitium primum nominat;
 * introitus cuius valor extra capsam stat praetermittitur (TRUNCATUM),
 * cetera servantur - orientatio non perit propter Make malum.
 */
ImagoExifStatus
imago_exif_legere (
    constans i8* tiff,
            i32  mensura,
      ImagoExif* exif);

/*
 * imago_exif_invenire - capsam TIFF in continente invenire ex indice
 * segmentorum: JPEG APP1 PRIMUM cuius oneratio "Exif\0\0" incipit (non
 * APP1 primum: XMP saepe ante stat), PNG eXIf. IMAGO_EXIF_ABSENS si
 * nullum. relatio->segmenta impleta esse debet (optiones.segmenta).
 */
ImagoExifStatus
imago_exif_invenire (
                 constans i8*  datum,
                         i32   mensura,
       constans ImagoRelatio*  relatio,
                 constans i8** tiff,
                         i32*  longitudo);

/* imago_exif_ex_datis - invenire et legere */
ImagoExifStatus
imago_exif_ex_datis (
              constans i8* datum,
                      i32  mensura,
    constans ImagoRelatio* relatio,
                ImagoExif* exif);

#endif /* IMAGO_EXIF_H */
