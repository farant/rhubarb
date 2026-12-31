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
                b32 atrum = tota->strata[k][y * LATUS + x] > ZEPHYRUM;

                plena += (i32)atrum;
                /* 322 / 4: hinc charta ipsa incipit */
                in_medio += (i32)(atrum && x >= LXXX && y >= LXXX
                    && x < LATUS - LXXX && y < LATUS - LXXX);
            }
        }
    }
    CREDO_VERUM(plena > LATUS * XL);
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
