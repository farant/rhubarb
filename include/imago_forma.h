/* imago_forma.h - quid imago sit et cur recusata: vocabularium commune
 * decodificatorum domus (JPEG, PNG), sine decodificatore ullo
 *
 * CUR SEPARATIM: agnitio formae, status, notae, index segmentorum,
 * optiones, fascia et relatio ab omnibus decodificatoribus et ab
 * imago.h communicantur. Qui solum formam agnoscere vult (pagina quae
 * "HEIC est" dicere debet) aut relationem legere, decodificatorem non
 * trahit. Lex imago_typus.h gradu superiore: caput sine implemento
 * gravi nihil trahit (spec IV).
 *
 * ARITHMETICA INTEGRA SOLA (spec D3): idem octeti eadem pixela in Mac
 * (arm64) et in VPS (x86-64) dant. Fluitantia per compilatorem et
 * architecturam differunt (contractio FMA); imago_photographica copias
 * derivatas octetim iterabiles postulat.
 *
 * LINEA SEVERITATIS (spec D9), verbatim:
 *   RECUSATUR quidquid pixela falsa aut ignota faceret: CRC fragmenti
 *     critici malum, Adler-32 malum, fluxus entropiae truncatus, codex
 *     Huffman malus, inflatio ultra mensuram capitis.
 *   ACCIPITUR CUM NOTA quod innocuum est et in mundo vero occurrit:
 *     octeti errantes inter segmenta JPEG (numerati), scansio integra
 *     sine EOI, data post EOI (MPF necessaria), CRC malum fragmenti
 *     ACCESSORII PNG (fragmentum omissum), data post IEND aut post
 *     fluxum zlib.
 * Imago partialis numquam redditur (spec VI).
 *
 * FASCIA: decodificator fasciam versuum RGBA reddit; pixela eius valent
 * usque ad vocationem proximam fasciae - qui retinere vult, copiat.
 *
 * VERSIO (spec D13): IMAGO_DECODIFICATOR_VERSIO pixela emissa nominat.
 * Optimizatio quae pixelum ullum mutat versionem auget et exemplaria
 * aurea consulto renovat; quae nihil mutat libera est.
 *
 * USUS:
 *   ImagoForma forma = imago_forma_agnoscere(datum, mensura);
 *   si (forma == IMAGO_FORMA_HEIF) ... "HEIF non decodificatur" ...
 *   imprimere("%s\n", imago_status_titulus(relatio.status));
 */
/* <aedilis corpus="lib/imago_forma.c"/> */
#ifndef IMAGO_FORMA_H
#define IMAGO_FORMA_H

#include "latina.h"


/* ==================================================
 * Constantiae
 * ================================================== */

/* Versio pixelorum emissorum (spec D13) */
#define IMAGO_DECODIFICATOR_VERSIO   1

/* Limes durus pixelorum (2^29 = 2 GiB RGBA), etiam sine limite
 * vocantis: latitudo * altitudo * IV in i32 ad 65535^2
 * circumvolvitur */
#define IMAGO_PIXELA_LIMES_DURUS 536870912


/* ==================================================
 * Forma
 * ================================================== */

nomen enumeratio {
    IMAGO_FORMA_IGNOTA = 0,
    IMAGO_FORMA_JPEG,
    IMAGO_FORMA_PNG,
    IMAGO_FORMA_HEIF,  /* ftyp heic/heix/hevc/mif1/msf1 */
    IMAGO_FORMA_AVIF,  /* ftyp avif/avis */
    IMAGO_FORMA_WEBP,
    IMAGO_FORMA_GIF,
    IMAGO_FORMA_BMP,
    IMAGO_FORMA_TIFF
} ImagoForma;

/*
 * imago_forma_agnoscere - formam ex octetis primis solis agnoscere
 *
 * Pura: nihil allocat, numquam ultra datum + mensura legit.
 * Plus agnoscit quam decodificatur (spec D8): decodificator postea
 * additus post eandem dispositionem stat.
 */
ImagoForma
imago_forma_agnoscere (
    constans i8* datum,
            i32  mensura);

/* "JPEG", "PNG", "HEIF", "AVIF", "WebP", "GIF", "BMP", "TIFF",
 * "ignota" */
constans character*
imago_forma_titulus (
    ImagoForma forma);


/* ==================================================
 * Status (spec D9)
 * ================================================== */

