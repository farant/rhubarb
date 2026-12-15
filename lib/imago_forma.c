/* imago_forma.c - formam ex octetis primis agnoscere; tituli formarum
 * et statuum
 *
 * Pura: nihil allocat, nullum statum tenet. Omnis lectio longitudinem
 * reliquam probat ante octetum tangendum (numquam ultra datum +
 * mensura).
 *
 * ISO-BMFF (HEIF, AVIF): capsa prima magnitudo(4, magno-endiana)
 * 'ftyp'(4) brand maior(4) versio minor(4) brandes compatibiles(4
 * singuli) usque ad finem capsae. Brandes et in maiore et in
 * compatibilibus quaeruntur, intra magnitudinem declaratam ET intra
 * mensuram. Ordo: brand AVIF ubivis -> AVIF; brand HEIF proprius
 * (heic, heix, hevc...) -> HEIF; mif1/msf1 soli -> HEIF (imago HEIF
 * generica); alia (isom, mp41: video) -> ignota.
 */
#include "imago_forma.h"


/* ==================================================
 * Auxilia
 * ================================================== */

/* quattuor octeti in positu p aequales literis s? (vocans longitudinem
 * iam probavit) */
interior b32
_quattuor_aequales (
           constans i8* p,
    constans character* s)
{
    redde p[0] == (i8)s[0] && p[1] == (i8)s[1]
        && p[2] == (i8)s[2] && p[3] == (i8)s[3];
}

interior b32
_signum_avif (
    constans i8* p)
{
    redde _quattuor_aequales(p, "avif")
        || _quattuor_aequales(p, "avis");
}

/* brandes HEIF proprii (ISO/IEC 23008-12 Annex B); mif1/msf1 non hic */
interior b32
_signum_heif (
    constans i8* p)
{
    redde _quattuor_aequales(p, "heic") || _quattuor_aequales(p, "heix")
        || _quattuor_aequales(p, "heim")
        || _quattuor_aequales(p, "heis")
        || _quattuor_aequales(p, "hevc")
        || _quattuor_aequales(p, "hevx")
        || _quattuor_aequales(p, "hevm")
        || _quattuor_aequales(p, "hevs");
}

interior b32
_signum_genericum (
    constans i8* p)
{
    redde _quattuor_aequales(p, "mif1")
        || _quattuor_aequales(p, "msf1");
}

/* capsa ftyp in initio: limes brandium = min(magnitudo, mensura).
 * Magnitudo 0 = usque ad finem datorum; 1 (largesize) et minor quam
 * XVI (caput ftyp integrum) -> ignota. */
interior ImagoForma
_capsa_typi (
    constans i8* datum,
            i32  mensura)
{
    i32 magnitudo_capsae;
    i32 limes;
    i32 positus;
    b32 generica;

    si (mensura < (i32)XII || !_quattuor_aequales(datum + IV, "ftyp"))
    {
        redde IMAGO_FORMA_IGNOTA;
    }
    magnitudo_capsae = ((i32)datum[0] << XXIV) | ((i32)datum[1] << XVI)
        | ((i32)datum[2] << VIII) | (i32)datum[3];
    si (magnitudo_capsae == ZEPHYRUM)
    {
        limes = mensura;
    }
    alioquin si (magnitudo_capsae < (i32)XVI)
    {
        redde IMAGO_FORMA_IGNOTA;
    }
    alioquin
    {
        limes = magnitudo_capsae < mensura ? magnitudo_capsae : mensura;
    }

    /* brand maior: praelatio sua */
    si (_signum_avif(datum + VIII))
    {
        redde IMAGO_FORMA_AVIF;
    }
    si (_signum_heif(datum + VIII))
    {
        redde IMAGO_FORMA_HEIF;
    }
    generica = _signum_genericum(datum + VIII);

    /* compatibiles post versionem minorem (positus XVI) */
    per (positus = (i32)XVI; positus + (i32)IV <= limes;
         positus += (i32)IV)
    {
        si (_signum_avif(datum + positus))
        {
            redde IMAGO_FORMA_AVIF;
        }
    }
    per (positus = (i32)XVI; positus + (i32)IV <= limes;
         positus += (i32)IV)
    {
        si (_signum_heif(datum + positus))
        {
            redde IMAGO_FORMA_HEIF;
        }
        si (_signum_genericum(datum + positus))
        {
            generica = VERUM;
        }
    }
    redde generica ? IMAGO_FORMA_HEIF : IMAGO_FORMA_IGNOTA;
}


/* ==================================================
 * Agnitio
 * ================================================== */

