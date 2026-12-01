/* probatio_flatura.c - Probationes pro DEFLATE/gzip bibliotheca
 */

#include "flatura.h"
#include "credo.h"
#include "piscina.h"

#include <stdio.h>
#include <string.h>


/* ========================================================================
 * PROBATIONES - CRC-32
 * ======================================================================== */

interior vacuum
_sectio_prima (
    CredoContextus* c)
{
            i32  crc;
    constans i8* testum;

    (vacuum)c;

    /* Notum vector: "123456789" -> 0xCBF43926 */
    testum  = (constans i8*)"123456789";
    crc     = flatura_crc32(testum, IX);

    printf("  CRC-32 de \"123456789\": 0x%08X\n", crc);
    CREDO_AEQUALIS_I32(crc, (i32)0xCBF43926);

    printf("\n");
}


interior vacuum
_sectio_secunda (
    CredoContextus* c)
{
    i32 crc;

    (vacuum)c;

    crc = flatura_crc32((constans i8*)"", 0);
    printf("  CRC-32 de \"\": 0x%08X\n", crc);
    CREDO_AEQUALIS_I32(crc, 0);

    printf("\n");
}


interior vacuum
_sectio_tertia (
    CredoContextus* c)
{
    i32 crc;
    i32 crc_totalis;

    (vacuum)c;

    /* Calculare in partibus */
    crc = 0xFFFFFFFF;
    crc = flatura_crc32_continuare(crc, (constans i8*)"1234", IV);
    crc = flatura_crc32_continuare(crc, (constans i8*)"56789", V);
    crc = crc ^ 0xFFFFFFFF;

    /* Comparare cum totali */
    crc_totalis = flatura_crc32((constans i8*)"123456789", IX);

    printf("  Incrementalis: 0x%08X\n", crc);
    printf("  Totalis:       0x%08X\n", crc_totalis);
    CREDO_AEQUALIS_I32(crc, crc_totalis);

    printf("\n");
}


/* ========================================================================
 * PROBATIONES - DEFLATE INFLATIO
 * ======================================================================== */

interior vacuum
_sectio_quarta (
    CredoContextus* c)
{
           Piscina* piscina;
    FlaturaFructus  compressa;
    FlaturaFructus  decompressa;
       constans i8* originalis;
               i32  mensura;

    piscina = c->piscina;

    originalis  = (constans i8*)"Hello, World!";
    mensura     = XIII;

    compressa = flatura_deflare(originalis, mensura,
                                FLATURA_COMPRESSIO_ORDINARIA, piscina);

    printf("  Originalis: %d bytes\n", mensura);
    printf("  Compressa:  %d bytes (status=%d)\n",
           compressa.mensura, compressa.status);

    CREDO_AEQUALIS_I32((i32)compressa.status, (i32)FLATURA_STATUS_OK);
    CREDO_NON_NIHIL(compressa.datum);

    decompressa = flatura_inflare(compressa.datum, compressa.mensura,
        piscina);

    printf("  Decompressa: %d bytes (status=%d)\n",
           decompressa.mensura, decompressa.status);

    CREDO_AEQUALIS_I32((i32)decompressa.status, (i32)FLATURA_STATUS_OK);
    CREDO_AEQUALIS_I32(decompressa.mensura, mensura);
    CREDO_VERUM(memcmp(decompressa.datum, originalis, (size_t)mensura)
        == 0);

    printf("\n");
}


interior vacuum
_sectio_quinta (
    CredoContextus* c)
{
           Piscina* piscina;
    FlaturaFructus  compressa;
    FlaturaFructus  decompressa;
                i8* originalis;
               i32  mensura;
               i32  i;

    piscina = c->piscina;

    /* Generare datum repetitivum (bonus pro compressione) */
    mensura = IV * MXXIV;  /* 4096 */
    originalis = (i8*)piscina_allocare(piscina,
        (memoriae_index)mensura);

    per (i = 0; i < mensura; i++)
    {
        originalis[i] = (i8)('A' + (i % XXVI));
    }

    compressa = flatura_deflare(originalis, mensura,
                                FLATURA_COMPRESSIO_ORDINARIA, piscina);

    printf("  Originalis: %d bytes\n", mensura);
    printf("  Compressa:  %d bytes (ratio: %.1f%%)\n",
           compressa.mensura,
           (double)compressa.mensura * 100.0 / (double)mensura);

    CREDO_AEQUALIS_I32((i32)compressa.status, (i32)FLATURA_STATUS_OK);
    CREDO_NON_NIHIL(compressa.datum);
    CREDO_VERUM(compressa.mensura < mensura);  /* Debet esse minor */

    decompressa = flatura_inflare(compressa.datum, compressa.mensura,
        piscina);

    printf("  Decompressa: %d bytes\n", decompressa.mensura);

    CREDO_AEQUALIS_I32((i32)decompressa.status, (i32)FLATURA_STATUS_OK);
    CREDO_AEQUALIS_I32(decompressa.mensura, mensura);
    CREDO_VERUM(memcmp(decompressa.datum, originalis, (size_t)mensura)
        == 0);

    printf("\n");
}


