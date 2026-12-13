/* probatio_imago_profilum.c - profila coloris agnoscere et P3 -> sRGB
 * (imago_photographica T5, spec IV, D8)
 *
 * PROFILA in probatione scripta: caput CXXVIII octetorum + tabula
 * signorum (rXYZ, gXYZ, bXYZ, wtpt). Primariae MENSURATAE 2026-12-02:
 * Display P3 ex profilo iPhone (DXXXVI octeti, missio Safari; idem ac
 * "Display P3.icc" macOS), sRGB ex "sRGB Profile.icc" macOS. AdobeRGB
 * ex specificatione (ad D50 adaptatae).
 *
 * CONTINENTES: profilum in fixa vera insertum (gradus_1x1_q50.jpg post
 * SOI; a3x2.png post IHDR, CRC refecta) et per decodificatorem
 * domus cum indice segmentorum lectum.
 *
 * CONVERSIO, valores congelati (Python float, 2026-12-02): matrix ex
 * chromaticitatibus publicatis (P3: R 0.680 0.320, G 0.265 0.690, B
 * 0.150 0.060; sRGB: R 0.640 0.330, G 0.300 0.600, B 0.150 0.060; D65
 * 0.3127 0.3290 utrimque) = M_sRGB^-1 M_P3:
 *    1.224940 -0.224940  0
 *   -0.042057  1.042057  0
 *   -0.019638 -0.078636  1.098274
 * curva sRGB exacta, coercitio [0, 1], rotundatio ad proximum.
 *   P3 (0, 255, 0)     -> (0, 255, 0)        extra gamut, coercitum
 *   P3 (255, 128, 0)   -> (255, 118.52, 0)   = (255, 119, 0)
 *   P3 (100, 150, 200) -> (83.465, 151.662, 204.605) = (83, 152, 205)
 * Tabulae integrae eosdem valores exacte dant (mensuratum 2026-12-02):
 * congelati exacte; recepta mutata eos iterum congelare debet.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "flatura.h"
#include "imago_typus.h"
#include "imago_forma.h"
#include "imago_jpeg.h"
#include "imago_png_lector.h"
#include "imago_profilum.h"
#include <string.h>

#define PROFILUM_MENSURA (CXXVIII + IV + IV * XII + IV * XX)

hic_manens constans s32 PRIMARIAE_P3[IX] = {
    33759, 15807, -69,
    19135, 45367, 2745,
    10296, 4363, 51385
};

hic_manens constans s32 PRIMARIAE_SRGB[IX] = {
    28578, 14581, 912,
    25241, 46981, 6362,
    9376, 3972, 46799
};

/* AdobeRGB (1998) ad D50: 0.60974 0.31111 0.01947 / 0.20528 0.62567
 * 0.06087 / 0.14919 0.06322 0.74457 */
hic_manens constans s32 PRIMARIAE_ADOBE[IX] = {
    39960, 20389, 1276,
    13453, 41004, 3989,
    9777, 4143, 48797
};

hic_manens constans s32 ALBUM_D50[III] = { 63189, 65536, 54060 };
hic_manens constans s32 ALBUM_D65[III] = { 62289, 65536, 71372 };

interior vacuum
_quattuor_ponere (
     i8* p,
    i32  valor)
{
    p[0]    = (i8)(valor >> XXIV);
    p[I]    = (i8)(valor >> XVI);
    p[II]   = (i8)(valor >> VIII);
    p[III]  = (i8)valor;
}

/* profilum CCLX octetorum in 'p' */
interior vacuum
_profilum_facere (
              i8* p,
    constans s32* primariae,
    constans s32* album)
{
     constans character* signa[IV] = { "rXYZ", "gXYZ", "bXYZ", "wtpt" };
                    i32  k;
                    i32  m;
                    i32  positus;

    memset(p, 0, (size_t)PROFILUM_MENSURA);
    _quattuor_ponere(p, PROFILUM_MENSURA);
    _quattuor_ponere(p + VIII, 0x04000000);
    memcpy(p + XII, "mntr", (size_t)IV);
    memcpy(p + XVI, "RGB ", (size_t)IV);
    memcpy(p + XX, "XYZ ", (size_t)IV);
    memcpy(p + XXXVI, "acsp", (size_t)IV);
    _quattuor_ponere(p + CXXVIII, IV);
    per (k = 0; k < IV; k++)
    {
        positus = CXXVIII + IV + IV * XII + k * XX;
        memcpy(p + CXXXII + k * XII, signa[k], (size_t)IV);
        _quattuor_ponere(p + CXXXII + k * XII + IV, positus);
        _quattuor_ponere(p + CXXXII + k * XII + VIII, XX);
        memcpy(p + positus, "XYZ ", (size_t)IV);
        per (m = 0; m < III; m++)
        {
            _quattuor_ponere(p + positus + VIII + m * IV,
                (i32)(k < III ? primariae[k * III + m] : album[m]));
        }
    }
}


