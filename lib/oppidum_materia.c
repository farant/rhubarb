/* oppidum_materia.c - vide oppidum_materia.h */
#include "oppidum_materia.h"
#include "fixus.h"
#include "muri_materia.h"
#include "superficies.h"
#include <string.h>

#define LATUS          OPPIDUM_MATERIA_LATUS
#define PIXELUM        (FIXUS_UNUM / LATUS)
#define LIGNI_LATUS    CCLVI

#define RIVUS_LAPSUS   101u
#define RIVUS_SORDIUM  103u
#define RIVUS_TEGULAE  107u
#define RIVUS_LICHEN   109u
#define RIVUS_VIAE     113u
#define RIVUS_LIGNI    127u

/* pars centesima FIXUS_UNUM */
#define C_PARTES(n)    ((s32)(n) * FIXUS_UNUM / C)

/* sRGB 0 .. 255 in punctum fixum */
interior s32
_octetus (
    s32 v)
{
    redde v * FIXUS_UNUM / CCLV;
}

interior b32
_imaginem_transcribere (
            Piscina* piscina,
     constans Imago* fons,
              Imago* exitus)
{
    memoriae_index n = (memoriae_index)fons->latitudo * fons->altitudo
        * IV;

    *exitus         = *fons;
    exitus->pixela  = (i8*)piscina_allocare(piscina, n);
    si (!exitus->pixela)
    {
        redde FALSUM;
    }
    memcpy(exitus->pixela, fons->pixela, n);
    redde VERUM;
}

interior b32
_texturam_transcribere (
                   Piscina* piscina,
    constans TexturaGenita* fons,
             TexturaGenita* exitus)
{
    redde _imaginem_transcribere(piscina, &fons->color, &exitus->color)
        && _imaginem_transcribere(piscina, &fons->normales,
            &exitus->normales)
        && _imaginem_transcribere(piscina, &fons->physica,
            &exitus->physica);
}

/* ==================================================
 * Tectorium: calx super opus, passim lapsa
 * ================================================== */

interior b32
_tectorium_generare (
           Piscina* piscina,
    constans Imago* opus,
               i32  semen,
               s32  genus,
     TexturaGenita* exitus)
{
    /* lacteus, ochra, rosa pallida */
    hic_manens constans s32 COLORES[OPPIDUM_TECTORII_COLORES][III] = {
        { 236, 216, 176 }, { 226, 176, 100 }, { 222, 164, 128 }
    };
    /* opus nudum sub calce: tofus */
    hic_manens constans s32 TOFUS[III] = { 226, 168, 102 };
    Superficies* s = superficies_creare(piscina, LATUS);
            s32  x;
            s32  y;
            s32  c;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            /* tegula operis bis in tegulam tectorii it: quattuor
             * pixela unum fiunt */
            constans i8* p = opus->pixela + ((memoriae_index)((y * II)
                % LATUS) * LATUS + (memoriae_index)((x * II) % LATUS))
                    * IV;
            constans i8* q = p + LATUS * IV;
            s32 lapsus  = fixus_moles(x * PIXELUM, y * PIXELUM, III, V,
                semen + RIVUS_LAPSUS);
            /* calx ubi lapsus parvus est; ora fere acuta */
            s32 calx    = FIXUS_UNUM - fixus_gradatio(C_PARTES(56),
                C_PARTES(58), lapsus);
            /* sub labro calcis umbra, in calce fissurae sordidae */
            s32 ora     = fixus_gradatio(C_PARTES(50), C_PARTES(56),
                lapsus);
            s32 sordes  = fixus_moles(x * PIXELUM, y * PIXELUM, IV, IV,
                semen + RIVUS_SORDIUM);
            s32 stria   = fixus_strepitus(x * PIXELUM, ZEPHYRUM, LXIV, semen + RIVUS_SORDIUM);
            s32 nudus[III];
            s32 tinctus[III];
            s32 tonus   = C_PARTES(82) + fixus_duc(C_PARTES(22),
                sordes) + fixus_duc(C_PARTES(8), stria)
                    - fixus_duc(C_PARTES(9), ora);

            per (c = ZEPHYRUM; c < III; c++)
            {
                s32 medius = ((s32)p[c] + (s32)p[c + IV] + (s32)q[c]
                    + (s32)q[c + IV]) / IV;

                nudus[c]    = _octetus(medius * TOFUS[c] / CCLV);
                tinctus[c]  = fixus_coge(fixus_duc(_octetus(
                    COLORES[genus][c]), tonus), ZEPHYRUM, FIXUS_UNUM);
            }
            superficies_miscere(s, (i32)x, (i32)y, nudus,
                C_PARTES(20) + nudus[ZEPHYRUM] / IV, C_PARTES(93),
                    FIXUS_UNUM - fixus_duc(C_PARTES(35), calx),
                    FIXUS_UNUM);
            superficies_miscere(s, (i32)x, (i32)y, tinctus,
                C_PARTES(66) + sordes / X, C_PARTES(95), FIXUS_UNUM,
                    calx);
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * IV / M, piscina, exitus);
}

