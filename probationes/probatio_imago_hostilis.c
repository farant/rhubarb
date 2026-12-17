/* probatio_imago_hostilis.c - decodificatores imaginum domus contra
 * data hostilia, et memoria eorum mensurata (imago T10)
 *
 * VERRITIO (spec V.3): fixa parva cuiusque generis (JPEG sequentialis,
 * progressivus, cum RST, griseus, scansionibus separatis; PNG cuiusque
 * generis coloris) truncantur ad omnem longitudinem et corrumpuntur ad
 * omnem positum (0x00, 0xFF, ^0x01, ^0x80). Deinde mutationes
 * fortuitae seminibus fixis (sors). Fructus aut imago valida aut
 * status typatus est; numquam ruina, numquam gyrus sine fine.
 *
 * CUSTODIA: datum ad finem regionis ponitur cui regio NON MAPPATA
 * sequitur (mmap duplex, dimidium posterius munmap - receptum
 * probatio_tls13_nuntii). Lectio unius octeti ultra datum + mensura =
 * SIGSEGV, quem CREDO_NON_PENDET (exitus non normalis) videt. Canarium
 * post datum scripturam solam caperet; decodificatores datum constans
 * accipiunt, ergo periculum est LECTIO.
 *
 * FILIUS: verritio tota unius fixi in filio furcato currit (furca una
 * per verritionem, non per praefixum). Fructus invalidus in filio ->
 * nuntius (positus, valor) et abort(): parens SIGABRT videt.
 *
 * MENDACIA ET MEMORIA (spec II.4, V.3, V.4): caput quod mentitur ante
 * allocationem recusatur; summa apex piscinae pro JPEG 'plano'
 * (tabulae Annex K, AC nulli, continuus per quadrum gradatim) ad
 * 4032x3024 et 8064x6048 contra formulas spec II.4 hic computatas.
 * Planum in probatione scribitur: nullum fixum 48 MP in repositorio.
 */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "flatura.h"
#include "sors.h"
#include "imago_forma.h"
#include "imago_jpeg.h"
#include "imago_png_lector.h"
#include "memoria_custodita.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VIA_JPEG "probationes/fixa/imago_jpeg/"
#define VIA_PNG  "probationes/fixa/imago_png/"

/* LXIV KiB: multiplex paginae (4 et 16 KiB), maior omni fixo */
#define CUSTODIA_SPATIUM (LXIV * MXXIV)

/* mutationes per formam (spec V.3: longitudo fixa) */
#define MUTATIONES 20000

/* semina mutationum: mutatio n = sors_derivare(radix, n); fractura
 * numerum n imprimit, ergo una mutatio sola iterari potest */
#define SEMEN_JPEG 0x4A504547
#define SEMEN_PNG  0x504E4720

/* limes vocantis in verritione: memoria cuiusque conatus finita
 * (limes durus suas sectiones habet) */
#define VERRITIO_PIXELA (I << XXIV)

/* terminus filii verritionis unius fixi (gyrus sine fine = SIGKILL) */
#define MORA_VERRITIONIS 60000

hic_manens constans character* constans FIXA_JPEG[] = {
    "gradus_2x2_q50",        /* sequentialis 4:2:0 */
    "gradus_2x2_prog",       /* progressivus */
    "gradus_2x2_q50_r1",     /* RST */
    "gradus_gray_q50",       /* griseus */
    "gradus_sa",             /* approximatio successiva */
    "gradus_separatus_r7b",  /* scansiones separatae, RST per quadra */
    "gradus_2x2_prog_r1"     /* progressivus cum RST */
};
#define FIXA_JPEG_NUMERUS VII

hic_manens constans character* constans FIXA_PNG[] = {
    "g2",       /* genus 0, sub octeto */
    "rgb16",    /* genus 2, XVI bit */
    "p8_trns",  /* genus 3 cum tRNS */
    "ga8",      /* genus 4 */
    "rgba8_i"   /* genus 6, Adam7 */
};
#define FIXA_PNG_NUMERUS V


/* ==================================================
 * Auxilia
 * ================================================== */

interior chorda
_legere (
         CredoContextus* c,
     constans character* via_directorii,
     constans character* titulus,
     constans character* suffixum)
{
    character via[CCLVI];

    sprintf(via, "%s%s%s", via_directorii, titulus, suffixum);
    redde filum_legere_totum(via, c->piscina);
}

/* n octetos ad finem regionis custoditae ponere; initium redditur */
interior i8*
_in_custodia (
             i8* custodia,
    constans i8* fons,
            i32  n)
{
    i8* initium = custodia + CUSTODIA_SPATIUM - n;

    memcpy(initium, fons, (size_t)n);
    redde initium;
}

/* CRC omnium fragmentorum PNG reficere (post mutationem), ut logica
 * post CRC quoque verratur; fragmentum longitudine mala = finis */
interior vacuum
_crc_reficere (
     i8* datum,
    i32  n)
{
    i32 positus = VIII;

    dum (positus + XII <= n)
    {
        i32 longitudo = ((i32)datum[positus] << XXIV)
            | ((i32)datum[positus + I] << XVI)
            | ((i32)datum[positus + II] << VIII)
            | (i32)datum[positus + III];
        i32 crc;

        si (longitudo > n - positus - XII)
        {
            redde;
        }
        crc = flatura_crc32(datum + positus + IV, longitudo + IV);
        datum[positus + VIII + longitudo] = (i8)(crc >> XXIV);
        datum[positus + VIII + longitudo + I] = (i8)(crc >> XVI);
        datum[positus + VIII + longitudo + II] = (i8)(crc >> VIII);
        datum[positus + VIII + longitudo + III] = (i8)crc;
        positus += longitudo + XII;
    }
}

/* fructus licitus: status typatus, relatio concors, imago tota aut
 * nulla (spec VI: imago partialis numquam) */
interior b32
_fructus_licitus (
              ImagoStatus  status,
           constans Imago* imago,
    constans ImagoRelatio* relatio)
{
    si (   (i32)status > (i32)IMAGO_STATUS_FILUM
        || status != relatio->status)
    {
        redde FALSUM;
    }
    si (status != IMAGO_STATUS_BENE)
    {
        redde imago->pixela == NIHIL;
    }
    redde imago->pixela != NIHIL && imago->latitudo > 0
        && imago->altitudo > 0 && imago->latitudo == relatio->latitudo
        && imago->altitudo == relatio->altitudo;
}

interior ImagoStatus
_decodere (
                 b32  png,
        constans i8*  datum,
                i32   n,
                i32   scala,
            Piscina*  piscina,
              Imago*  imago,
       ImagoRelatio*  relatio)
{
    ImagoOptiones optiones;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    memset(relatio, ZEPHYRUM, magnitudo(*relatio));
    optiones.scala          = scala;
    optiones.pixela_maxima  = VERRITIO_PIXELA;
    si (png)
    {
        redde imago_png_lector_decodere(datum, n, &optiones, piscina,
            imago, relatio);
    }
    redde imago_jpeg_decodere(datum, n, &optiones, piscina, imago,
        relatio);
}

interior vacuum
_fractura (
    constans character* genus,
    constans character* titulus,
                   i32  positus,
                   i32  valor,
           ImagoStatus  status)
{
    imprimere("  FRACTURA %s %s: positus %u valor %u status %u\n",
        genus,
        titulus, (insignatus integer)positus, (insignatus integer)valor,
        (insignatus integer)status);
    fflush(stdout);
    abort();
}


/* ==================================================
 * Verritio (in filio)
 * ================================================== */

nomen enumeratio {
    VERRITIO_TRUNCATIO = 0,
    VERRITIO_CORRUPTIO,
    VERRITIO_CORRUPTIO_CRC
} GenusVerritionis;

hic_manens constans i32 CORRUPTIO_GENERA = IV;

interior i8
_corrumpere (
     i8 octetus,
    i32 genus)
{
    commutatio (genus)
    {
        casus 0:  redde 0x00;
        casus I:  redde 0xFF;
        casus II: redde (i8)(octetus ^ 0x01);
        ordinarius: redde (i8)(octetus ^ 0x80);
    }
}

interior vacuum
_verrere (
                   chorda  integrum,
                      b32  png,
         GenusVerritionis  genus,
      constans character*  titulus)
{
         Piscina* piscina   = piscina_generare_dynamicum("verritio",
                                  LXIV * MXXIV);
               i8* custodia  =
                                  memoria_custodita_creare(
                                      CUSTODIA_SPATIUM);
     ImagoRelatio relatio;
            Imago imago;
      ImagoStatus status;
              i32 n         = (i32)integrum.mensura;
              i32 k;
              i32 g;
              i32 imagines  = 0;
              i32 conatus   = 0;

    si (piscina == NIHIL || custodia == NIHIL || n > CUSTODIA_SPATIUM)
    {
        _fractura("praeparatio", titulus, 0, 0, IMAGO_STATUS_MEMORIA);
    }
    per (k = 0; k < n; k++)
    {
        per (g = 0; g < (genus == VERRITIO_TRUNCATIO ? I
            : CORRUPTIO_GENERA); g++)
        {
             i8* datum;
            i32  longitudo = genus == VERRITIO_TRUNCATIO ? k : n;

            datum = _in_custodia(custodia, integrum.datum, longitudo);
            si (genus != VERRITIO_TRUNCATIO)
            {
                datum[k] = _corrumpere(datum[k], g);
                si (genus == VERRITIO_CORRUPTIO_CRC)
                {
                    _crc_reficere(datum, longitudo);
                }
            }
            status = _decodere(png, datum, longitudo, I, piscina,
                &imago,
                &relatio);
            si (!_fructus_licitus(status, &imago, &relatio))
            {
                _fractura(genus == VERRITIO_TRUNCATIO ? "truncatio"
                    : "corruptio", titulus, k, (i32)g, status);
            }
            imagines += status == IMAGO_STATUS_BENE ? I : 0;
            conatus++;
            piscina_vacare(piscina);
        }
    }
    imprimere("  %-22s %s: %u conatus, %u imagines\n", titulus,
        genus == VERRITIO_TRUNCATIO ? "truncatio"
        : genus == VERRITIO_CORRUPTIO ? "corruptio" : "corruptio+crc",
        (insignatus integer)conatus, (insignatus integer)imagines);
    /* filius per _exit finit: buffra stdout aliter perduntur */
    fflush(stdout);
    memoria_custodita_destruere(custodia, CUSTODIA_SPATIUM);
    piscina_destruere(piscina);
}

