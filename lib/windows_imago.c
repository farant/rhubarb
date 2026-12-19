/* windows_imago.c - vide windows_imago.h */

#include "windows_imago.h"
#include <string.h>

#define CAPUT_MINIMUM      40u
#define LATUS_MAXIMUM      32767u
#define COMPRESSIO_NULLA   0u       /* BI_RGB */
#define COMPRESSIO_LARVAE  3u       /* BI_BITFIELDS */
#define TABULA_MAXIMA      256u

nomen structura {
    i32 latitudo;
    i32 altitudo;
    b32 deorsum;          /* versus primus summus est */
    i32 biti;
    i32 larvae[III];      /* ruber, viridis, caeruleus */
    i32 colores;          /* numerus colorum in tabula */
    i32 locus_tabulae;
    i32 locus_pixelorum;
    i32 versus;           /* octeti per versum */
} ImaginisCaput;

interior i32
_legere_xvi (
    constans i8* p)
{
    redde (i32)p[0] | ((i32)p[1] << 8);
}

interior i32
_legere_xxxii (
    constans i8* p)
{
    redde _legere_xvi(p) | (_legere_xvi(p + 2) << 16);
}

/* Redde: causa recusationis, aut NIHIL si bene */
interior constans character*
_caput_legere (
         constans i8* p,
                 i32  mensura,
       ImaginisCaput* c)
{
    i32 caput;
    i32 compressio;
    i32 locus;
    i32 pixela;

    memset(c, ZEPHYRUM, magnitudo(*c));
    si (mensura < CAPUT_MINIMUM)
    {
        redde "DIB: caput truncatum";
    }
    caput = _legere_xxxii(p);
    si (caput < CAPUT_MINIMUM || caput > mensura)
    {
        redde "DIB: mensura capitis prava";
    }
    c->latitudo = _legere_xxxii(p + 4);
    c->altitudo = _legere_xxxii(p + 8);
    si (c->altitudo & 0x80000000u)
    {
        c->deorsum   = VERUM;
        c->altitudo  = 0u - c->altitudo;
    }
    si (   c->latitudo == ZEPHYRUM || c->latitudo > LATUS_MAXIMUM
        || c->altitudo == ZEPHYRUM || c->altitudo > LATUS_MAXIMUM)
    {
        redde "DIB: mensurae imaginis pravae";
    }
    c->biti     = _legere_xvi(p + 14);
    compressio  = _legere_xxxii(p + 16);
    c->colores  = _legere_xxxii(p + 32);
    si (   c->biti != 1u && c->biti != 4u && c->biti != 8u
        && c->biti != 16u && c->biti != 24u && c->biti != 32u)
    {
        redde "DIB: profunditas ignota";
    }
    locus = caput;
    si (   compressio == COMPRESSIO_LARVAE
        && (c->biti == 16u || c->biti == 32u))
    {
        /* caput longius (V4, V5) larvas INTUS habet, eodem loco */
        si (mensura < CAPUT_MINIMUM + 12u)
        {
            redde "DIB: larvae truncatae";
        }
        c->larvae[0] = _legere_xxxii(p + 40);
        c->larvae[1] = _legere_xxxii(p + 44);
        c->larvae[2] = _legere_xxxii(p + 48);
        si (caput < CAPUT_MINIMUM + 12u)
        {
            locus = CAPUT_MINIMUM + 12u;
        }
    }
    alioquin si (compressio != COMPRESSIO_NULLA)
    {
        redde "DIB: compressio non admissa";
    }
    alioquin si (c->biti == 16u)
    {
        c->larvae[0] = 0x7C00u;
        c->larvae[1] = 0x03E0u;
        c->larvae[2] = 0x001Fu;
    }
    alioquin
    {
        c->larvae[0] = 0x00FF0000u;
        c->larvae[1] = 0x0000FF00u;
        c->larvae[2] = 0x000000FFu;
    }
    si (c->biti <= 8u && c->colores == ZEPHYRUM)
    {
        c->colores = 1u << c->biti;
    }
    si (c->colores > TABULA_MAXIMA)
    {
        redde "DIB: tabula colorum prava";
    }
    c->locus_tabulae    = locus;
    c->locus_pixelorum  = locus + c->colores * 4u;
    c->versus           = (c->latitudo * c->biti + 31u) / 32u * 4u;
    /* latera <= LATUS_MAXIMUM: versus <= 131068, productum < 2^32 */
    pixela = c->versus * c->altitudo;
    si (   c->locus_pixelorum > mensura
        || pixela > mensura - c->locus_pixelorum)
    {
        redde "DIB: pixela truncata";
    }
    redde NIHIL;
}

