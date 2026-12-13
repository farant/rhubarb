/* probatio_imago_photographica.c - vocatio tota: photographia erecta
 * magnitudinis exactae (imago_photographica T6, spec V.1, V.2, V.4,
 * VI)
 *
 * FIXA: fons.jpg (400 x 300, baseline 4:2:0, cjpeg ex fontes.py;
 * probationes/fixa/imago_photographica/generare.sh). APP1 Exif
 * (orientatio, dimensiones) et APP2 ICC hic inseruntur: fixa signi
 * tantum.
 *
 * PLANA (24 MP 5712x4284, 48 MP 8064x6048): scriptor plani COPIATUS ex
 * probatio_imago_hostilis.c (_jpeg_planum_scribere cum adiutoribus,
 * tabulis Annex K, _jpeg_caput_solum) - quadrum quodque VIII x VIII
 * planum, lux 128 + _plani_valor(bx, by), chroma neutra: pixela ad
 * omnem scalam s exacte nota (quadrum VIII/s pixelorum). Oraculum
 * plani ad scalam analytice construitur.
 *
 * SINE DAMNO: imago referentiae 300 x 200 in orientatione inversa
 * cuiusque k servata (imago_orientare), PNG per imago_png_codificare,
 * fragmentum eXIf post IHDR insertum (CRC flatura_crc32): omnes octo
 * eandem imaginem deminutam dare debent (D4 per vocationem totam).
 *
 * PROFILUM: _profilum_facere COPIATUM ex probatio_imago_profilum.c
 * (primariae mensuratae).
 *
 * RECORDUM (T7): JPEG cum Exif pleniore (Make, Model, Orientation,
 * DateTimeOriginal, SubSec, OffsetTimeOriginal, MakerNote, IFD GPS cum
 * rationalibus PLANE FICTIS) in fons.jpg insertum; nulla forma
 * rationalium in recordo, receptione aut exemplaribus (D6).
 *
 * VIA VERA (T9): iphone_safari_6.jpg, photographia vera telephoni
 * (Franus 2026-12-03 permisit) cum IFD GPS IN LOCO nullato
 * (gps_delere.py); custos fixi valores nullos ipse probat.
 */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "flatura.h"
#include "friatio.h"
#include "imago.h"
#include "imago_png.h"
#include "imago_orientatio.h"
#include "imago_deminutio.h"
#include "imago_profilum.h"
#include "imago_photographica.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#define FONS_VIA "probationes/fixa/imago_photographica/fons.jpg"


/* ==================================================
 * JPEG planum (COPIA ex probatio_imago_hostilis.c)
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


/* ==================================================
 * Adiutores: TIFF, JPEG, PNG, ICC
 * ================================================== */

interior vacuum
_duo_ponere (
     i8* p,
    i32  valor)
{
    p[0] = (i8)(valor >> VIII);
    p[I] = (i8)valor;
}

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

interior vacuum
_introitum_ponere (
     i8* p,
    i32  signum,
    i32  typus,
    i32  valor)
{
    _duo_ponere(p, signum);
    _duo_ponere(p + II, typus);
    _quattuor_ponere(p + IV, I);
    _quattuor_ponere(p + VIII, valor);
}

/* TIFF MM: IFD0 Orientation [+ IFD Exif PixelX/YDimension si
 * latitudo_exif]; redde longitudinem (XXVI aut LXVIII) */
interior i32
_tiff_scribere (
     i8* p,
    i32  orientatio,
    i32  latitudo_exif,
    i32  altitudo_exif)
{
    memcpy(p, "MM\0*\0\0\0\x08", (size_t)VIII);
    si (latitudo_exif == 0)
    {
        _duo_ponere(p + VIII, I);
        _introitum_ponere(p + X, 0x0112, III, orientatio << XVI);
        _quattuor_ponere(p + XXII, 0);
        redde XXVI;
    }
    _duo_ponere(p + VIII, II);
    _introitum_ponere(p + X, 0x0112, III, orientatio << XVI);
    _introitum_ponere(p + XXII, 0x8769, IV, XXXVIII);
    _quattuor_ponere(p + XXXIV, 0);
    _duo_ponere(p + XXXVIII, II);
    _introitum_ponere(p + XL, 0xA002, IV, latitudo_exif);
    _introitum_ponere(p + LII, 0xA003, IV, altitudo_exif);
    _quattuor_ponere(p + LXIV, 0);
    redde LXVIII;
}

nomen structura {
             i32  signum;      /* 0xE1, 0xE2 */
     constans i8* oneratio;
             i32  longitudo;
} SegmentumNovum;

/* SOI + segmenta + reliqua fontis */
interior chorda
_jpeg_inserere (
                     chorda  fons,
    constans SegmentumNovum* segmenta,
                        i32  numerus,
                    Piscina* piscina)
{
    chorda d;
       i32 k;
       i32 m;
       i32 summa;

    summa = (i32)fons.mensura;
    per (m = 0; m < numerus; m++)
    {
        summa += segmenta[m].longitudo + IV;
    }
    d.datum     = (i8*)piscina_allocare(piscina, (memoriae_index)summa);
    d.datum[0]  = 0xFF;
    d.datum[I]  = 0xD8;
    k           = II;
    per (m = 0; m < numerus; m++)
    {
        d.datum[k]      = 0xFF;
        d.datum[k + I]  = (i8)segmenta[m].signum;
        _duo_ponere(d.datum + k + II, segmenta[m].longitudo + II);
        memcpy(d.datum + k + IV, segmenta[m].oneratio,
            (size_t)segmenta[m].longitudo);
        k += segmenta[m].longitudo + IV;
    }
    memcpy(d.datum + k, fons.datum + II, (size_t)((i32)fons.mensura
        - II));
    d.mensura = (i32)summa;
    redde d;
}

/* APP1 "Exif\0\0" + TIFF */
interior chorda
_jpeg_cum_exif (
      chorda  fons,
         i32  orientatio,
         i32  latitudo_exif,
         i32  altitudo_exif,
     Piscina* piscina)
{
    SegmentumNovum  s;
                i8* p;

    p = (i8*)piscina_allocare(piscina, (memoriae_index)LXXX);
    memcpy(p, "Exif\0\0", (size_t)VI);
    s.signum    = 0xE1;
    s.oneratio  = p;
    s.longitudo = VI + _tiff_scribere(p + VI, orientatio, latitudo_exif,
        altitudo_exif);
    redde _jpeg_inserere(fons, &s, I, piscina);
}

#define TERMINUS_PER_COLUMNAM CCLVI
#define TERMINUS_FIXUS        (DXII * MXXIV)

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

hic_manens constans s32 ALBUM_D50[III] = { 63189, 65536, 54060 };

/* COPIA ex probatio_imago_profilum.c */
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

/* APP2 ICC: profilum in frusta 'sequentiae' (numerus 'numerus' in
 * omnibus), quodque CXXX octetorum nisi ultimum */
interior chorda
_jpeg_cum_profilo (
             chorda  fons,
      constans s32*  primariae,
     constans i32*  sequentiae,
                i32  frusta,
                i32  numerus,
           Piscina*  piscina)
{
    SegmentumNovum  segmenta[IV];
                i8  profilum[PROFILUM_MENSURA];
                i8* p;
               i32  k;
               i32  initium;
               i32  finis;

    _profilum_facere(profilum, primariae, ALBUM_D50);
    per (k = 0; k < frusta; k++)
    {
        initium = (sequentiae[k] - I) * CXXX;
        finis = sequentiae[k] == numerus ? PROFILUM_MENSURA
            : initium + CXXX;
        si (finis > PROFILUM_MENSURA)
        {
            finis = PROFILUM_MENSURA;
        }
        p = (i8*)piscina_allocare(piscina,
            (memoriae_index)(finis - initium + XIV));
        memcpy(p, "ICC_PROFILE\0", (size_t)XII);
        p[XII]   = (i8)sequentiae[k];
        p[XIII]  = (i8)numerus;
        memcpy(p + XIV, profilum + initium, (size_t)(finis - initium));
        segmenta[k].signum     = 0xE2;
        segmenta[k].oneratio   = p;
        segmenta[k].longitudo  = finis - initium + XIV;
    }
    redde _jpeg_inserere(fons, segmenta, frusta, piscina);
}

/* PNG ex imagine, eXIf (orientatio) post IHDR si orientatio > 0 */
interior chorda
_png_cum_exif (
    constans Imago* imago,
               i32  orientatio,
           Piscina* piscina)
{
    PngFructus f;
        chorda d;
            i8 tiff[LXXX];
           i32 n;
           i32 crc;

    f          = imago_png_codificare(imago, piscina);
    d.datum    = NIHIL;
    d.mensura  = 0;
    si (!f.successus)
    {
        redde d;
    }
    si (orientatio == 0)
    {
        d.datum    = f.datum;
        d.mensura  = f.mensura;
        redde d;
    }
    n = _tiff_scribere(tiff, orientatio, 0, 0);
    d.datum = (i8*)piscina_allocare(piscina,
        (memoriae_index)(f.mensura + n + XII));
    memcpy(d.datum, f.datum, (size_t)XXXIII);
    _quattuor_ponere(d.datum + XXXIII, n);
    memcpy(d.datum + XXXVII, "eXIf", (size_t)IV);
    memcpy(d.datum + XLI, tiff, (size_t)n);
    crc = flatura_crc32(d.datum + XXXVII, n + IV);
    _quattuor_ponere(d.datum + XLI + n, crc);
    memcpy(d.datum + XLV + n, f.datum + XXXIII,
        (size_t)(f.mensura - XXXIII));
    d.mensura = f.mensura + n + XII;
    redde d;
}

/* imago asymmetrica, alpha plena */
interior Imago
_referentia (
         i32  latitudo,
         i32  altitudo,
     Piscina* piscina)
{
    Imago  im;
      i32  x;
      i32  y;
       i8* p;

    im.latitudo = latitudo;
    im.altitudo = altitudo;
    im.pixela = (i8*)piscina_allocare(piscina,
        (memoriae_index)(latitudo * altitudo * IV));
    per (y = 0; y < altitudo; y++)
    {
        per (x = 0; x < latitudo; x++)
        {
            p       = im.pixela + (y * latitudo + x) * IV;
            p[0]    = (i8)((x * VII + y * III) & 0xFF);
            p[I]    = (i8)((x * x + y) & 0xFF);
            p[II]   = (i8)(((y * V) ^ x) & 0xFF);
            p[III]  = (i8)CCLV;
        }
    }
    redde im;
}

/* planum ad scalam s analytice: pixelum (x, y) = 128 +
 * _plani_valor(x * s / 8, y * s / 8), cinereum, alpha plena */
interior Imago
_planum_ad_scalam (
         i32  latitudo,
         i32  altitudo,
         i32  scala,
     Piscina* piscina)
{
    Imago  im;
      i32  x;
      i32  y;
       i8* p;
       i8  v;

    im.latitudo = (latitudo + scala - I) / scala;
    im.altitudo = (altitudo + scala - I) / scala;
    im.pixela = (i8*)piscina_allocare(piscina,
        (memoriae_index)im.latitudo * im.altitudo * IV);
    per (y = 0; y < im.altitudo; y++)
    {
        per (x = 0; x < im.latitudo; x++)
        {
            p = im.pixela + ((memoriae_index)y * im.latitudo + x) * IV;
            v = (i8)(CXXVIII + _plani_valor(x * scala / VIII,
                y * scala / VIII));
            p[0]    = v;
            p[I]    = v;
            p[II]   = v;
            p[III]  = (i8)CCLV;
        }
    }
    redde im;
}

