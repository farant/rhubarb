/* ornatus_lusoris.c - vide ornatus_lusoris.h */

#include "ornatus_lusoris.h"
#include <string.h>

/* rota_iussuum.h: '#' lucet, 'o' dimidia */
hic_manens constans character* constans ICON_CUCULLI[XVI] = {
    "......####......",
    "....########....",
    "...##########...",
    "..####oooo####..",
    "..##oooooooo##..",
    ".###o......o###.",
    ".##o........o##.",
    ".##o.##..##.o##.",
    ".##o........o##.",
    ".##o...##...o##.",
    ".###o......o###.",
    "..###oooooo###..",
    "...##########...",
    "..####.##.####..",
    ".#####.##.#####.",
    "................"
};

/* persona nova cum ornatu: linea una */
hic_manens constans OrnatusForma ORNATUS[] = {
    { "arctic-fox", { "Hood up", "Hood down" }, ICON_CUCULLI, 600 }
};

#define ORNATUUM  ((i32)(magnitudo(ORNATUS) / magnitudo(ORNATUS[0])))

constans OrnatusForma*
ornatus_forma (
    constans character* persona)
{
    i32 k;

    per (k = ZEPHYRUM; persona && k < ORNATUUM; k++)
    {
        si (strcmp(ORNATUS[k].persona, persona) == ZEPHYRUM)
        {
            redde &ORNATUS[k];
        }
    }
    redde NIHIL;
}

vacuum
ornatus_ponere (
           OrnatusLusoris* o,
    constans OrnatusForma* forma,
                      b32  alter)
{
    o->forma  = forma;
    o->alter  = alter ? VERUM : FALSUM;
    o->pars   = forma && alter ? 1.0f : 0.0f;
}

b32
ornatus_mutare (
    OrnatusLusoris* o)
{
    si (!o->forma)
    {
        redde FALSUM;
    }
    o->alter = !o->alter;
    redde VERUM;
}

b32
ornatus_mutatur (
    constans OrnatusLusoris* o)
{
    redde o->forma
        && (o->alter ? o->pars < 1.0f : o->pars > 0.0f);
}

b32
ornatus_gradui (
    OrnatusLusoris* o,
               s64  ms)
{
    f32 gradus;

    si (!ornatus_mutatur(o))
    {
        redde FALSUM;
    }
    gradus   = o->forma->mora > 0 ? (f32)ms / (f32)o->forma->mora
        : 1.0f;
    o->pars  += o->alter ? gradus : -gradus;
    o->pars  = o->pars > 1.0f ? 1.0f
        : o->pars < 0.0f ? 0.0f : o->pars;
    redde VERUM;
}

constans character*
ornatus_iussum (
    constans OrnatusLusoris* o)
{
    redde o->forma ? o->forma->iussa[o->alter ? I : ZEPHYRUM] : NIHIL;
}