interior vacuum
_mutare (
    constans chorda* fixa,
                i32  numerus,
                b32  png)
{
         Piscina* piscina   = piscina_generare_dynamicum("mutatio",
                                  LXIV * MXXIV);
               i8* custodia  =
                                  memoria_custodita_creare(
                                      CUSTODIA_SPATIUM);
             Sors radix;
     ImagoRelatio relatio;
            Imago imago;
      ImagoStatus status;
              i32 i;
              i32 imagines  = 0;

    si (piscina == NIHIL || custodia == NIHIL)
    {
        _fractura("praeparatio", "mutatio", 0, 0, IMAGO_STATUS_MEMORIA);
    }
    sors_seminare(&radix, png ? SEMEN_PNG : SEMEN_JPEG, 0);
    per (i = 0; i < MUTATIONES; i++)
    {
        Sors  s      = sors_derivare(&radix, (i64)i);
         i32  f      = sors_intra(&s, numerus);
         i32  n      = (i32)fixa[f].mensura;
         i32  ictus  = I + sors_intra(&s, VIII);
         i32  scala  = png ? I : (I << sors_intra(&s, IV));
         i32  m;
          i8* datum;

        si (sors_intra(&s, IV) == 0)
        {
            n = I + sors_intra(&s, n);
        }
        datum = _in_custodia(custodia, fixa[f].datum, n);
        per (m = 0; m < ictus; m++)
        {
            i32 positus = sors_intra(&s, n);

            commutatio (sors_intra(&s, IV))
            {
                casus 0:
                    datum[positus] = (i8)sors_intra(&s, CCLVI);
                    frange;
                casus I:
                    datum[positus] = (i8)(datum[positus]
                        ^ (I << sors_intra(&s, VIII)));
                    frange;
                casus II:
                    datum[positus] = 0xFF;
                    frange;
                ordinarius:
                    datum[positus] = 0x00;
                    frange;
            }
        }
        si (png && sors_intra(&s, II) == 0)
        {
            _crc_reficere(datum, n);
        }
        status = _decodere(png, datum, n, scala, piscina, &imago,
            &relatio);
        si (!_fructus_licitus(status, &imago, &relatio))
        {
            imprimere("  mutatio %u (semen 0x%X, fixum %u)\n",
                (insignatus integer)i,
                (insignatus integer)(png ? SEMEN_PNG : SEMEN_JPEG),
                (insignatus integer)f);
            _fractura("mutatio", png ? "png" : "jpeg", i, 0, status);
        }
        imagines += status == IMAGO_STATUS_BENE ? I : 0;
        piscina_vacare(piscina);
    }
    imprimere("  mutationes %s: %u (semen 0x%X), %u imagines\n",
        png ? "png" : "jpeg", (insignatus integer)MUTATIONES,
        (insignatus integer)(png ? SEMEN_PNG : SEMEN_JPEG),
        (insignatus integer)imagines);
    /* filius per _exit finit: buffra stdout aliter perduntur */
    fflush(stdout);
    memoria_custodita_destruere(custodia, CUSTODIA_SPATIUM);
    piscina_destruere(piscina);
}


/* ==================================================
 * JPEG planum: tabulae Annex K, AC nulli, continuus per quadrum
 * ================================================== */

hic_manens constans i8 K_DC_LUCIS_BITS[XVI] = {
    0, 1, 5, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 };
hic_manens constans i8 K_DC_CHROMA_BITS[XVI] = {
    0, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 };
hic_manens constans i8 K_DC_VALORES[XII] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
/* AC: solum symbolum 0x00 (EOB) adhibetur; tabula tamen tota scribitur
 * ut Annex K (codices EOB: lucis 1010, chromae 00) */
hic_manens constans i8 K_AC_LUCIS_BITS[XVI] = {
    0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 0x7D };
hic_manens constans i8 K_AC_CHROMA_BITS[XVI] = {
    0, 2, 1, 2, 4, 4, 3, 4, 7, 5, 4, 4, 0, 1, 2, 0x77 };
hic_manens constans i8 K_AC_LUCIS_VALORES[CLXII] = {
    0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12, 0x21, 0x31, 0x41,
    0x06, 0x13, 0x51, 0x61, 0x07, 0x22, 0x71, 0x14, 0x32, 0x81, 0x91,
    0xA1, 0x08, 0x23, 0x42, 0xB1, 0xC1, 0x15, 0x52, 0xD1, 0xF0, 0x24,
    0x33, 0x62, 0x72, 0x82, 0x09, 0x0A, 0x16, 0x17, 0x18, 0x19, 0x1A,
    0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x53,
    0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x63, 0x64, 0x65, 0x66,
    0x67, 0x68, 0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
    0x7A, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A, 0x92, 0x93,
    0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3, 0xA4, 0xA5,
    0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
    0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9,
    0xCA, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xE1,
    0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF1, 0xF2,
    0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA };
hic_manens constans i8 K_AC_CHROMA_VALORES[CLXII] = {
    0x00, 0x01, 0x02, 0x03, 0x11, 0x04, 0x05, 0x21, 0x31, 0x06, 0x12,
    0x41, 0x51, 0x07, 0x61, 0x71, 0x13, 0x22, 0x32, 0x81, 0x08, 0x14,
    0x42, 0x91, 0xA1, 0xB1, 0xC1, 0x09, 0x23, 0x33, 0x52, 0xF0, 0x15,
    0x62, 0x72, 0xD1, 0x0A, 0x16, 0x24, 0x34, 0xE1, 0x25, 0xF1, 0x17,
    0x18, 0x19, 0x1A, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x35, 0x36, 0x37,
    0x38, 0x39, 0x3A, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A,
    0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x63, 0x64, 0x65,
    0x66, 0x67, 0x68, 0x69, 0x6A, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78,
    0x79, 0x7A, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8A,
    0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0xA2, 0xA3,
    0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xB2, 0xB3, 0xB4, 0xB5,
    0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7,
    0xC8, 0xC9, 0xCA, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9,
    0xDA, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9, 0xEA, 0xF2,
    0xF3, 0xF4, 0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA };

nomen structura {
     i8* datum;
    i32  positus;
    i32  capacitas;
    i32  acervus;
    i32  bits;
} ScriptorBitorum;

nomen structura {
    i32 codex[CCLVI];
    i32 longitudo[CCLVI];
} CodicesHuffman;

interior vacuum
_octetum_scribere (
    ScriptorBitorum* s,
                 i8  octetus)
{
    si (s->positus < s->capacitas)
    {
        s->datum[s->positus] = octetus;
    }
    s->positus++;
}

interior vacuum
_bits_scribere (
    ScriptorBitorum* s,
                i32  codex,
                i32  longitudo)
{
    s->acervus  = (s->acervus << longitudo)
        | (codex & (((i32)I << longitudo) - I));
    s->bits    += longitudo;
    dum (s->bits >= VIII)
    {
        i8 octetus = (i8)(s->acervus >> (s->bits - VIII));

        _octetum_scribere(s, octetus);
        si (octetus == 0xFF)
        {
            _octetum_scribere(s, 0x00);
        }
        s->bits     -= VIII;
        s->acervus  &= ((i32)I << s->bits) - I;
    }
}

/* finis fluxus: bits I usque ad octetum (F.1.2.3) */
interior vacuum
_bits_complere (
    ScriptorBitorum* s)
{
    si (s->bits > 0)
    {
        _bits_scribere(s, ((i32)I << (VIII - s->bits)) - I,
            VIII - s->bits);
    }
}

/* codices canonici ex BITS (C.2) */
interior vacuum
_codices_construere (
       constans i8* bits,
       constans i8* valores,
    CodicesHuffman* codices)
{
    i32 codex  = 0;
    i32 k      = 0;
    i32 l;
    i32 m;

    memset(codices, ZEPHYRUM, magnitudo(*codices));
    per (l = 0; l < XVI; l++)
    {
        per (m = 0; m < (i32)bits[l]; m++)
        {
            i32 symbolum = (i32)valores[k];

            codices->codex[symbolum]      = codex;
            codices->longitudo[symbolum]  = l + I;
            codex++;
            k++;
        }
        codex <<= I;
    }
}

/* differentia continui: categoria (Huffman) deinde bits (F.1.2.1) */
interior vacuum
_continuum_scribere (
             ScriptorBitorum* s,
     constans CodicesHuffman* dc,
                         s32  differentia)
{
    s32 magnitudo_absoluta = differentia < 0 ? -differentia
        : differentia;
    i32 categoria = 0;

    dum (magnitudo_absoluta > 0)
    {
        categoria++;
        magnitudo_absoluta >>= I;
    }
    _bits_scribere(s, dc->codex[categoria], dc->longitudo[categoria]);
    si (categoria > 0)
    {
        s32 v = differentia < 0 ? differentia - I : differentia;

        _bits_scribere(s, (i32)v, categoria);
    }
}

/* valor quadri (columna, versus) lucis: continuus = pixelum - CXXVIII
 * (quantizatio VIII: islow continuum solum ut valorem ipsum reddit) */
interior s32
_plani_valor (
    i32 columna,
    i32 versus)
{
    redde ((s32)((columna * VII + versus * XIII) % XLI) - XX) * III;
}

interior vacuum
_duo_scribere (
    ScriptorBitorum* s,
                i32  valor)
{
    _octetum_scribere(s, (i8)(valor >> VIII));
    _octetum_scribere(s, (i8)valor);
}

