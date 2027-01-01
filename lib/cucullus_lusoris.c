/* cucullus_lusoris.c - vide cucullus_lusoris.h */

#include "cucullus_lusoris.h"
#include <string.h>

/* medius motus nondum venit? Interruptus aut alius: FALSUM */
interior b32
_exspectat (
    constans CucullusLusoris* c,
       constans OtiumLusoris* otium,
             constans Statua* statua)
{
    s32 cyclus = otium_lusoris_cyclus(otium);

    redde cyclus >= ZEPHYRUM && cyclus == c->cyclus
        && otium_lusoris_tempus(otium)
            < 0.5f * statua->cycli[cyclus].duratio;
}

b32
cucullus_lusoris_aptare (
    CucullusLusoris* c,
       OtiumLusoris* otium,
                b32  sursum,
                b32  cum_motu,
       StatuaLocata* l)
{
    sursum = sursum ? VERUM : FALSUM;
    si (!l->statua || !l->matrices || !heros_cucullum_habet(l->statua))
    {
        c->petitus  = sursum;
        c->pictus   = sursum;
        redde FALSUM;
    }
    si (c->petitus != sursum)
    {
        c->petitus  = sursum;
        c->cyclus   = -I;
        si (   c->pictus != sursum && cum_motu
            && otium_lusoris_iubere(otium, sursum
                ? "iussu_cucullum_tollit" : "iussu_cucullum_deicit"))
        {
            c->cyclus = otium_lusoris_cyclus(otium);
        }
    }
    si (   c->pictus != c->petitus
        && !_exspectat(c, otium, l->statua))
    {
        c->pictus = c->petitus;
    }
    si (!c->pictus)
    {
        redde FALSUM;
    }
    memcpy(c->matrices, l->matrices, magnitudo(c->matrices));
    heros_cucullum_ponere(c->matrices, VERUM);
    l->matrices  = c->matrices;
    l->sphaerae  = NIHIL;
    redde VERUM;
}