interior vacuum
_sectio_sexta (
    CredoContextus* c)
{
           Piscina* piscina;
    FlaturaFructus  compressa;
    FlaturaFructus  decompressa;
       constans i8* originalis;
               i32  mensura;

    piscina = c->piscina;

    originalis  = (constans i8*)"Testum";
    mensura     = VI;

    compressa = flatura_deflare(originalis, mensura,
                                FLATURA_COMPRESSIO_NULLA, piscina);

    printf("  Originalis: %d bytes\n", mensura);
    printf("  Compressa:  %d bytes\n", compressa.mensura);

    CREDO_AEQUALIS_I32((i32)compressa.status, (i32)FLATURA_STATUS_OK);

    decompressa = flatura_inflare(compressa.datum, compressa.mensura,
        piscina);

    CREDO_AEQUALIS_I32((i32)decompressa.status, (i32)FLATURA_STATUS_OK);
    CREDO_AEQUALIS_I32(decompressa.mensura, mensura);
    CREDO_VERUM(memcmp(decompressa.datum, originalis, (size_t)mensura)
        == 0);

    printf("\n");
}


/* ========================================================================
 * PROBATIONES - GZIP
 * ======================================================================== */

interior vacuum
_sectio_octava (
    CredoContextus* c)
{
           Piscina* piscina;
    FlaturaFructus  compressa;
    FlaturaFructus  decompressa;
       constans i8* originalis;
               i32  mensura;

    piscina = c->piscina;

    originalis =
        (constans i8*)"Lorem ipsum dolor sit amet, consectetur adipiscing elit.";
    mensura = LVII;

    compressa = flatura_gzip_deflare(originalis, mensura,
                                     FLATURA_COMPRESSIO_ORDINARIA,
                                     piscina);

    printf("  Originalis: %d bytes\n", mensura);
    printf("  Gzip:       %d bytes (status=%d)\n",
           compressa.mensura, compressa.status);

    CREDO_AEQUALIS_I32((i32)compressa.status, (i32)FLATURA_STATUS_OK);
    CREDO_NON_NIHIL(compressa.datum);

    /* Verificare magic number */
    CREDO_AEQUALIS_I32((i32)compressa.datum[0], 0x1F);
    CREDO_AEQUALIS_I32((i32)compressa.datum[I], 0x8B);

    decompressa = flatura_gzip_inflare(compressa.datum,
        compressa.mensura, piscina);

    printf("  Decompressa: %d bytes (status=%d)\n",
           decompressa.mensura, decompressa.status);

    CREDO_AEQUALIS_I32((i32)decompressa.status, (i32)FLATURA_STATUS_OK);
    CREDO_AEQUALIS_I32(decompressa.mensura, mensura);
    CREDO_VERUM(memcmp(decompressa.datum, originalis, (size_t)mensura)
        == 0);

    printf("\n");
}


interior vacuum
_sectio_nona (
    CredoContextus* c)
{
           Piscina* piscina;
    FlaturaFructus  compressa;
    FlaturaFructus  decompressa;
       constans i8* originalis;
               i32  mensura;

    piscina = c->piscina;

    originalis  = (constans i8*)"Test CRC";
    mensura     = VIII;

    compressa = flatura_gzip_deflare(originalis, mensura,
                                     FLATURA_COMPRESSIO_ORDINARIA,
                                     piscina);

    CREDO_AEQUALIS_I32((i32)compressa.status, (i32)FLATURA_STATUS_OK);

    /* Corrumpere CRC in trailer */
    compressa.datum[compressa.mensura - V] ^= 0xFF;

    decompressa = flatura_gzip_inflare(compressa.datum,
        compressa.mensura, piscina);

    printf("  Status post CRC corruptum: %d\n", decompressa.status);
    CREDO_AEQUALIS_I32((i32)decompressa.status,
        (i32)FLATURA_STATUS_GZIP_FRACTA);

    printf("\n");
}


/* ========================================================================
 * PROBATIONES - LIMITES
 * ======================================================================== */

interior vacuum
_sectio_septima (
    CredoContextus* c)
{
           Piscina* piscina;
    FlaturaFructus  compressa;
    FlaturaFructus  decompressa;

    piscina = c->piscina;

    compressa = flatura_deflare((constans i8*)"", 0,
                                FLATURA_COMPRESSIO_ORDINARIA, piscina);

    printf("  Compressa mensura: %d\n", compressa.mensura);
    CREDO_AEQUALIS_I32((i32)compressa.status, (i32)FLATURA_STATUS_OK);

    decompressa = flatura_inflare(compressa.datum, compressa.mensura,
        piscina);

    CREDO_AEQUALIS_I32((i32)decompressa.status, (i32)FLATURA_STATUS_OK);
    CREDO_AEQUALIS_I32(decompressa.mensura, 0);

    printf("\n");
}


interior vacuum
_sectio_decima (
    CredoContextus* c)
{
           Piscina* piscina;
    FlaturaFructus  fructus;

    piscina = c->piscina;

    fructus = flatura_deflare(NIHIL, X, FLATURA_COMPRESSIO_ORDINARIA,
        piscina);
    CREDO_AEQUALIS_I32((i32)fructus.status,
        (i32)FLATURA_STATUS_FRACTA_DATUM);

    fructus = flatura_deflare((constans i8*)"test", IV,
        FLATURA_COMPRESSIO_ORDINARIA, NIHIL);
    CREDO_AEQUALIS_I32((i32)fructus.status,
        (i32)FLATURA_STATUS_FRACTA_DATUM);

    fructus = flatura_inflare(NIHIL, X, piscina);
    CREDO_AEQUALIS_I32((i32)fructus.status,
        (i32)FLATURA_STATUS_FRACTA_DATUM);

    printf("  NIHIL argumenta recte recusata\n");

    printf("\n");
}