interior vacuum
_tabulam_huffman_scribere (
    ScriptorBitorum* s,
                i32  classis_sedes,
        constans i8* bits,
        constans i8* valores,
                i32  numerus)
{
    i32 k;

    _octetum_scribere(s, (i8)classis_sedes);
    per (k = 0; k < XVI; k++)
    {
        _octetum_scribere(s, bits[k]);
    }
    per (k = 0; k < numerus; k++)
    {
        _octetum_scribere(s, valores[k]);
    }
}

/*
 * _jpeg_planum_scribere - JPEG validum quavis magnitudine: DQT
 * (quantizatio VIII ubique), SOF0 aut SOF2, DHT, scansio(nes), EOI.
 * subsampulatio: 0 griseum, I 4:4:4, II 4:2:2, IV 4:2:0. Chroma
 * neutra (continuus 0) -> RGB = lux exacte.
 */
interior chorda
_jpeg_planum_scribere (
         i32  latitudo,
         i32  altitudo,
         i32  subsampulatio,
         b32  progressivus,
     Piscina* piscina)
{
    ScriptorBitorum s;
     CodicesHuffman dc_lucis;
     CodicesHuffman dc_chromatis;
     CodicesHuffman ac_lucis;
     CodicesHuffman ac_chromatis;
                i32 componentes = subsampulatio
                    == 0 ? I : III;
               i32 summus_h = subsampulatio >= II ? II : I;
               i32 summus_v = subsampulatio == IV ? II : I;
               i32 mcu_w = (latitudo + VIII * summus_h - I)
                   / (VIII * summus_h);
               i32 mcu_h = (altitudo + VIII * summus_v - I)
                   / (VIII * summus_v);
               i32 quadra = mcu_w * mcu_h * (summus_h * summus_v
                        + (componentes == III ? II : 0));
       i32 k;
       i32 mx;
       i32 my;
       s32 ultimi[III];
    chorda fructus;

    s.capacitas = MMXLVIII + quadra * VI;
    s.datum     = (i8*)piscina_allocare(piscina,
        (memoriae_index)s.capacitas);
    s.positus  = 0;
    s.acervus  = 0;
    s.bits     = 0;
    _codices_construere(K_DC_LUCIS_BITS, K_DC_VALORES, &dc_lucis);
    _codices_construere(K_DC_CHROMA_BITS, K_DC_VALORES, &dc_chromatis);
    _codices_construere(K_AC_LUCIS_BITS, K_AC_LUCIS_VALORES, &ac_lucis);
    _codices_construere(K_AC_CHROMA_BITS, K_AC_CHROMA_VALORES,
        &ac_chromatis);

    _duo_scribere(&s, 0xFFD8);
    /* DQT: tabula 0, VIII ubique */
    _duo_scribere(&s, 0xFFDB);
    _duo_scribere(&s, LXVII);
    _octetum_scribere(&s, 0);
    per (k = 0; k < LXIV; k++)
    {
        _octetum_scribere(&s, VIII);
    }
    /* SOF */
    _duo_scribere(&s, progressivus ? 0xFFC2 : 0xFFC0);
    _duo_scribere(&s, VIII + III * componentes);
    _octetum_scribere(&s, VIII);
    _duo_scribere(&s, altitudo);
    _duo_scribere(&s, latitudo);
    _octetum_scribere(&s, (i8)componentes);
    per (k = 0; k < componentes; k++)
    {
        _octetum_scribere(&s, (i8)(k + I));
        _octetum_scribere(&s, (i8)(k == 0 ? (summus_h << IV) | summus_v
            : 0x11));
        _octetum_scribere(&s, 0);
    }
    /* DHT: quattuor tabulae */
    _duo_scribere(&s, 0xFFC4);
    _duo_scribere(&s, II + (XVII + XII) * II + (XVII + CLXII) * II);
    _tabulam_huffman_scribere(&s, 0x00, K_DC_LUCIS_BITS, K_DC_VALORES,
        XII);
    _tabulam_huffman_scribere(&s, 0x10, K_AC_LUCIS_BITS,
        K_AC_LUCIS_VALORES, CLXII);
    _tabulam_huffman_scribere(&s, 0x01, K_DC_CHROMA_BITS, K_DC_VALORES,
        XII);
    _tabulam_huffman_scribere(&s, 0x11, K_AC_CHROMA_BITS,
        K_AC_CHROMA_VALORES, CLXII);

    /* scansio prima: sequentialis tota, aut progressiva continuorum */
    _duo_scribere(&s, 0xFFDA);
    _duo_scribere(&s, VI + II * componentes);
    _octetum_scribere(&s, (i8)componentes);
    per (k = 0; k < componentes; k++)
    {
        _octetum_scribere(&s, (i8)(k + I));
        _octetum_scribere(&s, (i8)(k == 0 ? 0x00 : 0x11));
    }
    _octetum_scribere(&s, 0);
    _octetum_scribere(&s, progressivus ? 0 : LXIII);
    _octetum_scribere(&s, 0);
    ultimi[0]   = 0;
    ultimi[I]   = 0;
    ultimi[II]  = 0;
    si (componentes == I)
    {
        /* griseum: non intertextum, MCU = quadrum unum */
        i32 quadra_per_versum  = (latitudo + VII) / VIII;
        i32 versus_quadrorum   = (altitudo + VII) / VIII;

        per (my = 0; my < versus_quadrorum; my++)
        {
            per (mx = 0; mx < quadra_per_versum; mx++)
            {
                s32 v = _plani_valor(mx, my);

                _continuum_scribere(&s, &dc_lucis, v - ultimi[0]);
                ultimi[0] = v;
                si (!progressivus)
                {
                    _bits_scribere(&s, ac_lucis.codex[0],
                        ac_lucis.longitudo[0]);
                }
            }
        }
    }
    alioquin
    {
        per (my = 0; my < mcu_h; my++)
        {
            per (mx = 0; mx < mcu_w; mx++)
            {
                i32 h;
                i32 v;

                per (v = 0; v < summus_v; v++)
                {
                    per (h = 0; h < summus_h; h++)
                    {
                        s32 valor = _plani_valor(mx * summus_h + h,
                            my * summus_v + v);

                        _continuum_scribere(&s, &dc_lucis,
                            valor - ultimi[0]);
                        ultimi[0] = valor;
                        si (!progressivus)
                        {
                            _bits_scribere(&s, ac_lucis.codex[0],
                                ac_lucis.longitudo[0]);
                        }
                    }
                }
                per (k = I; k < III; k++)
                {
                    _continuum_scribere(&s, &dc_chromatis, 0);
                    si (!progressivus)
                    {
                        _bits_scribere(&s, ac_chromatis.codex[0],
                            ac_chromatis.longitudo[0]);
                    }
                }
            }
        }
    }
    _bits_complere(&s);

    /* progressivus: scansio AC (1..63) per componentem, EOB per
     * quadrum */
    si (progressivus)
    {
        per (k = 0; k < componentes; k++)
        {
            i32 h = k == 0 ? summus_h : I;
            i32 v = k == 0 ? summus_v : I;
            i32 cw = (latitudo * h + summus_h - I) / summus_h;
            i32 ch = (altitudo * v + summus_v - I) / summus_v;
            i32 quadra_per_versum = (cw + VII) / VIII;
            i32 versus_quadrorum = (ch + VII) / VIII;
            i32 q;
            i32 finis_codex    = k
                == 0 ? ac_lucis.codex[0] : ac_chromatis.codex[0];
            i32 finis_longitudo  = k == 0 ? ac_lucis.longitudo[0]
                : ac_chromatis.longitudo[0];

            _duo_scribere(&s, 0xFFDA);
            _duo_scribere(&s, VIII);
            _octetum_scribere(&s, I);
            _octetum_scribere(&s, (i8)(k + I));
            _octetum_scribere(&s, (i8)(k == 0 ? 0x00 : 0x11));
            _octetum_scribere(&s, I);
            _octetum_scribere(&s, LXIII);
            _octetum_scribere(&s, 0);
            per (q = 0; q < quadra_per_versum * versus_quadrorum; q++)
            {
                _bits_scribere(&s, finis_codex, finis_longitudo);
            }
            _bits_complere(&s);
        }
    }
    _duo_scribere(&s, 0xFFD9);

    fructus.datum    = s.datum;
    fructus.mensura  = s.positus <= s.capacitas ? s.positus : 0;
    redde fructus;
}

/* SOI + SOF0 (latitudo x altitudo, III componentes 4:2:0), nihil
 * aliud */
interior chorda
_jpeg_caput_solum (
         i32  latitudo,
         i32  altitudo,
     Piscina* piscina)
{
    ScriptorBitorum s;
             chorda fructus;
                i32 k;

    s.capacitas  = LXIV;
    s.datum      = (i8*)piscina_allocare(piscina, LXIV);
    s.positus    = 0;
    s.acervus    = 0;
    s.bits       = 0;
    _duo_scribere(&s, 0xFFD8);
    _duo_scribere(&s, 0xFFC0);
    _duo_scribere(&s, XVII);
    _octetum_scribere(&s, VIII);
    _duo_scribere(&s, altitudo);
    _duo_scribere(&s, latitudo);
    _octetum_scribere(&s, III);
    per (k = 0; k < III; k++)
    {
        _octetum_scribere(&s, (i8)(k + I));
        _octetum_scribere(&s, (i8)(k == 0 ? 0x22 : 0x11));
        _octetum_scribere(&s, 0);
    }
    fructus.datum    = s.datum;
    fructus.mensura  = s.positus;
    redde fructus;
}

/* planum veritum: planum parvum (LXIV x LXIV) cuius SOF magnitudinem
 * mentitur, truncatum post primum SOS et XVI octetos entropiae */
