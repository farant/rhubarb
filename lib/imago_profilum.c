/* imago_profilum.c - profila coloris agnoscere et Display P3 in sRGB
 * vertere (imago_photographica T5, spec IV, D8; regula in capite)
 *
 * AGNITIO: structura prius (caput, 'acsp', tabula signorum intra
 * mensuram: aliter MALUM), deinde spatium "RGB " et PCS "XYZ " (aliter
 * IGNOTUM), deinde rXYZ/gXYZ/bXYZ (absens -> IGNOTUM; genus non 'XYZ '
 * aut breve -> MALUM) cum primariis MENSURATIS comparatae intra
 * +-CXXXI (0.002 x 65536). wtpt numquam legitur.
 *
 * JPEG: APP2 "ICC_PROFILE\0" + sequentia + numerus; alia APP2 (MPF
 * iPhone) praetereuntur. PNG: cICP ante iCCP ante sRGB (ordo PNG
 * editionis tertiae). iCCP bis inflatur: primum CXXXII octeti (caput:
 * mensura declarata), deinde mensura declarata exacte - memoria =
 * profilum ipsum, numquam I MiB nisi profilum tantum est.
 */
#include "imago_profilum.h"
#include "imago_profilum_tabulae.h"
#include "flatura.h"
#include <string.h>

#define CAPUT_PROFILI          CXXXII
#define TOLERANTIA         CXXXI
#define GENUS_APPLICATIO_SECUNDA         0xE2
#define GENUS_ICCP         0x69434350
#define GENUS_SRGB         0x73524742
#define GENUS_CODICES         0x63494350
#define CODICES_SRGB          I
#define CODICES_DISPLAY_P3    XII
#define CODICES_TRANSLATIO    XIII   /* IEC 61966-2-1 (curva sRGB) */
#define SIGNUM_FRUSTI_LONGUM  XIV   /* "ICC_PROFILE\0" seq numerus */

/* MENSURATAE 2026-12-02 (s15Fixed16, ad D50): "sRGB Profile.icc"
 * macOS; Display P3 ex profilo iPhone = "Display P3.icc" macOS */
hic_manens constans s32 PRIMARIAE_SRGB[IX] = {
    28578, 14581, 912,
    25241, 46981, 6362,
    9376, 3972, 46799
};

hic_manens constans s32 PRIMARIAE_P3[IX] = {
    33759, 15807, -69,
    19135, 45367, 2745,
    10296, 4363, 51385
};

interior i32
_magnum (
    constans i8* p)
{
    redde ((i32)p[0] << XXIV) | ((i32)p[I] << XVI)
        | ((i32)p[II] << VIII) | (i32)p[III];
}