interior vacuum
_sectio_decima_prima (
    CredoContextus* c)
{
    constans character* nuntium;

    (vacuum)c;

    nuntium = flatura_status_nuntium(FLATURA_STATUS_OK);
    CREDO_NON_NIHIL(nuntium);
    printf("  OK: %s\n", nuntium);

    nuntium = flatura_status_nuntium(FLATURA_STATUS_FRACTA_DATUM);
    CREDO_NON_NIHIL(nuntium);
    printf("  FRACTA_DATUM: %s\n", nuntium);

    nuntium = flatura_status_nuntium(FLATURA_STATUS_GZIP_FRACTA);
    CREDO_NON_NIHIL(nuntium);
    printf("  GZIP_FRACTA: %s\n", nuntium);

    printf("\n");
}


interior vacuum
_sectio_decima_secunda (
    CredoContextus* c)
{
    i32 max_mag;

    (vacuum)c;

    max_mag = flatura_maxima_magnitudo_compressa(M);
    printf("  Maxima pro 1000 bytes: %d\n", max_mag);
    CREDO_VERUM(max_mag >= M);

    max_mag = flatura_maxima_magnitudo_compressa(0);
    printf("  Maxima pro 0 bytes: %d\n", max_mag);
    CREDO_VERUM(max_mag >= XVIII);  /* Header + trailer */

    printf("\n");
}


/* ========================================================================
 * PROBATIONES - COMPRESSIO EFFICACIA
 * ======================================================================== */

interior vacuum
_sectio_decima_tertia (
    CredoContextus* c)
{
           Piscina* piscina;
    FlaturaFructus  compressa;
                i8* originalis;
               i32  mensura;
               i32  i;

    piscina = c->piscina;

    /* Datum valde repetitivum - debet esse valde compressibile */
    mensura = IV * MXXIV;
    originalis = (i8*)piscina_allocare(piscina,
        (memoriae_index)mensura);

    per (i = 0; i < mensura; i++)
    {
        originalis[i] = 'A';  /* Omnes A */
    }

    compressa = flatura_deflare(originalis, mensura,
                                FLATURA_COMPRESSIO_ORDINARIA, piscina);

    printf("  Originalis: %d bytes (omnes 'A')\n", mensura);
    printf("  Compressa:  %d bytes (ratio: %.2f%%)\n",
           compressa.mensura,
           (double)compressa.mensura * 100.0 / (double)mensura);

    CREDO_AEQUALIS_I32((i32)compressa.status, (i32)FLATURA_STATUS_OK);
    /* Datum valde repetitivum debet habere bonam compressionem */
    CREDO_VERUM(compressa.mensura < mensura / X);  /* < 10% */

    printf("\n");
}


/* ========================================================================
 * PRINCIPALE
 * ======================================================================== */

/* TRUNCATIO = INCOMPLETUS (2026-10-27): fluxus truncatus INCOMPLETUS
 * reddere debet, non fracturam datorum - lector lib/git fenestram
 * crescentem in sarcinis legit (LXIV K, deinde quadruplicata) et SOLUM
 * INCOMPLETUS eam crescere facit; olim lector in fine vacuus bits
 * nullos addebat et distantia "invalida" reddebatur, ergo obiectum
 * compressum > LXIV K in sarcina numquam legebatur. Fractura vera
 * (genus blocki III reservatum) fractura manet. */
interior vacuum
_sectio_fluxus_brevis (
    CredoContextus* c)
{
                               Piscina* piscina = c->piscina;
                                    i8* originalis;
                                   i32  mensura  = (i32)CC * (i32)MXXIV;
                                   i32  semen    = (i32)12345;
                                   i32  k;
                                   i32  n;
                        FlaturaFructus  compressa;
                        FlaturaFructus  fructus;
                                    i8  reservatum[IV];
    constans FlaturaCompressioNivellus  modi[II] = {
        FLATURA_COMPRESSIO_ORDINARIA, FLATURA_COMPRESSIO_NULLA };

    originalis = (i8*)piscina_allocare(piscina,
        (memoriae_index)mensura);
    CREDO_NECESSE_NON_NIHIL(originalis);
    /* verba pseudo-fortuita: compressio partialis, blocki multi */
    per (k = ZEPHYRUM; k < mensura; k++)
    {
        semen = semen * (i32)1103515245 + (i32)12345;
        originalis[k] = (i8)((semen >> XVI) % VII == ZEPHYRUM
            ? ' ' : 'a' + (character)((semen >> XVIII) % XXVI));
    }
    per (n = ZEPHYRUM; n < II; n++)
    {
        compressa = flatura_deflare(originalis, mensura, modi[n],
            piscina);
        CREDO_NECESSE((i32)compressa.status == (i32)FLATURA_STATUS_OK);
        fructus = flatura_inflare(compressa.datum, compressa.mensura,
            piscina);
        CREDO_AEQUALIS_I32((i32)fructus.status, (i32)FLATURA_STATUS_OK);
        CREDO_AEQUALIS_I32(fructus.mensura, mensura);
        per (k = I; k <= VIII; k++)
        {
            i32 longitudo = k < VIII ? compressa.mensura * k / VIII
                : compressa.mensura - I;

            fructus = flatura_inflare(compressa.datum, longitudo,
                piscina);
            si ((i32)fructus.status != (i32)FLATURA_STATUS_INCOMPLETUS)
            {
                printf("  nivellus %d, longitudo %d/%d: status %d\n",
                    (integer)modi[n], (integer)longitudo,
                    (integer)compressa.mensura,
                    (integer)fructus.status);
            }
            CREDO_AEQUALIS_I32((i32)fructus.status,
                (i32)FLATURA_STATUS_INCOMPLETUS);
        }
    }
    /* BFINAL=1, BTYPE=11 (reservatum): fractura, non INCOMPLETUS */
    reservatum[ZEPHYRUM]  = (i8)0x07;
    reservatum[I]         = (i8)0;
    reservatum[II]        = (i8)0;
    reservatum[III]       = (i8)0;
    fructus               = flatura_inflare(reservatum, IV, piscina);
    CREDO_VERUM((i32)fructus.status != (i32)FLATURA_STATUS_OK
        && (i32)fructus.status != (i32)FLATURA_STATUS_INCOMPLETUS);
}