interior Imago
_copia (
    constans Imago* fons,
           Piscina* piscina)
{
    Imago im;

    im = *fons;
    im.pixela = (i8*)piscina_allocare(piscina,
        (memoriae_index)fons->latitudo * fons->altitudo * IV);
    memcpy(im.pixela, fons->pixela,
        (size_t)fons->latitudo * fons->altitudo * IV);
    redde im;
}

interior vacuum
_aequales (
    constans Imago* a,
    constans Imago* b)
{
    CREDO_AEQUALIS_I32(a->latitudo, b->latitudo);
    CREDO_AEQUALIS_I32(a->altitudo, b->altitudo);
    si (   a->latitudo == b->latitudo && a->altitudo == b->altitudo
        && a->pixela   != NIHIL && b->pixela != NIHIL)
    {
        CREDO_OCTETI_AEQUALES(a->pixela, b->pixela,
            (memoriae_index)a->latitudo * a->altitudo * IV);
    }
}

interior ImagoPhotographicaStatus
_erigere (
                 chorda  d,
                    i32  latus,
                Piscina* piscina,
                  Imago* ex,
     ImagoPhotographiae* de)
{
    redde imago_photographiam_erigere(d.datum, (i32)d.mensura, latus,
        NIHIL, piscina, ex, de);
}

interior chorda
_fons (
    Piscina* piscina)
{
    redde filum_legere_totum(FONS_VIA, piscina);
}

/* fons decodificatus ad scalam I (oraculum) */
interior Imago
_fons_lectus (
    Piscina* piscina)
{
          chorda f;
    ImagoFructus r;

    f = _fons(piscina);
    r = imago_caricare_optionibus(f.datum, (i32)f.mensura, NIHIL,
        piscina, NIHIL);
    redde r.imago;
}


/* ==================================================
 * Inspicere
 * ================================================== */