/* ==================================================
 * Tegulae: imbrices convexi, inter eos canales
 * ================================================== */

interior b32
_tegulas_generare (
          Piscina* piscina,
              i32  semen,
    TexturaGenita* exitus)
{
    hic_manens constans s32 COLORES[IV][III] = {
        { 208, 126, 82 }, { 184, 98, 62 }, { 224, 164, 116 },
        { 196, 140, 104 }
    };
    hic_manens constans s32 LICHEN[III] = { 176, 164, 132 };
    Superficies* s = superficies_creare(piscina, LATUS);
            s32  x;
            s32  y;
            s32  c;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            s32 columna  = x >> VI;
            s32 a_medio  = (x & LXIII) - XXXII;
            s32 convexus;
            s32 mota;
            s32 ordo;
            s32 v;
            s32 semi;
            s32 altitudo;
            s32 tonus;
            s32 maculae  = fixus_moles(x * PIXELUM, y * PIXELUM, III,
                IV, semen + RIVUS_LICHEN);
            s32 color[III];
            i32 signum;

            a_medio   = a_medio < ZEPHYRUM ? -a_medio : a_medio;
            /* imbrices non ad lineam iacent */
            mota      = (y + (s32)(fixus_dispersio((i32)columna, VII,
                semen + RIVUS_TEGULAE) % XX)) & (LATUS - I);
            v         = mota & (CXXVIII - I);
            semi      = XX + v * V / CXXVIII;
            convexus  = a_medio < semi ? I : ZEPHYRUM;
            si (!convexus)
            {
                /* canalis: ordines dimidio moti */
                mota = (y + LXIV) & (LATUS - I);
                v    = mota & (CXXVIII - I);
            }
            ordo    = mota >> VII;
            signum  = fixus_dispersio((i32)(columna * II + convexus),
                (i32)ordo, semen + RIVUS_TEGULAE);
            tonus   = C_PARTES(78) + (s32)((signum >> VIII) & 0x3FFFu);
            si (convexus)
            {
                s32 u = a_medio * FIXUS_UNUM / semi;
                s32 r = (s32)fixus_radix((i64)(FIXUS_UNUM
                    - fixus_duc(u, u)) << XVI);

                altitudo  = C_PARTES(42) + r * XLV / C + v * C_PARTES(8)
                    / CXXVIII;
                tonus     = fixus_duc(tonus, C_PARTES(70) + r * XXX
                    / C);
            }
            alioquin
            {
                altitudo  = C_PARTES(12);
                tonus     = fixus_duc(tonus, C_PARTES(46));
            }
            /* sub labro tegulae superioris umbra */
            si (v < XIV)
            {
                tonus = fixus_duc(tonus, C_PARTES(56) + v * C_PARTES(3));
            }
            per (c = ZEPHYRUM; c < III; c++)
            {
                color[c] = fixus_coge(fixus_duc(_octetus(
                    COLORES[signum & III][c]), tonus), ZEPHYRUM,
                        FIXUS_UNUM);
            }
            superficies_miscere(s, (i32)x, (i32)y, color, altitudo,
                C_PARTES(94), convexus ? FIXUS_UNUM : C_PARTES(55),
                    FIXUS_UNUM);
            per (c = ZEPHYRUM; c < III; c++)
            {
                color[c] = fixus_duc(_octetus(LICHEN[c]), tonus);
            }
            superficies_miscere(s, (i32)x, (i32)y, color, altitudo,
                FIXUS_UNUM, convexus ? FIXUS_UNUM : C_PARTES(55),
                    fixus_duc(C_PARTES(60), fixus_gradatio(
                        C_PARTES(55), C_PARTES(72), maculae)));
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * XXVI / M, piscina, exitus);
}

/* ==================================================
 * Via et lignum
 * ================================================== */

