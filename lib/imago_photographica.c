/* imago_photographica.c - photographia telephoni erecta ad magnitudinem
 * exactam (imago_photographica T6, spec V.1, V.4; regula in capite)
 *
 * ORDO: octeti (ante omnia, piscina intacta) -> imago_caput (forma,
 * magnitudo; nihil allocat) -> latus, pixela -> capsa exacta in
 * orientatione SERVATA (formula longi/brevis symmetrica: capsa servata
 * ab orientatione non pendet, ergo scala ante EXIF eligi potest) ->
 * scala -> lector cum indice segmentorum -> EXIF, profilum -> fasciae
 * in deminutorem -> orientare (si non I) -> P3 in sRGB.
 *
 * SCALA: maxima s in {1, 2, 4, 8} (JPEG; PNG 1) cum ceil(L/s) >= capsa
 * et ceil(A/s) >= capsa. Sine deminutione (capsa non minor, aut latus
 * 0) s = 1 et fasciae directe copiantur: nulla accumulatoria.
 */
#include "imago_photographica.h"
#include "imago.h"
#include "imago_orientatio.h"
#include "imago_deminutio.h"
#include <string.h>

nomen structura {
    i64 octeti;
    i64 pixela;
    i32 latus;
} Limites;

interior vacuum
_limites_ponere (
    constans ImagoPhotographicaOptiones* optiones,
                                Limites* limites)
{
    limites->octeti  = IMAGO_PHOTOGRAPHICA_OCTETI_ORDINARII;
    limites->pixela  = IMAGO_PHOTOGRAPHICA_PIXELA_ORDINARIA;
    limites->latus   = IMAGO_PHOTOGRAPHICA_LATUS_ORDINARIUM;
    si (optiones == NIHIL)
    {
        redde;
    }
    si (optiones->octeti_maximi != 0)
    {
        limites->octeti = optiones->octeti_maximi;
    }
    si (optiones->pixela_maxima != 0)
    {
        limites->pixela = optiones->pixela_maxima;
    }
    si (optiones->latus_maximum != 0)
    {
        limites->latus = optiones->latus_maximum;
    }
}

/* status decodificatoris -> status vocationis */
interior ImagoPhotographicaStatus
_ex_statu (
    ImagoStatus status)
{
    commutatio (status)
    {
    casus IMAGO_STATUS_BENE:
        redde IMAGO_PHOTOGRAPHICA_BENE;
    casus IMAGO_STATUS_FORMA_IGNOTA:
        redde IMAGO_PHOTOGRAPHICA_NON_IMAGO;
    casus IMAGO_STATUS_FORMA_NON_DECODIFICATA:
        redde IMAGO_PHOTOGRAPHICA_FORMA_NON_DECODIFICATA;
    casus IMAGO_STATUS_MEMORIA:
        redde IMAGO_PHOTOGRAPHICA_MEMORIA;
    casus IMAGO_STATUS_NIMIS_MAGNA:
        redde IMAGO_PHOTOGRAPHICA_NIMIS_PIXELORUM;
    ordinarius:
        redde IMAGO_PHOTOGRAPHICA_MALA;
    }
}

/* octeti, caput, limites; de impletur quantum notum est */
interior ImagoPhotographicaStatus
_capita_legere (
                              constans i8* datum,
                                      i32  mensura,
                         constans Limites* limites,
                       ImagoPhotographiae* de,
                             ImagoRelatio* relatio)
{
    ImagoStatus status;
            i64 latitudo;
            i64 altitudo;

    memset(de, 0, magnitudo(*de));
    imago_exif_ex_datis(NIHIL, 0, NIHIL, &de->exif);
    si (datum == NIHIL || mensura == 0)
    {
        redde IMAGO_PHOTOGRAPHICA_NON_IMAGO;
    }
    si ((i64)mensura > limites->octeti)
    {
        redde IMAGO_PHOTOGRAPHICA_NIMIS_OCTETORUM;
    }
    memset(relatio, 0, magnitudo(*relatio));
    status        = imago_caput(datum, mensura, relatio);
    de->forma     = relatio->forma;
    de->latitudo  = relatio->latitudo_plena;
    de->altitudo  = relatio->altitudo_plena;
    si (status != IMAGO_STATUS_BENE)
    {
        de->status_decodificatoris = status;
        redde _ex_statu(status);
    }
    latitudo = de->latitudo;
    altitudo = de->altitudo;
    si (latitudo > limites->latus || altitudo > limites->latus)
    {
        redde IMAGO_PHOTOGRAPHICA_LATUS_NIMIUM;
    }
    si (latitudo * altitudo > limites->pixela)
    {
        redde IMAGO_PHOTOGRAPHICA_NIMIS_PIXELORUM;
    }
    redde IMAGO_PHOTOGRAPHICA_BENE;
}

