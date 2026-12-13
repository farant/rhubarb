/* probatio_glyphae_ductae.c - characteres capsarum, quadrorum et
 * braille ut larvae (aemulator-plan D7c)
 *
 * Larvae exspectatae ut picturae: '.' vacuum, '#' plenum, '1' '2' '3'
 * umbrae (0x40 0x80 0xC0, Ghostty Shade). Valores manu derivati ex
 * algorithmo Ghostty (font/sprite/draw/box.zig linesChar, dash*,
 * block.zig, braille.zig) ad cellulam VI x VIII: linea levis ordine III
 * columna II, gravis ordinibus III-IV columnis II-III, duplex ordinibus
 * II et IV columnis I et III. Leges per tabulam totam: margo cellulae
 * unam ex quattuor formis lineae habet (continuitas inter cellulas);
 * nihil extra larvam scribitur, quaevis magnitudo. */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "glyphae_ductae.h"
#include <stdio.h>
#include <string.h>

#define LAT       VI
#define ALT       VIII
#define MAXIMA    MXXIV
#define CUSTOS    0xA5

interior i8
valor_signi (
    character s)
{
    commutatio (s)
    {
        casus '#': redde (i8)0xFF;
        casus '1': redde (i8)0x40;
        casus '2': redde (i8)0x80;
        casus '3': redde (i8)0xC0;
        ordinarius: redde ZEPHYRUM;
    }
}

interior character
signum_valoris (
    i8 v)
{
    commutatio (v)
    {
        casus 0x00: redde '.';
        casus 0xFF: redde '#';
        casus 0x40: redde '1';
        casus 0x80: redde '2';
        casus 0xC0: redde '3';
        ordinarius: redde '?';
    }
}

/* larva runae VI x VIII == pictura; discrepantia imprimitur */
interior b32
pictura_est (
                     s32   runa,
      constans character** pictura,
                      i8*  larva)
{
    i32 x;
    i32 y;
    b32 bonum;

    memset(larva, CUSTOS, (MAXIMA + XVI));
    si (!glyphae_ductae_pingere(runa, LAT, ALT, larva))
    {
        imprimere("  U+%04X: non pingitur\n", (unsigned)runa);
        redde FALSUM;
    }
    bonum = VERUM;
    per (y = ZEPHYRUM; y < ALT; y++)
    {
        per (x = ZEPHYRUM; x < LAT; x++)
        {
            si (larva[y * LAT + x] != valor_signi(pictura[y][x]))
            {
                bonum = FALSUM;
            }
        }
    }
    si (!bonum)
    {
        imprimere("  U+%04X: exspectatum | receptum\n", (unsigned)runa);
        per (y = ZEPHYRUM; y < ALT; y++)
        {
            imprimere("    %s | ", pictura[y]);
            per (x = ZEPHYRUM; x < LAT; x++)
            {
                imprimere("%c", signum_valoris(larva[y * LAT + x]));
            }
            imprimere("\n");
        }
    }
    redde bonum;
}

interior vacuum
lineas_probare (
    i8* larva)
{
    constans character* horizontalis[] = {
        "......", "......", "......", "######",
        "......", "......", "......", "......" };
    constans character* verticalis[] = {
        "..#...", "..#...", "..#...", "..#...",
        "..#...", "..#...", "..#...", "..#..." };
    constans character* angulus[] = {
        "......", "......", "......", "..####",
        "..#...", "..#...", "..#...", "..#..." };
    constans character* gravis[] = {
        "......", "......", "......", "######",
        "######", "......", "......", "......" };
    constans character* gravis_verticalis[] = {
        "..##..", "..##..", "..##..", "..##..",
        "..##..", "..##..", "..##..", "..##.." };
    constans character* crux[] = {
        "..#...", "..#...", "..#...", "######",
        "..#...", "..#...", "..#...", "..#..." };
    constans character* duplicata[] = {
        "......", "......", "######", "......",
        "######", "......", "......", "......" };
    constans character* duplex_verticalis[] = {
        ".#.#..", ".#.#..", ".#.#..", ".#.#..",
        ".#.#..", ".#.#..", ".#.#..", ".#.#.." };
    constans character* duplex_angulus[] = {
        "......", "......", ".#####", ".#....",
        ".#.###", ".#.#..", ".#.#..", ".#.#.." };
    constans character* dimidia_sinistra[] = {
        "......", "......", "......", "###...",
        "......", "......", "......", "......" };

    CREDO_VERUM(pictura_est(0x2500, horizontalis, larva));
    CREDO_VERUM(pictura_est(0x2502, verticalis, larva));
    CREDO_VERUM(pictura_est(0x250C, angulus, larva));
    CREDO_VERUM(pictura_est(0x2501, gravis, larva));
    CREDO_VERUM(pictura_est(0x2503, gravis_verticalis, larva));
    CREDO_VERUM(pictura_est(0x253C, crux, larva));
    CREDO_VERUM(pictura_est(0x2550, duplicata, larva));
    CREDO_VERUM(pictura_est(0x2551, duplex_verticalis, larva));
    CREDO_VERUM(pictura_est(0x2554, duplex_angulus, larva));
    CREDO_VERUM(pictura_est(0x2574, dimidia_sinistra, larva));
}

interior vacuum
interruptas_probare (
    i8* larva)
{
    constans character* tres[] = {
        "......", "......", "......", "#.#.#.",
        "......", "......", "......", "......" };
    constans character* duae[] = {
        "......", "......", "......", "##.##.",
        "......", "......", "......", "......" };
    constans character* tres_verticales[] = {
        "..#...", "..#...", "......", "..#...",
        "..#...", "......", "..#...", "......" };
    constans character* quattuor_verticales[] = {
        "..#...", "......", "..#...", "......",
        "..#...", "......", "..#...", "......" };
    /* IV lineolae in VI pixelis non capiunt: Ghostty lineam levem
     * plenam ducit (hlineMiddle) */
    constans character* plena[] = {
        "......", "......", "......", "######",
        "......", "......", "......", "......" };

    CREDO_VERUM(pictura_est(0x2504, tres, larva));
    CREDO_VERUM(pictura_est(0x254C, duae, larva));
    CREDO_VERUM(pictura_est(0x2506, tres_verticales, larva));
    CREDO_VERUM(pictura_est(0x250A, quattuor_verticales, larva));
    CREDO_VERUM(pictura_est(0x2508, plena, larva));
}