interior chorda
_jpeg_mendax (
         i32  latitudo,
         i32  altitudo,
         b32  progressivus,
     Piscina* piscina)
{
    chorda planum = _jpeg_planum_scribere(LXIV, LXIV, IV, progressivus,
        piscina);
    i32 k;

    per (k = 0; k + I < (i32)planum.mensura; k++)
    {
        si (   planum.datum[k] == 0xFF
            && (planum.datum[k + I] == 0xC0
            || planum.datum[k + I] == 0xC2))
        {
            planum.datum[k + V]     = (i8)(altitudo >> VIII);
            planum.datum[k + VI]    = (i8)altitudo;
            planum.datum[k + VII]   = (i8)(latitudo >> VIII);
            planum.datum[k + VIII]  = (i8)latitudo;
        }
        si (planum.datum[k] == 0xFF && planum.datum[k + I] == 0xDA)
        {
            i32 longitudo = ((i32)planum.datum[k + II] << VIII)
                | (i32)planum.datum[k + III];

            planum.mensura = k + II + longitudo + XVI;
            frange;
        }
    }
    redde planum;
}

/* PNG: IHDR (latitudo x altitudo, RGBA8), IDAT zlib parvum, IEND */
interior chorda
_png_mendax (
         i32  latitudo,
         i32  altitudo,
         b32  cum_idat,
     Piscina* piscina)
{
    /* zlib verum (Python zlib.compress de IX zephyris): IX octeti
     * crudi pro imagine quae CDLXXX milia milium poscit */
    hic_manens constans i8 IDAT_PARVUM[] = {
        0x78, 0x9C, 0x63, 0x60, 0x80, 0x02, 0x00, 0x00, 0x09, 0x00,
        0x01 };
     i8* d = (i8*)piscina_allocare(piscina, CXXVIII);
    i32  n = 0;

    memcpy(d, "\x89PNG\r\n\x1a\n", VIII);
    n = VIII;
    /* IHDR */
    d[n] = 0; d[n + I] = 0; d[n + II] = 0; d[n + III] = XIII;
    memcpy(d + n + IV, "IHDR", IV);
    d[n + VIII]   = (i8)(latitudo >> XXIV);
    d[n + IX]     = (i8)(latitudo >> XVI);
    d[n + X]      = (i8)(latitudo >> VIII);
    d[n + XI]     = (i8)latitudo;
    d[n + XII]    = (i8)(altitudo >> XXIV);
    d[n + XIII]   = (i8)(altitudo >> XVI);
    d[n + XIV]    = (i8)(altitudo >> VIII);
    d[n + XV]     = (i8)altitudo;
    d[n + XVI]    = VIII;   /* profunditas */
    d[n + XVII]   = VI;     /* RGBA */
    d[n + XVIII]  = 0;
    d[n + XIX]    = 0;
    d[n + XX]     = 0;
    n             += XXV;
    si (cum_idat)
    {
        d[n] = 0; d[n + I] = 0; d[n + II]  = 0;
        d[n + III]                         = (i8)magnitudo(IDAT_PARVUM);
        memcpy(d + n + IV, "IDAT", IV);
        memcpy(d + n + VIII, IDAT_PARVUM, magnitudo(IDAT_PARVUM));
        n += XII + (i32)magnitudo(IDAT_PARVUM);
    }
    d[n] = 0; d[n + I] = 0; d[n + II] = 0; d[n + III] = 0;
    memcpy(d + n + IV, "IEND", IV);
    n += XII;
    _crc_reficere(d, n);
    {
        chorda fructus;

        fructus.datum    = d;
        fructus.mensura  = n;
        redde fructus;
    }
}

/* PNG 4x4 RGBA cuius IDAT n blocos fixos vacuos habet, deinde blocum
 * repositum cum datis crudis (recensio imago C3: tabulae Huffman olim
 * per blocum ex piscina vocantis, C M blocorum 176 MB) */
interior chorda
_png_bloccorum_multorum (
         i32  n,
     Piscina* piscina)
{
     i8  crudum[LXVIII];
     i8* d;
    i32  capacitas  = C + n / IV + LXVIII;
    i32  k          = 0;
    i32  acervus    = 0;
    i32  bits       = 0;
    i32  i;
    i32  idat;
    i32  adler;

    per (i = 0; i < (i32)LXVIII; i++)
    {
        crudum[i] = (i8)(i % XVII == 0 ? 0 : (i * XXXVII) & 0xFF);
    }
    adler  = flatura_adler32(crudum, LXVIII);
    d      = (i8*)piscina_allocare(piscina, (memoriae_index)capacitas);
    memcpy(d, "\x89PNG\r\n\x1a\n", VIII);
    k     = VIII;
    d[k]  = 0; d[k + I] = 0; d[k + II] = 0; d[k + III] = XIII;
    memcpy(d + k + IV, "IHDR", IV);
    memset(d + k + VIII, 0, XIII);
    d[k + XI]    = IV;
    d[k + XV]    = IV;
    d[k + XVI]   = VIII;
    d[k + XVII]  = VI;
    k            += XXV;
    idat         = k;
    memcpy(d + k + IV, "IDAT", IV);
    k       += VIII;
    d[k++]  = 0x78;
    d[k++]  = 0x01;
    /* blocus fixus vacuus: BFINAL 0, BTYPE 01, EOB (VII zephyri) = X
     * bitus, ab infimo */
    per (i = 0; i < n; i++)
    {
        acervus  |= (i32)II << bits;
        bits     += X;
        dum (bits >= (i32)VIII)
        {
            d[k++]   = (i8)(acervus & 0xFF);
            acervus  >>= VIII;
            bits     -= (i32)VIII;
        }
    }
    /* blocus repositus finalis: BFINAL I, BTYPE 00, ad octetum */
    acervus  |= (i32)I << bits;
    bits     += III;
    dum (bits > 0)
    {
        d[k++]   = (i8)(acervus & 0xFF);
        acervus  >>= VIII;
        bits     = bits > (i32)VIII ? bits - (i32)VIII : 0;
    }
    d[k++] = LXVIII;
    d[k++] = 0;
    d[k++] = (i8)(LXVIII ^ 0xFF);
    d[k++] = 0xFF;
    memcpy(d + k, crudum, LXVIII);
    k              += LXVIII;
    d[k++]         = (i8)(adler >> XXIV);
    d[k++]         = (i8)(adler >> XVI);
    d[k++]         = (i8)(adler >> VIII);
    d[k++]         = (i8)adler;
    i              = k - idat - VIII;
    d[idat]        = (i8)(i >> XXIV);
    d[idat + I]    = (i8)(i >> XVI);
    d[idat + II]   = (i8)(i >> VIII);
    d[idat + III]  = (i8)i;
    k              += IV;
    d[k]           = 0; d[k + I] = 0; d[k + II] = 0; d[k + III] = 0;
    memcpy(d + k + IV, "IEND", IV);
    k += XII;
    _crc_reficere(d, k);
    {
        chorda fructus;

        fructus.datum    = d;
        fructus.mensura  = k;
        redde fructus;
    }
}

/* JPEG griseum 72 x 8 (IX quadra): DQT XVI bitorum, q[0] = 32767, DC
 * quisque +2047 (quadrum IX: 18423). In via brevi IDCT DC x q x 4
 * XXXII bitos excedit (recensio imago M4) */
interior chorda
_jpeg_continuus_magnus (
    Piscina* piscina)
{
    ScriptorBitorum s;
     CodicesHuffman dc_lucis;
     CodicesHuffman ac_lucis;
                i32 k;
             chorda fructus;

    s.capacitas = MXXIV;
    s.datum     = (i8*)piscina_allocare(piscina,
        (memoriae_index)s.capacitas);
    s.positus  = 0;
    s.acervus  = 0;
    s.bits     = 0;
    _codices_construere(K_DC_LUCIS_BITS, K_DC_VALORES, &dc_lucis);
    _codices_construere(K_AC_LUCIS_BITS, K_AC_LUCIS_VALORES, &ac_lucis);
    _duo_scribere(&s, 0xFFD8);
    _duo_scribere(&s, 0xFFDB);
    _duo_scribere(&s, II + I + CXXVIII);
    _octetum_scribere(&s, 0x10);
    _duo_scribere(&s, 32767);
    per (k = I; k < LXIV; k++)
    {
        _duo_scribere(&s, I);
    }
    _duo_scribere(&s, 0xFFC0);
    _duo_scribere(&s, XI);
    _octetum_scribere(&s, VIII);
    _duo_scribere(&s, VIII);
    _duo_scribere(&s, LXXII);
    _octetum_scribere(&s, I);
    _octetum_scribere(&s, I);
    _octetum_scribere(&s, 0x11);
    _octetum_scribere(&s, 0);
    _duo_scribere(&s, 0xFFC4);
    _duo_scribere(&s, II + (XVII + XII) + (XVII + CLXII));
    _tabulam_huffman_scribere(&s, 0x00, K_DC_LUCIS_BITS, K_DC_VALORES,
        XII);
    _tabulam_huffman_scribere(&s, 0x10, K_AC_LUCIS_BITS,
        K_AC_LUCIS_VALORES, CLXII);
    _duo_scribere(&s, 0xFFDA);
    _duo_scribere(&s, VIII);
    _octetum_scribere(&s, I);
    _octetum_scribere(&s, I);
    _octetum_scribere(&s, 0x00);
    _octetum_scribere(&s, 0);
    _octetum_scribere(&s, LXIII);
    _octetum_scribere(&s, 0);
    per (k = 0; k < (i32)IX; k++)
    {
        _continuum_scribere(&s, &dc_lucis, 2047);
        _bits_scribere(&s, ac_lucis.codex[0], ac_lucis.longitudo[0]);
    }
    _bits_complere(&s);
    _duo_scribere(&s, 0xFFD9);
    fructus.datum    = s.datum;
    fructus.mensura  = s.positus;
    redde fructus;
}


/* ==================================================
 * Sectiones: verritio
 * ================================================== */

