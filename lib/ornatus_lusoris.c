/* ornatus_lusoris.c - vide ornatus_lusoris.h */

#include "ornatus_lusoris.h"
#include <string.h>

b32
ornatus_lusoris_habet (
    constans Statua* statua)
{
    redde heros_cucullum_habet(statua);
}

vacuum
ornatus_lusoris_ponere (
    OrnatusLusoris* o,
               b32  sursum)
{
    o->sursum  = sursum ? VERUM : FALSUM;
    o->pictus  = o->sursum;
    o->cyclus  = -I;
}

b32
ornatus_lusoris_mutare (
     OrnatusLusoris* o,
       OtiumLusoris* otium,
    constans Statua* statua,
                b32  vacat)
{
    si (o->sursum != o->pictus || !ornatus_lusoris_habet(statua))
    {
        redde FALSUM;
    }
    o->sursum = !o->sursum;
    si (vacat && otium_lusoris_iubere(otium, o->sursum
        ? "iussu_cucullum_tollit" : "iussu_cucullum_deicit"))
    {
        o->cyclus = otium_lusoris_cyclus(otium);
    }
    alioquin
    {
        o->pictus = o->sursum;
    }
    redde VERUM;
}

b32
ornatus_lusoris_aptare (
           OrnatusLusoris* o,
    constans OtiumLusoris* otium,
             StatuaLocata* l)
{
    si (!l->statua || !l->matrices || !ornatus_lusoris_habet(l->statua))
    {
        o->pictus = o->sursum;
        redde FALSUM;
    }
    si (o->sursum != o->pictus)
    {
        s32 cyclus = otium_lusoris_cyclus(otium);

        /* motus interruptus: statim */
        si (   cyclus < ZEPHYRUM || cyclus != o->cyclus
            || otium_lusoris_tempus(otium)
                >= 0.5f * l->statua->cycli[cyclus].duratio)
        {
            o->pictus = o->sursum;
        }
    }
    si (!o->pictus)
    {
        redde FALSUM;
    }
    memcpy(o->matrices, l->matrices, magnitudo(o->matrices));
    heros_cucullum_ponere(o->matrices, VERUM);
    l->matrices  = o->matrices;
    l->sphaerae  = NIHIL;
    redde VERUM;
}