/* arcus et diagonales: Ghostty cum levigatione pingit, nos sine -
 * picturae oculis inspectae (6x8 et 12x16, D7c) deinde pinnatae; arcus
 * lineas puras in ordine III et columna II tangunt. Ascendens et
 * crux ordine VI iterum pinnatae 2026-12-01 (officina M5b II.3,
 * -ffp-contract=off): pixelum in ipso limine (centrum dimidia
 * crassitudine a linea) instructo fuso arm64 pingebatur, gradibus
 * duobus non pingitur - ut limen strictum viam_pingere vult */
interior vacuum
arcus_probare (
    i8* larva)
{
    constans character* arcus_dextrorsum_deorsum[] = {
        "......", "......", "......", "...###",
        "..##..", "..#...", "..#...", "..#..." };
    constans character* arcus_sinistrorsum_sursum[] = {
        "..#...", "..#...", ".##...", "##....",
        "......", "......", "......", "......" };
    constans character* ascendens[] = {
        ".....#", "....#.", "....#.", "...#..",
        "..#...", ".#....", ".#....", "#....." };
    constans character* crux_obliqua[] = {
        "#....#", "##..#.", ".#..#.", "..##..",
        "..##..", ".#..#.", ".#..#.", "#....#" };

    CREDO_VERUM(pictura_est(0x256D, arcus_dextrorsum_deorsum, larva));
    CREDO_VERUM(pictura_est(0x256F, arcus_sinistrorsum_sursum, larva));
    CREDO_VERUM(pictura_est(0x2571, ascendens, larva));
    CREDO_VERUM(pictura_est(0x2573, crux_obliqua, larva));
    /* limen strictum: ╳ 12x16 ordo IX "....#..#....", non "####" */
    CREDO_VERUM(glyphae_ductae_pingere(0x2573, XII, XVI, larva));
    CREDO_AEQUALIS_I32((i32)larva[IX * XII + IV], 0xFF);
    CREDO_AEQUALIS_I32((i32)larva[IX * XII + V], ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)larva[IX * XII + VI], ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)larva[IX * XII + VII], 0xFF);
}

interior vacuum
quadra_probare (
    i8* larva)
{
    constans character* superum[] = {
        "######", "######", "######", "######",
        "......", "......", "......", "......" };
    constans character* inferum[] = {
        "......", "......", "......", "......",
        "######", "######", "######", "######" };
    constans character* sinistrum[] = {
        "###...", "###...", "###...", "###...",
        "###...", "###...", "###...", "###..." };
    constans character* dextrum[] = {
        "...###", "...###", "...###", "...###",
        "...###", "...###", "...###", "...###" };
    constans character* octava_infima[] = {
        "......", "......", "......", "......",
        "......", "......", "......", "######" };
    constans character* octava_sinistra[] = {
        "#.....", "#.....", "#.....", "#.....",
        "#.....", "#.....", "#.....", "#....." };
    constans character* quadrantes[] = {
        "######", "######", "######", "######",
        "###...", "###...", "###...", "###..." };
    constans character* plenum[] = {
        "######", "######", "######", "######",
        "######", "######", "######", "######" };
    constans character* umbra_levis[] = {
        "111111", "111111", "111111", "111111",
        "111111", "111111", "111111", "111111" };
    constans character* umbra_media[] = {
        "222222", "222222", "222222", "222222",
        "222222", "222222", "222222", "222222" };
    constans character* umbra_densa[] = {
        "333333", "333333", "333333", "333333",
        "333333", "333333", "333333", "333333" };

    CREDO_VERUM(pictura_est(0x2580, superum, larva));
    CREDO_VERUM(pictura_est(0x2584, inferum, larva));
    CREDO_VERUM(pictura_est(0x258C, sinistrum, larva));
    CREDO_VERUM(pictura_est(0x2590, dextrum, larva));
    CREDO_VERUM(pictura_est(0x2581, octava_infima, larva));
    CREDO_VERUM(pictura_est(0x258F, octava_sinistra, larva));
    CREDO_VERUM(pictura_est(0x259B, quadrantes, larva));
    CREDO_VERUM(pictura_est(0x2588, plenum, larva));
    CREDO_VERUM(pictura_est(0x2591, umbra_levis, larva));
    CREDO_VERUM(pictura_est(0x2592, umbra_media, larva));
    CREDO_VERUM(pictura_est(0x2593, umbra_densa, larva));
}

interior vacuum
puncta_probare (
    i8* larva)
{
    constans character* omnia[] = {
        ".#..#.", "......", ".#..#.", "......",
        ".#..#.", "......", ".#..#.", "......" };
    constans character* primum[] = {
        ".#....", "......", "......", "......",
        "......", "......", "......", "......" };
    constans character* ultimum[] = {
        "......", "......", "......", "......",
        "......", "......", "....#.", "......" };
    constans character* vacuum_[] = {
        "......", "......", "......", "......",
        "......", "......", "......", "......" };

    CREDO_VERUM(pictura_est(0x28FF, omnia, larva));
    CREDO_VERUM(pictura_est(0x2801, primum, larva));
    CREDO_VERUM(pictura_est(0x2880, ultimum, larva));
    CREDO_VERUM(pictura_est(0x2800, vacuum_, larva));
}

/* ambitus: solum U+2500-259F et U+2800-28FF; aliena larvam non
 * tangunt */