/* ==================================================
 * Agnitio
 * ================================================== */

interior vacuum
_agnitio_probare (
    CredoContextus* c)
{
     i8 p[PROFILUM_MENSURA];
    s32 mutatae[IX];

    (vacuum)c;
    CREDO_GRADUS("P3, album D50 et D65");
    _profilum_facere(p, PRIMARIAE_P3, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_DISPLAY_P3);
    _profilum_facere(p, PRIMARIAE_P3, ALBUM_D65);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_DISPLAY_P3);

    CREDO_GRADUS("sRGB, album D65 et D50");
    _profilum_facere(p, PRIMARIAE_SRGB, ALBUM_D65);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_SRGB);
    _profilum_facere(p, PRIMARIAE_SRGB, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_SRGB);

    CREDO_GRADUS("AdobeRGB ignotum");
    _profilum_facere(p, PRIMARIAE_ADOBE, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_IGNOTUM);

    CREDO_GRADUS("tolerantia +-131");
    memcpy(mutatae, PRIMARIAE_P3, magnitudo(mutatae));
    mutatae[IV] += CXXXI;
    _profilum_facere(p, mutatae, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_DISPLAY_P3);
    mutatae[IV] += I;
    _profilum_facere(p, mutatae, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_IGNOTUM);
    mutatae[IV] = PRIMARIAE_P3[IV] - CXXXI;
    _profilum_facere(p, mutatae, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_DISPLAY_P3);

    /* inventum T10 (UBSan in verritione photographica): primaria
     * corrupta prope 2^31 minus norma negativa = redundantia signata
     * (comparatio nunc in s64) */
    CREDO_GRADUS("primariae extremae");
    memcpy(mutatae, PRIMARIAE_P3, magnitudo(mutatae));
    mutatae[II] = (s32)0x7FFFFFBB;
    _profilum_facere(p, mutatae, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_IGNOTUM);
    memcpy(mutatae, PRIMARIAE_P3, magnitudo(mutatae));
    mutatae[0] = -0x7FFFFFFF - I;
    _profilum_facere(p, mutatae, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_IGNOTUM);

    CREDO_GRADUS("spatium non RGB ignotum");
    _profilum_facere(p, PRIMARIAE_P3, ALBUM_D50);
    memcpy(p + XVI, "CMYK", (size_t)IV);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_IGNOTUM);

    CREDO_GRADUS("signum absens ignotum");
    _profilum_facere(p, PRIMARIAE_P3, ALBUM_D50);
    memcpy(p + CXXXII + XII, "gTRC", (size_t)IV);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_IGNOTUM);

    CREDO_GRADUS("mala");
    _profilum_facere(p, PRIMARIAE_P3, ALBUM_D50);
    _quattuor_ponere(p + CXXXII + XII + IV, PROFILUM_MENSURA - X);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_MALUM);
    _profilum_facere(p, PRIMARIAE_P3, ALBUM_D50);
    memcpy(p + XXXVI, "xxxx", (size_t)IV);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_MALUM);
    _profilum_facere(p, PRIMARIAE_P3, ALBUM_D50);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p, CXXX),
        (i32)IMAGO_PROFILUM_MALUM);
    _quattuor_ponere(p + CXXVIII, 0x10000000);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_MALUM);
    _profilum_facere(p, PRIMARIAE_P3, ALBUM_D50);
    memcpy(p + CXXVIII + IV + IV * XII, "curv", (size_t)IV);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(p,
        PROFILUM_MENSURA), (i32)IMAGO_PROFILUM_MALUM);
    CREDO_AEQUALIS_I32((i32)imago_profilum_agnoscere(NIHIL, 0),
        (i32)IMAGO_PROFILUM_MALUM);
}