interior b32
_primariae_congruunt (
    constans s32* lectae,
    constans s32* norma)
{
    i32 k;
    s64 d;

    /* s64: primaria corrupta prope 2^31 minus norma negativa in s32
     * redundaret (UBSan, verritio T10) */
    per (k = 0; k < IX; k++)
    {
        d = (s64)lectae[k] - (s64)norma[k];
        si (d > TOLERANTIA || d < -TOLERANTIA)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

ImagoProfilum
imago_profilum_agnoscere (
    constans i8* profilum,
            i32  mensura)
{
     constans character* signa[III] = { "rXYZ", "gXYZ", "bXYZ" };
                    i32  positus[III];
                    s32  lectae[IX];
                    i32  declarata;
                    i32  numerus;
                    i32  k;
                    i32  m;
                    i64  offset;
                    i64  longitudo;
            constans i8* introitus;

    si (   profilum == NIHIL || mensura < CAPUT_PROFILI
        || memcmp(profilum + XXXVI, "acsp", (size_t)IV) != 0)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    declarata = _magnum(profilum);
    si (declarata < CAPUT_PROFILI || declarata > mensura)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    mensura = declarata;
    numerus = _magnum(profilum + CXXVIII);
    si ((i64)CAPUT_PROFILI + (i64)numerus * XII > (i64)mensura)
    {
        redde IMAGO_PROFILUM_MALUM;
    }

    positus[0] = positus[I] = positus[II] = 0;
    per (k = 0; k < numerus; k++)
    {
        introitus  = profilum + CAPUT_PROFILI + k * XII;
        offset     = _magnum(introitus + IV);
        longitudo  = _magnum(introitus + VIII);
        si (offset + longitudo > (i64)mensura)
        {
            redde IMAGO_PROFILUM_MALUM;
        }
        per (m = 0; m < III; m++)
        {
            si (memcmp(introitus, signa[m], (size_t)IV) == 0)
            {
                si (   longitudo < XX
                    || memcmp(profilum + offset, "XYZ ",
                    (size_t)IV) != 0)
                {
                    redde IMAGO_PROFILUM_MALUM;
                }
                positus[m] = (i32)offset;
            }
        }
    }

    si (   memcmp(profilum + XVI, "RGB ", (size_t)IV) != 0
        || memcmp(profilum + XX, "XYZ ", (size_t)IV) != 0
        || positus[0] == 0
        || positus[I] == 0 || positus[II] == 0)
    {
        redde IMAGO_PROFILUM_IGNOTUM;
    }
    per (m = 0; m < III; m++)
    {
        per (k = 0; k < III; k++)
        {
            lectae[m * III + k] = (s32)_magnum(profilum + positus[m]
                + VIII
                + k * IV);
        }
    }
    si (_primariae_congruunt(lectae, PRIMARIAE_SRGB))
    {
        redde IMAGO_PROFILUM_SRGB;
    }
    si (_primariae_congruunt(lectae, PRIMARIAE_P3))
    {
        redde IMAGO_PROFILUM_DISPLAY_P3;
    }
    redde IMAGO_PROFILUM_IGNOTUM;
}

/* frusta APP2 ordine sequentiae coniungere */
interior ImagoProfilum
_ex_jpeg (
              constans i8* datum,
                      i32  mensura,
    constans ImagoRelatio* relatio,
                  Piscina* piscina)
{
    constans ImagoSegmentum* s;
                        i32  positus[CCLVI];
                        i32  longitudo[CCLVI];
                        i32  numerus;
                        i32  sequentia;
                        i32  k;
                        i64  summa;
                         i8* profilum;
                        i32  scriptum;

    memset(positus, 0, magnitudo(positus));
    numerus = 0;
    per (k = 0; k < relatio->segmenta_numerus; k++)
    {
        s = &relatio->segmenta[k];
        si (   s->genus != GENUS_APPLICATIO_SECUNDA
            || s->longitudo < SIGNUM_FRUSTI_LONGUM
            || (i64)s->positus + s->longitudo > (i64)mensura
            || memcmp(datum + s->positus, "ICC_PROFILE\0", (size_t)XII)
                != 0)
        {
            perge;
        }
        sequentia = datum[s->positus + XII];
        si (numerus == 0)
        {
            numerus = datum[s->positus + XIII];
        }
        si (   numerus == 0 || datum[s->positus + XIII] != numerus
            || sequentia == 0 || sequentia > numerus
            || positus[sequentia] != 0)
        {
            redde IMAGO_PROFILUM_MALUM;
        }
        positus[sequentia]    = s->positus + SIGNUM_FRUSTI_LONGUM;
        longitudo[sequentia]  = s->longitudo - SIGNUM_FRUSTI_LONGUM;
    }
    si (numerus == 0)
    {
        redde IMAGO_PROFILUM_NULLUM;
    }
    summa = 0;
    per (k = I; k <= numerus; k++)
    {
        si (positus[k] == 0)
        {
            redde IMAGO_PROFILUM_MALUM;
        }
        summa += longitudo[k];
    }
    si (summa > IMAGO_PROFILUM_ICCP_MAXIMUM)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    profilum = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)summa
        + I);
    si (profilum == NIHIL)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    scriptum = 0;
    per (k = I; k <= numerus; k++)
    {
        memcpy(profilum + scriptum, datum + positus[k],
            (size_t)longitudo[k]);
        scriptum += longitudo[k];
    }
    redde imago_profilum_agnoscere(profilum, scriptum);
}

/* oneratio iCCP: titulus (I..LXXIX) + NUL + methodus 0 + zlib */
interior ImagoProfilum
_ex_iccp (
    constans i8* oneratio,
            i32  longitudo,
        Piscina* piscina)
{
               i8  caput[CAPUT_PROFILI];
               i8* profilum;
              i32  k;
              i32  declarata;
              i32  scripta;
              i32  consumpta;
    FlaturaStatus  status;

    k = 0;
    dum (k < longitudo && k < LXXX && oneratio[k] != 0)
    {
        k++;
    }
    si (   k               == 0 || k >= LXXX || k + II >= longitudo
        || oneratio[k + I] != 0)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    oneratio   += k + II;
    longitudo  -= k + II;

    status = flatura_zlib_inflare_in(oneratio, longitudo, caput,
        CAPUT_PROFILI, &scripta, &consumpta, piscina);
    si ((status != FLATURA_STATUS_OK && status != FLATURA_STATUS_NIMIS)
        || scripta < CAPUT_PROFILI)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    declarata = _magnum(caput);
    si (   declarata < CAPUT_PROFILI
        || declarata > IMAGO_PROFILUM_ICCP_MAXIMUM)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    profilum = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)declarata);
    si (profilum == NIHIL)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    status = flatura_zlib_inflare_in(oneratio, longitudo, profilum,
        declarata,
        &scripta, &consumpta, piscina);
    si (status != FLATURA_STATUS_OK || scripta != declarata)
    {
        redde IMAGO_PROFILUM_MALUM;
    }
    redde imago_profilum_agnoscere(profilum, scripta);
}