interior vacuum
ambitum_probare (
    i8* larva)
{
    i32 k;
    b32 intacta;

    CREDO_FALSUM(glyphae_ductae_est(0x24FF));
    CREDO_VERUM(glyphae_ductae_est(0x2500));
    CREDO_VERUM(glyphae_ductae_est(0x257F));
    CREDO_VERUM(glyphae_ductae_est(0x2580));
    CREDO_VERUM(glyphae_ductae_est(0x259F));
    /* 0x25A0 ■ symbolum v2 est; finis quadrorum per 0x25A2 */
    CREDO_FALSUM(glyphae_ductae_est(0x25A2));
    CREDO_FALSUM(glyphae_ductae_est(0x27FF));
    CREDO_VERUM(glyphae_ductae_est(0x2800));
    CREDO_VERUM(glyphae_ductae_est(0x28FF));
    CREDO_FALSUM(glyphae_ductae_est(0x2900));
    CREDO_FALSUM(glyphae_ductae_est('A'));
    memset(larva, CUSTOS, (MAXIMA + XVI));
    CREDO_FALSUM(glyphae_ductae_pingere('A', LAT, ALT, larva));
    CREDO_FALSUM(glyphae_ductae_pingere(0x2500, ZEPHYRUM, ALT, larva));
    CREDO_FALSUM(glyphae_ductae_pingere(0x2500, LAT, ZEPHYRUM, larva));
    intacta = VERUM;
    per (k = ZEPHYRUM; k < (i32)(MAXIMA + XVI); k++)
    {
        si (larva[k] != CUSTOS)
        {
            intacta = FALSUM;
        }
    }
    CREDO_VERUM(intacta);
}

/* margo cellulae: columna (aut ordo) ut vector */
interior vacuum
marginem_legere (
    i32  lat,
    i32  alt,
    b32  verticalis,
    i32  index,
     i8* exitus,
     i8* larva)
{
    i32 k;
    i32 n;

    n = verticalis ? alt : lat;
    per (k = ZEPHYRUM; k < n; k++)
    {
        exitus[k] = verticalis ? larva[k * lat + index]
                               : larva[index * lat + k];
    }
}

/* lex continuitatis: omnis character linearum (non lineolae, arcus,
 * diagonales) in quoque margine habet formam vacuam aut formam
 * marginis lineae purae (─ ━ ═ dextrorsum/sinistrorsum,
 * │ ┃ ║ sursum/deorsum) - aliter linea inter cellulas
 * frangitur */
interior b32
continuitas (
    i32  lat,
    i32  alt,
     i8* larva)
{
     i8 formae[IV][IV][LXIV];   /* margo (s d i l), stilus, vector */
     i8 margo[LXIV];
    s32 purae_h[III];
    s32 purae_v[III];
    s32 runa;
    i32 m;
    i32 s;
    i32 n;
    b32 inventa;
    b32 bonum;

    purae_h[ZEPHYRUM]  = 0x2500;
    purae_h[I]         = 0x2501;
    purae_h[II]        = 0x2550;
    purae_v[ZEPHYRUM]  = 0x2502;
    purae_v[I]         = 0x2503;
    purae_v[II]        = 0x2551;
    memset(formae, ZEPHYRUM, magnitudo(formae));
    per (s = ZEPHYRUM; s < III; s++)
    {
        (vacuum)glyphae_ductae_pingere(purae_v[s], lat, alt, larva);
        marginem_legere(lat, alt, FALSUM, ZEPHYRUM, formae[ZEPHYRUM][s
            + I], larva);
        marginem_legere(lat, alt, FALSUM, alt - I, formae[II][s + I],
            larva);
        (vacuum)glyphae_ductae_pingere(purae_h[s], lat, alt, larva);
        marginem_legere(lat, alt, VERUM, lat - I, formae[I][s + I],
            larva);
        marginem_legere(lat, alt, VERUM, ZEPHYRUM, formae[III][s + I],
            larva);
    }
    bonum = VERUM;
    per (runa = 0x2500; runa < 0x2580; runa++)
    {
        si (   (runa >= 0x2504 && runa <= 0x250B)
            || (runa >= 0x254C && runa <= 0x254F)
            || (runa >= 0x256D && runa <= 0x2573))
        {
            perge;
        }
        (vacuum)glyphae_ductae_pingere(runa, lat, alt, larva);
        per (m = ZEPHYRUM; m < IV; m++)
        {
            n = (m == I || m == III) ? alt : lat;
            marginem_legere(lat, alt, m == I || m == III,
                m == ZEPHYRUM ? ZEPHYRUM
                : m == I ? lat - I
                : m == II ? alt - I : ZEPHYRUM, margo, larva);
            inventa = FALSUM;
            per (s = ZEPHYRUM; s < IV; s++)
            {
                si (memcmp(margo, formae[m][s], (memoriae_index)n)
                    == ZEPHYRUM)
                {
                    inventa = VERUM;
                }
            }
            si (!inventa)
            {
                imprimere("  U+%04X %ux%u: margo %u fractus\n",
                    (unsigned)runa, (unsigned)lat, (unsigned)alt,
                    (unsigned)m);
                bonum = FALSUM;
            }
        }
    }
    redde bonum;
}