interior vacuum
_truncatio_probare (
    CredoContextus* c)
{
    i32 k;

    per (k = 0; k < FIXA_JPEG_NUMERUS; k++)
    {
        chorda d = _legere(c, VIA_JPEG, FIXA_JPEG[k], ".jpg");

        CREDO_NECESSE_NON_NIHIL(d.datum);
        CREDO_NON_PENDET(_verrere(d, FALSUM, VERRITIO_TRUNCATIO,
            FIXA_JPEG[k]), MORA_VERRITIONIS);
    }
    per (k = 0; k < FIXA_PNG_NUMERUS; k++)
    {
        chorda d = _legere(c, VIA_PNG, FIXA_PNG[k], ".png");

        CREDO_NECESSE_NON_NIHIL(d.datum);
        CREDO_NON_PENDET(_verrere(d, VERUM, VERRITIO_TRUNCATIO,
            FIXA_PNG[k]), MORA_VERRITIONIS);
    }
}

interior vacuum
_corruptio_probare (
    CredoContextus* c)
{
    i32 k;

    per (k = 0; k < FIXA_JPEG_NUMERUS; k++)
    {
        chorda d = _legere(c, VIA_JPEG, FIXA_JPEG[k], ".jpg");

        CREDO_NECESSE_NON_NIHIL(d.datum);
        CREDO_NON_PENDET(_verrere(d, FALSUM, VERRITIO_CORRUPTIO,
            FIXA_JPEG[k]), MORA_VERRITIONIS);
    }
    per (k = 0; k < FIXA_PNG_NUMERUS; k++)
    {
        chorda d = _legere(c, VIA_PNG, FIXA_PNG[k], ".png");

        CREDO_NECESSE_NON_NIHIL(d.datum);
        CREDO_NON_PENDET(_verrere(d, VERUM, VERRITIO_CORRUPTIO,
            FIXA_PNG[k]), MORA_VERRITIONIS);
        /* CRC refectum: corruptio ultra CRC ad inflationem et
         * defiltrationem pervenit */
        CREDO_NON_PENDET(_verrere(d, VERUM, VERRITIO_CORRUPTIO_CRC,
            FIXA_PNG[k]), MORA_VERRITIONIS);
    }
}

interior vacuum
_mutatio_probare (
    CredoContextus* c)
{
    chorda jpeg[FIXA_JPEG_NUMERUS];
    chorda png[FIXA_PNG_NUMERUS];
       i32 k;

    per (k = 0; k < FIXA_JPEG_NUMERUS; k++)
    {
        jpeg[k] = _legere(c, VIA_JPEG, FIXA_JPEG[k], ".jpg");
        CREDO_NECESSE_NON_NIHIL(jpeg[k].datum);
    }
    per (k = 0; k < FIXA_PNG_NUMERUS; k++)
    {
        png[k] = _legere(c, VIA_PNG, FIXA_PNG[k], ".png");
        CREDO_NECESSE_NON_NIHIL(png[k].datum);
    }
    CREDO_NON_PENDET(_mutare(jpeg, FIXA_JPEG_NUMERUS, FALSUM),
        MORA_VERRITIONIS);
    CREDO_NON_PENDET(_mutare(png, FIXA_PNG_NUMERUS, VERUM),
        MORA_VERRITIONIS);
}


/* ==================================================
 * Segmenta hostilia: longitudo congrua, campi mali (recensio imago
 * I3 - verritio per octetos mendacium coordinatum numquam facit)
 * ================================================== */

#define SEGMENTA_MAXIMA LXIV

/* segmenta capitis (signum, initium FF, finis capitis) per totum
 * fluxum; data entropiae transiliuntur. Numerus redditur. */
interior i32
_segmenta_legere (
    constans chorda  d,
                i32* signa,
                i32* initia,
                i32* fines)
{
    i32 i = II;
    i32 n = 0;

    dum (i + III < (i32)d.mensura && n < SEGMENTA_MAXIMA)
    {
        i32 m;
        i32 longitudo;

        si (d.datum[i] != 0xFF)
        {
            i++;
            perge;
        }
        m = (i32)d.datum[i + I];
        si (m == 0x00 || m == 0xFF || (m >= 0xD0 && m <= 0xD7))
        {
            i += m == 0xFF ? I : II;
            perge;
        }
        si (m == 0xD9)
        {
            frange;
        }
        longitudo  = ((i32)d.datum[i + II] << VIII)
            | (i32)d.datum[i + III];
        signa[n]   = m;
        initia[n]  = i;
        fines[n]   = i + II + longitudo;
        n++;
        i += II + longitudo;
    }
    redde n;
}

/* d[0..initium) + FF signum L onus + d[finis..) */
interior chorda
_segmentum_reponere (
    constans chorda  d,
                i32  initium,
                i32  finis,
                i32  signum,
        constans i8* onus,
                i32  n,
            Piscina* piscina)
{
    chorda ex;
       i32 k = 0;

    ex.datum = (i8*)piscina_allocare(piscina, (memoriae_index)(
        (i32)d.mensura + n + VIII));
    memcpy(ex.datum, d.datum, (size_t)initium);
    k              = initium;
    ex.datum[k++]  = 0xFF;
    ex.datum[k++]  = (i8)signum;
    ex.datum[k++]  = (i8)((n + II) >> VIII);
    ex.datum[k++]  = (i8)(n + II);
    memcpy(ex.datum + k, onus, (size_t)n);
    k += n;
    memcpy(ex.datum + k, d.datum + finis, (size_t)((i32)d.mensura
        - finis));
    ex.mensura = k + (i32)d.mensura - finis;
    redde ex;
}

/* segmentum n-tum signi m; -1 si abest */
interior s32
_segmentum_quaerere (
    constans chorda  d,
                i32  signum,
                i32  occurrentia,
                i32* finis)
{
    i32 signa[SEGMENTA_MAXIMA];
    i32 initia[SEGMENTA_MAXIMA];
    i32 fines[SEGMENTA_MAXIMA];
    i32 n = _segmenta_legere(d, signa, initia, fines);
    i32 k;
    i32 visa = 0;

    per (k = 0; k < n; k++)
    {
        si (signa[k] == signum && visa++ == occurrentia)
        {
            *finis = fines[k];
            redde (s32)initia[k];
        }
    }
    redde -1;
}

/* in filio: caput et decodificatio (cum indice et sine) in custodia;
 * status alienus aut ruina = fractura */
interior vacuum
_casum_probare (
       constans chorda  d,
           ImagoStatus  speratum,
    constans character* titulus)
{
         Piscina* piscina   = piscina_generare_dynamicum("casus",
                                  LXIV * MXXIV);
                i8* custodia  =
                                  memoria_custodita_creare(
                                      CUSTODIA_SPATIUM);
     ImagoOptiones  optiones;
      ImagoRelatio  relatio;
             Imago  imago;
       ImagoStatus  status;
                i8* datum;
               i32  modus;

    si (piscina == NIHIL || custodia == NIHIL)
    {
        _fractura("praeparatio", titulus, 0, 0, IMAGO_STATUS_MEMORIA);
    }
    datum   = _in_custodia(custodia, d.datum, (i32)d.mensura);
    status  = imago_jpeg_caput(datum, (i32)d.mensura, NIHIL, &relatio);
    si (status != IMAGO_STATUS_BENE && status != speratum)
    {
        _fractura("caput", titulus, 0, 0, status);
    }
    per (modus = 0; modus < (i32)II; modus++)
    {
        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        optiones.segmenta       = (b32)modus;
        optiones.pixela_maxima  = VERRITIO_PIXELA;
        memset(&relatio, ZEPHYRUM, magnitudo(relatio));
        status = imago_jpeg_decodere(datum, (i32)d.mensura, &optiones,
            piscina, &imago, &relatio);
        imprimere("  %-34s modus %u: %s '%s'\n", titulus,
            (insignatus integer)modus, imago_status_titulus(status),
            relatio.causa != NIHIL ? relatio.causa : "");
        si (   status != speratum || !_fructus_licitus(status, &imago,
            &relatio))
        {
            _fractura("casus", titulus, modus, 0, status);
        }
        piscina_vacare(piscina);
    }
    fflush(stdout);
    memoria_custodita_destruere(custodia, CUSTODIA_SPATIUM);
    piscina_destruere(piscina);
}

/* DHT unius tabulae: classis/sedes, BITS, valores 0.. */
interior i32
_dht_onus (
              i8* onus,
             i32  classis_sedes,
     constans i8* bits)
{
    i32 numerus = 0;
    i32 k;

    onus[0] = (i8)classis_sedes;
    per (k = 0; k < (i32)XVI; k++)
    {
        onus[I + k]  = bits[k];
        numerus      += (i32)bits[k];
    }
    per (k = 0; k < numerus; k++)
    {
        onus[XVII + k] = (i8)k;
    }
    redde XVII + numerus;
}