/* lector cum indice; deinde EXIF, profilum, notae */
interior ImagoLector*
_lectorem_aperire (
                    constans i8* datum,
                            i32  mensura,
               constans Limites* limites,
                            i32  scala,
                        Piscina* piscina,
             ImagoPhotographiae* de,
                   ImagoRelatio* relatio)
{
    ImagoOptiones  o;
      ImagoLector* lector;

    memset(&o, 0, magnitudo(o));
    o.scala          = scala;
    o.pixela_maxima  = (i32)limites->pixela;
    o.latus_maximum  = limites->latus;
    o.segmenta       = VERUM;
    lector = imago_lectorem_aperire(datum, mensura, &o, piscina,
        relatio);
    si (lector == NIHIL)
    {
        de->status_decodificatoris = relatio->status;
        redde NIHIL;
    }
    imago_exif_ex_datis(datum, mensura, relatio, &de->exif);
    de->profilum = imago_profilum_ex_datis(datum, mensura, relatio,
        piscina);
    si (de->profilum == IMAGO_PROFILUM_MALUM)
    {
        de->notae |= IMAGO_PHOTOGRAPHICA_NOTA_PROFILUM_MALUM;
    }
    si (   de->exif.latitudo_exif != 0 && de->exif.altitudo_exif != 0
        && (de->exif.latitudo_exif != de->latitudo
        || de->exif.altitudo_exif != de->altitudo))
    {
        de->notae |= IMAGO_PHOTOGRAPHICA_NOTA_DIMENSIONES_EXIF;
    }
    redde lector;
}

ImagoPhotographicaStatus
imago_photographiam_inspicere (
                            constans i8* datum,
                                    i32  mensura,
    constans ImagoPhotographicaOptiones* optiones,
                                Piscina* piscina,
                     ImagoPhotographiae* de)
{
                     Limites limites;
                ImagoRelatio relatio;
    ImagoPhotographicaStatus status;

    _limites_ponere(optiones, &limites);
    status = _capita_legere(datum, mensura, &limites, de, &relatio);
    si (status != IMAGO_PHOTOGRAPHICA_BENE)
    {
        redde status;
    }
    /* scala minima: fasciae minimae; nulla fascia petitur */
    si (_lectorem_aperire(datum, mensura, &limites,
        de->forma == IMAGO_FORMA_JPEG ? VIII : I, piscina, de,
        &relatio) == NIHIL)
    {
        redde _ex_statu(de->status_decodificatoris);
    }
    redde IMAGO_PHOTOGRAPHICA_BENE;
}

/* capsa exacta (spec I): longum -> latus, breve = (2 breve latus +
 * longum) / (2 longum), saltem I */
interior vacuum
_capsam_computare (
    i32  latitudo,
    i32  altitudo,
    i32  latus,
    i32* lat_d,
    i32* alt_d)
{
    i64 longum;
    i64 breve;
    i64 novum;

    longum  = latitudo >= altitudo ? latitudo : altitudo;
    breve   = latitudo >= altitudo ? altitudo : latitudo;
    si (latus == 0 || longum <= (i64)latus)
    {
        *lat_d = latitudo;
        *alt_d = altitudo;
        redde;
    }
    novum = (II * breve * latus + longum) / (II * longum);
    si (novum < I)
    {
        novum = I;
    }
    *lat_d = latitudo >= altitudo ? latus : (i32)novum;
    *alt_d = latitudo >= altitudo ? (i32)novum : latus;
}