/* ==================================================
 * PROBATIONES - ZLIB IN BUFFER VOCANTIS (imago T3)
 * ================================================== */

/* Adler-32 directa: modulus post omnem octetum (lenta, independens a
 * regula blocorum 5552 bibliothecae) */
interior i32
_adler_lentus (
    constans i8* datum,
            i32  mensura)
{
    i32 a = I;
    i32 b = ZEPHYRUM;
    i32 i;

    per (i = ZEPHYRUM; i < mensura; i++)
    {
        a = (a + (i32)datum[i]) % 65521;
        b = (b + a) % 65521;
    }
    redde (b << XVI) | a;
}

/* caput zlib (78 01: CM VIII, fenestra 32K, FCHECK rectum) + deflate +
 * Adler magno-endiana + octeti extra post fluxum */
interior i8*
_zlib_involvere (
        Piscina* piscina,
    constans i8* deflata,
            i32  mensura_deflata,
    constans i8* originalis,
            i32  mensura_originalis,
            i32  extra,
            i32* mensura_out)
{
     i8* fluxus;
    i32  adler;
    i32  n;
    i32  i;

    n          = II + mensura_deflata + IV + extra;
    fluxus     = (i8*)piscina_allocare(piscina, (memoriae_index)n);
    fluxus[0]  = (i8)0x78;
    fluxus[1]  = (i8)0x01;
    memcpy(fluxus + II, deflata, (size_t)mensura_deflata);
    adler = _adler_lentus(originalis, mensura_originalis);
    fluxus[II + mensura_deflata] = (i8)((adler >> XXIV) & 0xFF);
    fluxus[II + mensura_deflata + I] = (i8)((adler >> XVI) & 0xFF);
    fluxus[II + mensura_deflata + II] = (i8)((adler >> VIII) & 0xFF);
    fluxus[II + mensura_deflata + III] = (i8)(adler & 0xFF);
    per (i = ZEPHYRUM; i < extra; i++)
    {
        fluxus[II + mensura_deflata + IV + i] = (i8)(0xA0 + i);
    }
    *mensura_out = n;
    redde fluxus;
}

/* datum probationis: textus repetitivus cum numeris (V M octeti) */
interior i8*
_zlib_originalis (
    Piscina* piscina,
        i32  mensura)
{
     i8* d;
    i32  i;

    d = (i8*)piscina_allocare(piscina, (memoriae_index)mensura);
    per (i = ZEPHYRUM; i < mensura; i++)
    {
        d[i] = (i8)((i32)(i8)"abracadabra rhubarb "[i % XX]
            + (i / CCC) % V);
    }
    redde d;
}

interior vacuum
_zlib_reditus_probare (
    CredoContextus* c)
{
    FlaturaCompressioNivellus  gradus[IV];
                           i8* originalis;
                           i8* destinatio;
                          i32  n;
                          i32  k;

    gradus[0]   = FLATURA_COMPRESSIO_NULLA;
    gradus[1]   = FLATURA_COMPRESSIO_RAPIDA;
    gradus[2]   = FLATURA_COMPRESSIO_ORDINARIA;
    gradus[3]   = FLATURA_COMPRESSIO_OPTIMA;
    n           = (i32)V * (i32)M;
    originalis  = _zlib_originalis(c->piscina, n);
    destinatio  = (i8*)piscina_allocare(c->piscina, (memoriae_index)n);
    CREDO_NECESSE_NON_NIHIL(destinatio);

    per (k = ZEPHYRUM; k < (i32)IV; k++)
    {
        FlaturaFructus  deflata;
         FlaturaStatus  status;
                    i8* fluxus;
                   i32  mensura_fluxus;
                   i32  scripta;
                   i32  consumpta;

        deflata = flatura_deflare(originalis, n, gradus[k],
            c->piscina);
        CREDO_NECESSE(deflata.status == FLATURA_STATUS_OK);
        fluxus = _zlib_involvere(c->piscina, deflata.datum,
            deflata.mensura, originalis, n, III, &mensura_fluxus);
        memset(destinatio, ZEPHYRUM, (size_t)n);
        status = flatura_zlib_inflare_in(fluxus, mensura_fluxus,
            destinatio, n, &scripta, &consumpta, c->piscina);
        CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_OK);
        CREDO_AEQUALIS_I32(scripta, n);
        /* octeti III post caudam non consumuntur */
        CREDO_AEQUALIS_I32(consumpta, mensura_fluxus - (i32)III);
        CREDO_VERUM(memcmp(destinatio, originalis, (size_t)n)
            == ZEPHYRUM);
    }
}

/* Fluxus a zlib Pythonis (compressobj(9), Z_SYNC_FLUSH in medio,
 * deinde Z_FINISH): blocus Huffman dynamicus, deinde blocus repositus
 * vacuus (00 00 FF FF) post blocum Huffman - forma quam flatura_deflare
 * numquam emittit. Datum: "rhubarb %d " (i * 37 % 1009) pro i < CCC,
 * deinde C octeti ((i * 7) ^ (i >> 3)) & 0xFF. */