interior vacuum
_segmenta_hostilia_probare (
    CredoContextus* c)
{
    hic_manens constans i8  BITS_TRES[XVI]     = { 3 };
    hic_manens constans i8  BITS_QUINQUE[XVI]  = { 0, 5 };
    hic_manens constans i8  BITS_MULTI[XVI]    = { 255 };
               constans i8* bits[III];
                    chorda  sequ;
                    chorda  progressiva;
                    chorda  d;
                        i8  onus[CCCXX];
                       i32  n;
                       i32  k;
                       s32  initium;
                       i32  finis;

    sequ         = _legere(c, VIA_JPEG, "gradus_1x1_q50", ".jpg");
    progressiva  = _legere(c, VIA_JPEG, "gradus_2x2_prog", ".jpg");
    CREDO_NECESSE_NON_NIHIL(sequ.datum);
    CREDO_NECESSE_NON_NIHIL(progressiva.datum);
    bits[0]   = BITS_TRES;
    bits[I]   = BITS_QUINQUE;
    bits[II]  = BITS_MULTI;

    /* C1: DHT codicibus nimiis (codex > 2^l) - ante SOF (caput in
     * acervo) et post SOF (in piscina) */
    per (k = 0; k < (i32)III; k++)
    {
        n = _dht_onus(onus, k == II ? 0x10 : 0x00, bits[k]);
        d = _segmentum_reponere(sequ, II, II, 0xC4, onus, n,
            c->piscina);
        CREDO_NON_RUIT(_casum_probare(d, IMAGO_STATUS_HUFFMAN_MALUM,
            k == 0 ? "DHT {3} ante SOF" : k == I ? "DHT {0,5} ante SOF"
            : "DHT {255} ante SOF"));
        initium = _segmentum_quaerere(sequ, 0xC4, 0, &finis);
        CREDO_NECESSE(initium > 0);
        d = _segmentum_reponere(sequ, (i32)initium, (i32)initium, 0xC4,
            onus, n, c->piscina);
        CREDO_NON_RUIT(_casum_probare(d, IMAGO_STATUS_HUFFMAN_MALUM,
            k == 0 ? "DHT {3} post SOF" : k == I ? "DHT {0,5} post SOF"
            : "DHT {255} post SOF"));
    }

    /* C2: SOS cum componentibus plus quam SOF aut iteratis */
    initium = _segmentum_quaerere(sequ, 0xDA, 0, &finis);
    CREDO_NECESSE(initium > 0);
    {
        hic_manens constans i8 QUATTUOR[XI] = { 4, 1, 0x00, 2, 0x11, 3,
            0x11, 1, 0x00, 0, 63 };
        hic_manens constans i8 ITERATUS[IX] = { 3, 1, 0x00, 2, 0x11, 2,
            0x11, 0, 63 };

        memcpy(onus, QUATTUOR, XI);
        onus[XI] = 0;
        d = _segmentum_reponere(sequ, (i32)initium, finis, 0xDA, onus,
            XII, c->piscina);
        CREDO_NON_RUIT(_casum_probare(d, IMAGO_STATUS_CAPUT_MALUM,
            "SOS IV componentes in III"));
        memcpy(onus, ITERATUS, IX);
        onus[IX] = 0;
        d = _segmentum_reponere(sequ, (i32)initium, finis, 0xDA, onus,
            X,
            c->piscina);
        CREDO_NON_RUIT(_casum_probare(d, IMAGO_STATUS_CAPUT_MALUM,
            "SOS componens iteratus"));
    }
    initium = _segmentum_quaerere(progressiva, 0xDA, 0, &finis);
    CREDO_NECESSE(initium > 0);
    {
        /* scansio DC prima progressiva (Ss 0, Se 0, Ah 0, Al I) */
        hic_manens constans i8 QUATTUOR_DC[XII] = { 4, 1, 0x00, 2, 0x00,
            3, 0x00, 1, 0x00, 0, 0, 1 };
        hic_manens constans i8 ITERATUS_DC[X] = { 3, 1, 0x00, 1, 0x00,
            2,
            0x00, 0, 0, 1 };

        d = _segmentum_reponere(progressiva, (i32)initium, finis, 0xDA,
            QUATTUOR_DC, XII, c->piscina);
        CREDO_NON_RUIT(_casum_probare(d, IMAGO_STATUS_CAPUT_MALUM,
            "SOS progressivus IV in III"));
        d = _segmentum_reponere(progressiva, (i32)initium, finis, 0xDA,
            ITERATUS_DC, X, c->piscina);
        CREDO_NON_RUIT(_casum_probare(d, IMAGO_STATUS_CAPUT_MALUM,
            "SOS progressivus iteratus"));
    }
}

/* mutatio structurata: segmentum capitis rescriptum, longitudine
 * congrua, campis fortuitis */
#define MUTATIONES_SEGMENTORUM 3000

interior chorda
_segmentum_mutare (
    constans chorda  d,
               Sors* s,
            Piscina* piscina)
{
    i32 signa[SEGMENTA_MAXIMA];
    i32 initia[SEGMENTA_MAXIMA];
    i32 fines[SEGMENTA_MAXIMA];
    i32 scansiones[SEGMENTA_MAXIMA];
     i8 onus[CCCXX];
    i32 n                   = _segmenta_legere(d, signa, initia, fines);
    i32 numerus_scansionum  = 0;
    i32 k;
    i32 genus  = sors_intra(s, VI);
    i32 m      = 0;
    i32 sedes;

    per (k = 0; k < n; k++)
    {
        si (signa[k] == 0xDA)
        {
            scansiones[numerus_scansionum++] = k;
        }
    }
    si (n == 0 || numerus_scansionum == 0)
    {
        redde d;
    }
    /* locus insertionis: post SOI aut ante scansionem fortuitam */
    sedes = sors_intra(s, III) == 0 ? II
        : initia[scansiones[sors_intra(s, numerus_scansionum)]];
    commutatio (genus)
    {
        casus 0:
        {
            /* DHT: BITS fortuiti (saepe nimii), valores fortuiti */
            i32 summa = 0;

            onus[0] = (i8)((sors_intra(s, II) << IV) | sors_intra(s,
                sors_intra(s, IV) == 0 ? XVI : II));
            per (k = 0; k < (i32)XVI; k++)
            {
                i32 b = sors_intra(s, IV) == 0 ? sors_intra(s, CCLVI)
                    : sors_intra(s, V);

                si (summa + b > CCLVI)
                {
                    b = CCLVI - summa;
                }
                onus[I + k]  = (i8)b;
                summa        += b;
            }
            per (k = 0; k < summa; k++)
            {
                onus[XVII + k] = (i8)sors_intra(s, CCLVI);
            }
            m = XVII + summa;
            redde _segmentum_reponere(d, sedes, sedes, 0xC4, onus, m,
                piscina);
        }
        casus I:
        {
            /* SOS: Ns I..IV, componentes et tabulae fortuitae */
            i32 q   = scansiones[sors_intra(s, numerus_scansionum)];
            i32 ns  = I + sors_intra(s, IV);

            onus[0] = (i8)ns;
            per (k = 0; k < ns; k++)
            {
                onus[I + k * II]  = (i8)(I + sors_intra(s, IV));
                onus[II + k * II] = (i8)(sors_intra(s, IV) == 0
                    ? sors_intra(s, CCLVI)
                    : (sors_intra(s, II) << IV) | sors_intra(s, II));
            }
            per (k = 0; k < (i32)III; k++)
            {
                onus[I + ns * II + k] = sors_intra(s, II) == 0
                    ? d.datum[fines[q] - III + k]
                    : (i8)sors_intra(s, k == 0 ? LXIV : CCLVI);
            }
            m = I + ns * II + III;
            redde _segmentum_reponere(d, initia[q], fines[q], 0xDA,
                onus,
                m, piscina);
        }
        casus II:
        {
            /* SOF eiusdem signi: dimensiones parvae, componentes et
             * factores fortuiti */
            per (k = 0; k < n && signa[k] != 0xC0 && signa[k] != 0xC1
                && signa[k] != 0xC2; k++)
            {
            }
            si (k == n)
            {
                redde d;
            }
            {
                i32 f   = k;
                i32 nc  = I + sors_intra(s, IV);

                onus[0]    = VIII;
                onus[I]    = 0;
                onus[II]   = (i8)(I + sors_intra(s, CC));
                onus[III]  = 0;
                onus[IV]   = (i8)(I + sors_intra(s, CC));
                onus[V]    = (i8)nc;
                per (k = 0; k < nc; k++)
                {
                    onus[VI + k * III] = (i8)(I + sors_intra(s, IV));
                    onus[VII + k * III] = (i8)(sors_intra(s, IV) == 0
                        ? sors_intra(s, CCLVI)
                        : ((I + sors_intra(s, IV)) << IV)
                          | (I + sors_intra(s, IV)));
                    onus[VIII + k * III] = (i8)sors_intra(s, V);
                }
                m = VI + nc * III;
                redde _segmentum_reponere(d, initia[f], fines[f],
                    signa[f], onus, m, piscina);
            }
        }
        casus III:
        {
            /* DQT: praecisio et sedes fortuitae */
            i32 praecisio = sors_intra(s, II);

            onus[0] = (i8)((praecisio << IV) | sors_intra(s,
                sors_intra(s, IV)
                == 0 ? XVI : IV));
            per (k = 0; k < LXIV * (praecisio + I); k++)
            {
                onus[I + k] = (i8)(sors_intra(s, VIII) == 0 ? 0
                    : sors_intra(s, CCLVI));
            }
            m = I + LXIV * (praecisio + I);
            redde _segmentum_reponere(d, sedes, sedes, 0xDB, onus, m,
                piscina);
        }
        casus IV:
        {
            /* DRI intervallo fortuito */
            onus[0] = 0;
            onus[I] = (i8)sors_intra(s, XII);
            redde _segmentum_reponere(d, sedes, sedes, 0xDD, onus, II,
                piscina);
        }
        ordinarius:
        {
            /* segmentum capitis duplicatum ante scansionem */
            i32 q          = sors_intra(s, n);
            i32 longitudo  = fines[q] - initia[q] - IV;

            si (longitudo < 0 || longitudo > (i32)CCCXX)
            {
                redde d;
            }
            memcpy(onus, d.datum + initia[q] + IV, (size_t)longitudo);
            redde _segmentum_reponere(d, sedes, sedes, signa[q], onus,
                longitudo, piscina);
        }
    }
}