interior ImagoProfilum
_ex_png (
              constans i8* datum,
                      i32  mensura,
    constans ImagoRelatio* relatio,
                  Piscina* piscina)
{
    constans ImagoSegmentum* s;
    constans ImagoSegmentum* codices;
    constans ImagoSegmentum* iccp;
                        b32  srgb;
                        i32  k;
                constans i8* p;

    codices  = NIHIL;
    iccp     = NIHIL;
    srgb     = FALSUM;
    per (k = 0; k < relatio->segmenta_numerus; k++)
    {
        s = &relatio->segmenta[k];
        si ((i64)s->positus + s->longitudo > (i64)mensura)
        {
            redde IMAGO_PROFILUM_MALUM;
        }
        si (s->genus == GENUS_CODICES && codices == NIHIL)
        {
            codices = s;
        }
        alioquin si (s->genus == GENUS_ICCP && iccp == NIHIL)
        {
            iccp = s;
        }
        alioquin si (s->genus == GENUS_SRGB)
        {
            srgb = VERUM;
        }
    }
    si (codices != NIHIL)
    {
        si (codices->longitudo != IV)
        {
            redde IMAGO_PROFILUM_MALUM;
        }
        p = datum + codices->positus;
        si (p[I] != CODICES_TRANSLATIO || p[II] != 0)
        {
            redde IMAGO_PROFILUM_IGNOTUM;
        }
        redde p[0] == CODICES_SRGB ? IMAGO_PROFILUM_SRGB
            : p[0] == CODICES_DISPLAY_P3 ? IMAGO_PROFILUM_DISPLAY_P3
            : IMAGO_PROFILUM_IGNOTUM;
    }
    si (iccp != NIHIL)
    {
        redde _ex_iccp(datum + iccp->positus, iccp->longitudo, piscina);
    }
    redde srgb ? IMAGO_PROFILUM_SRGB : IMAGO_PROFILUM_NULLUM;
}

ImagoProfilum
imago_profilum_ex_datis (
              constans i8* datum,
                      i32  mensura,
    constans ImagoRelatio* relatio,
                  Piscina* piscina)
{
    si (   datum             == NIHIL || relatio == NIHIL
        || relatio->segmenta == NIHIL)
    {
        redde IMAGO_PROFILUM_NULLUM;
    }
    si (relatio->forma == IMAGO_FORMA_JPEG)
    {
        redde _ex_jpeg(datum, mensura, relatio, piscina);
    }
    si (relatio->forma == IMAGO_FORMA_PNG)
    {
        redde _ex_png(datum, mensura, relatio, piscina);
    }
    redde IMAGO_PROFILUM_NULLUM;
}

/* lineare (cum signo, ex matrice) -> sRGB 8 bit, coercitum */
interior i8
_codificare (
    s32 summa)
{
    s32 lineare;

    si (summa <= 0)
    {
        redde 0;
    }
    lineare = (summa + (s32)(I << XIII)) >> XIV;
    si (lineare > 65535)
    {
        lineare = 65535;
    }
    redde IMAGO_PROFILUM_CODIFICATIO[lineare >> IV];
}

vacuum
imago_p3_ad_srgb (
    Imago* imago)
{
    constans s32* m;
              i8* p;
             s32  r;
             s32  g;
             s32  b;
             i64  k;
             i64  numerus;

    si (imago == NIHIL || imago->pixela == NIHIL)
    {
        redde;
    }
    m        = IMAGO_PROFILUM_MATRIX;
    numerus  = (i64)imago->latitudo * (i64)imago->altitudo;
    p        = imago->pixela;
    per (k = 0; k < numerus; k++)
    {
        r      = (s32)IMAGO_PROFILUM_DECODIFICATIO[p[0]];
        g      = (s32)IMAGO_PROFILUM_DECODIFICATIO[p[I]];
        b      = (s32)IMAGO_PROFILUM_DECODIFICATIO[p[II]];
        p[0]   = _codificare(m[0] * r + m[I] * g + m[II] * b);
        p[I]   = _codificare(m[III] * r + m[IV] * g + m[V] * b);
        p[II]  = _codificare(m[VI] * r + m[VII] * g + m[VIII] * b);
        p      += IV;
    }
}

constans character*
imago_profilum_titulus (
    ImagoProfilum profilum)
{
    commutatio (profilum)
    {
    casus IMAGO_PROFILUM_SRGB:
        redde "sRGB";
    casus IMAGO_PROFILUM_DISPLAY_P3:
        redde "Display P3";
    casus IMAGO_PROFILUM_IGNOTUM:
        redde "ignotum";
    casus IMAGO_PROFILUM_MALUM:
        redde "malum";
    casus IMAGO_PROFILUM_NULLUM:
    ordinarius:
        redde "nullum";
    }
}