interior i32
_scalam_eligere (
    i32 latitudo,
    i32 altitudo,
    i32 lat_d,
    i32 alt_d)
{
    i32 s;

    per (s = VIII; s > I; s /= II)
    {
        si (   ((i64)latitudo + s - I) / s >= (i64)lat_d
            && ((i64)altitudo + s - I) / s >= (i64)alt_d)
        {
            redde s;
        }
    }
    redde I;
}

/* sine deminutione: fasciae in imaginem directe */
interior ImagoPhotographicaStatus
_copiare (
     ImagoLector* lector,
    ImagoRelatio* relatio,
         Piscina* piscina,
           Imago* ex)
{
    ImagoFascia f;
            i64 gradus;
            i32 lineae;

    ex->latitudo  = relatio->latitudo;
    ex->altitudo  = relatio->altitudo;
    gradus        = (i64)relatio->latitudo * IV;
    ex->pixela = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)(gradus * relatio->altitudo));
    si (ex->pixela == NIHIL)
    {
        redde IMAGO_PHOTOGRAPHICA_MEMORIA;
    }
    lineae = 0;
    dum (imago_lector_fascia(lector, &f))
    {
        si (f.latitudo != relatio->latitudo || f.linea_prima != lineae
            || (i64)f.linea_prima + f.lineae > (i64)relatio->altitudo)
        {
            redde IMAGO_PHOTOGRAPHICA_MALA;
        }
        memcpy(ex->pixela + (memoriae_index)(gradus * f.linea_prima),
            f.pixela, (size_t)(gradus * f.lineae));
        lineae += f.lineae;
    }
    si (relatio->status != IMAGO_STATUS_BENE)
    {
        redde _ex_statu(relatio->status);
    }
    redde lineae == relatio->altitudo ? IMAGO_PHOTOGRAPHICA_BENE
        : IMAGO_PHOTOGRAPHICA_MALA;
}

/* fasciae in deminutorem */
interior ImagoPhotographicaStatus
_deminuere (
     ImagoLector* lector,
    ImagoRelatio* relatio,
             i32  lat_d,
             i32  alt_d,
         Piscina* piscina,
           Imago* ex)
{
    ImagoDeminutor* d;
       ImagoFascia  f;

    d = imago_deminutorem_aperire(relatio->latitudo, relatio->altitudo,
        lat_d, alt_d, piscina);
    si (d == NIHIL)
    {
        redde IMAGO_PHOTOGRAPHICA_MEMORIA;
    }
    dum (imago_lector_fascia(lector, &f))
    {
        si (!imago_deminutori_fasciam_dare(d, &f))
        {
            redde IMAGO_PHOTOGRAPHICA_MALA;
        }
    }
    si (relatio->status != IMAGO_STATUS_BENE)
    {
        redde _ex_statu(relatio->status);
    }
    redde imago_deminutoris_imago(d, ex) ? IMAGO_PHOTOGRAPHICA_BENE
        : IMAGO_PHOTOGRAPHICA_MALA;
}

