/* probatio_terrenum_aculei.c - in insula nova nullum punctum reticuli
 * solum supra omnia vicina eminet (ACULEI, lib/terrenum.c); pauca
 * puncta mutantur, omnia deorsum; insula vetus aculeos suos servat.
 * Mundus sine viis et operibus (orbis_terrenum_insulam_parare) */
#include "latina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum.h"
#include <stdio.h>
#include <string.h>

#define SEMINA     III
#define DIMIDIUM   700      /* campus exploratus circa medium insulae */
#define LATUS      (DIMIDIUM * II)
#define INSULA     512
#define EMINENTIA  1.0f

nomen structura {
    TerrenumRegio regio;
              f32 lineae[III][LATUS];
              s32 aculei;
} Campus;

interior vacuum
_lineam_legere (
    Campus* campus,
       s32  j)
{
    s32 i;

    memmove(campus->lineae[ZEPHYRUM], campus->lineae[I],
        magnitudo(campus->lineae[I]) * II);
    per (i = ZEPHYRUM; i < LATUS; i++)
    {
        campus->lineae[II][i] = terrenum_altitudo(&campus->regio,
            (f32)(i - DIMIDIUM), (f32)(j - DIMIDIUM));
    }
}

/* linea media: quot puncta omnia octo vicina superent */
interior vacuum
_aculeos_numerare (
    Campus* campus)
{
    s32 i;
    s32 k;

    per (i = I; i < LATUS - I; i++)
    {
        f32 h      = campus->lineae[I][i] - EMINENTIA;
        b32 solus  = VERUM;

        per (k = ZEPHYRUM; k < IX && solus; k++)
        {
            solus = k == IV
                || campus->lineae[k / III][i + k % III - I] < h;
        }
        campus->aculei += solus ? I : ZEPHYRUM;
    }
}

interior vacuum
_sectio_insula_nova (
    CredoContextus* c)
{
    Campus* cum   = (Campus*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(Campus), VIII);
    Campus* sine  = (Campus*)piscina_allocare_ordinatum(c->piscina,
        magnitudo(Campus), VIII);
       i32 semen;

    per (semen = I; semen <= SEMINA; semen++)
    {
              OrbisMundus  mundus   = orbis_mundus(semen);
            OrbisTerrenum* o;
       constans character* vitium   = NIHIL;
                      s32  mutata   = ZEPHYRUM;
                      b32  deorsum  = VERUM;
                      s32  j;
                      s32  i;

        memset(cum, ZEPHYRUM, magnitudo(*cum));
        cum->regio = ambulator_regio(semen, TERRENUM_PLAGA_PINETUM);
        mundus.formula.insulae_latus = INSULA;
        o = orbis_terrenum_insulam_parare(c->piscina, &mundus, INSULA
            + INSULA / XVI * II, &cum->regio, &vitium);
        CREDO_NECESSE (o != NIHIL);
        cum->regio.sine_plano_aquae = VERUM;
        CREDO_VERUM (cum->regio.rupis_pars_minima > ZEPHYRUM);
        *sine                          = *cum;
        sine->regio.rupis_pars_minima  = ZEPHYRUM;
        per (j = ZEPHYRUM; j < LATUS; j++)
        {
            _lineam_legere(cum, j);
            _lineam_legere(sine, j);
            per (i = ZEPHYRUM; i < LATUS; i++)
            {
                f32 a = sine->lineae[II][i];
                f32 b = cum->lineae[II][i];

                mutata   += a < b || a > b ? I : ZEPHYRUM;
                deorsum  = deorsum && b <= a;
            }
            si (j >= II)
            {
                _aculeos_numerare(cum);
                _aculeos_numerare(sine);
            }
        }
        imprimere("   semen %u: aculei %d, olim %d; puncta mutata %d\n",
            (insignatus integer)semen, (integer)cum->aculei,
            (integer)sine->aculei, (integer)mutata);
        CREDO_VERUM (cum->aculei == ZEPHYRUM);
        CREDO_VERUM (sine->aculei > ZEPHYRUM);
        CREDO_VERUM (deorsum);
        CREDO_VERUM (mutata < LATUS / V);
    }
}

interior vacuum
_sectio_insula_vetus (
    CredoContextus* c)
{
           OrbisMundus mundus  = orbis_mundus(I);
         TerrenumRegio regio   = ambulator_regio(I,
             TERRENUM_PLAGA_PINETUM);
    constans character* vitium  = NIHIL;

    mundus.formula.insulae_latus = INSULA;
    CREDO_NECESSE (orbis_terrenum_parare(c->piscina, &mundus, INSULA,
        &regio, &vitium) != NIHIL);
    CREDO_VERUM (regio.rupis_pars_minima == ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "insula nova", _sectio_insula_nova, NIHIL, NIHIL, NIHIL, NIHIL },
    { "insula vetus", _sectio_insula_vetus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_aculei", SECTIONES);
}