/* nihil extra larvam, quaevis magnitudo (etiam I x I) */
interior b32
intra_larvam (
    i32  lat,
    i32  alt,
     i8* larva)
{
    s32 runa;
    i32 k;

    per (runa = 0x2500; runa <= 0x28FF; runa++)
    {
        si (!glyphae_ductae_est(runa))
        {
            perge;
        }
        memset(larva, CUSTOS, (MAXIMA + XVI));
        (vacuum)glyphae_ductae_pingere(runa, lat, alt, larva);
        per (k = lat * alt; k < (i32)(MAXIMA + XVI); k++)
        {
            si (larva[k] != CUSTOS)
            {
                imprimere("  U+%04X %ux%u: extra larvam\n",
                    (unsigned)runa, (unsigned)lat, (unsigned)alt);
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

interior vacuum
leges_probare (
    i8* larva)
{
    CREDO_VERUM(continuitas(VI, VIII, larva));
    CREDO_VERUM(continuitas(VII, IX, larva));
    CREDO_VERUM(continuitas(XII, XVI, larva));
    CREDO_VERUM(continuitas(IX, XX, larva));
    CREDO_VERUM(continuitas(XX, XL, larva));
    CREDO_VERUM(intra_larvam(I, I, larva));
    CREDO_VERUM(intra_larvam(II, III, larva));
    CREDO_VERUM(intra_larvam(VI, VIII, larva));
    CREDO_VERUM(intra_larvam(XVII, XXXI, larva));
}

/* VII: symbola (v2, census Claude Code): picturae VI x VIII manu
 * ductae, scalatae per proximum; lex: quodque symbolum agnoscitur et
 * aliquid pingit */
interior vacuum
symbola_probare (
    i8* larva)
{
    hic_manens constans s32 symbola[] = {
        0x2013, 0x2014, 0x2022, 0x2026, 0x203A, 0x2190, 0x2191,
        0x2192, 0x2193, 0x21B5, 0x21E7, 0x2219, 0x2261, 0x2264,
        0x2265, 0x22EE, 0x2318, 0x2325, 0x23BF, 0x23CE, 0x23F5,
        0x23F8, 0x23FA, 0x25A0, 0x25A1, 0x25AA, 0x25B2, 0x25B6,
        0x25B8, 0x25BC, 0x25C9, 0x25CB, 0x25CF, 0x25D0, 0x25D1,
        0x25D2, 0x25D3, 0x25EF, 0x2605, 0x2610, 0x2612, 0x26A0,
        0x2713, 0x2714, 0x2715, 0x2716, 0x2717, 0x2718, 0x2722,
        0x2726, 0x2733, 0x2736, 0x273B, 0x273D, 0x276F, 0x29C9,
        0x2B24, ZEPHYRUM };
    constans character* nota[] = {
        "......", "......", ".....#", "....#.",
        ".#.#..", "..#...", "......", "......" };
    constans character* circulus[] = {
        "......", "..###.", ".#####", ".#####",
        ".#####", "..###.", "......", "......" };
    i32 k;
    i32 j;
    b32 omnia;
    b32 pictum;

    CREDO_VERUM(pictura_est(0x2713, nota, larva));
    CREDO_VERUM(pictura_est(0x23FA, circulus, larva));
    /* XII x XVI = II x: pixelum (x, y) = pictura[y / II][x / II] */
    CREDO_VERUM(glyphae_ductae_pingere(0x25CF, XII, XVI, larva));
    CREDO_AEQUALIS_I32((i32)larva[II * XII + IV], 0xFF);
    CREDO_AEQUALIS_I32((i32)larva[II * XII + III], ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)larva[III * XII + V], 0xFF);
    CREDO_AEQUALIS_I32((i32)larva[ZEPHYRUM * XII + V], ZEPHYRUM);
    omnia = VERUM;
    per (k = ZEPHYRUM; symbola[k]; k++)
    {
        si (   !glyphae_ductae_est(symbola[k])
            || !glyphae_ductae_pingere(symbola[k], LAT, ALT, larva))
        {
            imprimere("  U+%04X: non agnitum\n", (unsigned)symbola[k]);
            omnia = FALSUM;
            perge;
        }
        pictum = FALSUM;
        per (j = ZEPHYRUM; j < LAT * ALT; j++)
        {
            si (larva[j] != ZEPHYRUM)
            {
                pictum = VERUM;
            }
        }
        si (!pictum)
        {
            imprimere("  U+%04X: vacuum\n", (unsigned)symbola[k]);
            omnia = FALSUM;
        }
    }
    CREDO_VERUM(omnia);
    CREDO_AEQUALIS_I32(k, LVII);
    CREDO_FALSUM(glyphae_ductae_est(0x2012));
    CREDO_FALSUM(glyphae_ductae_est(0x2600));
    CREDO_FALSUM(glyphae_ductae_est(0x2B23));
    CREDO_FALSUM(glyphae_ductae_est(0x2B25));
}

/* VIII: symbola v3 (Franus 2026-10-08, tofu in terminale): Graeca
 * Latinis dissimilia, numeri supra et infra scripti, radices, >> et
 * <<. Similia (Alpha, omicron) per fons, non hic. */
interior vacuum
graeca_probare (
    i8* larva)
{
    hic_manens constans s32 nova[] = {
        0x00B2, 0x00B3, 0x00B9, 0x0393, 0x0394, 0x0398, 0x039B,
        0x039E, 0x03A0, 0x03A3, 0x03A6, 0x03A8, 0x03A9, 0x03B1,
        0x03B2, 0x03B3, 0x03B4, 0x03B5, 0x03B6, 0x03B7, 0x03B8,
        0x03B9, 0x03BA, 0x03BB, 0x03BC, 0x03BD, 0x03BE, 0x03C0,
        0x03C1, 0x03C2, 0x03C3, 0x03C4, 0x03C5, 0x03C6, 0x03C7,
        0x03C8, 0x03C9, 0x2070, 0x2074, 0x2075, 0x2076, 0x2077,
        0x2078, 0x2079, 0x207A, 0x207B, 0x207F, 0x2080, 0x2081,
        0x2082, 0x2083, 0x2084, 0x2085, 0x2086, 0x2087, 0x2088,
        0x2089, 0x221A, 0x221B, 0x226A, 0x226B, 0x2295, 0x2297,
        0x2296, 0x2298, 0x2299, 0x203B, 0x2282, 0x2283,
        0x2286, 0x2287, 0x25B0, 0x25B1, ZEPHYRUM };
    /* Franus 2026-10-16 (tofu in vico): circulus magnus ut U+25EF,
     * brachia X et + limbum tangunt */
    constans character* circulus_plus[] = {
        "..###.", ".#.#.#", ".#.#.#", ".#####",
        ".#.#.#", ".#.#.#", "..###.", "......" };
    constans character* circulus_minus[] = {
        "..###.", ".#...#", ".#...#", ".#####",
        ".#...#", ".#...#", "..###.", "......" };
    constans character* circulus_obliquus[] = {
        "..###.", ".#...#", ".#..##", ".#.#.#",
        ".##..#", ".#...#", "..###.", "......" };
    constans character* circulus_punctum[] = {
        "..###.", ".#...#", ".#...#", ".#.#.#",
        ".#...#", ".#...#", "..###.", "......" };
    /* nota relationis: X parva cum punctis IV in intervallis (X magna
     * cum punctis in VI x VIII tabula latrunculorum fit) */
    constans character* nota_relationis[] = {
        "...#..", "......", "..#.#.", ".#.#.#",
        "..#.#.", "......", "...#..", "......" };
    /* Franus 2026-10-17 (tofu in vico): contentum et continens */
    constans character* contentum[] = {
        "......", "..####", ".#....", ".#....",
        ".#....", "..####", "......", "......" };
    constans character* continens[] = {
        "......", ".####.", ".....#", ".....#",
        ".....#", ".####.", "......", "......" };
    constans character* contentum_aequale[] = {
        "..####", ".#....", ".#....", ".#....",
        "..####", "......", ".#####", "......" };
    constans character* continens_aequale[] = {
        ".####.", ".....#", ".....#", ".....#",
        ".####.", "......", ".#####", "......" };
    /* Franus 2026-10-17 (tofu in vico): parallelogramma (vectes
     * progressus ▰▰▱): ordines II-V, limbi uno gradu post ordines
     * duos */
    constans character* rhombus_plenus[] = {
        "......", "......", "..####", "..####",
        ".####.", ".####.", "......", "......" };
    constans character* rhombus_vacuus[] = {
        "......", "......", "..####", "..#..#",
        ".#..#.", ".####.", "......", "......" };
    constans character* circulus_x[] = {
        "..###.", ".#...#", ".##.##", ".#.#.#",
        ".##.##", ".#...#", "..###.", "......" };
    constans character* pi[] = {
        "......", "......", ".#####", "..#.#.",
        "..#.#.", "..#.#.", "..#..#", "......" };
    constans character* duo_supra[] = {
        ".###..", "...#..", ".###..", ".#....",
        ".###..", "......", "......", "......" };
    i32 k;
    i32 j;
    b32 omnia;
    b32 situs;

    CREDO_VERUM(pictura_est(0x03C0, pi, larva));
    CREDO_VERUM(pictura_est(0x00B2, duo_supra, larva));
    CREDO_VERUM(pictura_est(0x2297, circulus_x, larva));
    CREDO_VERUM(pictura_est(0x2295, circulus_plus, larva));
    CREDO_VERUM(pictura_est(0x2296, circulus_minus, larva));
    CREDO_VERUM(pictura_est(0x2298, circulus_obliquus, larva));
    CREDO_VERUM(pictura_est(0x2299, circulus_punctum, larva));
    CREDO_VERUM(pictura_est(0x203B, nota_relationis, larva));
    CREDO_VERUM(pictura_est(0x2282, contentum, larva));
    CREDO_VERUM(pictura_est(0x2283, continens, larva));
    CREDO_VERUM(pictura_est(0x2286, contentum_aequale, larva));
    CREDO_VERUM(pictura_est(0x2287, continens_aequale, larva));
    CREDO_VERUM(pictura_est(0x25B0, rhombus_plenus, larva));
    CREDO_VERUM(pictura_est(0x25B1, rhombus_vacuus, larva));
    omnia = VERUM;
    situs = VERUM;
    per (k = ZEPHYRUM; nova[k]; k++)
    {
        si (   !glyphae_ductae_est(nova[k])
            || !glyphae_ductae_pingere(nova[k], LAT, ALT, larva))
        {
            imprimere("  U+%04X: non agnitum\n", (unsigned)nova[k]);
            omnia = FALSUM;
            perge;
        }
        /* supra scripti: ordines V-VII vacui; infra: 0-II vacui */
        per (j = ZEPHYRUM; j < LAT * ALT; j++)
        {
            si (larva[j] == ZEPHYRUM)
            {
                perge;
            }
            si (   (   nova[k] == 0x00B2 || nova[k] == 0x00B3
                    || nova[k] == 0x00B9
                    || (nova[k] >= 0x2070 && nova[k] <= 0x207F))
                && j / LAT >= V)
            {
                situs = FALSUM;
            }
            si (   nova[k] >= 0x2080 && nova[k] <= 0x2089
                && j / LAT < III)
            {
                situs = FALSUM;
            }
        }
    }
    CREDO_VERUM(omnia);
    CREDO_VERUM(situs);
    CREDO_AEQUALIS_I32(k, LXXIII);
    /* similia Latinis per fons; vicini non assignati */
    CREDO_FALSUM(glyphae_ductae_est(0x0391));
    CREDO_FALSUM(glyphae_ductae_est(0x03BF));
    CREDO_FALSUM(glyphae_ductae_est(0x03A2));
    /* 0x03CA (iota cum diaeresi) nunc composita (XVII) */
    CREDO_FALSUM(glyphae_ductae_est(0x03D0));
    CREDO_FALSUM(glyphae_ductae_est(0x208A));
    CREDO_FALSUM(glyphae_ductae_est(0x221C));
}

/* IX: ellipsis media (pinacotheca D10): tria puncta in ordine III
 * (altitudo lineolae et puncti medii ⋮), columnis eisdem quibus
 * ellipsis U+2026 in ordine VI; scalata II x in XII x XVI */
interior vacuum
ellipsin_mediam_probare (
    i8* larva)
{
    constans character* media[] = {
        "......", "......", "......", ".#.#.#",
        "......", "......", "......", "......" };
    constans character* infima[] = {
        "......", "......", "......", "......",
        "......", "......", ".#.#.#", "......" };
    i32 j;
    i32 lucida;
    b32 extra;

    CREDO_VERUM(glyphae_ductae_est(0x22EF));
    CREDO_VERUM(pictura_est(0x22EF, media, larva));
    CREDO_VERUM(pictura_est(0x2026, infima, larva));
    CREDO_VERUM(glyphae_ductae_pingere(0x22EF, XII, XVI, larva));
    lucida  = ZEPHYRUM;
    extra   = FALSUM;
    per (j = ZEPHYRUM; j < XII * XVI; j++)
    {
        si (larva[j] != ZEPHYRUM)
        {
            lucida++;
            si (j / XII != VI && j / XII != VII)
            {
                extra = VERUM;
            }
        }
    }
    CREDO_AEQUALIS_I32(lucida, XII);
    CREDO_FALSUM(extra);
    CREDO_AEQUALIS_I32((i32)larva[VI * XII + II], 0xFF);
    CREDO_AEQUALIS_I32((i32)larva[VI * XII + VI], 0xFF);
    CREDO_AEQUALIS_I32((i32)larva[VI * XII + X], 0xFF);
}

interior vacuum
_sectio_decima (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    ellipsin_mediam_probare(larva);
}

/* X: nota alba U+2705 (Franus 2026-10-27, tofu in terminale - Claude
 * Code eam scribit): signum ut ✔ (U+2714) pingitur, sine quadrato
 * viridi; cellula lata (II) - pictura in cellula prima */
interior vacuum
_sectio_undecima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
    constans character* nota_gravis[] = {
        "......", ".....#", "....##", ".#.##.",
        ".###..", "..#...", "......", "......" };

    (vacuum)c;
    CREDO_VERUM(glyphae_ductae_est(0x2705));
    CREDO_VERUM(pictura_est(0x2705, nota_gravis, larva));
    CREDO_VERUM(pictura_est(0x2714, nota_gravis, larva));
    CREDO_FALSUM(glyphae_ductae_est(0x2704));
    CREDO_FALSUM(glyphae_ductae_est(0x2706));
}

/* XI: fere aequale U+2248 (Franus 2026-10-27): duae undae ordinum
 * binorum, altitudine eadem qua ≡ (ordines I-V) */
interior vacuum
_sectio_duodecima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
    constans character* fere_aequale[] = {
        "......", "..##.#", ".#..#.", "......",
        "..##.#", ".#..#.", "......", "......" };

    (vacuum)c;
    CREDO_VERUM(glyphae_ductae_est(0x2248));
    CREDO_VERUM(pictura_est(0x2248, fere_aequale, larva));
    CREDO_FALSUM(glyphae_ductae_est(0x2247));
    CREDO_FALSUM(glyphae_ductae_est(0x2249));
}

/* XII: sagitta utrimque U+2194 (Franus 2026-10-27, tofu in terminale):
 * hastile per latitudinem totam, capita ut in sagittis ← et → */
interior vacuum
_sectio_tertia_decima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
    constans character* utrimque[] = {
        "......", "......", ".#..#.", "######",
        ".#..#.", "......", "......", "......" };

    (vacuum)c;
    CREDO_VERUM(glyphae_ductae_est(0x2194));
    CREDO_VERUM(pictura_est(0x2194, utrimque, larva));
    CREDO_FALSUM(glyphae_ductae_est(0x2195));
}