/* pars coloris sub larva, ad 0 .. CCLV extensa */
interior i8
_partem (
    i32 valor,
    i32 larva)
{
    si (larva == ZEPHYRUM)
    {
        redde (i8)0;
    }
    valor &= larva;
    dum (!(larva & 1u))
    {
        larva >>= 1;
        valor >>= 1;
    }
    /* larva lata: biti summi octo sufficiunt, productum non exundat */
    dum (larva > 0xFFFFu)
    {
        larva >>= 1;
        valor >>= 1;
    }
    redde (i8)((valor * 255u + larva / 2u) / larva);
}

interior vacuum
_pixelum_legere (
    constans ImaginisCaput* c,
               constans i8* datum,
               constans i8* versus,
                       i32  x,
                        i8* exitus)
{
    i32 valor;

    si (c->biti <= 8u)
    {
        i32 per_octetum  = 8u / c->biti;
        i32 index        = versus[x / per_octetum];

        index >>= 8u - c->biti * (x % per_octetum + 1u);
        index &= (1u << c->biti) - 1u;
        /* index ultra tabulam: niger */
        valor = index < c->colores
            ? _legere_xxxii(datum + c->locus_tabulae + index * 4u) : 0u;
    }
    alioquin si (c->biti == 16u)
    {
        valor = _legere_xvi(versus + x * 2u);
    }
    alioquin si (c->biti == 24u)
    {
        valor = _legere_xvi(versus + x * 3u)
              | ((i32)versus[x * 3u + 2u] << 16);
    }
    alioquin
    {
        valor = _legere_xxxii(versus + x * 4u);
    }
    exitus[0] = _partem(valor, c->larvae[0]);
    exitus[1] = _partem(valor, c->larvae[1]);
    exitus[2] = _partem(valor, c->larvae[2]);
    exitus[3] = (i8)255;
}

ImagoFructus
windows_imaginem_legere (
    constans i8* datum,
            i32  mensura,
        Piscina* piscina)
{
                ImagoFructus  fructus;
               ImaginisCaput  c;
          constans character* causa;
                         i32  x;
                         i32  y;

    memset(&fructus, ZEPHYRUM, magnitudo(fructus));
    causa = datum ? _caput_legere(datum, mensura, &c)
                  : "DIB: datum deest";
    si (!causa)
    {
        fructus.imago.pixela = (i8*)piscina_allocare(piscina,
            (memoriae_index)c.latitudo * c.altitudo * 4u);
        causa = fructus.imago.pixela ? NIHIL : "DIB: memoria deest";
    }
    si (causa)
    {
        fructus.error = chorda_ex_literis(causa, piscina);
        redde fructus;
    }
    per (y = ZEPHYRUM; y < c.altitudo; y++)
    {
        constans i8* versus = datum + c.locus_pixelorum
            + (c.deorsum ? y : c.altitudo - 1u - y) * c.versus;
                 i8* exitus = fructus.imago.pixela
                     + (memoriae_index)y * c.latitudo * 4u;

        per (x = ZEPHYRUM; x < c.latitudo; x++)
        {
            _pixelum_legere(&c, datum, versus, x, exitus + x * 4u);
        }
    }
    fructus.imago.latitudo  = c.latitudo;
    fructus.imago.altitudo  = c.altitudo;
    fructus.successus       = VERUM;
    redde fructus;
}