ImagoPhotographicaStatus
imago_photographiam_erigere (
                            constans i8* datum,
                                    i32  mensura,
                                    i32  latus_longum,
    constans ImagoPhotographicaOptiones* optiones,
                                Piscina* piscina,
                                  Imago* ex,
                     ImagoPhotographiae* de)
{
                     Limites  limites;
                ImagoRelatio  relatio;
    ImagoPhotographicaStatus  status;
                 ImagoLector* lector;
                       Imago  parva;
                       Imago  erecta;
                         i32  lat_d;
                         i32  alt_d;
                         i32  scala;
                         b32  deminuenda;

    ex->pixela    = NIHIL;
    ex->latitudo  = 0;
    ex->altitudo  = 0;
    _limites_ponere(optiones, &limites);
    status = _capita_legere(datum, mensura, &limites, de, &relatio);
    si (status != IMAGO_PHOTOGRAPHICA_BENE)
    {
        redde status;
    }

    _capsam_computare(de->latitudo, de->altitudo, latus_longum, &lat_d,
        &alt_d);
    deminuenda = lat_d != de->latitudo || alt_d != de->altitudo;
    scala = deminuenda && de->forma == IMAGO_FORMA_JPEG
        ? _scalam_eligere(de->latitudo, de->altitudo, lat_d, alt_d) : I;
    lector = _lectorem_aperire(datum, mensura, &limites, scala, piscina,
        de, &relatio);
    si (lector == NIHIL)
    {
        redde _ex_statu(de->status_decodificatoris);
    }

    si (deminuenda)
    {
        status = _deminuere(lector, &relatio, lat_d, alt_d, piscina,
            &parva);
    }
    alioquin
    {
        status = _copiare(lector, &relatio, piscina, &parva);
    }
    si (status != IMAGO_PHOTOGRAPHICA_BENE)
    {
        de->status_decodificatoris = relatio.status;
        redde status;
    }

    erecta = parva;
    si (de->exif.orientatio != I)
    {
        erecta = imago_orientare(&parva, de->exif.orientatio, piscina);
        si (erecta.pixela == NIHIL)
        {
            redde IMAGO_PHOTOGRAPHICA_MEMORIA;
        }
    }
    si (de->profilum == IMAGO_PROFILUM_DISPLAY_P3)
    {
        imago_p3_ad_srgb(&erecta);
    }
    *ex = erecta;
    redde IMAGO_PHOTOGRAPHICA_BENE;
}

/* forma nominata (spec V.4) */
interior constans character*
_forma_nuntius (
    ImagoForma forma)
{
    commutatio (forma)
    {
    casus IMAGO_FORMA_HEIF:
        redde "HEIF photos are not supported yet: set the camera to "
            "Most Compatible, or send as JPEG.";
    casus IMAGO_FORMA_AVIF:
        redde "AVIF images are not supported yet: please send a JPEG "
            "or PNG.";
    casus IMAGO_FORMA_WEBP:
        redde "WebP images are not supported yet: please send a JPEG "
            "or PNG.";
    casus IMAGO_FORMA_GIF:
        redde "GIF images are not supported yet: please send a JPEG "
            "or PNG.";
    casus IMAGO_FORMA_BMP:
        redde "BMP images are not supported yet: please send a JPEG "
            "or PNG.";
    casus IMAGO_FORMA_TIFF:
        redde "TIFF images are not supported yet: please send a JPEG "
            "or PNG.";
    ordinarius:
        redde "This image format is not supported yet: please send a "
            "JPEG or PNG.";
    }
}

constans character*
imago_photographica_nuntius (
    ImagoPhotographicaStatus status,
                  ImagoForma forma)
{
    commutatio (status)
    {
    casus IMAGO_PHOTOGRAPHICA_BENE:
        redde "The photo was read.";
    casus IMAGO_PHOTOGRAPHICA_NIMIS_OCTETORUM:
        redde "This file is too large to accept.";
    casus IMAGO_PHOTOGRAPHICA_NIMIS_PIXELORUM:
        redde "This photo has too many pixels to accept.";
    casus IMAGO_PHOTOGRAPHICA_LATUS_NIMIUM:
        redde "This photo is too wide or too tall to accept.";
    casus IMAGO_PHOTOGRAPHICA_NON_IMAGO:
        redde "This file is not a photo that can be read.";
    casus IMAGO_PHOTOGRAPHICA_FORMA_NON_DECODIFICATA:
        redde _forma_nuntius(forma);
    casus IMAGO_PHOTOGRAPHICA_MALA:
        redde "This photo appears to be damaged and could not be read.";
    casus IMAGO_PHOTOGRAPHICA_MEMORIA:
    ordinarius:
        redde "There was not enough memory to read this photo.";
    }
}