interior vacuum
_inspicere_probare (
    CredoContextus* c)
{
                chorda  planum;
                chorda  d;
               Piscina* p;
    ImagoPhotographiae  de;
                   i32  sequentiae[I];

    CREDO_GRADUS("24 MP planum, orientatio VI, sine decodificatione");
    planum  = _jpeg_planum_scribere(5712, 4284, IV, FALSUM, c->piscina);
    d       = _jpeg_cum_exif(planum, VI, 0, 0, c->piscina);
    p = piscina_generare_dynamicum("inspicere", (memoriae_index)
        (LXIV * MXXIV));
    CREDO_AEQUALIS_I32((i32)imago_photographiam_inspicere(d.datum,
        (i32)d.mensura, NIHIL, p, &de), (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32((i32)de.forma, (i32)IMAGO_FORMA_JPEG);
    CREDO_AEQUALIS_I32(de.latitudo, 5712);
    CREDO_AEQUALIS_I32(de.altitudo, 4284);
    CREDO_AEQUALIS_I32(de.exif.orientatio, VI);
    CREDO_AEQUALIS_I32((i32)de.profilum, (i32)IMAGO_PROFILUM_NULLUM);
    imprimere("  inspicere 24 MP: apex %lu octeti\n",
        (insignatus longus)piscina_summa_apex_usus(p));
    CREDO_VERUM(piscina_summa_apex_usus(p) < LXIV * MXXIV);
    piscina_destruere(p);

    CREDO_GRADUS("fons cum P3");
    sequentiae[0] = I;
    d = _jpeg_cum_profilo(_fons(c->piscina), PRIMARIAE_P3, sequentiae,
        I, I,
        c->piscina);
    CREDO_AEQUALIS_I32((i32)imago_photographiam_inspicere(d.datum,
        (i32)d.mensura, NIHIL, c->piscina, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32((i32)de.profilum,
        (i32)IMAGO_PROFILUM_DISPLAY_P3);
    CREDO_AEQUALIS_I32(de.latitudo, CD);
    CREDO_AEQUALIS_I32(de.altitudo, CCC);
    CREDO_AEQUALIS_I32(de.exif.orientatio, I);
    CREDO_VERUM(de.exif.orientatio_absens);
}


/* ==================================================
 * Signum tantum: fons + tag k
 * ================================================== */

interior vacuum
_signum_tantum_probare (
    CredoContextus* c)
{
                 Imago plena;
                 Imago parva;
                 Imago exspectata;
                 Imago ex;
    ImagoPhotographiae de;
                chorda fons;
                   i32 k;

    fons   = _fons(c->piscina);
    plena  = _fons_lectus(c->piscina);
    CREDO_NECESSE_NON_NIHIL(plena.pixela);
    parva = imago_deminuere(&plena, CCLVI, CXCII, c->piscina);
    per (k = I; k <= VIII; k++)
    {
        CREDO_GRADUS(k == I ? "I" : k == II ? "II" : k == III ? "III"
            : k == IV ? "IV" : k == V ? "V" : k == VI ? "VI"
            : k == VII ? "VII" : "VIII");
        CREDO_AEQUALIS_I32((i32)_erigere(_jpeg_cum_exif(fons, k, 0, 0,
            c->piscina), CCLVI, c->piscina, &ex, &de),
            (i32)IMAGO_PHOTOGRAPHICA_BENE);
        CREDO_AEQUALIS_I32(de.exif.orientatio, k);
        exspectata = imago_orientare(&parva, k, c->piscina);
        _aequales(&ex, &exspectata);
        CREDO_AEQUALIS_I32(ex.latitudo, k >= V ? CXCII : CCLVI);
    }
}


/* ==================================================
 * Sine damno: octo PNG, una imago
 * ================================================== */

interior vacuum
_sine_damno_probare (
    CredoContextus* c)
{
                 Imago referentia;
                 Imago servata;
                 Imago parva;
                 Imago ex;
    ImagoPhotographiae de;
                   i32 k;
                   i32 inversa;

    referentia = _referentia(CCC, CC, c->piscina);
    /* 300x200 -> 256 x (2*200*256 + 300) / 600 = 171 */
    parva = imago_deminuere(&referentia, CCLVI, CLXXI, c->piscina);
    per (k = I; k <= VIII; k++)
    {
        per (inversa = I; inversa <= VIII; inversa++)
        {
            si (imago_orientationes_componere(inversa, k) == I)
            {
                frange;
            }
        }
        servata = imago_orientare(&referentia, inversa, c->piscina);
        CREDO_AEQUALIS_I32((i32)_erigere(_png_cum_exif(&servata, k,
            c->piscina), CCLVI, c->piscina, &ex, &de),
            (i32)IMAGO_PHOTOGRAPHICA_BENE);
        CREDO_AEQUALIS_I32((i32)de.forma, (i32)IMAGO_FORMA_PNG);
        CREDO_AEQUALIS_I32(de.exif.orientatio, k);
        _aequales(&ex, &parva);
    }
}


/* ==================================================
 * Magnitudines (gravis)
 * ================================================== */

interior vacuum
_planum_probare (
    CredoContextus* c,
               i32  latitudo,
               i32  altitudo,
               i32  orientatio,
               i32  latus,
               i32  scala,
               i32  lat_exspectata,
               i32  alt_exspectata)
{
               Piscina* p;
                chorda  d;
                 Imago  ex;
                 Imago  oraculi;
                 Imago  ad_scalam;
    ImagoPhotographiae  de;

    (vacuum)c;
    p = piscina_generare_dynamicum("planum", (memoriae_index)
        (XVI * MXXIV * MXXIV));
    d = _jpeg_planum_scribere(latitudo, altitudo, IV, FALSUM, p);
    si (orientatio != I)
    {
        d = _jpeg_cum_exif(d, orientatio, 0, 0, p);
    }
    CREDO_AEQUALIS_I32((i32)_erigere(d, latus, p, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32(ex.latitudo, lat_exspectata);
    CREDO_AEQUALIS_I32(ex.altitudo, alt_exspectata);
    ad_scalam = _planum_ad_scalam(latitudo, altitudo, scala, p);
    oraculi = imago_deminuere(&ad_scalam, orientatio >= V
        ? alt_exspectata : lat_exspectata, orientatio >= V
        ? lat_exspectata : alt_exspectata, p);
    oraculi = imago_orientare(&oraculi, orientatio, p);
    _aequales(&ex, &oraculi);
    piscina_destruere(p);
}

interior vacuum
_magnitudines_probare (
    CredoContextus* c)
{
                 Imago plena;
                 Imago exspectata;
                 Imago ex;
    ImagoPhotographiae de;

    CREDO_GRADUS("24 MP -> 1600x1200 (scala II)");
    _planum_probare(c, 5712, 4284, I, MDC, II, MDC, MCC);
    CREDO_GRADUS("24 MP -> 256x192 (scala VIII)");
    _planum_probare(c, 5712, 4284, I, CCLVI, VIII, CCLVI, CXCII);
    CREDO_GRADUS("48 MP -> 1600x1200 (scala IV)");
    _planum_probare(c, 8064, 6048, I, MDC, IV, MDC, MCC);
    CREDO_GRADUS("24 MP orientatio VI -> 1200x1600");
    _planum_probare(c, 5712, 4284, VI, MDC, II, MCC, MDC);

    CREDO_GRADUS("latus 0: magnitudo plena erecta");
    plena       = _fons_lectus(c->piscina);
    exspectata  = imago_orientare(&plena, VI, c->piscina);
    CREDO_AEQUALIS_I32((i32)_erigere(_jpeg_cum_exif(_fons(c->piscina),
        VI, 0, 0, c->piscina), 0, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    _aequales(&ex, &exspectata);
}


/* ==================================================
 * Parva, extrema (Review Focus 3, 4)
 * ================================================== */

interior vacuum
_parva_probare (
    CredoContextus* c)
{
                 Imago referentia;
                 Imago ex;
    ImagoPhotographiae de;

    referentia = _referentia(CCC, CC, c->piscina);
    CREDO_GRADUS("300x200, capsa 1600: non augetur");
    CREDO_AEQUALIS_I32((i32)_erigere(_png_cum_exif(&referentia, 0,
        c->piscina), MDC, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    _aequales(&ex, &referentia);
    CREDO_GRADUS("300x200, capsa 300: aequalis");
    CREDO_AEQUALIS_I32((i32)_erigere(_png_cum_exif(&referentia, 0,
        c->piscina), CCC, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    _aequales(&ex, &referentia);
}

interior vacuum
_extrema_probare (
    CredoContextus* c)
{
                 Imago referentia;
                 Imago exspectata;
                 Imago ex;
    ImagoPhotographiae de;

    CREDO_GRADUS("3x5000 -> 1x256");
    referentia = _referentia(III, V * M, c->piscina);
    exspectata = imago_deminuere(&referentia, I, CCLVI, c->piscina);
    CREDO_AEQUALIS_I32((i32)_erigere(_png_cum_exif(&referentia, 0,
        c->piscina), CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    _aequales(&ex, &exspectata);

    CREDO_GRADUS("5000x3 orientatio VI -> 1x256");
    referentia = _referentia(V * M, III, c->piscina);
    exspectata = imago_deminuere(&referentia, CCLVI, I, c->piscina);
    exspectata = imago_orientare(&exspectata, VI, c->piscina);
    CREDO_AEQUALIS_I32((i32)_erigere(_png_cum_exif(&referentia, VI,
        c->piscina), CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    _aequales(&ex, &exspectata);
}


/* ==================================================
 * Colores
 * ================================================== */

interior vacuum
_colores_probare (
    CredoContextus* c)
{
                chorda fons;
                 Imago basis;
                 Imago conversa;
                 Imago ex;
    ImagoPhotographiae de;
                   i32 sequentiae[II];

    fons = _fons(c->piscina);
    CREDO_NECESSE((i32)_erigere(fons, CCLVI, c->piscina, &basis, &de)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);

    CREDO_GRADUS("P3 convertitur");
    sequentiae[0] = I;
    sequentiae[I] = II;
    CREDO_AEQUALIS_I32((i32)_erigere(_jpeg_cum_profilo(fons,
        PRIMARIAE_P3,
        sequentiae, II, II, c->piscina), CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32((i32)de.profilum,
        (i32)IMAGO_PROFILUM_DISPLAY_P3);
    conversa = _copia(&basis, c->piscina);
    imago_p3_ad_srgb(&conversa);
    _aequales(&ex, &conversa);
    CREDO_VERUM(memcmp(conversa.pixela, basis.pixela,
        (size_t)(CCLVI * CXCII * IV)) != 0);

    CREDO_GRADUS("sRGB et nullum intacta");
    CREDO_AEQUALIS_I32((i32)_erigere(_jpeg_cum_profilo(fons,
        PRIMARIAE_SRGB,
        sequentiae, II, II, c->piscina), CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32((i32)de.profilum, (i32)IMAGO_PROFILUM_SRGB);
    _aequales(&ex, &basis);
    CREDO_AEQUALIS_I32((i32)_erigere(fons, CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32((i32)de.profilum, (i32)IMAGO_PROFILUM_NULLUM);
    _aequales(&ex, &basis);
}


/* ==================================================
 * Recusationes
 * ================================================== */

hic_manens constans i8 CAPUT_HEIF[XXXII] = {
    0, 0, 0, 0x18, 'f', 't', 'y', 'p', 'h', 'e', 'i', 'c', 0, 0, 0, 0,
    'm', 'i', 'f', '1', 'h', 'e', 'i', 'c', 0, 0, 0, 0, 0, 0, 0, 0
};

hic_manens constans i8 NON_IMAGO[XXXII] = {
    'h', 'o', 'c', ' ', 'n', 'o', 'n', ' ', 'e', 's', 't', ' ', 'i',
        'm',
    'a', 'g', 'o', ',', ' ', 's', 'e', 'd', ' ', 'v', 'e', 'r', 'b',
        'a',
    ' ', 's', 'o', 'l'
};

interior vacuum
_recusationes_probare (
    CredoContextus* c)
{
                        chorda  fons;
                        chorda  d;
                         Imago  basis;
                         Imago  ex;
            ImagoPhotographiae  de;
    ImagoPhotographicaOptiones  o;
                       Piscina* p;
                           i32  k;
                           i32  sequentiae[II];
            constans character* nuntius;

    fons = _fons(c->piscina);

    CREDO_GRADUS("octeti nimii ante omnia");
    memset(&o, 0, magnitudo(o));
    o.octeti_maximi = M;
    p = piscina_generare_dynamicum("recusatio", (memoriae_index)MXXIV);
    CREDO_AEQUALIS_I32((i32)imago_photographiam_erigere(fons.datum,
        (i32)fons.mensura, CCLVI, &o, p, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_NIMIS_OCTETORUM);
    CREDO_AEQUALIS_I32((i32)piscina_summa_apex_usus(p), 0);
    piscina_destruere(p);

    CREDO_GRADUS("pixela nimia (praefinita L MP)");
    d = _jpeg_caput_solum(8000, 6251, c->piscina);
    CREDO_AEQUALIS_I32((i32)_erigere(d, CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_NIMIS_PIXELORUM);
    CREDO_AEQUALIS_I32(de.latitudo, 8000);

    CREDO_GRADUS("latus nimium (praefinitum 8192)");
    d = _jpeg_caput_solum(8193, C, c->piscina);
    CREDO_AEQUALIS_I32((i32)_erigere(d, CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_LATUS_NIMIUM);

    CREDO_GRADUS("limites vocantis");
    memset(&o, 0, magnitudo(o));
    o.pixela_maxima = CD * CCC - I;
    CREDO_AEQUALIS_I32((i32)imago_photographiam_erigere(fons.datum,
        (i32)fons.mensura, CCLVI, &o, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_NIMIS_PIXELORUM);
    memset(&o, 0, magnitudo(o));
    o.latus_maximum = CCCXCIX;
    CREDO_AEQUALIS_I32((i32)imago_photographiam_erigere(fons.datum,
        (i32)fons.mensura, CCLVI, &o, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_LATUS_NIMIUM);

    CREDO_GRADUS("CAPUT_HEIF nominata");
    CREDO_AEQUALIS_I32((i32)imago_photographiam_erigere(CAPUT_HEIF,
        XXXII,
        CCLVI, NIHIL, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_FORMA_NON_DECODIFICATA);
    CREDO_AEQUALIS_I32((i32)de.forma, (i32)IMAGO_FORMA_HEIF);
    nuntius = imago_photographica_nuntius(
        IMAGO_PHOTOGRAPHICA_FORMA_NON_DECODIFICATA, de.forma);
    CREDO_NECESSE_NON_NIHIL(nuntius);
    CREDO_VERUM(strstr(nuntius, "HEIF") != NIHIL);

    CREDO_GRADUS("non imago");
    CREDO_AEQUALIS_I32((i32)imago_photographiam_erigere(NON_IMAGO,
        (i32)magnitudo(NON_IMAGO), CCLVI, NIHIL, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_NON_IMAGO);
    CREDO_AEQUALIS_I32((i32)imago_photographiam_erigere(NIHIL, 0, CCLVI,
        NIHIL, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_NON_IMAGO);

    CREDO_GRADUS("truncatum post SOF: mala");
    k = II;
    dum (k + III < (i32)fons.mensura && fons.datum[k + I] != 0xC0)
    {
        k += II + ((i32)fons.datum[k + II] << VIII)
            + (i32)fons.datum[k + III];
    }
    k += II + ((i32)fons.datum[k + II] << VIII) + (i32)fons.datum[k
        + III];
    d.datum    = fons.datum;
    d.mensura  = k;
    CREDO_AEQUALIS_I32((i32)_erigere(d, CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_MALA);
    CREDO_VERUM(de.status_decodificatoris != IMAGO_STATUS_BENE);
    CREDO_AEQUALIS_I32(de.latitudo, CD);

    CREDO_GRADUS("profilum malum: BENE, intactum, notatum");
    CREDO_NECESSE((i32)_erigere(fons, CCLVI, c->piscina, &basis, &de)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    sequentiae[0] = I;
    sequentiae[I] = III;
    CREDO_AEQUALIS_I32((i32)_erigere(_jpeg_cum_profilo(fons,
        PRIMARIAE_P3,
        sequentiae, II, III, c->piscina), CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32((i32)de.profilum, (i32)IMAGO_PROFILUM_MALUM);
    CREDO_VERUM((de.notae & IMAGO_PHOTOGRAPHICA_NOTA_PROFILUM_MALUM)
        != 0);
    _aequales(&ex, &basis);

    CREDO_GRADUS("nuntii omnes");
    per (k = (i32)IMAGO_PHOTOGRAPHICA_BENE;
         k <= (i32)IMAGO_PHOTOGRAPHICA_MEMORIA; k++)
    {
        nuntius = imago_photographica_nuntius(
            (ImagoPhotographicaStatus)k, IMAGO_FORMA_JPEG);
        CREDO_NECESSE_NON_NIHIL(nuntius);
        CREDO_VERUM(strlen(nuntius) > X);
    }
    per (k = (i32)IMAGO_FORMA_HEIF; k <= (i32)IMAGO_FORMA_TIFF; k++)
    {
        nuntius = imago_photographica_nuntius(
            IMAGO_PHOTOGRAPHICA_FORMA_NON_DECODIFICATA, (ImagoForma)k);
        CREDO_VERUM(strstr(nuntius,
            imago_forma_titulus((ImagoForma)k)) != NIHIL);
    }
}


/* ==================================================
 * Dimensiones EXIF
 * ================================================== */

interior vacuum
_dimensiones_exif_probare (
    CredoContextus* c)
{
                chorda fons;
                 Imago ex;
    ImagoPhotographiae de;

    fons = _fons(c->piscina);
    CREDO_GRADUS("EXIF 5712x4284, caput 400x300");
    CREDO_AEQUALIS_I32((i32)_erigere(_jpeg_cum_exif(fons, VI, 5712,
        4284,
        c->piscina), CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_VERUM((de.notae & IMAGO_PHOTOGRAPHICA_NOTA_DIMENSIONES_EXIF)
        != 0);
    CREDO_AEQUALIS_I32(ex.latitudo, CXCII);
    CREDO_AEQUALIS_I32(ex.altitudo, CCLVI);

    CREDO_GRADUS("EXIF congruens");
    CREDO_AEQUALIS_I32((i32)_erigere(_jpeg_cum_exif(fons, VI, CD, CCC,
        c->piscina), CCLVI, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32(
        de.notae & IMAGO_PHOTOGRAPHICA_NOTA_DIMENSIONES_EXIF, 0);
}


/* ==================================================
 * Memoria (gravis lentus): apex piscinae <= terminus capitis
 * ================================================== */

/* TERMINI capitis (imago_photographica.h, MEMORIA) hic iterum scripti:
 * capsa exacta, scala s, deinde summa partium. */
interior i32
_scala_eligere (
    i32 latitudo,
    i32 altitudo,
    i32 lat_d,
    i32 alt_d)
{
    i32 s;

    per (s = VIII; s > I; s /= II)
    {
        si (   (latitudo + s - I) / s >= lat_d
            && (altitudo + s - I) / s >= alt_d)
        {
            redde s;
        }
    }
    redde I;
}

interior i64
_terminus (
    i32 latitudo,
    i32 altitudo,
    b32 progressivus,
    b32 copia_erecta,
    i32 latus)
{
    i32 longum;
    i32 breve;
    i32 lat_d;
    i32 alt_d;
    i32 s;
    i64 lat_s;
    i64 terminus;
    i64 quadra_mcu;
    i64 k_lucis;
    i64 k_chromatis;

    longum  = latitudo > altitudo ? latitudo : altitudo;
    breve   = latitudo > altitudo ? altitudo : latitudo;
    breve = (i32)(((i64)II * breve * latus + longum)
        / ((i64)II * longum));
    lat_d  = latitudo >= altitudo ? latus : breve;
    alt_d  = latitudo >= altitudo ? breve : latus;
    s      = _scala_eligere(latitudo, altitudo, lat_d, alt_d);
    lat_s  = (latitudo + s - I) / s;
    /* emissio (+ copia erecta), accumulatores, tabula columnarum */
    terminus = (i64)lat_d * alt_d * IV * (copia_erecta ? II : I)
        + (i64)lat_d * LXIV + lat_s * VIII;
    /* decodificator: fasciae et plana (per columnam scalae) + fixum */
    terminus += lat_s * TERMINUS_PER_COLUMNAM + TERMINUS_FIXUS;
    si (progressivus)
    {
        /* acervus coefficientium 4:2:0 per quadrum (MCU impleta): II
         * octeti per coefficientem servatum, + VIII (larva LXIV
         * bitorum) si non omnes LXIV servantur; lux (8/s)^2 (IV quadra
         * per MCU), chroma min(8, 16/s)^2 (II componentes) */
        quadra_mcu = (i64)((latitudo + XV) / XVI) *
            ((altitudo + XV) / XVI);
        k_lucis      = (VIII / s) * (VIII / s);
        k_chromatis  = (XVI / s > VIII ? VIII : XVI / s);
        k_chromatis  *= k_chromatis;
        terminus += quadra_mcu * (IV * (II * k_lucis + (k_lucis < LXIV
            ? VIII : 0)) + II * (II * k_chromatis + (k_chromatis < LXIV
            ? VIII : 0)));
    }
    redde terminus;
}

/* Adam7: imago tota (IV F) + fluxus inflatus + emissio */
interior i64
_terminus_adam7 (
    i32 latitudo,
    i32 altitudo,
    i32 lat_d,
    i32 alt_d)
{
    redde (i64)latitudo * altitudo * IV * II + (i64)altitudo * IX
        + (i64)lat_d * alt_d * IV * II + (i64)lat_d * LXIV
        + (i64)latitudo * VIII + TERMINUS_FIXUS;
}

interior vacuum
_memoria_in (
    CredoContextus* c,
               i32  latitudo,
               i32  altitudo,
               b32  progressivus,
               i32  orientatio,
               i32  latus)
{
               Piscina* planum_piscina;
               Piscina* p;
                chorda  d;
                 Imago  ex;
    ImagoPhotographiae  de;
                   i64  apex;
                   i64  terminus;

    (vacuum)c;
    planum_piscina = piscina_generare_dynamicum("planum",
        (memoriae_index)(XVI * MXXIV * MXXIV));
    d = _jpeg_planum_scribere(latitudo, altitudo, IV, progressivus,
        planum_piscina);
    si (orientatio != I)
    {
        d = _jpeg_cum_exif(d, orientatio, 0, 0, planum_piscina);
    }
    p = piscina_generare_dynamicum("erigere", (memoriae_index)
        (MXXIV * MXXIV));
    CREDO_AEQUALIS_I32((i32)_erigere(d, latus, p, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    apex = (i64)piscina_summa_apex_usus(p);
    terminus = _terminus(latitudo, altitudo, progressivus,
        orientatio != I, latus);
    imprimere("  %ux%u %s orientatio %u -> %u: apex %lu, terminus %lu"
        " (%u%%)\n", (insignatus integer)latitudo,
        (insignatus integer)altitudo, progressivus ? "progressivus"
        : "sequentialis", (insignatus integer)orientatio,
        (insignatus integer)latus, (insignatus longus)apex,
        (insignatus longus)terminus,
        (insignatus integer)(apex * C / (terminus ? terminus : I)));
    CREDO_VERUM(apex <= terminus);
    piscina_destruere(p);
    piscina_destruere(planum_piscina);
}

interior vacuum
_memoria_probare (
    CredoContextus* c)
{
                chorda  d;
               Piscina* p;
                 Imago  ex;
    ImagoPhotographiae  de;

    CREDO_GRADUS("24 MP sequentialis");
    _memoria_in(c, 5712, 4284, FALSUM, I, MDC);
    _memoria_in(c, 5712, 4284, FALSUM, VI, MDC);
    _memoria_in(c, 5712, 4284, FALSUM, I, CCLVI);
    CREDO_GRADUS("24 MP progressivus");
    _memoria_in(c, 5712, 4284, VERUM, VI, MDC);
    _memoria_in(c, 5712, 4284, VERUM, I, CCLVI);
    CREDO_GRADUS("48 MP sequentialis");
    _memoria_in(c, 8064, 6048, FALSUM, VI, MDC);
    _memoria_in(c, 8064, 6048, FALSUM, I, CCLVI);
    CREDO_GRADUS("48 MP progressivus");
    _memoria_in(c, 8064, 6048, VERUM, VI, MDC);
    _memoria_in(c, 8064, 6048, VERUM, I, CCLVI);

    CREDO_GRADUS("PNG Adam7");
    d = filum_legere_totum("probationes/fixa/imago_png/rgba8_i.png",
        c->piscina);
    p = piscina_generare_dynamicum("adam7", (memoriae_index)MXXIV);
    CREDO_AEQUALIS_I32((i32)_erigere(d, VIII, p, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    imprimere("  Adam7 %ux%u -> %ux%u: apex %lu\n",
        (insignatus integer)de.latitudo,
        (insignatus integer)de.altitudo,
        (insignatus integer)ex.latitudo,
        (insignatus integer)ex.altitudo,
        (insignatus longus)piscina_summa_apex_usus(p));
    CREDO_VERUM((i64)piscina_summa_apex_usus(p)
        <= _terminus_adam7(de.latitudo, de.altitudo, ex.latitudo,
        ex.altitudo));
    piscina_destruere(p);
}


/* ==================================================
 * T7: recordum et receptiones (spec V.3, D6, D7, D9, D13)
 * ================================================== */

/* TIFF MM plenior: IFD0 (Make, Model, Orientation, Exif, GPS) ad VIII,
 * IFD Exif (DateTimeOriginal, OffsetTimeOriginal, SubSecTimeOriginal,
 * MakerNote) ad 0x60, IFD GPS ad 0xA0, data ab 0x100. GPS rationalia
 * PLANE FICTA ut in probatio_imago_exif.c: 12/1 34/1 5678/100 N,
 * 98/1 76/1 5432/100 W. */
nomen structura {
    constans character* fabricator;
    constans character* exemplar;
                   i32  orientatio;
    constans character* dies;        /* NIHIL = absens */
    constans character* subsec;
    constans character* offset;      /* NIHIL = absens */
                   i32  nota_fabricatoris;  /* octetus in MakerNote */
                   b32  gps;
} CampiPhotographiae;

#define TIFF_DATA_INITIUM 0x100

hic_manens constans i32 GPS_RATIONALIA[XII] = {
    12, 1, 34, 1, 5678, 100,
    98, 1, 76, 1, 5432, 100
};

nomen structura {
     i8 datum[DCCLXVIII];
    i32 data;   /* positus proximus in area datorum */
} TiffPlenus;

/* valor > IV octetis in aream datorum; redde offset */
interior i32
_tiff_data (
       TiffPlenus* t,
      constans i8* valor,
              i32  n)
{
    i32 positus;

    positus = t->data;
    memcpy(t->datum + positus, valor, (size_t)n);
    t->data += (n + I) & ~(i32)I;
    redde positus;
}

interior vacuum
_tiff_ascii (
                TiffPlenus* t,
                       i32  sedes,
                       i32  signum,
        constans character* textus)
{
    i32 n;

    n = (i32)strlen(textus) + I;
    _duo_ponere(t->datum + sedes, signum);
    _duo_ponere(t->datum + sedes + II, II);
    _quattuor_ponere(t->datum + sedes + IV, n);
    si (n <= IV)
    {
        memset(t->datum + sedes + VIII, 0, (size_t)IV);
        memcpy(t->datum + sedes + VIII, textus, (size_t)n);
    }
    alioquin
    {
        _quattuor_ponere(t->datum + sedes + VIII, _tiff_data(t,
            (constans i8*)textus, n));
    }
}

interior vacuum
_tiff_simplex (
    TiffPlenus* t,
           i32  sedes,
           i32  signum,
           i32  typus,
           i32  numerus,
           i32  valor)
{
    _duo_ponere(t->datum + sedes, signum);
    _duo_ponere(t->datum + sedes + II, typus);
    _quattuor_ponere(t->datum + sedes + IV, numerus);
    _quattuor_ponere(t->datum + sedes + VIII, valor);
}

interior i32
_tiff_plenum_scribere (
                     TiffPlenus* t,
    constans CampiPhotographiae* f)
{
    i32 n;
    i32 sedes;
     i8 rationalia[XXIV];
     i8 nota[XVI];
    i32 k;

    memset(t, 0, magnitudo(*t));
    t->data = TIFF_DATA_INITIUM;
    memcpy(t->datum, "MM\0*\0\0\0\x08", (size_t)VIII);

    /* IFD0 */
    n = f->gps ? V : IV;
    _duo_ponere(t->datum + VIII, n);
    sedes = X;
    _tiff_ascii(t, sedes, 0x010F, f->fabricator);
    sedes += XII;
    _tiff_ascii(t, sedes, 0x0110, f->exemplar);
    sedes += XII;
    _tiff_simplex(t, sedes, 0x0112, III, I, f->orientatio << XVI);
    sedes += XII;
    _tiff_simplex(t, sedes, 0x8769, IV, I, 0x60);
    sedes += XII;
    si (f->gps)
    {
        _tiff_simplex(t, sedes, 0x8825, IV, I, 0xA0);
        sedes += XII;
    }
    _quattuor_ponere(t->datum + sedes, 0);

    /* IFD Exif */
    n = (f->dies != NIHIL ? I : 0) + (f->offset != NIHIL ? I : 0)
        + (f->subsec != NIHIL ? I : 0) + I;
    _duo_ponere(t->datum + 0x60, n);
    sedes = 0x62;
    si (f->dies != NIHIL)
    {
        _tiff_ascii(t, sedes, 0x9003, f->dies);
        sedes += XII;
    }
    si (f->offset != NIHIL)
    {
        _tiff_ascii(t, sedes, 0x9011, f->offset);
        sedes += XII;
    }
    si (f->subsec != NIHIL)
    {
        _tiff_ascii(t, sedes, 0x9291, f->subsec);
        sedes += XII;
    }
    memcpy(nota, "Apple iOS\0\0\x01MM", (size_t)XIV);
    nota[XIV]  = (i8)f->nota_fabricatoris;
    nota[XV]   = 0;
    _tiff_simplex(t, sedes, 0x927C, VII, XVI, _tiff_data(t, nota, XVI));
    sedes += XII;
    _quattuor_ponere(t->datum + sedes, 0);

    /* IFD GPS */
    si (f->gps)
    {
        _duo_ponere(t->datum + 0xA0, IV);
        _tiff_ascii(t, 0xA2, 0x0001, "N");
        per (k = 0; k < VI; k++)
        {
            _quattuor_ponere(rationalia + k * IV, GPS_RATIONALIA[k]);
        }
        _tiff_simplex(t, 0xAE, 0x0002, V, III, _tiff_data(t, rationalia,
            XXIV));
        _tiff_ascii(t, 0xBA, 0x0003, "W");
        per (k = 0; k < VI; k++)
        {
            _quattuor_ponere(rationalia + k * IV, GPS_RATIONALIA[VI
                + k]);
        }
        _tiff_simplex(t, 0xC6, 0x0004, V, III, _tiff_data(t, rationalia,
            XXIV));
        _quattuor_ponere(t->datum + 0xD2, 0);
    }
    redde t->data;
}

interior chorda
_jpeg_photographiae (
    constans CampiPhotographiae* f,
                        Piscina* piscina)
{
        TiffPlenus  t;
    SegmentumNovum  s;
                i8* p;
               i32  n;

    n = _tiff_plenum_scribere(&t, f);
    p = (i8*)piscina_allocare(piscina, (memoriae_index)(n + VI));
    memcpy(p, "Exif\0\0", (size_t)VI);
    memcpy(p + VI, t.datum, (size_t)n);
    s.signum     = 0xE1;
    s.oneratio   = p;
    s.longitudo  = n + VI;
    redde _jpeg_inserere(_fons(piscina), &s, I, piscina);
}

/* campi missionis Safari (iPhone 15 Pro Max, 2026-12-02) */
interior CampiPhotographiae
_campi_telephoni (vacuum)
{
    CampiPhotographiae f;

    f.fabricator         = "Apple";
    f.exemplar           = "iPhone 15 Pro Max";
    f.orientatio         = VI;
    f.dies               = "2026:12:02 01:33:32";
    f.subsec             = "281";
    f.offset             = "-05:00";
    f.nota_fabricatoris  = 0x11;
    f.gps                = VERUM;
    redde f;
}

hic_manens constans i32 LATERA[II] = { CCLVI, MDC };

interior b32
_continet (
           chorda  fenum,
      constans i8* acus,
              i32  n)
{
    i32 k;

    per (k = 0; k + n <= (i32)fenum.mensura; k++)
    {
        si (memcmp(fenum.datum + k, acus, (size_t)n) == 0)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_continet_literas (
                 chorda  fenum,
     constans character* acus)
{
    redde _continet(fenum, (constans i8*)acus, (i32)strlen(acus));
}

interior vacuum
_recordum_probare (
    CredoContextus* c)
{
    CampiPhotographiae f;
                chorda d;
                chorda exemplaria[II];
                chorda textus;
                chorda iterum;
         ImagoRecordum r;
         ImagoRecordum lectum;
                 Imago ex;
    ImagoPhotographiae de;
                    i8 friatio[XXXII];
          ImagoFructus png;

    f = _campi_telephoni();
    d = _jpeg_photographiae(&f, c->piscina);
    CREDO_GRADUS("campi");
    CREDO_AEQUALIS_I32((i32)imago_recordum_facere(d.datum,
        (i32)d.mensura,
        LATERA, II, NIHIL, c->piscina, &r, exemplaria),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    sha256_friare(d.datum, (i32)d.mensura, friatio);
    CREDO_OCTETI_AEQUALES(r.friatio, friatio, XXXII);
    CREDO_AEQUALIS_I32((i32)r.octeti, (i32)d.mensura);
    CREDO_AEQUALIS_I32((i32)r.forma, (i32)IMAGO_FORMA_JPEG);
    CREDO_AEQUALIS_I32(r.latitudo, CD);
    CREDO_AEQUALIS_I32(r.altitudo, CCC);
    CREDO_AEQUALIS_I32(r.exif.orientatio, VI);
    CREDO_VERUM(r.exif.gps_praesens);
    CREDO_AEQUALIS_I32((i32)r.profilum, (i32)IMAGO_PROFILUM_NULLUM);
    CREDO_AEQUALIS_I32(r.recepta_versio,
        IMAGO_PHOTOGRAPHICA_RECEPTA_VERSIO);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.identitas_captionis,
        "Apple|iPhone 15 Pro Max|2026:12:02 01:33:32|281|-05:00");

    CREDO_GRADUS("exemplaria");
    CREDO_AEQUALIS_I32(r.exemplaria_numerus, II);
    CREDO_AEQUALIS_I32(r.exemplaria[0].latus_longum, CCLVI);
    CREDO_AEQUALIS_I32(r.exemplaria[0].latitudo, CXCII);
    CREDO_AEQUALIS_I32(r.exemplaria[0].altitudo, CCLVI);
    CREDO_LITERAE_AEQUALES(r.exemplaria[0].forma, "PNG");
    sha256_friare(exemplaria[0].datum, (i32)exemplaria[0].mensura,
        friatio);
    CREDO_OCTETI_AEQUALES(r.exemplaria[0].friatio, friatio, XXXII);
    /* capsa 1600 maior: magnitudo propria erecta */
    CREDO_AEQUALIS_I32(r.exemplaria[I].latitudo, CCC);
    CREDO_AEQUALIS_I32(r.exemplaria[I].altitudo, CD);
    /* exemplar PNG = imago vocationis */
    png = imago_caricare_ex_memoria(exemplaria[0].datum,
        (i32)exemplaria[0].mensura, c->piscina);
    CREDO_NECESSE(png.successus);
    CREDO_NECESSE((i32)_erigere(d, CCLVI, c->piscina, &ex, &de)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    _aequales(&png.imago, &ex);

    CREDO_GRADUS("iter circulare octetim");
    textus = imago_recordum_scribere(&r, c->piscina);
    CREDO_VERUM(imago_recordum_legere(textus, c->piscina, &lectum));
    iterum = imago_recordum_scribere(&lectum, c->piscina);
    CREDO_CHORDA_AEQUALIS(textus, iterum);
    CREDO_OCTETI_AEQUALES(lectum.friatio, r.friatio, XXXII);
    CREDO_AEQUALIS_I32(lectum.exif.captio.millesimae, CCLXXXI);
    CREDO_AEQUALIS_I32(lectum.exemplaria_numerus, II);
    CREDO_CHORDA_AEQUALIS(lectum.identitas_captionis,
        r.identitas_captionis);
    imprimere("%.*s\n", (integer)textus.mensura,
        (character*)textus.datum);

    CREDO_GRADUS("textus hostilis cum virgula: <@exemplar=>");
    f.exemplar  = "x \"q\" & <y> 100% \xC3\xA9";
    d           = _jpeg_photographiae(&f, c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &r, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    textus = imago_recordum_scribere(&r, c->piscina);
    CREDO_VERUM(imago_recordum_legere(textus, c->piscina, &lectum));
    CREDO_LITERAE_AEQUALES(lectum.exif.exemplar, f.exemplar);
    CREDO_CHORDA_AEQUALIS(lectum.identitas_captionis,
        r.identitas_captionis);
    iterum = imago_recordum_scribere(&lectum, c->piscina);
    CREDO_CHORDA_AEQUALIS(textus, iterum);

    CREDO_GRADUS("textus hostilis sine virgula: inscriptum");
    f.exemplar  = "a\tb <c> & 100% \xE9\x01";
    d           = _jpeg_photographiae(&f, c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &r, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    textus = imago_recordum_scribere(&r, c->piscina);
    CREDO_VERUM(imago_recordum_legere(textus, c->piscina, &lectum));
    CREDO_LITERAE_AEQUALES(lectum.exif.exemplar, f.exemplar);
    CREDO_CHORDA_AEQUALIS(imago_recordum_scribere(&lectum, c->piscina),
        textus);

    CREDO_GRADUS("textus malus: FALSUM");
    CREDO_FALSUM(imago_recordum_legere(chorda_ex_literis(
        "<photographia", c->piscina), c->piscina, &lectum));
    CREDO_FALSUM(imago_recordum_legere(chorda_ex_literis(
        "<photographia friatio=\"zz\"/>", c->piscina), c->piscina,
        &lectum));
}

interior vacuum
_sine_loco_probare (
    CredoContextus* c)
{
    CampiPhotographiae  f;
                chorda  d;
                chorda  exemplaria[II];
                chorda  textus;
         ImagoRecordum  r;
         ImagoReceptio  receptio;
                    i8  rationalia[XII];
                   i32  k;
                   i32  m;
    constans character* formae[VIII] = {
        "5678", "5432", "12.58", "99.28", "162e", "162E", "1538",
            "56.78"
    };

    f = _campi_telephoni();
    d = _jpeg_photographiae(&f, c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, II, NIHIL, c->piscina, &r, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    /* originale ipsum rationalia tenet (probatio probationis) */
    per (k = 0; k < III; k++)
    {
        _quattuor_ponere(rationalia + k * IV, GPS_RATIONALIA[k * II]);
    }
    CREDO_VERUM(_continet(d, rationalia + VIII, IV));

    memset(&receptio, 0, magnitudo(receptio));
    memcpy(receptio.friatio_originalis, r.friatio, (size_t)XXXII);
    receptio.mittens  = chorda_ex_literis("telephonum", c->piscina);
    receptio.nota     = chorda_ex_literis("hortus", c->piscina);

    per (m = 0; m < III; m++)
    {
        textus = m == 0 ? imago_recordum_scribere(&r, c->piscina)
            : m == I ? imago_receptionem_scribere(&receptio, c->piscina)
            : exemplaria[0];
        CREDO_GRADUS(m == 0 ? "recordum" : m == I ? "receptio"
            : "exemplaria PNG");
        per (k = 0; k < VIII; k++)
        {
            CREDO_FALSUM(_continet_literas(textus, formae[k]));
        }
        per (k = 0; k < VI; k++)
        {
            _quattuor_ponere(rationalia, GPS_RATIONALIA[k]);
            si (GPS_RATIONALIA[k] > C)
            {
                CREDO_FALSUM(_continet(textus, rationalia, IV));
            }
        }
    }
    CREDO_FALSUM(_continet_literas(exemplaria[0], "eXIf"));
    CREDO_FALSUM(_continet_literas(exemplaria[I], "eXIf"));
    CREDO_FALSUM(_continet_literas(exemplaria[I], "5678"));
}

interior vacuum
_regeneratio_probare (
    CredoContextus* c)
{
    CampiPhotographiae  f;
                chorda  d;
                chorda  exemplaria[II];
         ImagoRecordum  prima;
         ImagoRecordum  secunda;
               Piscina* p;
                   i32  k;

    f = _campi_telephoni();
    d = _jpeg_photographiae(&f, c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, II, NIHIL, c->piscina, &prima, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    /* exemplaria deleta: piscina nova, iterum facta */
    p = piscina_generare_dynamicum("regeneratio", (memoriae_index)
        (MXXIV * MXXIV));
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, II, NIHIL, p, &secunda, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    per (k = 0; k < II; k++)
    {
        CREDO_OCTETI_AEQUALES(prima.exemplaria[k].friatio,
            secunda.exemplaria[k].friatio, XXXII);
    }
    CREDO_CHORDA_AEQUALIS(imago_recordum_scribere(&prima, c->piscina),
        imago_recordum_scribere(&secunda, c->piscina));
    piscina_destruere(p);
}

interior vacuum
_receptiones_probare (
    CredoContextus* c)
{
    CampiPhotographiae f;
                chorda d;
                chorda exemplaria[II];
         ImagoRecordum prima;
         ImagoRecordum secunda;
         ImagoReceptio a;
         ImagoReceptio b;
         ImagoReceptio lecta;
                chorda textus;

    f = _campi_telephoni();
    d = _jpeg_photographiae(&f, c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &prima, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &secunda, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_GRADUS("idem octeti: clavis una");
    CREDO_OCTETI_AEQUALES(prima.friatio, secunda.friatio, XXXII);

    CREDO_GRADUS("receptiones duae ad eandem clavem");
    memset(&a, 0, magnitudo(a));
    memcpy(a.friatio_originalis, prima.friatio, (size_t)XXXII);
    a.mittens = chorda_ex_literis("telephonum Frani", c->piscina);
    a.nota = chorda_ex_literis("prima", c->piscina);
    a.tempus_receptionis.millesimae_unix = 1764660815000;
    a.tempus_receptionis.praesens = VERUM;
    b = a;
    memcpy(b.friatio_originalis, secunda.friatio, (size_t)XXXII);
    b.nota = chorda_ex_literis("iterum missa", c->piscina);
    b.tempus_receptionis.millesimae_unix = 1764661000000;
    textus = imago_receptionem_scribere(&b, c->piscina);
    CREDO_VERUM(imago_receptionem_legere(textus, c->piscina, &lecta));
    CREDO_OCTETI_AEQUALES(lecta.friatio_originalis, prima.friatio,
        XXXII);
    CREDO_CHORDA_AEQUALIS_LITERIS(lecta.nota, "iterum missa");
    CREDO_CHORDA_AEQUALIS(imago_receptionem_scribere(&lecta,
        c->piscina),
        textus);
    CREDO_FALSUM(imago_receptionem_legere(chorda_ex_literis(
        "<receptio/>", c->piscina), c->piscina, &lecta));
}

interior vacuum
_identitas_probare (
    CredoContextus* c)
{
    CampiPhotographiae f;
                chorda d;
                chorda e;
                chorda exemplaria[II];
         ImagoRecordum prima;
         ImagoRecordum secunda;

    CREDO_GRADUS("nota fabricatoris alia: claves duae, identitas una");
    f                    = _campi_telephoni();
    d                    = _jpeg_photographiae(&f, c->piscina);
    f.nota_fabricatoris  = 0x22;
    e                    = _jpeg_photographiae(&f, c->piscina);
    CREDO_AEQUALIS_I32((i32)d.mensura, (i32)e.mensura);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &prima, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_NECESSE((i32)imago_recordum_facere(e.datum, (i32)e.mensura,
        LATERA, 0, NIHIL, c->piscina, &secunda, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_VERUM(memcmp(prima.friatio, secunda.friatio, (size_t)XXXII)
        != 0);
    CREDO_CHORDA_AEQUALIS(prima.identitas_captionis,
        secunda.identitas_captionis);
    CREDO_CHORDA_NON_VACUA(prima.identitas_captionis);

    CREDO_GRADUS("sine DateTimeOriginal: identitas vacua");
    f       = _campi_telephoni();
    f.dies  = NIHIL;
    d       = _jpeg_photographiae(&f, c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &prima, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_CHORDA_VACUA(prima.identitas_captionis);
    CREDO_FALSUM(_continet_literas(imago_recordum_scribere(&prima,
        c->piscina), "identitas"));

    CREDO_GRADUS("sine EXIF: identitas vacua");
    d = _fons(c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &prima, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_CHORDA_VACUA(prima.identitas_captionis);
}

interior vacuum
_tempora_probare (
    CredoContextus* c)
{
    CampiPhotographiae f;
                chorda d;
                chorda exemplaria[II];
                chorda textus;
         ImagoRecordum r;
         ImagoRecordum lectum;
         ImagoReceptio receptio;
         ImagoReceptio lecta;

    CREDO_GRADUS("captio cum offset");
    f = _campi_telephoni();
    d = _jpeg_photographiae(&f, c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &r, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    textus = imago_recordum_scribere(&r, c->piscina);
    CREDO_VERUM(_continet_literas(textus, "dies=\"2026-12-02\""));
    CREDO_VERUM(_continet_literas(textus, "hora=\"01:33:32\""));
    CREDO_VERUM(_continet_literas(textus, "offset=\"-05:00\""));
    CREDO_VERUM(_continet_literas(textus, "fons=\"exif\""));
    CREDO_FALSUM(_continet_literas(textus, "zona=\"ignota\""));

    CREDO_GRADUS("offset absens: zona ignota");
    f.offset  = NIHIL;
    d         = _jpeg_photographiae(&f, c->piscina);
    CREDO_NECESSE((i32)imago_recordum_facere(d.datum, (i32)d.mensura,
        LATERA, 0, NIHIL, c->piscina, &r, exemplaria)
        == (i32)IMAGO_PHOTOGRAPHICA_BENE);
    textus = imago_recordum_scribere(&r, c->piscina);
    CREDO_VERUM(_continet_literas(textus, "zona=\"ignota\""));
    CREDO_FALSUM(_continet_literas(textus, "offset="));
    CREDO_VERUM(imago_recordum_legere(textus, c->piscina, &lectum));
    CREDO_FALSUM(lectum.exif.captio.zona_nota);
    CREDO_VERUM(lectum.exif.captio.praesens);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.identitas_captionis,
        "Apple|iPhone 15 Pro Max|2026:12:02 01:33:32|281|");

    CREDO_GRADUS("receptio: mittens et receptio separata");
    memset(&receptio, 0, magnitudo(receptio));
    memcpy(receptio.friatio_originalis, r.friatio, (size_t)XXXII);
    receptio.mittens = chorda_ex_literis("telephonum", c->piscina);
    receptio.nota = chorda_ex_literis("", c->piscina);
    receptio.tempus_mittentis.millesimae_unix = 1764660812281;
    receptio.tempus_mittentis.praesens = VERUM;
    receptio.tempus_receptionis.millesimae_unix = 1764660815000;
    receptio.tempus_receptionis.praesens = VERUM;
    textus = imago_receptionem_scribere(&receptio, c->piscina);
    CREDO_VERUM(_continet_literas(textus, "fons=\"mittens\""));
    CREDO_VERUM(_continet_literas(textus, "fons=\"receptio\""));
    CREDO_VERUM(imago_receptionem_legere(textus, c->piscina, &lecta));
    CREDO_VERUM(lecta.tempus_mittentis.praesens);
    CREDO_VERUM(lecta.tempus_mittentis.millesimae_unix
        == 1764660812281);
    CREDO_VERUM(lecta.tempus_receptionis.millesimae_unix
        == 1764660815000);

    CREDO_GRADUS("tempus mittentis absens");
    receptio.tempus_mittentis.praesens = FALSUM;
    textus = imago_receptionem_scribere(&receptio, c->piscina);
    CREDO_FALSUM(_continet_literas(textus, "fons=\"mittens\""));
    CREDO_VERUM(imago_receptionem_legere(textus, c->piscina, &lecta));
    CREDO_FALSUM(lecta.tempus_mittentis.praesens);
    CREDO_VERUM(lecta.tempus_receptionis.praesens);
}


/* ==================================================
 * Via vera (T9): photographia telephoni vera (IMG_2316, iPhone 15 Pro
 * Max per Safari, orientatio VI), IFD GPS per gps_delere.py nullato.
 * Exemplaria aurea post aspectum Frani (2026-12-03) fixa.
 * ================================================== */

#define VERA_VIA \
    "probationes/fixa/imago_photographica/iphone_safari_6.jpg"

/* numerus TIFF n octetorum (II aut IV) ordine dato */
interior i64
_tiff_numerus (
     constans i8* p,
             b32  ordo_magnus,
             i32  n)
{
    i64 valor = 0;
    i32 k;

    per (k = 0; k < n; k++)
    {
        valor = (valor << VIII) | p[ordo_magnus ? k : n - I - k];
    }
    redde valor;
}

/* CUSTOS FIXI: IFD GPS primi APP1 Exif adest et OMNES octeti valorum
 * eius nulli sunt (in introitu et extra). Redde numerum introituum, aut
 * 0 si structura mala aut valor quisquam non nullus - photographia non
 * deleta hic numquam stare potest. Numquam valores imprimit. */
interior i32
_gps_nullum (
    chorda d)
{
    hic_manens constans i64 MAGNITUDINES[XIII] = {
        0, I, I, II, IV, VIII, I, I, II, IV, VIII, IV, VIII
    };
             i64 p;
             i64 basis;
             i64 finis;
             i64 ifd;
             i64 gps = 0;
             i64 numerus;
             i64 k;
             i64 j;
             b32 ordo_magnus;

    per (p = 0; p + X <= (i64)d.mensura; p++)
    {
        si (   d.datum[p] == 0xFF && d.datum[p + I] == 0xE1
            && memcmp(d.datum + p + IV, "Exif\0\0", (size_t)VI) == 0)
        {
            frange;
        }
    }
    si (p + X > (i64)d.mensura)
    {
        redde 0;
    }
    finis = p + II + _tiff_numerus(d.datum + p + II, VERUM, II);
    basis = p + X;
    si (finis > (i64)d.mensura || basis + VIII > finis)
    {
        redde 0;
    }
    ordo_magnus  = d.datum[basis] == 'M';
    ifd          = basis + _tiff_numerus(d.datum + basis + IV,
        ordo_magnus, IV);
    si (ifd + II > finis)
    {
        redde 0;
    }
    numerus = _tiff_numerus(d.datum + ifd, ordo_magnus, II);
    per (k = 0; k < numerus && ifd + II + XII * (k + I) <= finis; k++)
    {
        constans i8* introitus = d.datum + ifd + II + XII * k;

        si (_tiff_numerus(introitus, ordo_magnus, II) == 0x8825)
        {
            gps = basis + _tiff_numerus(introitus + VIII, ordo_magnus,
                IV);
        }
    }
    si (gps == 0 || gps + II > finis)
    {
        redde 0;
    }
    numerus = _tiff_numerus(d.datum + gps, ordo_magnus, II);
    per (k = 0; k < numerus; k++)
    {
         constans i8* introitus = d.datum + gps + II + XII * k;
                 i64  genus;
                 i64  n;
                 i64  sedes;

        si (gps + II + XII * (k + I) > finis)
        {
            redde 0;
        }
        genus  = _tiff_numerus(introitus + II, ordo_magnus, II);
        n      = (genus < XIII ? MAGNITUDINES[genus] : I)
            * _tiff_numerus(introitus + IV, ordo_magnus, IV);
        sedes  = n <= IV ? (i64)(introitus + VIII - d.datum)
            : basis + _tiff_numerus(introitus + VIII, ordo_magnus, IV);
        si (sedes + n > finis)
        {
            redde 0;
        }
        per (j = 0; j < n; j++)
        {
            si (d.datum[sedes + j] != 0)
            {
                redde 0;
            }
        }
    }
    redde (i32)numerus;
}

/* friatio ut hex minusculae (LXV) */
interior vacuum
_hex_ponere (
    constans i8* friatio,
      character* hex)
{
    i32 k;

    per (k = 0; k < XXXII; k++)
    {
        (vacuum)sprintf(hex + k * II, "%02x", (insignatus)friatio[k]);
    }
}

interior vacuum
_via_vera_probare (
    CredoContextus* c)
{
                chorda d;
                chorda exemplaria[II];
                chorda textus;
         ImagoRecordum r;
                 Imago ex;
    ImagoPhotographiae de;
                    i8 friatio[XXXII];
             character hex[LXV];

    d = filum_legere_totum(VERA_VIA, c->piscina);
    CREDO_NECESSE(d.mensura == 3883032);

    CREDO_GRADUS("fixum sine loco");
    CREDO_AEQUALIS_I32(_gps_nullum(d), XV);

    CREDO_GRADUS("erigere 1600");
    CREDO_AEQUALIS_I32((i32)imago_photographiam_erigere(d.datum,
        (i32)d.mensura, MDC, NIHIL, c->piscina, &ex, &de),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    CREDO_AEQUALIS_I32(ex.latitudo, MCC);
    CREDO_AEQUALIS_I32(ex.altitudo, MDC);
    CREDO_AEQUALIS_I32(de.latitudo, 5712);
    CREDO_AEQUALIS_I32(de.altitudo, 4284);
    CREDO_AEQUALIS_I32(de.exif.orientatio, VI);
    CREDO_AEQUALIS_I32((i32)de.profilum,
        (i32)IMAGO_PROFILUM_DISPLAY_P3);
    CREDO_VERUM(de.exif.gps_praesens);

    CREDO_GRADUS("recordum");
    CREDO_AEQUALIS_I32((i32)imago_recordum_facere(d.datum,
        (i32)d.mensura, LATERA, II, NIHIL, c->piscina, &r, exemplaria),
        (i32)IMAGO_PHOTOGRAPHICA_BENE);
    sha256_friare(d.datum, (i32)d.mensura, friatio);
    CREDO_OCTETI_AEQUALES(r.friatio, friatio, XXXII);
    CREDO_VERUM(r.exif.gps_praesens);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.identitas_captionis,
        "Apple|iPhone 15 Pro Max|2026:12:02 01:33:32|281|-05:00");
    textus = imago_recordum_scribere(&r, c->piscina);
    CREDO_VERUM(_continet_literas(textus, "dies=\"2026-12-02\""));
    CREDO_VERUM(_continet_literas(textus, "hora=\"01:33:32\""));
    CREDO_VERUM(_continet_literas(textus, "millesimae=\"281\""));
    CREDO_VERUM(_continet_literas(textus, "offset=\"-05:00\""));
    CREDO_VERUM(_continet_literas(textus, "fons=\"exif\""));
    CREDO_VERUM(_continet_literas(textus, "fabricator=\"Apple\""));
    CREDO_VERUM(_continet_literas(textus, "<gps praesens=\"ita\"/>"));

    CREDO_GRADUS("exemplaria aurea");
    CREDO_AEQUALIS_I32(r.exemplaria_numerus, II);
    CREDO_AEQUALIS_I32(r.exemplaria[0].latitudo, CXCII);
    CREDO_AEQUALIS_I32(r.exemplaria[0].altitudo, CCLVI);
    CREDO_AEQUALIS_I32(r.exemplaria[I].latitudo, MCC);
    CREDO_AEQUALIS_I32(r.exemplaria[I].altitudo, MDC);
    _hex_ponere(r.exemplaria[0].friatio, hex);
    CREDO_LITERAE_AEQUALES(hex,
        "1ba7cbaa7d86f9ee94a22cf863223bac"
        "084b16974800c88da2795a58ccf07384");
    _hex_ponere(r.exemplaria[I].friatio, hex);
    CREDO_LITERAE_AEQUALES(hex,
        "5d28c18ae422504388f29ea6ee1f5a41"
        "31e89869b74efa107f562217dcdaa270");
    CREDO_FALSUM(_continet_literas(exemplaria[0], "eXIf"));
    CREDO_FALSUM(_continet_literas(exemplaria[I], "eXIf"));
    CREDO_FALSUM(_continet_literas(exemplaria[I], "Exif"));
}


/* ==================================================
 * Hostilis (T10): truncatio ad omnem longitudinem et corruptio ad omnem
 * positum (0x00, 0xFF, ^0x01, ^0x80; PNG etiam CRC refecto) per
 * vocationem totam, in filio, datum ad finem custodiae
 * ================================================== */

#define HOSTILIS_LATUS  CCLVI
#define MORA_HOSTILIS   600000
#define PAGINA_MAGNA    (XVI * MXXIV)

/* in filio: exit() quisquam (piscina_allocare fatalis exire(I)
 * vocat) in signum vertitur - credo exitum normalem cum quovis codice
 * praeterire sinit. Tractator solum DUM expressio currit vetat
 * (_exitum_vetare ... _exitum_permittere): sub furca filius per
 * _exit finit et tractatorem numquam vocat, sed sub custode Windows
 * aut CREDO_ISOLATIO=intra expressio IN HOC processu currit, et
 * tractator perpetuus finem bonum probationis ipsius abrumperet
 * (inventum experimento intra, 2026-12-10) */
hic_manens b32 _exitus_vetatur  = FALSUM;
hic_manens b32 _exitus_positus  = FALSUM;

interior vacuum
_exitus_vetitus (vacuum)
{
    si (_exitus_vetatur)
    {
        abort();
    }
}

interior vacuum
_exitum_vetare (vacuum)
{
    si (!_exitus_positus)
    {
        (vacuum)atexit(_exitus_vetitus);
        _exitus_positus = VERUM;
    }
    _exitus_vetatur = VERUM;
}

interior vacuum
_exitum_permittere (vacuum)
{
    _exitus_vetatur = FALSUM;
}

/* purgare sectionum quae exitum vetant: status inter sectiones non
 * manet. Tractator iterum poni potest - sine vetatione nihil agit */
interior vacuum
_exitus_purgare (
    CredoContextus* c)
{
    (vacuum)c;
    _exitus_vetatur = FALSUM;
    _exitus_positus = FALSUM;
}

/* regio 'spatium' octetorum cui regio NON MAPPATA sequitur: lectio
 * ultra datum + mensura = SIGSEGV (receptum probatio_imago_hostilis) */
interior i8*
_custodiam_creare (
    i32 spatium)
{
    i8* sedes = (i8*)mmap(NIHIL, (size_t)(II * spatium),
        PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -I, 0);

    si ((vacuum*)sedes == MAP_FAILED)
    {
        redde NIHIL;
    }
    (vacuum)munmap(sedes + spatium, (size_t)spatium);
    redde sedes;
}

/* CRC omnium fragmentorum PNG reficere, ut corruptio ultra CRC ad
 * eXIf et IDAT perveniat (COPIA ex probatio_imago_hostilis.c) */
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
        _quattuor_ponere(datum + positus + VIII + longitudo, crc);
        positus += longitudo + XII;
    }
}

/* status typatus; BENE = imago tota magnitudinis exactae quam caput,
 * orientatio et capsa dicunt; aliter nulla (numquam partialis) */
interior b32
_hostilis_licitus (
          ImagoPhotographicaStatus  status,
                    constans Imago* ex,
       constans ImagoPhotographiae* de)
{
    i32 latitudo;
    i32 altitudo;
    i32 longum;
    i32 breve;
    i32 latus;
    i32 minor;

    si ((i32)status > (i32)IMAGO_PHOTOGRAPHICA_MEMORIA)
    {
        redde FALSUM;
    }
    si (status != IMAGO_PHOTOGRAPHICA_BENE)
    {
        redde ex->pixela == NIHIL && ex->latitudo == 0
            && ex->altitudo == 0;
    }
    si (de->exif.orientatio < I || de->exif.orientatio > VIII)
    {
        redde FALSUM;
    }
    latitudo  = de->exif.orientatio >= V ? de->altitudo : de->latitudo;
    altitudo  = de->exif.orientatio >= V ? de->latitudo : de->altitudo;
    longum    = latitudo >= altitudo ? latitudo : altitudo;
    breve     = latitudo >= altitudo ? altitudo : latitudo;
    latus     = longum < HOSTILIS_LATUS ? longum : HOSTILIS_LATUS;
    minor    = (i32)(((i64)II * breve * latus + longum)
        / ((i64)II * longum));
    minor    = minor < I ? I : minor;
    redde ex->pixela != NIHIL
        && ex->latitudo == (latitudo >= altitudo ? latus : minor)
        && ex->altitudo == (latitudo >= altitudo ? minor : latus);
}

/* recordum eorundem octetorum: scribere(legere(t)) == t etiam cum
 * textu EXIF hostili */
interior b32
_recordum_circulus (
    constans i8* datum,
            i32  n,
        Piscina* piscina)
{
    ImagoRecordum r;
    ImagoRecordum lectum;
           chorda t;
           chorda iterum;

    (vacuum)imago_recordum_facere(datum, n, LATERA, 0, NIHIL, piscina,
        &r, NIHIL);
    t = imago_recordum_scribere(&r, piscina);
    si (!imago_recordum_legere(t, piscina, &lectum))
    {
        redde FALSUM;
    }
    iterum = imago_recordum_scribere(&lectum, piscina);
    redde t.mensura == iterum.mensura
        && memcmp(t.datum, iterum.datum, (size_t)t.mensura) == 0;
}

interior i8
_corrumpere (
     i8 octetus,
    i32 genus)
{
    commutatio (genus)
    {
        casus 0:
            redde 0x00;
        casus I:
            redde 0xFF;
        casus II:
            redde (i8)(octetus ^ 0x01);
        ordinarius:
            redde (i8)(octetus ^ 0x80);
    }
}

/* in filio: fructus illicitus -> nuntius (positus, genus) et abort() */
interior vacuum
_hostilis_verrere (
                 chorda  integrum,
                    b32  truncatio,
                    b32  crc,
    constans character*  titulus)
{
               Piscina* piscina   = piscina_generare_dynamicum(
                   "hostilis", LXIV * MXXIV);
                   i32 n         = (i32)integrum.mensura;
                   i32 spatium   = (n / PAGINA_MAGNA + I)
                       * PAGINA_MAGNA;
                          i8* custodia  = _custodiam_creare(spatium);
                       Imago  ex;
          ImagoPhotographiae  de;
    ImagoPhotographicaStatus  status;
                         i32  k;
                         i32  g;
                         i32  conatus   = 0;
                         i32  imagines  = 0;

    _exitum_vetare();
    si (piscina == NIHIL || custodia == NIHIL)
    {
        imprimere("  FRACTURA %s: praeparatio\n", titulus);
        fflush(stdout);
        abort();
    }
    per (k = 0; k < n; k++)
    {
        per (g = 0; g < (truncatio ? I : IV); g++)
        {
            i32  longitudo  = truncatio ? k : n;
             i8* datum      = custodia + spatium - longitudo;

            memcpy(datum, integrum.datum, (size_t)longitudo);
            si (!truncatio)
            {
                datum[k] = _corrumpere(datum[k], g);
                si (crc)
                {
                    _crc_reficere(datum, longitudo);
                }
            }
            status = imago_photographiam_erigere(datum, longitudo,
                HOSTILIS_LATUS, NIHIL, piscina, &ex, &de);
            si (   !_hostilis_licitus(status, &ex, &de)
                || !_recordum_circulus(datum, longitudo, piscina))
            {
                imprimere("  FRACTURA %s: positus %u genus %u status"
                    " %u (%u x %u)\n", titulus, (insignatus integer)k,
                    (insignatus integer)g, (insignatus integer)status,
                    (insignatus integer)ex.latitudo,
                    (insignatus integer)ex.altitudo);
                fflush(stdout);
                abort();
            }
            imagines += status == IMAGO_PHOTOGRAPHICA_BENE ? I : 0;
            conatus++;
            piscina_vacare(piscina);
        }
    }
    imprimere("  %-24s %u conatus, %u imagines\n", titulus,
        (insignatus integer)conatus, (insignatus integer)imagines);
    fflush(stdout);
    (vacuum)munmap(custodia, (size_t)spatium);
    piscina_destruere(piscina);
    _exitum_permittere();
}

interior vacuum
_hostilis_probare (
    CredoContextus* c)
{
    CampiPhotographiae f;
                 Imago referentia;
                chorda jpeg;
                chorda png;
                   i32 sequentiae[I];

    /* JPEG 400 x 300: Exif plenum (orientatio VI, textus, GPS fictum,
     * MakerNote) + APP2 ICC P3. PNG sine damno 60 x 40 cum eXIf
     * (VI). */
    f              = _campi_telephoni();
    sequentiae[0]  = I;
    jpeg = _jpeg_cum_profilo(_jpeg_photographiae(&f, c->piscina),
        PRIMARIAE_P3, sequentiae, I, I, c->piscina);
    referentia  = _referentia(LX, XL, c->piscina);
    png         = _png_cum_exif(&referentia, VI, c->piscina);
    CREDO_NECESSE(jpeg.mensura > 0 && png.mensura > 0);
    imprimere("  JPEG %u octeti, PNG %u octeti\n",
        (insignatus integer)jpeg.mensura,
        (insignatus integer)png.mensura);

    /* inventum verritionis primae: caput latitudinem 0xFF00003C dicit
     * (CRC refecto) - recordum eam scribit, lector olim supra
     * 0x7FFFFFFF recusabat (i32 sine signo est) */
    CREDO_GRADUS("recordum capitis mendacis");
    {
               chorda mendax;
               chorda textus;
        ImagoRecordum r;
        ImagoRecordum lectum;

        mendax.mensura  = png.mensura;
        mendax.datum    = (i8*)piscina_allocare(c->piscina,
            (memoriae_index)png.mensura);
        memcpy(mendax.datum, png.datum, (size_t)png.mensura);
        mendax.datum[XVI] = 0xFF;
        _crc_reficere(mendax.datum, (i32)mendax.mensura);
        CREDO_VERUM(imago_recordum_facere(mendax.datum,
            (i32)mendax.mensura, LATERA, 0, NIHIL, c->piscina, &r,
            NIHIL)
            != IMAGO_PHOTOGRAPHICA_BENE);
        textus = imago_recordum_scribere(&r, c->piscina);
        CREDO_VERUM(_continet_literas(textus,
            "latitudo=\"4278190140\""));
        CREDO_VERUM(imago_recordum_legere(textus, c->piscina, &lectum));
        CREDO_AEQUALIS_I32(lectum.latitudo, r.latitudo);
        CREDO_CHORDA_AEQUALIS(imago_recordum_scribere(&lectum,
            c->piscina), textus);
    }

    CREDO_GRADUS("JPEG truncatio");
    CREDO_NON_PENDET(_hostilis_verrere(jpeg, VERUM, FALSUM,
        "jpeg truncatio"), MORA_HOSTILIS);
    CREDO_GRADUS("JPEG corruptio");
    CREDO_NON_PENDET(_hostilis_verrere(jpeg, FALSUM, FALSUM,
        "jpeg corruptio"), MORA_HOSTILIS);
    CREDO_GRADUS("PNG truncatio");
    CREDO_NON_PENDET(_hostilis_verrere(png, VERUM, FALSUM,
        "png truncatio"), MORA_HOSTILIS);
    CREDO_GRADUS("PNG corruptio");
    CREDO_NON_PENDET(_hostilis_verrere(png, FALSUM, FALSUM,
        "png corruptio"), MORA_HOSTILIS);
    CREDO_GRADUS("PNG corruptio CRC refecto");
    CREDO_NON_PENDET(_hostilis_verrere(png, FALSUM, VERUM,
        "png corruptio+crc"), MORA_HOSTILIS);
}


/* ==================================================
 * Circulus structurae (recensio finalis): legere(scribere(r)) per
 * CAMPOS, non per textum - scribere(legere(t)) == t vitia stabilia non
 * videt (vacuum -> "true" iterum nudum scribitur)
 * ================================================== */

/* receptio cum nota et mittente datis; redde notam lectam */
interior chorda
_nota_circumire (
    constans character* nota,
    constans character* mittens,
               Piscina* piscina,
                chorda* mittens_lectus)
{
    ImagoReceptio receptio;
    ImagoReceptio lecta;
           chorda vacua;

    memset(&receptio, 0, magnitudo(receptio));
    receptio.nota = chorda_ex_literis(nota, piscina);
    receptio.mittens = chorda_ex_literis(mittens, piscina);
    receptio.tempus_receptionis.praesens = VERUM;
    receptio.tempus_receptionis.millesimae_unix = 1764660815000;
    vacua.datum = NIHIL;
    vacua.mensura = 0;
    *mittens_lectus = vacua;
    si (!imago_receptionem_legere(imago_receptionem_scribere(&receptio,
        piscina), piscina, &lecta))
    {
        redde chorda_ex_literis("<legi non potuit>", piscina);
    }
    *mittens_lectus = lecta.mittens;
    redde lecta.nota;
}

interior vacuum
_circulus_structurae_probare (
    CredoContextus* c)
{
    ImagoRecordum r;
    ImagoRecordum lectum;
           chorda mittens;

    CREDO_GRADUS("sine Make/Model");
    (vacuum)imago_recordum_facere(_fons(c->piscina).datum,
        (i32)_fons(c->piscina).mensura, LATERA, 0, NIHIL, c->piscina,
        &r, NIHIL);
    CREDO_LITERAE_AEQUALES(r.exif.fabricator, "");
    CREDO_VERUM(imago_recordum_legere(imago_recordum_scribere(&r,
        c->piscina), c->piscina, &lectum));
    CREDO_LITERAE_AEQUALES(lectum.exif.fabricator, "");
    CREDO_LITERAE_AEQUALES(lectum.exif.exemplar, "");
    CREDO_AEQUALIS_I32(lectum.identitas_captionis.mensura, 0);

    CREDO_GRADUS("receptio sine nota et mittente");
    CREDO_AEQUALIS_I32(_nota_circumire("", "", c->piscina,
        &mittens).mensura, 0);
    CREDO_AEQUALIS_I32(mittens.mensura, 0);

    CREDO_GRADUS("textus ut est");
    CREDO_CHORDA_AEQUALIS_LITERIS(_nota_circumire("  margo  ", "a",
        c->piscina, &mittens), "  margo  ");
    CREDO_CHORDA_AEQUALIS_LITERIS(_nota_circumire("prima\nsecunda",
        "a", c->piscina, &mittens), "prima\nsecunda");
    CREDO_CHORDA_AEQUALIS_LITERIS(_nota_circumire("dixit \"ita\"\tet",
        "a", c->piscina, &mittens), "dixit \"ita\"\tet");

    /* STML: '\r' repraesentari non potest, cursus spatiorum in margine
     * cum linea nova trivia est - recordum normalizat, lex in capite */
    CREDO_GRADUS("normalizatio CR et marginum");
    CREDO_CHORDA_AEQUALIS_LITERIS(_nota_circumire("a\r\nb\rc", "a",
        c->piscina, &mittens), "a\nb\nc");
    CREDO_CHORDA_AEQUALIS_LITERIS(_nota_circumire("dixit \"ita\"\r\n",
        "a", c->piscina, &mittens), "dixit \"ita\"");
    CREDO_CHORDA_AEQUALIS_LITERIS(_nota_circumire("\n \"x\"", "a",
        c->piscina, &mittens), "\"x\"");
    CREDO_CHORDA_AEQUALIS_LITERIS(_nota_circumire("sine \n", "a",
        c->piscina, &mittens), "sine");
    CREDO_CHORDA_AEQUALIS_LITERIS(_nota_circumire("\n\r\n", "a",
        c->piscina, &mittens), "");
    CREDO_CHORDA_AEQUALIS_LITERIS(mittens, "a");
}


/* ==================================================
 * Memoria angusta (recensio finalis I2): piscina certae magnitudinis
 * ab IV KiB ad III MiB; omnis fructus BENE cum pixelis aut MEMORIA cum
 * ex nulla - numquam ruina (piscina_allocare fatalis erat)
 * ================================================== */

interior vacuum
_angusta_verrere (
    chorda d)
{
                         i32 latera[II];
                         i32 k;
                         i32 mensura;
                         i32 memoriae  = 0;
                         i32 bona      = 0;
                       Imago ex;
          ImagoPhotographiae de;
    ImagoPhotographicaStatus status;

    _exitum_vetare();
    latera[0] = 0;
    latera[I] = CCLVI;
    per (k = 0; k < II; k++)
    {
        per (mensura = IV * MXXIV; mensura <= III * MXXIV * MXXIV;
            mensura += XVI * MXXIV)
        {
            Piscina* p = piscina_generare_certae_magnitudinis("angusta",
                (memoriae_index)mensura);

            si (p == NIHIL)
            {
                abort();
            }
            status = imago_photographiam_erigere(d.datum,
                (i32)d.mensura,
                latera[k], NIHIL, p, &ex, &de);
            si (   status    == IMAGO_PHOTOGRAPHICA_BENE
                && ex.pixela != NIHIL)
            {
                bona++;
            }
            alioquin si (   status      == IMAGO_PHOTOGRAPHICA_MEMORIA
                         && ex.pixela   == NIHIL && ex.latitudo == 0
                         && ex.altitudo == 0)
            {
                memoriae++;
            }
            alioquin
            {
                imprimere("  FRACTURA angusta: latus %u mensura %u"
                    " status %u\n", (insignatus integer)latera[k],
                    (insignatus integer)mensura,
                    (insignatus integer)status);
                fflush(stdout);
                abort();
            }
            piscina_destruere(p);
        }
    }
    imprimere("  angusta: %u MEMORIA, %u BENE\n",
        (insignatus integer)memoriae, (insignatus integer)bona);
    fflush(stdout);
    si (memoriae == 0 || bona == 0)
    {
        abort();
    }
    _exitum_permittere();
}

interior vacuum
_memoria_angusta_probare (
    CredoContextus* c)
{
    CampiPhotographiae f;
                chorda jpeg;
                   i32 sequentiae[I];

    f              = _campi_telephoni();
    sequentiae[0]  = I;
    jpeg = _jpeg_cum_profilo(_jpeg_photographiae(&f, c->piscina),
        PRIMARIAE_P3, sequentiae, I, I, c->piscina);
    CREDO_NON_RUIT(_angusta_verrere(jpeg));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "inspicere", _inspicere_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "signum tantum", _signum_tantum_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "sine damno", _sine_damno_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "magnitudines", _magnitudines_probare, NIHIL, NIHIL,
        "gravis lentus", NIHIL },
    { "parva", _parva_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "extrema", _extrema_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "colores", _colores_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusationes", _recusationes_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "dimensiones exif", _dimensiones_exif_probare, NIHIL, NIHIL,
        NIHIL,
        NIHIL },
    { "memoria", _memoria_probare, NIHIL, NIHIL, "gravis lentus",
        NIHIL },
    { "recordum", _recordum_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sine loco", _sine_loco_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "regeneratio", _regeneratio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "receptiones", _receptiones_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "identitas", _identitas_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempora", _tempora_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circulus structurae", _circulus_structurae_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "memoria angusta", _memoria_angusta_probare, NIHIL,
        _exitus_purgare, "gravis", NIHIL },
    { "via vera", _via_vera_probare, NIHIL, NIHIL, "gravis lentus",
        NIHIL },
    { "hostilis", _hostilis_probare, NIHIL, _exitus_purgare,
        "gravis lentus", NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_photographica", SECTIONES);
}