ImagoForma
imago_forma_agnoscere (
    constans i8* datum,
            i32  mensura)
{
    si (datum == NIHIL)
    {
        redde IMAGO_FORMA_IGNOTA;
    }

    /* JPEG: SOI (FF D8) et signum sequens (FF) */
    si (   mensura  >= (i32)III && datum[0] == 0xFF && datum[1] == 0xD8
        && datum[2] == 0xFF)
    {
        redde IMAGO_FORMA_JPEG;
    }
    /* PNG: signum VIII octetorum */
    si (   mensura  >= (i32)VIII && datum[0] == 0x89
        && _quattuor_aequales(datum + I, "PNG\r")
        && datum[5] == 0x0A && datum[6] == 0x1A && datum[7] == 0x0A)
    {
        redde IMAGO_FORMA_PNG;
    }
    /* TIFF: II*\0 aut MM\0* */
    si (   mensura >= (i32)IV
        && ((datum[0] == 'I' && datum[1] == 'I' && datum[2] == 0x2A
             && datum[3] == 0)
         || (datum[0] == 'M' && datum[1] == 'M' && datum[2] == 0
             && datum[3] == 0x2A)))
    {
        redde IMAGO_FORMA_TIFF;
    }
    /* GIF87a / GIF89a */
    si (   mensura >= (i32)VI && _quattuor_aequales(datum, "GIF8")
        && (datum[4] == '7' || datum[4] == '9') && datum[5] == 'a')
    {
        redde IMAGO_FORMA_GIF;
    }
    /* WebP: RIFF magnitudo(4) WEBP */
    si (   mensura >= (i32)XII && _quattuor_aequales(datum, "RIFF")
        && _quattuor_aequales(datum + VIII, "WEBP"))
    {
        redde IMAGO_FORMA_WEBP;
    }
    /* BMP: "BM" et caput plagulae integrum (XIV octeti) - "BM" solum
     * in textu vulgaris est */
    si (mensura >= (i32)XIV && datum[0] == 'B' && datum[1] == 'M')
    {
        redde IMAGO_FORMA_BMP;
    }
    redde _capsa_typi(datum, mensura);
}


/* ==================================================
 * Tituli
 * ================================================== */

constans character*
imago_forma_titulus (
    ImagoForma forma)
{
    commutatio (forma)
    {
        casus IMAGO_FORMA_JPEG: redde "JPEG";
        casus IMAGO_FORMA_PNG:  redde "PNG";
        casus IMAGO_FORMA_HEIF: redde "HEIF";
        casus IMAGO_FORMA_AVIF: redde "AVIF";
        casus IMAGO_FORMA_WEBP: redde "WebP";
        casus IMAGO_FORMA_GIF:  redde "GIF";
        casus IMAGO_FORMA_BMP:  redde "BMP";
        casus IMAGO_FORMA_TIFF: redde "TIFF";
        casus IMAGO_FORMA_IGNOTA:
        ordinarius:
            redde "ignota";
    }
}

constans character*
imago_status_titulus (
    ImagoStatus status)
{
    commutatio (status)
    {
        casus IMAGO_STATUS_BENE:
            redde "bene";
        casus IMAGO_STATUS_TRUNCATUM:
            redde "data truncata";
        casus IMAGO_STATUS_SIGNUM_MALUM:
            redde "signum malum";
        casus IMAGO_STATUS_HUFFMAN_MALUM:
            redde "codex Huffman malus";
        casus IMAGO_STATUS_CRC_MALUM:
            redde "CRC fragmenti critici malum";
        casus IMAGO_STATUS_ADLER_MALUM:
            redde "Adler-32 malum";
        casus IMAGO_STATUS_NIMIS_DATORUM:
            redde "plura data quam caput dicit";
        casus IMAGO_STATUS_DATUM_MALUM:
            redde "data mala";
        casus IMAGO_STATUS_CAPUT_MALUM:
            redde "caput malum";
        casus IMAGO_STATUS_NIMIS_MAGNA:
            redde "imago nimis magna";
        casus IMAGO_STATUS_NON_SUSTENTATUM:
            redde "varietas non sustentata";
        casus IMAGO_STATUS_FORMA_NON_DECODIFICATA:
            redde "forma non decodificata";
        casus IMAGO_STATUS_FORMA_IGNOTA:
            redde "forma ignota";
        casus IMAGO_STATUS_MEMORIA:
            redde "memoria defecit";
        casus IMAGO_STATUS_FILUM:
            redde "plagula legi non potuit";
        ordinarius:
            redde "status ignotus";
    }
}