/* opus ipsum ut stratum: color per locum mutatur */
interior b32
_viam_generare (
           Piscina* piscina,
    constans Imago* opus,
               i32  semen,
             Imago* exitus)
{
    s32 x;
    s32 y;
    s32 c;

    si (!_imaginem_transcribere(piscina, opus, exitus))
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            i8* p = exitus->pixela + ((memoriae_index)y * LATUS
                + (memoriae_index)x) * IV;
            s32 a_medio = x < LATUS / II ? LATUS / II - x : x - LATUS
                / II;
            s32 flexus  = fixus_moles(x * PIXELUM, y * PIXELUM, IV, III,
                semen + RIVUS_VIAE);
            s32 tritum  = FIXUS_UNUM - fixus_gradatio(C_PARTES(14),
                C_PARTES(78), a_medio * PIXELUM * II + (flexus
                    - FIXUS_DIMIDIUM) / II);
            s32 tonus   = C_PARTES(84) + flexus / VI
                - fixus_duc(C_PARTES(30), tritum);

            per (c = ZEPHYRUM; c < III; c++)
            {
                p[c] = (i8)fixus_coge(fixus_duc((s32)p[c], tonus),
                    ZEPHYRUM, CCLV);
            }
        }
    }
    redde VERUM;
}

interior b32
_lignum_generare (
          Piscina* piscina,
              i32  semen,
    TexturaGenita* exitus)
{
    Superficies* s = superficies_creare(piscina, LIGNI_LATUS);
            s32  x;
            s32  y;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LIGNI_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LIGNI_LATUS; x++)
        {
            /* octo asseres in tegula */
            s32 asser  = x >> V;
            s32 in_eo  = x & XXXI;
            s32 vena   = (fixus_strepitus(x * (FIXUS_UNUM / LIGNI_LATUS),
                ZEPHYRUM, CXXVIII, semen + RIVUS_LIGNI) + fixus_moles(x
                    * (FIXUS_UNUM / LIGNI_LATUS), y * (FIXUS_UNUM
                        / LIGNI_LATUS), IV, III, semen + RIVUS_LIGNI))
                            / II;
            s32 rima   = in_eo < II ? FIXUS_UNUM : ZEPHYRUM;
            s32 tonus  = C_PARTES(72) + (s32)(fixus_dispersio(
                (i32)asser, III, semen + RIVUS_LIGNI) >> XX) * II
                    + vena / VI;
            s32 color[III];

            tonus            = rima ? tonus / III : tonus;
            color[ZEPHYRUM]  = tonus;
            color[I]         = tonus;
            color[II]        = tonus;
            superficies_miscere(s, (i32)x, (i32)y, color, rima
                ? C_PARTES(20) : C_PARTES(60) + vena / X, C_PARTES(86),
                    FIXUS_UNUM, FIXUS_UNUM);
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * VIII / M, piscina, exitus);
}

b32
oppidum_materiam_generare (
            Piscina* piscina,
     constans Imago* petra,
                f32  tegula,
                i32  semen,
     OppidumMateria* exitus)
{
      MuriMateria  muri;
    TexturaGenita  t;
          Piscina* labor;
              b32  bene;
              s32  k;

    si (!piscina || !exitus)
    {
        redde FALSUM;
    }
    /* tabulae laboris magnae sunt: in piscina sua pereunt */
    labor = piscina_generare_dynamicum("oppidum_materia", M * M * IV);
    si (!labor)
    {
        redde FALSUM;
    }
    bene = muri_materia_generare(labor, petra, tegula, semen, &muri)
        && muri.strata.color.latitudo == LATUS
        && muri.strata.color.altitudo == LATUS
        && _texturam_transcribere(piscina, &muri.strata, &exitus->opus)
        && _viam_generare(piscina, &muri.strata.color, semen,
            &exitus->via);
    per (k = ZEPHYRUM; bene && k < OPPIDUM_TECTORII_COLORES; k++)
    {
        bene = _tectorium_generare(labor, &muri.strata.color, semen, k,
            &t)
            && _imaginem_transcribere(piscina, &t.color,
                &exitus->tectorium[k]);
        si (bene && k == ZEPHYRUM)
        {
            bene = _imaginem_transcribere(piscina, &t.normales,
                &exitus->tectorium_normales)
                && _imaginem_transcribere(piscina, &t.physica,
                    &exitus->tectorium_physica);
        }
    }
    bene = bene && _tegulas_generare(labor, semen, &t)
        && _texturam_transcribere(piscina, &t, &exitus->tegulae)
        && _lignum_generare(labor, semen, &t)
        && _texturam_transcribere(piscina, &t, &exitus->lignum);
    piscina_destruere(labor);
    redde bene;
}