/* XIII: IPA (Franus 2026-10-27: pronuntiationes Vicipaediae tofu in
 * navigatore) - vocales et consonantes Anglicae, accentus, longa;
 * litterae versae ex fonte ipso (e, a, v versa; c inversum) */
nomen structura {
                    s32  runa;
     constans character* pictura[VIII];
} PicturaPhonetica;

interior vacuum
_sectio_quarta_decima (
    CredoContextus* c)
{
    PicturaPhonetica tabula[] = {
        { 0x014B, { "......", "......", ".#.##.", ".##..#",
            ".#...#", ".#...#", ".#...#", "...##." } },
        { 0x0250, { "......", "......", ".####.", ".#...#",
            ".####.", ".#....", "..###.", "......" } },
        { 0x0251, { "......", "......", "..####", ".#...#",
            ".#...#", ".#..##", "..##.#", "......" } },
        { 0x0252, { "......", "......", ".#.##.", ".##..#",
            ".#...#", ".#...#", ".####.", "......" } },
        { 0x0254, { "......", "......", "..###.", ".#...#",
            ".....#", ".#...#", "..###.", "......" } },
        { 0x0259, { "......", "......", "..###.", ".....#",
            ".#####", ".#...#", "..###.", "......" } },
        { 0x025B, { "......", "......", "..####", ".#....",
            "..###.", ".#....", "..####", "......" } },
        { 0x025C, { "......", "......", ".####.", ".....#",
            "..###.", ".....#", ".####.", "......" } },
        { 0x0261, { "......", "......", "..##.#", ".#..##",
            ".#...#", "..####", ".....#", "..###." } },
        { 0x026A, { "......", "......", "..###.", "...#..",
            "...#..", "...#..", "..###.", "......" } },
        { 0x0279, { "......", "......", "....#.", "....#.",
            "....#.", ".#..#.", "..##.#", "......" } },
        { 0x027E, { "......", "......", "...##.", "..#...",
            "..#...", "..#...", "..#...", "......" } },
        { 0x0283, { "....##", "...#..", "...#..", "...#..",
            "...#..", "...#..", "...#..", ".##..." } },
        { 0x028A, { "......", "......", ".##.##", ".#...#",
            ".#...#", ".#...#", "..###.", "......" } },
        { 0x028C, { "......", "......", "...#..", "..#.#.",
            ".#...#", ".#...#", ".#...#", "......" } },
        { 0x0292, { "......", "......", ".#####", "....#.",
            "...##.", ".....#", ".#...#", "..###." } },
        { 0x0294, { "..###.", ".#...#", ".....#", "....#.",
            "...#..", "...#..", "...#..", "......" } },
        { 0x02C8, { "...#..", "...#..", "...#..", "......",
            "......", "......", "......", "......" } },
        { 0x02CC, { "......", "......", "......", "......",
            "......", "...#..", "...#..", "...#.." } },
        { 0x02D0, { "......", "......", "..###.", "...#..",
            "......", "...#..", "..###.", "......" } },
        { 0x02D1, { "......", "......", "..###.", "...#..",
            "......", "......", "......", "......" } },
        { ZEPHYRUM, { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL,
            NIHIL } }
    };
                    i8 larva[MAXIMA + XVI];
                   i32 i;
                   i32 mala = ZEPHYRUM;

    (vacuum)c;
    per (i = ZEPHYRUM; tabula[i].runa; i++)
    {
        si (   !glyphae_ductae_est(tabula[i].runa)
            || !pictura_est(tabula[i].runa, tabula[i].pictura, larva))
        {
            imprimere("  IPA U+%04X non pictum\n",
                (insignatus integer)tabula[i].runa);
            mala++;
        }
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_FALSUM(glyphae_ductae_est(0x0258));   /* ɘ: nondum */
    CREDO_FALSUM(glyphae_ductae_est(0x0253));   /* ɓ: nondum */
}

interior vacuum
_sectio_prima (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    lineas_probare(larva);
}

interior vacuum
_sectio_secunda (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    interruptas_probare(larva);
}

interior vacuum
_sectio_tertia (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    arcus_probare(larva);
}

interior vacuum
_sectio_quarta (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    quadra_probare(larva);
}

interior vacuum
_sectio_quinta (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    puncta_probare(larva);
}

interior vacuum
_sectio_sexta (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    ambitum_probare(larva);
}

interior vacuum
_sectio_septima (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    leges_probare(larva);
}

interior vacuum
_sectio_octava (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    symbola_probare(larva);
}

interior vacuum
_sectio_nona (
    CredoContextus* c)
{
    i8 larva[MAXIMA + XVI];

    (vacuum)c;
    graeca_probare(larva);
}

/* XIV: i in circulo U+24D8 (Franus 2026-10-27: nexus auditionis
 * Vicipaediae, "/ə'kwaɪnəs/ ⓘ") - circulus ut ◯, i intus */
interior vacuum
_sectio_quinta_decima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
    constans character* informatio[] = {
        "..###.", ".#.#.#", ".#...#", ".#.#.#",
        ".#.#.#", ".#.#.#", "..###.", "......" };

    (vacuum)c;
    CREDO_VERUM(glyphae_ductae_est(0x24D8));
    CREDO_VERUM(pictura_est(0x24D8, informatio, larva));
    CREDO_FALSUM(glyphae_ductae_est(0x24D7));
    CREDO_FALSUM(glyphae_ductae_est(0x24D9));
}