/* ==================================================
 * JPEG: frusta APP2
 * ================================================== */

nomen structura {
    i32 sequentia;
    i32 numerus;
    i32 initium;   /* in profilo */
    i32 finis;
} Frustum;

/* JPEG = SOI + APP2 MPF + frusta + reliqua fixi */
interior ImagoProfilum
_jpeg_cum_frustis (
    CredoContextus* c,
    constans Frustum* frusta,
               i32  numerus)
{
           chorda  fons;
               i8  profilum[PROFILUM_MENSURA];
               i8* datum;
              i32  k;
              i32  f;
              i32  n;
    ImagoOptiones  o;
     ImagoRelatio  r;

    fons = filum_legere_totum(
        "probationes/fixa/imago_jpeg/gradus_1x1_q50.jpg", c->piscina);
    _profilum_facere(profilum, PRIMARIAE_P3, ALBUM_D50);
    datum = (i8*)piscina_allocare(c->piscina, (memoriae_index)(
        (i32)fons.mensura + numerus * (PROFILUM_MENSURA + XX) + LXIV));
    k           = 0;
    datum[k++]  = 0xFF;
    datum[k++]  = 0xD8;
    /* APP2 MPF (iPhone): non ICC, praetereundum */
    datum[k++] = 0xFF;
    datum[k++] = 0xE2;
    datum[k++] = 0;
    datum[k++] = X;
    memcpy(datum + k, "MPF\0II*\0", (size_t)VIII);
    k += VIII;
    per (f = 0; f < numerus; f++)
    {
        n           = frusta[f].finis - frusta[f].initium;
        datum[k++]  = 0xFF;
        datum[k++]  = 0xE2;
        datum[k++]  = (i8)((n + XVI) >> VIII);
        datum[k++]  = (i8)(n + XVI);
        memcpy(datum + k, "ICC_PROFILE\0", (size_t)XII);
        k           += XII;
        datum[k++]  = (i8)frusta[f].sequentia;
        datum[k++]  = (i8)frusta[f].numerus;
        memcpy(datum + k, profilum + frusta[f].initium, (size_t)n);
        k += n;
    }
    memcpy(datum + k, fons.datum + II, (size_t)((i32)fons.mensura
        - II));
    k += (i32)fons.mensura - II;

    memset(&o, 0, magnitudo(o));
    o.segmenta = VERUM;
    si (imago_jpeg_aperire(datum, k, &o, c->piscina, &r) == NIHIL)
    {
        CREDO_CULPA("jpeg non apertum");
        redde IMAGO_PROFILUM_NULLUM;
    }
    redde imago_profilum_ex_datis(datum, k, &r, c->piscina);
}

