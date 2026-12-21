/* genitores.c - index genitorum: vide genitores.h */
#include "genitores.h"
#include "genitor_betula.h"
#include <string.h>

#define GENITORES I

interior constans Genitor*
_genitor (
    i32 index)
{
    commutatio (index)
    {
        casus ZEPHYRUM:
            redde genitor_betula();
        ordinarius:
            redde NIHIL;
    }
}

i32
genitores_numerus (vacuum)
{
    redde GENITORES;
}

constans Genitor*
genitores_index (
    i32 index)
{
    redde index < GENITORES ? _genitor(index) : NIHIL;
}

constans Genitor*
genitores_invenire (
    constans character* titulus)
{
    i32 k;

    si (!titulus)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < GENITORES; k++)
    {
        constans Genitor* g = _genitor(k);

        si (g && strcmp(g->titulus, titulus) == ZEPHYRUM)
        {
            redde g;
        }
    }
    redde NIHIL;
}