/* XV: tecta U+2308/2309 (Franus 2026-10-28, tofu in navigatore) -
 * '[' et ']' fontis ipsius sine linea ima */
interior vacuum
_sectio_sexta_decima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
    constans character* sinistrum[] = {
        ".###..", ".#....", ".#....", ".#....",
        ".#....", ".#....", ".#....", "......" };
    constans character* dextrum[] = {
        ".###..", "...#..", "...#..", "...#..",
        "...#..", "...#..", "...#..", "......" };

    (vacuum)c;
    CREDO_VERUM(glyphae_ductae_est(0x2308));
    CREDO_VERUM(pictura_est(0x2308, sinistrum, larva));
    CREDO_VERUM(glyphae_ductae_est(0x2309));
    CREDO_VERUM(pictura_est(0x2309, dextrum, larva));
    CREDO_FALSUM(glyphae_ductae_est(0x230A));
}

/* XVI: anguli mathematici U+27E8/27E9 (Franus 2026-10-28) - alti et
 * tenues, apex in ordine III, ordines eosdem ac tecta */
interior vacuum
_sectio_septima_decima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
    constans character* sinister[] = {
        "...#..", "..#...", "..#...", ".#....",
        "..#...", "..#...", "...#..", "......" };
    constans character* dexter[] = {
        "..#...", "...#..", "...#..", "....#.",
        "...#..", "...#..", "..#...", "......" };

    (vacuum)c;
    CREDO_VERUM(glyphae_ductae_est(0x27E8));
    CREDO_VERUM(pictura_est(0x27E8, sinister, larva));
    CREDO_VERUM(glyphae_ductae_est(0x27E9));
    CREDO_VERUM(pictura_est(0x27E9, dexter, larva));
    CREDO_FALSUM(glyphae_ductae_est(0x27EA));
}