/* in filio: MUTATIONES_SEGMENTORUM mutationes unius fixi */
interior vacuum
_segmenta_verrere (
       constans chorda  integrum,
                   i32  index,
    constans character* titulus)
{
         Piscina* piscina   = piscina_generare_dynamicum("segmenta",
                                  LXIV * MXXIV);
         Piscina* fabrica   = piscina_generare_dynamicum("fabrica",
                                  LXIV * MXXIV);
               i8* custodia  =
                                  memoria_custodita_creare(
                                      CUSTODIA_SPATIUM);
             Sors radix;
     ImagoRelatio relatio;
            Imago imago;
      ImagoStatus status;
              i32 i;
              i32 imagines  = 0;

    si (piscina == NIHIL || fabrica == NIHIL || custodia == NIHIL)
    {
        _fractura("praeparatio", titulus, 0, 0, IMAGO_STATUS_MEMORIA);
    }
    sors_seminare(&radix, SEMEN_JPEG + (i32)index, 0);
    per (i = 0; i < MUTATIONES_SEGMENTORUM; i++)
    {
          Sors  s      = sors_derivare(&radix, (i64)i);
        chorda  d      = integrum;
           i32  ictus  = I + sors_intra(&s, III);
           i32  scala  = I << sors_intra(&s, IV);
           i32  m;
            i8* datum;

        per (m = 0; m < ictus; m++)
        {
            d = _segmentum_mutare(d, &s, fabrica);
        }
        si ((i32)d.mensura > CUSTODIA_SPATIUM)
        {
            piscina_vacare(fabrica);
            perge;
        }
        datum = _in_custodia(custodia, d.datum, (i32)d.mensura);
        (vacuum)imago_jpeg_caput(datum, (i32)d.mensura, NIHIL,
            &relatio);
        status = _decodere(FALSUM, datum, (i32)d.mensura, scala,
            piscina,
            &imago, &relatio);
        si (!_fructus_licitus(status, &imago, &relatio))
        {
            imprimere("  mutatio segmentorum %u (fixum %s)\n",
                (insignatus integer)i, titulus);
            _fractura("segmenta", titulus, i, 0, status);
        }
        imagines += status == IMAGO_STATUS_BENE ? I : 0;
        piscina_vacare(piscina);
        piscina_vacare(fabrica);
    }
    imprimere("  %-22s segmenta: %u mutationes, %u imagines\n", titulus,
        (insignatus integer)MUTATIONES_SEGMENTORUM,
        (insignatus integer)imagines);
    fflush(stdout);
    memoria_custodita_destruere(custodia, CUSTODIA_SPATIUM);
    piscina_destruere(fabrica);
    piscina_destruere(piscina);
}

interior vacuum
_segmenta_mutata_probare (
    CredoContextus* c)
{
    i32 k;

    per (k = 0; k < FIXA_JPEG_NUMERUS; k++)
    {
        chorda d = _legere(c, VIA_JPEG, FIXA_JPEG[k], ".jpg");

        CREDO_NECESSE_NON_NIHIL(d.datum);
        CREDO_NON_PENDET(_segmenta_verrere(d, k, FIXA_JPEG[k]),
            MORA_VERRITIONIS);
    }
}


/* ==================================================
 * Sectiones: mendacia et limes durus
 * ================================================== */

/* decodere cum piscina recenti; apex redditur */
interior memoriae_index
_apex_totius (
                       b32  png,
           constans chorda  datum,
    constans ImagoOptiones* optiones,
               ImagoStatus* status,
              ImagoRelatio* relatio)
{
          Piscina* piscina = piscina_generare_dynamicum("apex",
                                 LXIV * MXXIV);
             Imago imago;
    memoriae_index apex;

    memset(relatio, ZEPHYRUM, magnitudo(*relatio));
    *status = png
        ? imago_png_lector_decodere(datum.datum, (i32)datum.mensura,
              optiones, piscina, &imago, relatio)
        : imago_jpeg_decodere(datum.datum, (i32)datum.mensura, optiones,
              piscina, &imago, relatio);
    apex = piscina_summa_apex_usus(piscina);
    piscina_destruere(piscina);
    redde apex;
}

interior vacuum
_mendacia_probare (
    CredoContextus* c)
{
     ImagoOptiones optiones;
      ImagoRelatio relatio;
       ImagoStatus status;
    memoriae_index apex;
            chorda d;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));

    /* caput 20000 x 20000 (intra limitem durum) cum XVI octetis
     * entropiae: data imaginem implere non possunt -> recusatum ante
     * allocationem pixelorum (non 1.6 GB petita) */
    d     = _jpeg_mendax(20000, 20000, FALSUM, c->piscina);
    apex  = _apex_totius(FALSUM, d, &optiones, &status, &relatio);
    imprimere("  jpeg sequentialis mendax: status %s apex %lu\n",
        imago_status_titulus(status), (insignatus longus)apex);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_TRUNCATUM);
    CREDO_VERUM(apex < (memoriae_index)(MXXIV * MXXIV));

    d     = _jpeg_mendax(20000, 20000, VERUM, c->piscina);
    apex  = _apex_totius(FALSUM, d, &optiones, &status, &relatio);
    imprimere("  jpeg progressivus mendax: status %s apex %lu\n",
        imago_status_titulus(status), (insignatus longus)apex);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_TRUNCATUM);
    CREDO_VERUM(apex < (memoriae_index)(MXXIV * MXXIV));

    d     = _png_mendax(20000, 20000, VERUM, c->piscina);
    apex  = _apex_totius(VERUM, d, &optiones, &status, &relatio);
    imprimere("  png mendax: status %s apex %lu\n",
        imago_status_titulus(status), (insignatus longus)apex);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_TRUNCATUM);
    CREDO_VERUM(apex < (memoriae_index)(MXXIV * MXXIV));

    /* progressivus cuius scansio prima AC est (recensio imago I2): AC
     * ante DC ante allocationem recusatur - limes 'unus bitus per
     * quadrum' solum scansioni DC valet (cursus EOB quadra XXXII milia
     * paucis bitis tegit) */
    {
        hic_manens constans i8 AC_PRIMA[VI] = { 1, 1, 0x00, 1, 63, 0 };
                           s32 initium;
                           i32 finis;

        d        = _jpeg_mendax(4000, 4000, VERUM, c->piscina);
        initium  = _segmentum_quaerere(d, 0xDA, 0, &finis);
        CREDO_NECESSE(initium > 0);
        d = _segmentum_reponere(d, (i32)initium, finis, 0xDA, AC_PRIMA,
            VI,
            c->piscina);
        apex = _apex_totius(FALSUM, d, &optiones, &status, &relatio);
        imprimere("  jpeg progressivus AC primum mendax: status %s "
            "apex %lu\n", imago_status_titulus(status),
            (insignatus longus)apex);
        CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_CAPUT_MALUM);
        CREDO_VERUM(apex < (memoriae_index)(MXXIV * MXXIV));
    }

    /* PNG cuius IDAT C M blocos vacuos habet: apex idem ac blocus unus
     * (recensio imago C3) */
    {
        memoriae_index apex_unius;

        d = _png_bloccorum_multorum(I, c->piscina);
        apex_unius = _apex_totius(VERUM, d, &optiones, &status,
            &relatio);
        CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_BENE);
        d     = _png_bloccorum_multorum((i32)C * (i32)M, c->piscina);
        apex  = _apex_totius(VERUM, d, &optiones, &status, &relatio);
        imprimere("  png C M bloci vacui: status %s apex %lu (blocus "
            "unus %lu)\n", imago_status_titulus(status),
            (insignatus longus)apex, (insignatus longus)apex_unius);
        CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_BENE);
        CREDO_VERUM(apex == apex_unius);
    }

    /* fixum verum cum pixela_maxima infra mensuram: NIMIS_MAGNA, apex
     * nullus (ne structura quidem decodificatoris) */
    optiones.pixela_maxima = MM;
    d = _legere(c, VIA_JPEG, "gradus_2x2_q50", ".jpg");
    CREDO_NECESSE_NON_NIHIL(d.datum);
    apex = _apex_totius(FALSUM, d, &optiones, &status, &relatio);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_AEQUALIS_I32((i32)apex, 0);
    d = _legere(c, VIA_JPEG, "gradus_2x2_prog", ".jpg");
    CREDO_NECESSE_NON_NIHIL(d.datum);
    apex = _apex_totius(FALSUM, d, &optiones, &status, &relatio);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_AEQUALIS_I32((i32)apex, 0);
    d = _legere(c, VIA_PNG, "rgba8", ".png");
    CREDO_NECESSE_NON_NIHIL(d.datum);
    optiones.pixela_maxima = L;
    apex = _apex_totius(VERUM, d, &optiones, &status, &relatio);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_AEQUALIS_I32((i32)apex, 0);
}

/* Review Focus 5: 65535 x 65535, optiones nullae -> NIMIS_MAGNA ex
 * limite duro, apex nullus, nulla circumvolutio */
interior vacuum
_limes_durus_probare (
    CredoContextus* c)
{
     ImagoOptiones optiones;
      ImagoRelatio relatio;
       ImagoStatus status;
    memoriae_index apex;
            chorda d;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));

    d     = _jpeg_caput_solum(65535, 65535, c->piscina);
    apex  = _apex_totius(FALSUM, d, &optiones, &status, &relatio);
    imprimere("  jpeg 65535^2: status %s causa '%s' apex %lu\n",
        imago_status_titulus(status), relatio.causa,
        (insignatus longus)apex);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_AEQUALIS_I32((i32)apex, 0);
    CREDO_AEQUALIS_I32((i32)relatio.latitudo, 65535);

    /* cum indice segmentorum petito recusatio ad SOS differtur (index
     * plenus, T6) - data ante SOS desinentia tamen NIMIS_MAGNA, non
     * TRUNCATUM, nominant; index ipse allocatio petita est */
    optiones.segmenta = VERUM;
    apex = _apex_totius(FALSUM, d, &optiones, &status, &relatio);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_VERUM(apex < (memoriae_index)(LXIV * MXXIV));
    optiones.segmenta = FALSUM;

    /* caput totum (tabulae, SOS) - limes durus etiam ibi primus */
    d = _jpeg_mendax(65535, 65535, FALSUM, c->piscina);
    CREDO_VERUM(d.mensura > 0);
    apex = _apex_totius(FALSUM, d, &optiones, &status, &relatio);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_AEQUALIS_I32((i32)apex, 0);

    d     = _png_mendax(65535, 65535, FALSUM, c->piscina);
    apex  = _apex_totius(VERUM, d, &optiones, &status, &relatio);
    imprimere("  png 65535^2: status %s causa '%s' apex %lu\n",
        imago_status_titulus(status), relatio.causa,
        (insignatus longus)apex);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_NIMIS_MAGNA);
    CREDO_AEQUALIS_I32((i32)apex, 0);
}