interior vacuum
_jpeg_probare (
    CredoContextus* c)
{
    Frustum frusta[III];

    CREDO_GRADUS("1/2, 2/2");
    frusta[0].sequentia  = I;
    frusta[0].numerus    = II;
    frusta[0].initium    = 0;
    frusta[0].finis      = CXXX;
    frusta[I].sequentia  = II;
    frusta[I].numerus    = II;
    frusta[I].initium    = CXXX;
    frusta[I].finis      = PROFILUM_MENSURA;
    CREDO_AEQUALIS_I32((i32)_jpeg_cum_frustis(c, frusta, II),
        (i32)IMAGO_PROFILUM_DISPLAY_P3);

    CREDO_GRADUS("2/2, 1/2 (reconstructum)");
    frusta[II] = frusta[0];
    CREDO_AEQUALIS_I32((i32)_jpeg_cum_frustis(c, frusta + I, II),
        (i32)IMAGO_PROFILUM_DISPLAY_P3);

    CREDO_GRADUS("frustum unum 1/1");
    frusta[II].numerus  = I;
    frusta[II].finis    = PROFILUM_MENSURA;
    CREDO_AEQUALIS_I32((i32)_jpeg_cum_frustis(c, frusta + II, I),
        (i32)IMAGO_PROFILUM_DISPLAY_P3);

    CREDO_GRADUS("lacuna 1/3, 3/3");
    frusta[0].numerus    = III;
    frusta[I].numerus    = III;
    frusta[I].sequentia  = III;
    CREDO_AEQUALIS_I32((i32)_jpeg_cum_frustis(c, frusta, II),
        (i32)IMAGO_PROFILUM_MALUM);

    CREDO_GRADUS("iteratio 1/2, 1/2, 2/2");
    frusta[0].numerus     = II;
    frusta[0].finis       = CXXX;
    frusta[I]             = frusta[0];
    frusta[II].sequentia  = II;
    frusta[II].numerus    = II;
    frusta[II].initium    = CXXX;
    frusta[II].finis      = PROFILUM_MENSURA;
    CREDO_AEQUALIS_I32((i32)_jpeg_cum_frustis(c, frusta, III),
        (i32)IMAGO_PROFILUM_MALUM);

    CREDO_GRADUS("numerus discors 1/2, 2/3");
    frusta[I]          = frusta[II];
    frusta[I].numerus  = III;
    CREDO_AEQUALIS_I32((i32)_jpeg_cum_frustis(c, frusta, II),
        (i32)IMAGO_PROFILUM_MALUM);

    CREDO_GRADUS("sequentia 0");
    frusta[0].sequentia  = 0;
    frusta[0].numerus    = I;
    frusta[0].finis      = PROFILUM_MENSURA;
    CREDO_AEQUALIS_I32((i32)_jpeg_cum_frustis(c, frusta, I),
        (i32)IMAGO_PROFILUM_MALUM);

    CREDO_GRADUS("sine APP2 ICC");
    CREDO_AEQUALIS_I32((i32)_jpeg_cum_frustis(c, frusta, 0),
        (i32)IMAGO_PROFILUM_NULLUM);
}


/* ==================================================
 * PNG: iCCP, sRGB, cICP
 * ================================================== */

nomen structura {
    constans character* genus;
                    i8* oneratio;
                   i32  longitudo;
} Fragmentum;

/* a3x2.png cum fragmentis post IHDR (octeti XXXIII) */
interior ImagoProfilum
_png_cum_fragmentis (
    CredoContextus* c,
    constans Fragmentum* fragmenta,
               i32  numerus)
{
           chorda  fons;
               i8* datum;
              i32  k;
              i32  f;
              i32  magnitudo_tota;
              i32  crc;
    ImagoOptiones  o;
     ImagoRelatio  r;

    fons = filum_legere_totum("probationes/fixa/imago_png/a3x2.png",
        c->piscina);
    magnitudo_tota = (i32)fons.mensura;
    per (f = 0; f < numerus; f++)
    {
        magnitudo_tota += fragmenta[f].longitudo + XII;
    }
    datum = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)magnitudo_tota);
    memcpy(datum, fons.datum, (size_t)XXXIII);
    k = XXXIII;
    per (f = 0; f < numerus; f++)
    {
        _quattuor_ponere(datum + k, fragmenta[f].longitudo);
        memcpy(datum + k + IV, fragmenta[f].genus, (size_t)IV);
        memcpy(datum + k + VIII, fragmenta[f].oneratio,
            (size_t)fragmenta[f].longitudo);
        crc = flatura_crc32(datum + k + IV, fragmenta[f].longitudo
            + IV);
        _quattuor_ponere(datum + k + VIII + fragmenta[f].longitudo,
            crc);
        k += fragmenta[f].longitudo + XII;
    }
    memcpy(datum + k, fons.datum + XXXIII,
        (size_t)((i32)fons.mensura - XXXIII));
    k += (i32)fons.mensura - XXXIII;

    memset(&o, 0, magnitudo(o));
    o.segmenta = VERUM;
    si (imago_png_lector_aperire(datum, k, &o, c->piscina, &r) == NIHIL)
    {
        CREDO_CULPA("png non apertum");
        redde IMAGO_PROFILUM_NULLUM;
    }
    redde imago_profilum_ex_datis(datum, k, &r, c->piscina);
}

