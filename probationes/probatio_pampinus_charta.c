/* probatio_pampinus_charta.c - limbus chartae: fenestrae sine sutura,
 * planta eadem quacumque scala, medium vacuum */

#include "latina.h"
#include "charta_stilus.h"
#include "credo.h"
#include "pampinus_charta.h"
#include "pampinus_ora.h"
#include "piscina.h"
#include <string.h>

#define LATUS    896u        /* pars quarta gradus I */
#define TESSERA  224u

interior Charta*
_ducere (
                          Piscina* piscina,
               constans Pampinus*  p,
       constans PampinusOraMores*  ora,
                              s32  x0,
                              s32  y0,
                              i32  latus)
{
                 Charta* c = charta_creare(piscina, latus, latus, VII);
    PampinusChartaMores  mores = pampinus_chartae_mores();

    si (!c)
    {
        redde NIHIL;
    }
    charta_fenestram_ponere(c, x0, y0, LATUS, LATUS);
    mores.scala   = 0.25f;
    mores.stilus  = 1.0f;
    pampinus_oram_ducere(c, p, ora, &mores);
    redde c;
}

interior vacuum
_sectio_fenestrae (
    CredoContextus* ctx)
{
             Piscina* piscina = piscina_generare_dynamicum(
                 "pampinus_charta", (memoriae_index)XVI * MXXIV * MXXIV);
    PampinusOraMores  ora = pampinus_orae_mores(I, PAMPINUS_ORA_LATUS,
        PAMPINUS_ORA_EXTRA, PAMPINUS_ORA_INTRA);
            Pampinus* p = pampinus_oram_facere(piscina, &ora, NIHIL);
              Charta* tota;
                 i32  diversa  = ZEPHYRUM;
                 i32  plena    = ZEPHYRUM;
                 i32  in_medio = ZEPHYRUM;
                 i32  x;
                 i32  y;
                 i32  k;
                 i32  r;

    (vacuum)ctx;
    CREDO_NECESSE(p != NIHIL);
    tota = _ducere(piscina, p, &ora, ZEPHYRUM, ZEPHYRUM, LATUS);
    CREDO_NECESSE(tota != NIHIL);
    per (y = ZEPHYRUM; y < LATUS; y += TESSERA)
    {
        per (x = ZEPHYRUM; x < LATUS; x += TESSERA)
        {
            Charta* pars = _ducere(piscina, p, &ora, (s32)x, (s32)y,
                TESSERA);

            CREDO_NECESSE(pars != NIHIL);
            per (k = ZEPHYRUM; k < CHARTA_ATRAMENTA; k++)
            {
                per (r = ZEPHYRUM; r < TESSERA; r++)
                {
                    diversa += (i32)(memcmp(pars->strata[k] + r
                            * TESSERA, tota->strata[k] + (y + r) * LATUS
                            + x, TESSERA) != ZEPHYRUM);
                }
            }
        }
    }
    CREDO_AEQUALIS_I32(diversa, ZEPHYRUM);
    per (k = ZEPHYRUM; k < CHARTA_ATRAMENTA; k++)
    {
        per (y = ZEPHYRUM; y < LATUS; y++)
        {
            per (x = ZEPHYRUM; x < LATUS; x++)
            {
                plena += (i32)(tota->strata[k][y * LATUS + x] > ZEPHYRUM);
            }
        }
    }
    CREDO_VERUM(plena > LATUS * XL);
    /* mensurae verae: linea quaeque, cum crassitudine et stilo, ante
     * quadrum chartae (322) manet. Stilus hic pro quadrante crassior est,
     * ergo puncta, non pixela, iudicant */
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        constans PampinusLinea* l = &p->lineae[k];
                           f64  r = (l->genus == PAMPINUS_CAULIS
            ? (l->prima > l->ultima ? l->prima : l->ultima) * 0.5 : 0.0)
            + 3.0;

        per (r = 322.0 - r, x = ZEPHYRUM; x < l->numerus; x++)
        {
            f64 a = l->puncta[x * II];
            f64 b = l->puncta[x * II + I];

            in_medio += (i32)(a > r && b > r
                && a < PAMPINUS_ORA_LATUS - r
                && b < PAMPINUS_ORA_LATUS - r);
        }
    }
    CREDO_AEQUALIS_I32(in_medio, ZEPHYRUM);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "fenestrae", _sectio_fenestrae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pampinus_charta", SECTIONES);
}