nomen enumeratio {
    IMAGO_STATUS_BENE = 0,
    /* data desinunt ante finem */
    IMAGO_STATUS_TRUNCATUM,
    /* signum JPEG malum, RST extra ordinem */
    IMAGO_STATUS_SIGNUM_MALUM,
    /* tabula aut codex Huffman malus */
    IMAGO_STATUS_HUFFMAN_MALUM,
    /* CRC fragmenti critici PNG */
    IMAGO_STATUS_CRC_MALUM,
    /* Adler-32 zlib */
    IMAGO_STATUS_ADLER_MALUM,
    /* inflatio ultra mensuram capitis */
    IMAGO_STATUS_NIMIS_DATORUM,
    /* deflate fractum, filtrum malum, index tabulae colorum extra */
    IMAGO_STATUS_DATUM_MALUM,
    /* mensura nulla, tabula absens, componens ignotus, IHDR malum */
    IMAGO_STATUS_CAPUT_MALUM,
    /* ultra limitem vocantis aut durum */
    IMAGO_STATUS_NIMIS_MAGNA,
    /* varietas nota sed non decodificata (causa eam nominat) */
    IMAGO_STATUS_NON_SUSTENTATUM,
    /* HEIF, WebP... agnita, non decodificata */
    IMAGO_STATUS_FORMA_NON_DECODIFICATA,
    IMAGO_STATUS_FORMA_IGNOTA,
    /* piscina defecit */
    IMAGO_STATUS_MEMORIA,
    /* plagula legi non potuit */
    IMAGO_STATUS_FILUM
} ImagoStatus;

constans character*
imago_status_titulus (
    ImagoStatus status);


/* ==================================================
 * Notae (accepta cum nota, spec D9) - bits in ImagoRelatio.notae
 * ================================================== */

#define IMAGO_NOTA_OCTETI_ERRANTES 0x01 /* inter segmenta JPEG */
#define IMAGO_NOTA_SINE_FINE       0x02 /* sine EOI / IEND */
#define IMAGO_NOTA_POST_FINEM      0x04 /* data post EOI, IEND, zlib */
/* fragmentum accessorium omissum */
#define IMAGO_NOTA_CRC_ACCESSORII  0x08
/* JPEG sine DHT: tabulae Huffman Annex K suppositae (Motion JPEG) */
#define IMAGO_NOTA_TABULAE_PRAEFINITAE 0x10
/* JPEG progressivus: ordo approximationis successivae inconstans (Ah
 * scansionis non Al prior coefficientis); decodificatum ut libjpeg,
 * quae solum monet (JWRN_BOGUS_PROGRESSION) */
#define IMAGO_NOTA_PROGRESSIO_INCONSTANS 0x20


/* ==================================================
 * Index segmentorum
 * ================================================== */

/*
 * ImagoSegmentum - ubi segmentum metadatorum in datis stat
 *
 * genus:    JPEG: octetus secundus signi (0xE1 = APP1, 0xFE = COM...);
 *           PNG: genus fragmenti magno-endiano (iCCP = 0x69434350).
 * positus:  offset onerationis in datum (non capitis segmenti).
 * Oneratio numquam copiatur; non interpretatur hic (imago_photographica
 * EXIF et ICC ex his legit).
 */
nomen structura {
    i32 genus;
    i32 positus;
    i32 longitudo;
} ImagoSegmentum;


/* ==================================================
 * Optiones, relatio, fascia
 * ================================================== */

/*
 * ImagoOptiones - omnia nulla = scala I, nullus limes vocantis (limes
 * durus tamen valet), nullus index.
 *
 * scala:          0 aut 1, 2, 4, 8 (solum JPEG; PNG solum 1). Alia
 *                 -> NON_SUSTENTATUM.
 * pixela_maxima:  0 = nullus; latitudo * altitudo plena maior ->
 *                 NIMIS_MAGNA ANTE allocationem pixelorum.
 * latus_maximum:  0 = nullus; latus plenum maius -> NIMIS_MAGNA.
 * segmenta:       VERUM = indicem segmentorum implere.
 */
nomen structura {
    i32 scala;
    i32 pixela_maxima;
    i32 latus_maximum;
    b32 segmenta;
} ImagoOptiones;

/*
 * ImagoRelatio - impletur et in successu et in recusatione
 *
 * causa:     varietas ("JPEG arithmeticus") aut "" - chorda stativa
 * latitudo, altitudo:  emissae, ad scalam
 * notae:     IMAGO_NOTA_*
 * segmenta:  NIHIL nisi optiones.segmenta
 * versio:    IMAGO_DECODIFICATOR_VERSIO
 */
nomen structura {
            ImagoStatus  status;
             ImagoForma  forma;
     constans character* causa;
                    i32  latitudo;
                    i32  altitudo;
                    i32  latitudo_plena;
                    i32  altitudo_plena;
                    i32  notae;
                    i32  octeti_errantes;
         ImagoSegmentum* segmenta;
                    i32  segmenta_numerus;
                    i32  versio;
} ImagoRelatio;

/*
 * ImagoFascia - versus RGBA8 (alpha recta), gradus latitudo * IV.
 * Valet usque ad vocationem proximam fasciae.
 */
nomen structura {
    constans i8* pixela;
            i32  linea_prima;
            i32  lineae;
            i32  latitudo;
} ImagoFascia;

#endif /* IMAGO_FORMA_H */