/* oneratio iCCP: "ICC Profile\0" + methodus 0 + zlib(profilum) */
interior Fragmentum
_iccp_facere (
    CredoContextus* c,
      constans i8* profilum,
               i32  mensura)
{
        Fragmentum  f;
    FlaturaFructus  cruda;
                i8* p;
               i32  adler;

    cruda = flatura_deflare(profilum, mensura,
        FLATURA_COMPRESSIO_ORDINARIA, c->piscina);
    CREDO_AEQUALIS_I32((i32)cruda.status, (i32)FLATURA_STATUS_OK);
    p = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(cruda.mensura + XX));
    memcpy(p, "ICC Profile\0", (size_t)XII);
    p[XII]   = 0;
    p[XIII]  = 0x78;
    p[XIV]   = 0x9C;
    memcpy(p + XV, cruda.datum, (size_t)cruda.mensura);
    adler = flatura_adler32(profilum, mensura);
    _quattuor_ponere(p + XV + cruda.mensura, adler);
    f.genus      = "iCCP";
    f.oneratio   = p;
    f.longitudo  = cruda.mensura + XIX;
    redde f;
}

interior Fragmentum
_codices_facere (
     i8* oneratio,
    i32  primariae,
    i32  translatio)
{
    Fragmentum f;

    oneratio[0]    = (i8)primariae;
    oneratio[I]    = (i8)translatio;
    oneratio[II]   = 0;
    oneratio[III]  = I;
    f.genus        = "cICP";
    f.oneratio     = oneratio;
    f.longitudo    = IV;
    redde f;
}

interior vacuum
_png_probare (
    CredoContextus* c)
{
            i8  profilum[PROFILUM_MENSURA];
            i8* magnum;
           i32  magnum_mensura;
            i8  intentio[I];
            i8  codices[IV];
    Fragmentum  fragmenta[II];

    CREDO_GRADUS("iCCP P3");
    _profilum_facere(profilum, PRIMARIAE_P3, ALBUM_D50);
    fragmenta[0] = _iccp_facere(c, profilum, PROFILUM_MENSURA);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_DISPLAY_P3);

    CREDO_GRADUS("iCCP ultra I MiB");
    magnum_mensura = IMAGO_PROFILUM_ICCP_MAXIMUM + XVI;
    magnum = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)magnum_mensura);
    memset(magnum, 0, (size_t)magnum_mensura);
    _profilum_facere(magnum, PRIMARIAE_P3, ALBUM_D50);
    _quattuor_ponere(magnum, magnum_mensura);
    fragmenta[0] = _iccp_facere(c, magnum, magnum_mensura);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_MALUM);

    CREDO_GRADUS("iCCP mendax: caput CCLX, fluxus longior");
    _quattuor_ponere(magnum, PROFILUM_MENSURA);
    fragmenta[0] = _iccp_facere(c, magnum, MM);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_MALUM);

    CREDO_GRADUS("iCCP fluxus fractus");
    fragmenta[0] = _iccp_facere(c, profilum, PROFILUM_MENSURA);
    fragmenta[0].oneratio[XIII] = 0x00;
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_MALUM);

    CREDO_GRADUS("sRGB");
    intentio[0]             = 0;
    fragmenta[0].genus      = "sRGB";
    fragmenta[0].oneratio   = intentio;
    fragmenta[0].longitudo  = I;
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_SRGB);

    CREDO_GRADUS("cICP XII, I, IX; translatio PQ");
    fragmenta[0] = _codices_facere(codices, XII, XIII);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_DISPLAY_P3);
    fragmenta[0] = _codices_facere(codices, I, XIII);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_SRGB);
    fragmenta[0] = _codices_facere(codices, IX, XIII);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_IGNOTUM);
    fragmenta[0] = _codices_facere(codices, XII, XVI);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, I),
        (i32)IMAGO_PROFILUM_IGNOTUM);

    CREDO_GRADUS("cICP ante iCCP");
    _profilum_facere(profilum, PRIMARIAE_SRGB, ALBUM_D65);
    fragmenta[0] = _iccp_facere(c, profilum, PROFILUM_MENSURA);
    fragmenta[I] = _codices_facere(codices, XII, XIII);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, II),
        (i32)IMAGO_PROFILUM_DISPLAY_P3);

    CREDO_GRADUS("iCCP ante sRGB");
    _profilum_facere(profilum, PRIMARIAE_P3, ALBUM_D50);
    fragmenta[0].genus = "sRGB";
    fragmenta[0].oneratio = intentio;
    fragmenta[0].longitudo = I;
    fragmenta[I] = _iccp_facere(c, profilum, PROFILUM_MENSURA);
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, II),
        (i32)IMAGO_PROFILUM_DISPLAY_P3);

    CREDO_GRADUS("nullum");
    CREDO_AEQUALIS_I32((i32)_png_cum_fragmentis(c, fragmenta, 0),
        (i32)IMAGO_PROFILUM_NULLUM);
}


