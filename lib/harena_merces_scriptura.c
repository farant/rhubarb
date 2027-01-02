/* harena_merces_scriptura.c - vide harena_merces_scriptura.h */

#include "harena_merces_scriptura.h"
#include "chorda.h"
#include <stdio.h>
#include <string.h>

#define NUMMORUM_Y   XXXVIII
#define MERCIS_Y     CXII
#define FUGARUM_X    VI
#define FLAVUS       RGB(CCLV, CCXX, CXX)
#define VIRIDIS      RGB(CXC, CCXL, CC)
#define RUBER        RGB(CCXL, C, C)
#define ALBUS        RGB(CCL, CCL, CCXL)
#define UMBRA        RGB(X, XIV, XX)

interior vacuum
_scribere (
        TabulaPixelorum* tabula,
                Piscina* piscina,
                    i32  x,
                    i32  y,
                    i32  color,
    constans character* textus)
{
    chorda c = chorda_ex_literis(textus, piscina);

    tabula_pixelorum_pingere_chordam(tabula, x + I, y + I, c, UMBRA);
    tabula_pixelorum_pingere_chordam(tabula, x, y, c, color);
}

interior vacuum
_medium (
        TabulaPixelorum* tabula,
                Piscina* piscina,
                    i32  y,
                    i32  color,
    constans character* textus)
{
    i32 longitudo = (i32)strlen(textus) * VI;

    _scribere(tabula, piscina, longitudo < tabula->latitudo
        ? (tabula->latitudo - longitudo) / II : ZEPHYRUM, y, color,
        textus);
}

interior vacuum
_glandem (
    TabulaPixelorum* tabula,
                i32  x,
                i32  y)
{
    hic_manens constans character* constans FORMA[] = {
        "...b...", ".bbbbb.", "bbbbbbb", ".aaaaa.", ".aaaaa.",
        "..aaa..", "...a..."
    };
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < VII; j++)
    {
        per (k = ZEPHYRUM; k < VII; k++)
        {
            si (FORMA[j][k] != '.')
            {
                tabula_pixelorum_ponere_pixelum(tabula, x + k, y + j,
                    FORMA[j][k] == 'a' ? RGB(CCXXX, CLX, LXX)
                    : RGB(CXL, XC, L));
            }
        }
    }
}

/* fugae additae: plenae lucent, consumptae obscurae */
interior vacuum
_fugas (
           TabulaPixelorum* tabula,
    constans PugnaAthleta* a,
                       i32  y)
{
    i32 k;
    i32 i;
    i32 j;

    per (k = ZEPHYRUM; k < a->fugae_additae && k < XX; k++)
    {
        per (j = ZEPHYRUM; j < V; j++)
        {
            i32 dimidium = j < III ? j : IV - j;

            per (i = ZEPHYRUM; i <= dimidium * II; i++)
            {
                tabula_pixelorum_ponere_pixelum(tabula, FUGARUM_X
                    + k * VII + II - dimidium + i, y + j,
                    k < a->fugae_paratae ? RGB(CXX, CCXXVI, CCLV)
                    : RGB(LXX, LXXV, LXXXV));
            }
        }
    }
}

interior vacuum
_nuntium (
         constans HarenaMerces* m,
    constans HarenaMercesMores* mores,
                     character* textus,
                           i32* color)
{
    constans character* titulus = peculium_titulus(m->res);

    *color = RUBER;
    si (m->amissi > ZEPHYRUM)
    {
        sprintf(textus, "You lost %d %s, but kept what you bought",
            m->amissi, peculium_nummi_titulus(m->amissi));
        redde;
    }
    si (m->sanus)
    {
        sprintf(textus, "You are not hurt. Keep your %s.",
            peculium_nummi_titulus(II));
        redde;
    }
    commutatio (m->emptio)
    {
        casus PECULIUM_EMPTUM:
            *color = VIRIDIS;
            sprintf(textus, "%s! %s", titulus,
                peculium_descriptio(m->res));
            frange;
        casus PECULIUM_PAUPER:
        {
            s32 desunt = mores->peculium.pretium[m->res]
                - m->peculium.nummi;

            sprintf(textus, "You need %d more %s", desunt,
                peculium_nummi_titulus(desunt));
            frange;
        }
        casus PECULIUM_PLENUM:
            sprintf(textus, m->res >= PECULIUM_SPINA
                && m->res <= PECULIUM_FLOS
                ? "You have no pet left to change"
                : "You cannot carry another one");
            frange;
        casus PECULIUM_NIHIL_EMPTUM:
        ordinarius:
            textus[ZEPHYRUM] = '\0';
            frange;
    }
}

vacuum
harena_merces_scribere (
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mores,
                constans Pugna* pugna,
               TabulaPixelorum* tabula,
                       Piscina* piscina,
                           b32  plenus)
{
    character textus[CC];
          i32 color;
          i32 x;
          i32 k;

    sprintf(textus, "%d", merces->peculium.nummi);
    x = tabula->latitudo - VI - (i32)strlen(textus) * VI;
    _scribere(tabula, piscina, x, NUMMORUM_Y, FLAVUS, textus);
    _glandem(tabula, x - X, NUMMORUM_Y);
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        _fugas(tabula, &pugna->athletae[k], pugna->athletarum > I
            ? XXVI + k * VII : XVI);
    }
    si (!plenus)
    {
        redde;
    }
    si (merces->nuntii_tempus > 0.0f)
    {
        _nuntium(merces, mores, textus, &color);
        _medium(tabula, piscina, MERCIS_Y, color, textus);
        redde;
    }
    si (merces->ad_mercem != HARENA_MERCES_NULLA)
    {
        PeculiumRes res     = merces->taberna.merx[merces->ad_mercem];
                s32 pretium = mores->peculium.pretium[res];

        sprintf(textus, "%s: %d %s", peculium_titulus(res), pretium,
            peculium_nummi_titulus(pretium));
        _medium(tabula, piscina, MERCIS_Y, merces->peculium.nummi
            >= pretium ? FLAVUS : RUBER, textus);
        sprintf(textus, "%s. Attack to buy.", peculium_descriptio(res));
        _medium(tabula, piscina, MERCIS_Y + XI, ALBUS, textus);
    }
}

vacuum
harena_merces_res_scribere (
    constans HarenaMerces* merces,
          TabulaPixelorum* tabula,
                  Piscina* piscina,
                      i32  y)
{
    hic_manens constans character* constans BREVES[PECULIUM_RES] = {
        "dash", "boots", "feather", "speed", "pets", "thorn", "puff",
        "bloom", "hole", ""
    };
    character textus[CC];
          i32 k;

    strcpy(textus, "You have:");
    per (k = ZEPHYRUM; k < PECULIUM_REMEDIUM; k++)
    {
        si (merces->peculium.res[k] > ZEPHYRUM)
        {
            sprintf(textus + strlen(textus), "  %s x%d", BREVES[k],
                merces->peculium.res[k]);
        }
    }
    si (strcmp(textus, "You have:") != ZEPHYRUM)
    {
        _medium(tabula, piscina, y, FLAVUS, textus);
    }
}