/* ==================================================
 * Sectiones: planum et memoria
 * ================================================== */

/* planum ipsum probatum: pixela = CXXVIII + valor quadri, exacte, ad
 * omnem scalam (quadra plana: arca = valor; IDCT continui solius =
 * valor) - oraculum ex mathematica JPEG, non ex decodificatore */
interior vacuum
_planum_probare (
    CredoContextus* c)
{
    hic_manens constans i32 SUBSAMPULATIONES[IV] = { 0, I, II, IV };
                        i32 g;
                        i32 p;
                        i32 e;

    per (g = 0; g < IV; g++)
    {
        per (p = 0; p < II; p++)
        {
            chorda d = _jpeg_planum_scribere(LXXV, LIII,
                SUBSAMPULATIONES[g], (b32)p, c->piscina);

            CREDO_VERUM(d.mensura > 0);
            per (e = 0; e < IV; e++)
            {
                  i32 scala = I << e;
                Imago imago;
         ImagoRelatio relatio;
          ImagoStatus status;
                  i32 x;
                  i32 y;
                  i32 errata = 0;

                status = _decodere(FALSUM, d.datum, (i32)d.mensura,
                    scala, c->piscina, &imago, &relatio);
                CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_BENE);
                si (status != IMAGO_STATUS_BENE)
                {
                    perge;
                }
                CREDO_AEQUALIS_I32(imago.latitudo,
                    (LXXV + scala - I) / scala);
                CREDO_AEQUALIS_I32(imago.altitudo,
                    (LIII + scala - I) / scala);
                per (y = 0; y < imago.altitudo; y++)
                {
                    per (x = 0; x < imago.latitudo; x++)
                    {
                        constans i8* px = imago.pixela
                            + (y * imago.latitudo + x) * IV;
                        s32 speratum = CXXVIII + _plani_valor(
                            x * scala / VIII, y * scala / VIII);

                        si (   (s32)px[0]  != speratum
                            || (s32)px[I]  != speratum
                            || (s32)px[II] != speratum)
                        {
                            errata++;
                        }
                    }
                }
                si (errata > 0)
                {
                    imprimere("  planum sub %u prog %u scala %u: %u "
                        "pixela errata\n",
                        (insignatus integer)SUBSAMPULATIONES[g],
                        (insignatus integer)p,
                        (insignatus integer)scala,
                        (insignatus integer)errata);
                }
                CREDO_AEQUALIS_I32(errata, 0);
            }
        }
    }
}

/* continuus magnus (recensio imago M4): DC x q x 4 in via brevi IDCT
 * XXXII bitos excedit (quadrum IX). Valores ex JSIMD_FORCENONE=1 djpeg
 * -dct int (libjpeg-turbo 3.0.3, jidctint.c: LEFT_SHIFT insignatum
 * involvit); djpeg cum NEON quadra III-VI aliter dat (multiplicatio XVI
 * bitorum in via SIMD) - oraculum est via C. Olim s32: mores
 * indefiniti, sub UBSan 'signed integer overflow'. */
interior vacuum
_continuus_magnus_probare (
    CredoContextus* c)
{
    hic_manens constans i32 SPERATA[IX] = { 0, 0, 255, 129, 0, 0, 255,
        129, 0 };
          chorda d = _jpeg_continuus_magnus(c->piscina);
           Imago imago;
    ImagoRelatio relatio;
     ImagoStatus status;
             i32 k;

    status = _decodere(FALSUM, d.datum, (i32)d.mensura, I, c->piscina,
        &imago, &relatio);
    CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_BENE);
    CREDO_NECESSE_NON_NIHIL(imago.pixela);
    per (k = 0; k < (i32)IX; k++)
    {
        imprimere("  quadrum %u: %u\n", (insignatus integer)k,
            (insignatus integer)imago.pixela[k * VIII * IV]);
        CREDO_AEQUALIS_I32((i32)imago.pixela[k * VIII * IV],
            SPERATA[k]);
    }
}

/* spec II.4 ex principiis: latus IDCT componentis, planae, acervus */
interior i64
_latus (
    i32 maximum,
    i32 factor,
    i32 scala)
{
    i32 latus = VIII * (maximum / factor) / scala;

    redde (i64)(latus > VIII ? VIII : latus);
}

/*
 * _formula - octeti a spec II.4 praedicti (4:2:0):
 *   fluens:  per componentem II versus MCU planae (currens + proximus,
 *            pro upsampling 'fancy' versus infra) + versus unus
 *            servatus
 *            + versus ampliatus unus; fascia RGBA versuum MCU ad scalam
 *   tota:    + IV P
 *   progr.:  + acervus: II x latus^2 x quadra (+ VIII x quadra larvae
 *            si
 *            latus^2 < LXIV)
 */
interior i64
_formula (
    i32 latitudo,
    i32 altitudo,
    i32 scala,
    b32 progressivus,
    b32 tota)
{
    i64 mcu_w            = (latitudo + XV) / XVI;
    i64 mcu_h            = (altitudo + XV) / XVI;
    i64 latitudo_emissa  = (latitudo + scala - I) / scala;
    i64 altitudo_emissa  = (altitudo + scala - I) / scala;
    i64 summa            = 0;
    i32 k;

    per (k = 0; k < III; k++)
    {
        i32 f        = k == 0 ? II : I;
        i64 latus_h  = _latus(II, f, scala);
        i64 latus_v  = _latus(II, f, scala);
        i64 gradus   = mcu_w * f * latus_h;
        i64 quadra   = mcu_w * f * mcu_h * f;

        summa += II * gradus * f * latus_v + gradus + latitudo_emissa;
        si (progressivus)
        {
            summa += II * latus_h * latus_v * quadra;
            si (latus_h * latus_v < LXIV)
            {
                summa += VIII * quadra;
            }
        }
    }
    summa += latitudo_emissa * IV * (XVI / scala);
    si (tota)
    {
        summa += IV * latitudo_emissa * altitudo_emissa;
    }
    redde summa;
}

/* apex fasciarum: aperire + fasciae omnes, nihil retentum */
interior memoriae_index
_apex_fasciarum (
    constans chorda  datum,
                i32  scala,
        ImagoStatus* status)
{
          Piscina* piscina = piscina_generare_dynamicum("fasciae",
                                 LXIV * MXXIV);
     ImagoOptiones  optiones;
      ImagoRelatio  relatio;
         ImagoJpeg* j;
       ImagoFascia  fascia;
    memoriae_index  apex;
               i32  versus = 0;

    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    optiones.scala = scala;
    j = imago_jpeg_aperire(datum.datum, (i32)datum.mensura, &optiones,
        piscina, &relatio);
    si (j != NIHIL)
    {
        dum (imago_jpeg_fascia(j, &fascia))
        {
            versus += fascia.lineae;
        }
    }
    *status = j != NIHIL && versus == relatio.altitudo
        ? relatio.status : IMAGO_STATUS_TRUNCATUM;
    apex = piscina_summa_apex_usus(piscina);
    piscina_destruere(piscina);
    redde apex;
}

/* tabulae et structura: decodificator (tabulae Huffman, relatio) */
#define ONUS_FIXUM (CXXVIII * MXXIV)

interior vacuum
_memoria_probare (
    CredoContextus* c)
{
    hic_manens constans i32 LATITUDINES[II] = { 4032, 8064 };
    hic_manens constans i32 ALTITUDINES[II] = { 3024, 6048 };
                        i32 m;
                        i32 p;
                        i32 e;

    imprimere("  %-14s %-5s %-6s %12s %12s %12s\n", "magnitudo",
        "modus", "scala", "apex", "formula", "excessus");
    per (m = 0; m < II; m++)
    {
        per (p = 0; p < II; p++)
        {
            chorda d = _jpeg_planum_scribere(LATITUDINES[m],
                ALTITUDINES[m], IV, (b32)p, c->piscina);

            CREDO_VERUM(d.mensura > 0);
            per (e = 0; e < IV; e++)
            {
                  i32 scala = I << e;
                  i32 t;

                per (t = 0; t < II; t++)
                {
                     ImagoOptiones optiones;
                      ImagoRelatio relatio;
                       ImagoStatus status;
                    memoriae_index apex;
                               i64 formula = _formula(LATITUDINES[m],
                                   ALTITUDINES[m], scala, (b32)p,
                                   (b32)(t == 0));

                    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
                    optiones.scala = scala;
                    apex = t == 0
                        ? _apex_totius(FALSUM, d, &optiones, &status,
                              &relatio)
                        : _apex_fasciarum(d, scala, &status);
                    imprimere("  %4ux%-4u %-5s %-5s 1/%u %12lu %12lu "
                        "%12ld\n",
                        (insignatus integer)LATITUDINES[m],
                        (insignatus integer)ALTITUDINES[m],
                        p ? "prog" : "seq", t
                            == 0 ? "tota" : "fasc",
                        (insignatus integer)scala,
                        (insignatus longus)apex,
                        (insignatus longus)formula,
                        (longus)((s64)apex - (s64)formula));
                    CREDO_AEQUALIS_I32((i32)status,
                        (i32)IMAGO_STATUS_BENE);
                    CREDO_VERUM((i64)apex >= formula);
                    CREDO_VERUM((i64)apex <= formula + formula / XX
                        + ONUS_FIXUM);
                }
            }
        }
    }
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "planum", _planum_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "continuus magnus", _continuus_magnus_probare, NIHIL, NIHIL,
        NIHIL,
        NIHIL },
    { "limes durus", _limes_durus_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mendacia", _mendacia_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "truncatio", _truncatio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "corruptio", _corruptio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mutatio", _mutatio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "segmenta hostilia", _segmenta_hostilia_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "segmenta mutata", _segmenta_mutata_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "memoria", _memoria_probare, NIHIL, NIHIL, "gravis lentus",
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_hostilis", SECTIONES);
}