/* ==================================================
 * Conversio
 * ================================================== */

interior vacuum
_pixelum_convertere (
    constans i8* in,
             i8* ex)
{
    Imago im;

    memcpy(ex, in, (size_t)IV);
    im.pixela    = ex;
    im.latitudo  = I;
    im.altitudo  = I;
    imago_p3_ad_srgb(&im);
}

interior vacuum
_conversio_probare (
    CredoContextus* c)
{
       i8  in[IV];
       i8  ex[IV];
    Imago  im;
       i8* singula;
      i32  v;
      i32  k;

    CREDO_GRADUS("viride P3 extra gamut, coercitum");
    in[0] = 0; in[I] = CCLV; in[II] = 0; in[III] = LXXVII;
    _pixelum_convertere(in, ex);
    CREDO_AEQUALIS_I32(ex[0], 0);
    CREDO_AEQUALIS_I32(ex[I], CCLV);
    CREDO_AEQUALIS_I32(ex[II], 0);
    CREDO_AEQUALIS_I32(ex[III], LXXVII);

    CREDO_GRADUS("aurantium (255, 128, 0) -> (255, 119, 0)");
    in[0] = CCLV; in[I] = CXXVIII; in[II] = 0; in[III] = CCLV;
    _pixelum_convertere(in, ex);
    CREDO_AEQUALIS_I32(ex[0], CCLV);
    CREDO_AEQUALIS_I32(ex[I], CXIX);
    CREDO_AEQUALIS_I32(ex[II], 0);

    CREDO_GRADUS("(100, 150, 200) -> (83, 152, 205)");
    in[0] = C; in[I] = CL; in[II] = CC; in[III] = CCLV;
    _pixelum_convertere(in, ex);
    CREDO_AEQUALIS_I32(ex[0], LXXXIII);
    CREDO_AEQUALIS_I32(ex[I], CLII);
    CREDO_AEQUALIS_I32(ex[II], CCV);

    CREDO_GRADUS("cineres omnes immutati");
    per (v = 0; v < CCLVI; v++)
    {
        in[0] = (i8)v; in[I] = (i8)v; in[II]  = (i8)v;
        in[III]                               = (i8)(CCLV - v);
        _pixelum_convertere(in, ex);
        CREDO_OCTETI_AEQUALES(ex, in, IV);
    }

    CREDO_GRADUS("imago 16x16 == per pixelum");
    im.latitudo = XVI;
    im.altitudo = XVI;
    im.pixela = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(XVI * XVI * IV));
    singula = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(XVI * XVI * IV));
    per (k = 0; k < XVI * XVI * IV; k++)
    {
        im.pixela[k] = (i8)((k * XXXVII + k / IV * XIII) & 0xFF);
    }
    per (k = 0; k < XVI * XVI; k++)
    {
        _pixelum_convertere(im.pixela + k * IV, singula + k * IV);
    }
    imago_p3_ad_srgb(&im);
    CREDO_OCTETI_AEQUALES(im.pixela, singula, XVI * XVI * IV);
}

interior vacuum
_tituli_probare (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_LITERAE_AEQUALES(imago_profilum_titulus(IMAGO_PROFILUM_SRGB),
        "sRGB");
    CREDO_LITERAE_AEQUALES(imago_profilum_titulus(
        IMAGO_PROFILUM_DISPLAY_P3), "Display P3");
    CREDO_LITERAE_AEQUALES(imago_profilum_titulus(
        IMAGO_PROFILUM_NULLUM), "nullum");
    CREDO_LITERAE_AEQUALES(imago_profilum_titulus(
        IMAGO_PROFILUM_IGNOTUM), "ignotum");
    CREDO_LITERAE_AEQUALES(imago_profilum_titulus(
        IMAGO_PROFILUM_MALUM), "malum");
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "agnitio", _agnitio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "jpeg", _jpeg_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "png", _png_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "conversio", _conversio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tituli", _tituli_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_profilum", SECTIONES);
}