/* XVII: litterae notatae compositae (Franus 2026-10-28: macron et
 * accentus Graeci in Vicipaedia) - basis (fons aut pictura nostra) et
 * notae in ordinibus 0-1; maiusculae ad corpus (ordines II-VI)
 * contractae; iota subscriptum in ordine VII */
interior vacuum
_sectio_duodevicesima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
                    i8  alpha[MAXIMA + XVI];
    constans character* e_macron[] = {
        "......", ".####.", "..###.", ".#...#",
        ".#####", ".#....", "..###.", "......" };
    constans character* i_macron[] = {
        "......", ".####.", "...##.", "....#.",
        "....#.", "....#.", "...###", "......" };
    constans character* E_macron[] = {
        "......", ".####.", ".#####", ".#....",
        ".####.", ".#....", ".#####", "......" };
    constans character* o_tono[] = {
        "....#.", "...#..", "..###.", ".#...#",
        ".#...#", ".#...#", "..###.", "......" };
    constans character* o_aspero[] = {
        "..##..", "..#...", "..###.", ".#...#",
        ".#...#", ".#...#", "..###.", "......" };
    constans character* o_aspero_acuto[] = {
        "##...#", "#...#.", "..###.", ".#...#",
        ".#...#", ".#...#", "..###.", "......" };
    constans character* gamma_latina[] = {
        "......", "......", ".#...#", ".#...#",
        "..#.#.", "...#..", "..#.#.", "...#.." };
             s32 r;
             i32 numerus;
             i32 i;

    (vacuum)c;
    CREDO_GRADUS("Latina: e et i (punctum demptum) cum macron, E "
        "contracta");
    CREDO_VERUM(pictura_est(0x0113, e_macron, larva));
    CREDO_VERUM(pictura_est(0x012B, i_macron, larva));
    CREDO_VERUM(pictura_est(0x0112, E_macron, larva));

    CREDO_GRADUS("Graeca: tonos, spiritus asper, asper + acutus");
    CREDO_VERUM(pictura_est(0x03CC, o_tono, larva));
    CREDO_VERUM(pictura_est(0x1F41, o_aspero, larva));
    CREDO_VERUM(pictura_est(0x1F45, o_aspero_acuto, larva));

    CREDO_GRADUS("iota subscriptum: alpha (ordines 0-VI) + ordo VII");
    CREDO_VERUM(glyphae_ductae_pingere(0x1FB3, LAT, ALT, larva));
    CREDO_VERUM(glyphae_ductae_pingere(0x03B1, LAT, ALT, alpha));
    CREDO_VERUM(memcmp(larva, alpha, (memoriae_index)(VII * LAT))
        == ZEPHYRUM);
    CREDO_VERUM(larva[VII * LAT + II] != ZEPHYRUM);

    CREDO_GRADUS("gamma Latina (IPA) U+0263");
    CREDO_VERUM(pictura_est(0x0263, gamma_latina, larva));

    CREDO_GRADUS("ambitus: Graeca extensa CCXVII, tonos XX, Latina "
        "XXII; koronis (sine littera) non");
    numerus = ZEPHYRUM;
    per (r = 0x1F00; r <= 0x1FFF; r++)
    {
        si (glyphae_ductae_est(r))
        {
            numerus++;
            CREDO_VERUM(glyphae_ductae_pingere(r, LAT, ALT, larva));
        }
    }
    CREDO_AEQUALIS_I32(numerus, CCXVII);
    numerus = ZEPHYRUM;
    per (r = 0x0386; r <= 0x03CE; r++)
    {
        numerus += glyphae_ductae_est(r) ? I : ZEPHYRUM;
    }
    CREDO_VERUM(numerus >= XX);
    numerus = ZEPHYRUM;
    per (i = ZEPHYRUM; i < XXII; i++)
    {
        constans s32 latina[] = { 0x0100, 0x0101, 0x0102, 0x0103,
            0x0112, 0x0113, 0x0114, 0x0115, 0x012A, 0x012B, 0x012C,
            0x012D, 0x014C, 0x014D, 0x014E, 0x014F, 0x016A, 0x016B,
            0x016C, 0x016D, 0x0232, 0x0233 };

        numerus += glyphae_ductae_est(latina[i]) ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(numerus, XXII);
    CREDO_FALSUM(glyphae_ductae_est(0x1FBD));
}