hic_manens constans i8 zlib_alienum[] = {
    0x78, 0xDA, 0x54, 0xD6, 0x31, 0x72, 0xDD, 0x30, 0x0C, 0x00, 0xD1,
    0xAB, 0xF8, 0x08, 0x24, 0x01, 0x90, 0xC4, 0x71, 0xE2, 0x2A, 0xB5,
    0x67, 0x72, 0xFF, 0xB8, 0xC8, 0x98, 0x2F, 0x1D, 0x0B, 0x7D, 0xE1,
    0x73, 0xA5, 0x5D, 0xF1, 0xEB, 0xF7, 0x9F, 0xCF, 0x5F, 0x5F, 0x9F,
    0x1F, 0xE3, 0xE3, 0xEB, 0xDF, 0x2A, 0xCE, 0xCF, 0xF2, 0xE4, 0xCF,
    0x72, 0xCE, 0xF9, 0xD6, 0x79, 0xDF, 0xFA, 0xD6, 0xCF, 0x7A, 0xAD,
    0xF5, 0xD6, 0xD5, 0x6F, 0xDD, 0xFB, 0xDD, 0x3D, 0x82, 0x49, 0x6F,
    0x6A, 0x8E, 0x37, 0x36, 0xF3, 0xCD, 0xCD, 0xFB, 0xE6, 0xD6, 0x7C,
    0x73, 0xAB, 0xDE, 0xDC, 0xEA, 0x37, 0x77, 0xAF, 0x37, 0x77, 0xEF,
    0x37, 0xF7, 0x8C, 0x60, 0x5B, 0x6F, 0xEE, 0x39, 0x6F, 0xEE, 0x9D,
    0x6F, 0xEE, 0xAD, 0x37, 0xF7, 0xDE, 0x37, 0xB7, 0xD7, 0x9B, 0xDB,
    0xFB, 0xCD, 0xED, 0x66, 0xBF, 0xEF, 0x96, 0x1B, 0x82, 0x03, 0x82,
    0x01, 0xC1, 0x03, 0xC1, 0x09, 0xC1, 0xE4, 0x8E, 0x17, 0x82, 0x0B,
    0x82, 0x9B, 0xE7, 0xD6, 0x10, 0x0C, 0x08, 0x1E, 0x08, 0x0E, 0x08,
    0x26, 0x04, 0x2F, 0x04, 0x27, 0x04, 0xEB, 0xCD, 0xDD, 0x0D, 0xC1,
    0x80, 0xE0, 0x86, 0xE0, 0x80, 0x60, 0x42, 0xF0, 0x40, 0x70, 0x42,
    0xB0, 0x20, 0x78, 0x1B, 0x26, 0xFC, 0x4D, 0x7E, 0xF9, 0x2E, 0x58,
    0x00, 0xDC, 0x00, 0x1C, 0x00, 0x0C, 0x1F, 0x09, 0x00, 0x27, 0x00,
    0x0B, 0x80, 0x17, 0x80, 0x0B, 0x80, 0xFB, 0xCD, 0xCD, 0x06, 0x60,
    0x00, 0xF0, 0x00, 0x70, 0x00, 0x30, 0x01, 0x78, 0x01, 0xB8, 0x00,
    0x58, 0x18, 0xD7, 0x00, 0x0C, 0x00, 0x6E, 0x00, 0x0E, 0x00, 0x26,
    0x00, 0xCF, 0x9B, 0xAB, 0x4C, 0xBC, 0xDF, 0xE8, 0x0C, 0x3F, 0x54,
    0x9A, 0xA8, 0xB4, 0x50, 0x69, 0xA1, 0x52, 0xA0, 0x52, 0xA4, 0xE1,
    0x60, 0x2A, 0x2A, 0x25, 0x2A, 0x25, 0x2A, 0x15, 0x2A, 0x15, 0x2A,
    0x15, 0x2A, 0xED, 0x80, 0xDF, 0x81, 0xDF, 0x84, 0x5F, 0xC2, 0xEF,
    0xB2, 0xDD, 0x05, 0xBF, 0x7A, 0x73, 0x6F, 0xC3, 0x2F, 0xE0, 0xB7,
    0x79, 0x01, 0xC7, 0x60, 0xC3, 0xC9, 0x5C, 0x2E, 0x01, 0x21, 0x2E,
    0x4D, 0x5C, 0x5A, 0xB8, 0xB4, 0x70, 0x69, 0xE1, 0x52, 0xE0, 0x52,
    0xE0, 0x52, 0xE2, 0x52, 0xE2, 0x52, 0xE2, 0x52, 0xE1, 0x52, 0xE1,
    0x52, 0xE1, 0xD2, 0x5E, 0x20, 0xDC, 0x20, 0x1C, 0x20, 0x34, 0xFA,
    0xC7, 0x37, 0x06, 0x84, 0x54, 0xFF, 0x52, 0xFD, 0xA6, 0xFA, 0x4D,
    0xF5, 0x9B, 0xEA, 0x63, 0x13, 0x32, 0xE1, 0xD2, 0xC4, 0xA5, 0x89,
    0x4B, 0x0B, 0x97, 0x16, 0x2E, 0x2D, 0x5C, 0x0A, 0x5C, 0x0A, 0x5C,
    0x0A, 0x5C, 0x4A, 0x5C, 0x4A, 0x5C, 0x2A, 0x5C, 0x2A, 0x5C, 0x2A,
    0x5C, 0xDA, 0x13, 0x80, 0x15, 0x04, 0x11, 0x80, 0x34, 0xFF, 0x10,
    0xFD, 0x4B, 0xF4, 0x2F, 0xD1, 0xBF, 0x44, 0xBF, 0x89, 0x7E, 0x13,
    0xFD, 0x26, 0xFA, 0xE8, 0xF4, 0xDF, 0x87, 0x89, 0x20, 0x02, 0x10,
    0x99, 0xA6, 0xDF, 0x25, 0x64, 0x5A, 0xC8, 0x14, 0xC8, 0x14, 0xC8,
    0x14, 0xC8, 0x94, 0xC8, 0x94, 0xC8, 0x94, 0xC8, 0x54, 0xC8, 0x54,
    0xC8, 0xB4, 0x71, 0x69, 0x27, 0x00, 0x2F, 0x00, 0x49, 0xFE, 0xA1,
    0xF9, 0x87, 0xE8, 0x5F, 0xA2, 0x7F, 0x89, 0x7E, 0x13, 0xFD, 0x26,
    0xFA, 0x4D, 0xF4, 0xD9, 0xC9, 0xA4, 0x16, 0x04, 0x11, 0x7E, 0x98,
    0x34, 0x31, 0x69, 0x61, 0xD2, 0xC2, 0xA4, 0xC0, 0xA4, 0xC0, 0xA4,
    0x38, 0x4E, 0x85, 0x1F, 0x26, 0x25, 0x26, 0x15, 0x26, 0x15, 0x26,
    0x15, 0x26, 0x6D, 0xCE, 0x4F, 0x9B, 0xF3, 0xD3, 0x19, 0x1E, 0xDB,
    0xE0, 0x47, 0xF4, 0x2F, 0xD1, 0xBF, 0x44, 0xFF, 0x12, 0xFD, 0x26,
    0xFA, 0x4D, 0xF4, 0xBF, 0x83, 0xE8, 0x0B, 0xC3, 0x33, 0xE4, 0x12,
    0x10, 0xE2, 0xD2, 0xC4, 0xA5, 0x85, 0x4B, 0x0B, 0x97, 0x16, 0x2E,
    0x05, 0x2E, 0x05, 0x2E, 0x25, 0x2E, 0x25, 0x2E, 0x25, 0x2E, 0x15,
    0x2E, 0x15, 0x2E, 0x15, 0x2E, 0x6D, 0x0E, 0x50, 0x9B, 0x03, 0xD4,
    0xE6, 0x00, 0x75, 0x6C, 0x3E, 0xD1, 0xBF, 0x44, 0xFF, 0x12, 0xFD,
    0x4B, 0xF4, 0x9B, 0xE8, 0x37, 0xD1, 0x6F, 0xA2, 0x8F, 0x4D, 0xC8,
    0x84, 0x4B, 0x13, 0x97, 0x26, 0x2E, 0xAD, 0x61, 0x55, 0xB9, 0x21,
    0x2E, 0x05, 0x2E, 0x05, 0x2E, 0x05, 0x2E, 0x25, 0x2E, 0x25, 0x2E,
    0x15, 0x2E, 0x15, 0x2E, 0x15, 0x2E, 0x6D, 0x0E, 0x50, 0x9B, 0x03,
    0xD4, 0xE6, 0x00, 0x75, 0x48, 0xFE, 0xA1, 0xF9, 0x87, 0xE8, 0x5F,
    0xA2, 0x7F, 0x89, 0x7E, 0x13, 0xFD, 0x26, 0xFA, 0x4D, 0xF4, 0xD5,
    0xC9, 0xB7, 0x9A, 0x20, 0x02, 0x10, 0x99, 0xA6, 0x9F, 0x25, 0x64,
    0x5A, 0xC8, 0x14, 0xC8, 0x14, 0xC8, 0x14, 0xC8, 0x94, 0xC8, 0x94,
    0xC8, 0x94, 0xC8, 0x54, 0xC8, 0x54, 0xC8, 0xB4, 0x71, 0x69, 0x73,
    0x82, 0xDA, 0x9C, 0xA0, 0x0E, 0xC9, 0x3F, 0x65, 0xB3, 0xD8, 0x2E,
    0xD1, 0xBF, 0x44, 0xFF, 0x12, 0xFD, 0x26, 0xFA, 0xFD, 0x1D, 0xFD,
    0xBF, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0x63, 0x60, 0xE7, 0x13, 0x95,
    0x51, 0xD6, 0x32, 0xB4, 0xB4, 0x73, 0xF7, 0x09, 0x8D, 0x4A, 0xCE,
    0x28, 0x2A, 0xAD, 0x69, 0xEF, 0x9B, 0x38, 0x63, 0xF1, 0xEA, 0x35,
    0x5B, 0xF7, 0x1D, 0x3F, 0x71, 0xF1, 0xD6, 0x93, 0xC7, 0xAF, 0x3E,
    0xFE, 0x00, 0xAA, 0x91, 0x95, 0x52, 0xD6, 0x30, 0x04, 0xAA, 0x09,
    0x0B, 0x8C, 0x48, 0xCE, 0x02, 0xAA, 0xE9, 0xEF, 0x98, 0x38, 0x6B,
    0x31, 0x50, 0xCD, 0x89, 0xF3, 0xC7, 0xEE, 0x5E, 0x79, 0xFD, 0xE8,
    0xE7, 0xC7, 0x6F, 0xFC, 0x2C, 0xB2, 0x42, 0xDA, 0x0A, 0x56, 0xB6,
    0x26, 0xFE, 0x6E, 0x91, 0x01, 0xD9, 0xC9, 0x29, 0xB5, 0x65, 0xFD,
    0x0D, 0x33, 0x27, 0xAD, 0x59, 0xBD, 0x68, 0x27, 0x00, 0xDA, 0xE7,
    0x91, 0xFD
};

