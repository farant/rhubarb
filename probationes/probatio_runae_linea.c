/* probatio_runae_linea.c - rupturae linearum contra LineBreakTest.txt
 * Unicode 15.1 (lineae omnes), et regulae Iaponicae manu scriptae */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "runae_linea.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define VIA "probationes/fixa/unicode/15.1.0/LineBreakTest.txt"

interior i32
_utf8 (
    i32  runa,
     i8* p)
{
    si (runa < 0x80u)
    {
        p[ZEPHYRUM] = (i8)runa;
        redde I;
    }
    si (runa < 0x800u)
    {
        p[ZEPHYRUM]  = (i8)(0xC0u | (runa >> VI));
        p[I]         = (i8)(0x80u | (runa & 0x3Fu));
        redde II;
    }
    si (runa < 0x10000u)
    {
        p[ZEPHYRUM]  = (i8)(0xE0u | (runa >> XII));
        p[I]         = (i8)(0x80u | ((runa >> VI) & 0x3Fu));
        p[II]        = (i8)(0x80u | (runa & 0x3Fu));
        redde III;
    }
    p[ZEPHYRUM]  = (i8)(0xF0u | (runa >> XVIII));
    p[I]         = (i8)(0x80u | ((runa >> XII) & 0x3Fu));
    p[II]        = (i8)(0x80u | ((runa >> VI) & 0x3Fu));
    p[III]       = (i8)(0x80u | (runa & 0x3Fu));
    redde IV;
}

interior vacuum
_sectio_unicode (
    CredoContextus* c)
{
    chorda plagula  = filum_legere_totum(VIA, c->piscina);
       i32 locus    = ZEPHYRUM;
       i32 lineae   = ZEPHYRUM;
       i32 fractae  = ZEPHYRUM;
       i32 linea    = ZEPHYRUM;

    dum (locus < plagula.mensura)
    {
         i8 textus[CCLVI];
         i8 speratae[CCLVI];
         i8 rupturae[CCLVI];
        i32 n      = ZEPHYRUM;
        b32 licet  = FALSUM;
        b32 nota   = FALSUM;
        i32 k;

        linea++;
        dum (locus < plagula.mensura && plagula.datum[locus] != '\n')
        {
            i32 o = (i32)plagula.datum[locus];

            si (o == '#')
            {
                nota = VERUM;
            }
            si (!nota && o == 0xC3u)
            {
                /* U+00F7 divisio, U+00D7 multiplicatio */
                licet = plagula.datum[locus + I] == 0xB7;
                locus += II;
                perge;
            }
            si (   !nota && n < CCL && ((o >= '0' && o <= '9')
                || (o >= 'A' && o <= 'F')))
            {
                i32 runa   = ZEPHYRUM;
                i32 octeti;

                dum (   (o >= '0' && o <= '9')
                     || (o >= 'A' && o <= 'F'))
                {
                    runa = runa * XVI + (o <= '9' ? o - '0'
                        : o - 'A' + X);
                    locus++;
                    o = (i32)plagula.datum[locus];
                }
                octeti = _utf8(runa, textus + n);
                memset(speratae + n, ZEPHYRUM, octeti);
                speratae[n]  = (i8)(licet && n > ZEPHYRUM);
                n            += octeti;
                perge;
            }
            locus++;
        }
        locus++;
        si (n == ZEPHYRUM)
        {
            perge;
        }
        lineae++;
        runae_linea_rupturae(textus, n, RUNAE_LINEA_STRICTA, rupturae);
        per (k = ZEPHYRUM; k < n; k++)
        {
            si ((rupturae[k] != RUNAE_LINEA_NON)
                != (speratae[k] != ZEPHYRUM))
            {
                fractae++;
                si (fractae <= XX)
                {
                    imprimere("  linea %u, octetus %u: speratum %d\n",
                        linea, k, (integer)speratae[k]);
                }
                frange;
            }
        }
    }
    imprimere("  %u lineae, %u fractae\n", lineae, fractae);
    CREDO_MAIOR_I32(lineae, 10000);
    CREDO_AEQUALIS_I32(fractae, ZEPHYRUM);
}

/* signa: '|' licet, '!' debet, ceterum non */
interior vacuum
_probare (
     constans character* textus,
     RunaeLineaPolitica  politica,
     constans character* speratum)
{
           i8 rupturae[CCLVI];
    character signa[CCLVI];
          i32 n = (i32)strlen(textus);
          i32 k;
          i32 j = ZEPHYRUM;

    runae_linea_rupturae((constans i8*)textus, n, politica, rupturae);
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (((i32)(i8)textus[k] & 0xC0u) != 0x80u)
        {
            signa[j] = rupturae[k] == RUNAE_LINEA_LICET ? '|'
                : rupturae[k] == RUNAE_LINEA_DEBET ? '!' : '.';
            j++;
        }
    }
    signa[j] = '\0';
    CREDO_LITERAE_AEQUALES(signa, speratum);
}

interior vacuum
_sectio_iaponica (
    CredoContextus* c)
{
    (vacuum)c;
    /* punctum et comma lineam non incipiunt; uncus lineam non finit */
    _probare("\346\234\250\343\200\201\346\234\250\343\200\202",
        RUNAE_LINEA_STRICTA, "..|.");
    _probare("\346\234\250\343\200\214\346\234\250\343\200\215\346\234"
        "\250", RUNAE_LINEA_STRICTA, ".|..|");
    /* kana parvum (っ): stricta vetat, laxa licet */
    _probare("\343\201\213\343\201\243\343\201\246",
        RUNAE_LINEA_STRICTA, "..|");
    _probare("\343\201\213\343\201\243\343\201\246", RUNAE_LINEA_LAXA,
        ".||");
    _probare("ab cd\nef", RUNAE_LINEA_STRICTA, "...|..!.");
    _probare("", RUNAE_LINEA_STRICTA, "");
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "LineBreakTest 15.1", _sectio_unicode, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "Iaponica", _sectio_iaponica, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("runae_linea", SECTIONES);
}
