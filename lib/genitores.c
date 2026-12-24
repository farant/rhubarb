/* genitores.c - index genitorum: vide genitores.h */
#include "genitores.h"
#include "genitor_acer.h"
#include "genitor_conifera.h"
#include "genitor_betula.h"
#include "genitor_cautes.h"
#include "genitor_granitum.h"
#include "genitor_lapis.h"
#include "genitor_saxum.h"
#include "genitor_scopulus.h"
#include "genitor_turris.h"
#include <string.h>

#define GENITORES XII

interior constans Genitor*
_genitor (
    i32 index)
{
    commutatio (index)
    {
        casus ZEPHYRUM:
            redde genitor_betula();
        casus I:
            redde genitor_lapis();
        casus II:
            redde genitor_granitum();
        casus III:
            redde genitor_saxum();
        casus IV:
            redde genitor_scopulus();
        casus V:
            redde genitor_cautes();
        casus VI:
            redde genitor_acer();
        casus VII:
            redde genitor_picea();
        casus VIII:
            redde genitor_pinus();
        casus IX:
            redde genitor_betula_lutea();
        casus X:
            redde genitor_betula_in_saxo();
        casus XI:
            redde genitor_turris();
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