interior i8*
_zlib_alienum_originalis (
    Piscina* piscina,
        i32* mensura)
{
     i8* d;
    i32  n;
    i32  i;

    d = (i8*)piscina_allocare(piscina, (memoriae_index)(IV * M));
    n = ZEPHYRUM;
    per (i = ZEPHYRUM; i < (i32)CCC; i++)
    {
        n += (i32)sprintf((character*)d + n, "rhubarb %u ",
            (insignatus integer)((i * (i32)XXXVII) % (i32)MIX));
    }
    per (i = ZEPHYRUM; i < (i32)C; i++)
    {
        d[n + i] = (i8)(((i * (i32)VII) ^ (i >> III)) & 0xFF);
    }
    *mensura = n + (i32)C;
    redde d;
}

interior vacuum
_zlib_alienum_probare (
    CredoContextus* c)
{
     FlaturaStatus  status;
    FlaturaFructus  fructus;
                i8* originalis;
                i8* destinatio;
               i32  n;
               i32  scripta;
               i32  consumpta;

    originalis = _zlib_alienum_originalis(c->piscina, &n);
    CREDO_AEQUALIS_I32(n, (i32)MMMDCLXIX);
    destinatio = (i8*)piscina_allocare(c->piscina, (memoriae_index)n);
    status = flatura_zlib_inflare_in(zlib_alienum,
        (i32)magnitudo(zlib_alienum), destinatio, n, &scripta,
        &consumpta, c->piscina);
    CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_OK);
    CREDO_AEQUALIS_I32(scripta, n);
    CREDO_AEQUALIS_I32(consumpta, (i32)magnitudo(zlib_alienum));
    CREDO_VERUM(memcmp(destinatio, originalis, (size_t)n) == ZEPHYRUM);

    /* flatura_inflare eundem fluxum deflate (sine caput et cauda) */
    fructus = flatura_inflare(zlib_alienum + II,
        (i32)magnitudo(zlib_alienum) - (i32)VI, c->piscina);
    CREDO_AEQUALIS_I32((i32)fructus.status, (i32)FLATURA_STATUS_OK);
    CREDO_AEQUALIS_I32(fructus.mensura, n);
    CREDO_NECESSE_NON_NIHIL(fructus.datum);
    CREDO_VERUM(memcmp(fructus.datum, originalis, (size_t)n)
        == ZEPHYRUM);
}

