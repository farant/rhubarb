/* valor_ingens.c - HUGE_VAL infinitum est (M5b II.2): lexicon olim
 * 1e308 dabat (numerum finitum), unde aequalitas cum fructu strtod
 * superfluentis cadebat. Fructus = signa bitorum, unum per
 * assertionem; LXIII = omnia tenent.
 *
 * Usus: interpretare -fons <haec plagula> [-nativum]
 *           fixum_valor_ingens */

#include "latina.h"
#include <math.h>
#include <stdlib.h>

hic_manens duplex ingens_staticus = HUGE_VAL;

s32
fixum_valor_ingens (vacuum);

s32
fixum_valor_ingens (vacuum)
{
    duplex ingens   = HUGE_VAL;
    duplex maximus  = 1.7976931348623157e308;
       s32 signa    = ZEPHYRUM;

    /* I: maior quam maximus finitus */
    si (ingens > maximus)
    {
        signa |= I;
    }
    /* II, IV: idem ac fructus strtod superfluentis, utroque signo */
    si (strtod("1e400", NIHIL) == HUGE_VAL)
    {
        signa |= II;
    }
    si (strtod("-1e400", NIHIL) == -HUGE_VAL)
    {
        signa |= IV;
    }
    /* VIII: imago statica infinita (dimidium infiniti infinitum) */
    si (   ingens_staticus > maximus
        && ingens_staticus * 0.5 == ingens_staticus)
    {
        signa |= VIII;
    }
    /* XVI: vere infinitus, non solum magnus */
    si (ingens * 0.5 == ingens)
    {
        signa |= XVI;
    }
    /* XXXII: maximus finitus finitus manet */
    si (maximus * 0.5 < maximus)
    {
        signa |= XXXII;
    }
    redde signa;
}