/* œ Œ ℟ ℣ (picturae v2) et ǽ (composita: æ fontis cum
 * acuto) - textus Latinus cantus (gabc pars II, P4) */
interior vacuum
_sectio_undevicesima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
    constans character* ligatura_minuscula[] = {
        "......", "......", ".#.##.", "#.#..#",
        "#.####", "#.#...", ".#.###", "......" };
    constans character* ligatura_maiuscula[] = {
        ".#####", "#..#..", "#..#..", "#..###",
        "#..#..", "#..#..", ".#####", "......" };
    /* æ fontis (ordines II-VI) cum acuto (0-I) */
    constans character* ae_acutum[] = {
        "....#.", "...#..", ".##.##", "...#.#",
        ".#####", ".#.#..", ".#####", "......" };

    constans character* responsum[] = {
        "####..", "#...#.", "#...#.", "####..",
        "#.#..#", "#..##.", "#..##.", "......" };
    constans character* versiculus[] = {
        "#...#.", "#...##", ".#.##.", ".#.#..",
        ".#.#..", "..#...", "..#...", "......" };

    (vacuum)c;
    CREDO_VERUM(pictura_est(0x211F, responsum, larva));
    CREDO_VERUM(pictura_est(0x2123, versiculus, larva));
    CREDO_VERUM(pictura_est(0x0153, ligatura_minuscula, larva));
    CREDO_VERUM(pictura_est(0x0152, ligatura_maiuscula, larva));
    CREDO_VERUM(pictura_est(0x01FD, ae_acutum, larva));
}

/* XIX: obelus U+2020 et 'non aequale' U+2260 (Franus 2026-11-12,
 * tofu) - obelus: hasta in columna III cum transverso in ordine I;
 * non aequale: '=' (ordines II et IV) linea obliqua transfixum */
interior vacuum
_sectio_vicesima (
    CredoContextus* c)
{
                    i8  larva[MAXIMA + XVI];
    constans character* obelus[] = {
        "...#..", ".#####", "...#..", "...#..",
        "...#..", "...#..", "...#..", "......" };
    constans character* non_aequale[] = {
        "......", "....#.", ".#####", "...#..",
        ".#####", "..#...", "......", "......" };

    (vacuum)c;
    CREDO_VERUM(glyphae_ductae_est(0x2020));
    CREDO_VERUM(pictura_est(0x2020, obelus, larva));
    CREDO_VERUM(glyphae_ductae_est(0x2260));
    CREDO_VERUM(pictura_est(0x2260, non_aequale, larva));
    /* vicini non nostri manent */
    CREDO_FALSUM(glyphae_ductae_est(0x2021));
    CREDO_FALSUM(glyphae_ductae_est(0x2262));
    /* vicini iam nostri intacti */
    CREDO_VERUM(glyphae_ductae_est(0x2022));
    CREDO_VERUM(glyphae_ductae_est(0x2261));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "I: lineae (Ghostty linesChar)", _sectio_prima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "II: lineolae (Ghostty dash*)", _sectio_secunda, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "II b: arcus et diagonales (pinnata oculis)", _sectio_tertia,
        NIHIL, NIHIL, NIHIL, NIHIL },
    { "III: elementa quadrata (Ghostty block.zig)", _sectio_quarta,
        NIHIL, NIHIL, NIHIL, NIHIL },
    { "IV: braille (Ghostty braille.zig)", _sectio_quinta, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "V: ambitus", _sectio_sexta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "VI: leges per tabulam", _sectio_septima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "VII: symbola (v2)", _sectio_octava, NIHIL, NIHIL, NIHIL, NIHIL },
    { "VIII: symbola v3 (Graeca, mathematica)", _sectio_nona, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "IX: ellipsis media (pinacotheca)", _sectio_decima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "X: nota alba (U+2705)", _sectio_undecima, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "XI: fere aequale (U+2248)", _sectio_duodecima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XII: sagitta utrimque (U+2194)", _sectio_tertia_decima, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XIII: IPA", _sectio_quarta_decima,
        NIHIL, NIHIL, NIHIL, NIHIL },
    { "XIV: i in circulo (U+24D8)", _sectio_quinta_decima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XV: tecta (U+2308, U+2309)", _sectio_sexta_decima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XVI: anguli (U+27E8, U+27E9)", _sectio_septima_decima, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XVII: litterae notatae", _sectio_duodevicesima, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "XVIII: oe OE R V ae acutum (gabc)", _sectio_undevicesima, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "XIX: obelus et non aequale (U+2020, U+2260)",
        _sectio_vicesima, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("glyphae_ductae", SECTIONES);
}