interior vacuum
_zlib_limes_probare (
    CredoContextus* c)
{
    FlaturaCompressioNivellus  gradus[II];
                           i8* originalis;
                           i8* destinatio;
                          i32  n;
                          i32  k;

    gradus[0]   = FLATURA_COMPRESSIO_NULLA;
    gradus[1]   = FLATURA_COMPRESSIO_ORDINARIA;
    n           = (i32)V * (i32)M;
    originalis  = _zlib_originalis(c->piscina, n);
    destinatio = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(n + I));
    CREDO_NECESSE_NON_NIHIL(destinatio);

    per (k = ZEPHYRUM; k < (i32)II; k++)
    {
        FlaturaFructus  deflata;
         FlaturaStatus  status;
                    i8* fluxus;
                   i32  mensura_fluxus;
                   i32  scripta;
                   i32  consumpta;
                   i32  sectio;

        deflata = flatura_deflare(originalis, n, gradus[k],
            c->piscina);
        CREDO_NECESSE(deflata.status == FLATURA_STATUS_OK);
        fluxus = _zlib_involvere(c->piscina, deflata.datum,
            deflata.mensura, originalis, n, ZEPHYRUM, &mensura_fluxus);

        /* capacitas uno octeto brevior: NIMIS, canarius intactus */
        destinatio[n - I] = (i8)0xA5;
        status = flatura_zlib_inflare_in(fluxus, mensura_fluxus,
            destinatio, n - I, &scripta, &consumpta, c->piscina);
        CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_NIMIS);
        CREDO_AEQUALIS_I32((i32)destinatio[n - I], 0xA5);
        CREDO_VERUM(scripta <= n - I);

        /* capacitas exacta: OK, canarius post finem intactus */
        destinatio[n] = (i8)0x5A;
        status = flatura_zlib_inflare_in(fluxus, mensura_fluxus,
            destinatio, n, &scripta, &consumpta, c->piscina);
        CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_OK);
        CREDO_AEQUALIS_I32((i32)destinatio[n], 0x5A);

        /* truncatus: in medio deflate, in cauda Adler, caput solum */
        per (sectio = ZEPHYRUM; sectio < (i32)IV; sectio++)
        {
            i32 longitudo;

            commutatio (sectio)
            {
                casus 0:  longitudo = mensura_fluxus / II; frange;
                casus 1:  longitudo = mensura_fluxus - I;  frange;
                casus 2:  longitudo = mensura_fluxus - IV; frange;
                ordinarius: longitudo = I;                frange;
            }
            status = flatura_zlib_inflare_in(fluxus, longitudo,
                destinatio, n, &scripta, &consumpta, c->piscina);
            CREDO_AEQUALIS_I32((i32)status,
                (i32)FLATURA_STATUS_INCOMPLETUS);
        }
    }
}

interior vacuum
_zlib_capitis_probare (
    CredoContextus* c)
{
    FlaturaFructus  deflata;
     FlaturaStatus  status;
                i8* originalis;
                i8* destinatio;
                i8* fluxus;
               i32  n;
               i32  mensura_fluxus;
               i32  scripta;
               i32  consumpta;

    n           = (i32)D;
    originalis  = _zlib_originalis(c->piscina, n);
    destinatio  = (i8*)piscina_allocare(c->piscina, (memoriae_index)n);
    deflata = flatura_deflare(originalis, n,
        FLATURA_COMPRESSIO_ORDINARIA, c->piscina);
    CREDO_NECESSE(deflata.status == FLATURA_STATUS_OK);
    fluxus = _zlib_involvere(c->piscina, deflata.datum, deflata.mensura,
        originalis, n, ZEPHYRUM, &mensura_fluxus);

    /* CM = VII (77 09: FCHECK rectum pro 0x77) */
    fluxus[0] = (i8)0x77;
    fluxus[1] = (i8)0x09;
    status = flatura_zlib_inflare_in(fluxus, mensura_fluxus, destinatio,
        n, &scripta, &consumpta, c->piscina);
    CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_ZLIB_FRACTA);

    /* CINFO VIII (fenestra 64K, illicita; 88 1C FCHECK rectum) */
    fluxus[0] = (i8)0x88;
    fluxus[1] = (i8)0x1C;
    status = flatura_zlib_inflare_in(fluxus, mensura_fluxus, destinatio,
        n, &scripta, &consumpta, c->piscina);
    CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_ZLIB_FRACTA);

    /* FCHECK malum */
    fluxus[0] = (i8)0x78;
    fluxus[1] = (i8)0x02;
    status = flatura_zlib_inflare_in(fluxus, mensura_fluxus, destinatio,
        n, &scripta, &consumpta, c->piscina);
    CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_ZLIB_FRACTA);

    /* FDICT (78 20: FCHECK rectum, dictionarium praepositum) */
    fluxus[1] = (i8)0x20;
    status = flatura_zlib_inflare_in(fluxus, mensura_fluxus, destinatio,
        n, &scripta, &consumpta, c->piscina);
    CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_ZLIB_FRACTA);

    /* caput rectum, unus bitus caudae Adler versus */
    fluxus[1] = (i8)0x01;
    fluxus[mensura_fluxus - I] = (i8)(fluxus[mensura_fluxus - I]
        ^ 0x10);
    status = flatura_zlib_inflare_in(fluxus, mensura_fluxus, destinatio,
        n, &scripta, &consumpta, c->piscina);
    CREDO_AEQUALIS_I32((i32)status, (i32)FLATURA_STATUS_ADLER_FRACTA);

    /* nuntia statuum novorum: propria, non "Error ignotus" */
    CREDO_VERUM(strcmp(flatura_status_nuntium(FLATURA_STATUS_NIMIS),
        "Error ignotus") != ZEPHYRUM);
    CREDO_VERUM(strcmp(flatura_status_nuntium(
        FLATURA_STATUS_ZLIB_FRACTA), "Error ignotus") != ZEPHYRUM);
    CREDO_VERUM(strcmp(flatura_status_nuntium(
        FLATURA_STATUS_ADLER_FRACTA), "Error ignotus") != ZEPHYRUM);
}

interior vacuum
_adler_probare (
    CredoContextus* c)
{
     i8* magnus;
    i32  n;

    CREDO_AEQUALIS_I32(flatura_adler32((constans i8*)"Wikipedia", IX),
        (i32)0x11E60398);
    CREDO_AEQUALIS_I32(flatura_adler32((constans i8*)"", ZEPHYRUM), I);

    /* MiB octetorum 0xFF: summae maximae, regula blocorum probata */
    n       = (i32)MXXIV * (i32)MXXIV;
    magnus  = (i8*)piscina_allocare(c->piscina, (memoriae_index)n);
    CREDO_NECESSE_NON_NIHIL(magnus);
    memset(magnus, 0xFF, (size_t)n);
    CREDO_AEQUALIS_I32(flatura_adler32(magnus, n),
        _adler_lentus(magnus, n));
    /* et longitudo non multiplex blocorum */
    CREDO_AEQUALIS_I32(flatura_adler32(magnus, 5553),
        _adler_lentus(magnus, 5553));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "CRC-32 vector", _sectio_prima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "CRC-32 vacuus", _sectio_secunda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "CRC-32 incrementalis", _sectio_tertia, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "round-trip parvus", _sectio_quarta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "round-trip magnus", _sectio_quinta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "stored block (sine compressione)", _sectio_sexta, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "datum vacuus", _sectio_septima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gzip round-trip", _sectio_octava, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gzip CRC invalidus", _sectio_nona, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nullum argumenta", _sectio_decima, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status nuntia", _sectio_decima_prima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "maxima magnitudo", _sectio_decima_secunda, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "compressio repetitiva", _sectio_decima_tertia, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "truncatio = INCOMPLETUS", _sectio_fluxus_brevis, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "zlib reditus", _zlib_reditus_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "zlib alienum (Huffman dynamicus, repositus post Huffman)",
        _zlib_alienum_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "zlib limes", _zlib_limes_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "zlib caput et cauda", _zlib_capitis_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "adler-32", _adler_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("flatura", SECTIONES);
}
